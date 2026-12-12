#include "WarpRuntime.h"
#include "FactoryWarpCommand.h"
#include "FactoryWarpSimulation.h"
#include "WarpBudget.h"
#include "WarpGuest.h"
#include "WarpSettings.h"
#include "WarpTiming.h"
#include "FactoryModPanelKeys.h"

#include "Command/ChatCommandLibrary.h"
#include "Command/CommandSender.h"
#include "Engine/Engine.h"
#include "Engine/Console.h"
#include "Engine/GameInstance.h"
#include "Engine/GameViewportClient.h"
#include "Engine/NetConnection.h"
#include "Engine/NetDriver.h"
#include "Engine/World.h"
#include "FGBuildableSubsystem.h"
#include "FGCircuitSubsystem.h"
#include "FGFactoryTickSettings.h"
#include "FGPlayerController.h"
#include "FGSaveSession.h"
#include "FactoryTick.h"
#include "Framework/Application/IInputProcessor.h"
#include "Framework/Application/SlateApplication.h"
#include "HAL/FileManager.h"
#include "InputCoreTypes.h"
#include "Misc/CommandLine.h"
#include "Misc/CoreDelegates.h"
#include "Misc/FileHelper.h"
#include "Modules/ModuleManager.h"
#include "Patching/NativeHookManager.h"
#include "Player/SMLRemoteCallObject.h"
#include "Subsystem/SubsystemActorManager.h"
#include "UI/FGLoadingScreenWidgetWrapper.h"
#include "UnrealClient.h"

DEFINE_LOG_CATEGORY_STATIC(LogFactoryTickWarp, Log, All);

namespace FactoryWarp {
namespace {
using WarpPanel::StartResult;
using WarpPanel::Outcome;
const FLinearColor ChatColor(0.45f, 0.86f, 1.f);
FString DiagnosticPath;
double Now() { return FPlatformTime::Seconds(); }

struct FRun {
    TWeakObjectPtr<UWorld> World;
    FDelegateHandle DispatchHandle;
    double Requested = 0, Advanced = 0, Started = 0, PausedAt = 0, TimePaused = 0;
    double Credit = 0, CreditAt = 0, BaseCost = 0.006, SubstepCost = 0;
    double BatchTime = 0, FactoryTime = 0, PipeTime = 0, CircuitTime = 0;
    double LastProgress = 0, NextScreen = 0, LastNetworkTick = 0, MaxNetworkGap = 0;
    uint64 Steps = 0, Updates = 0, Batches = 0, Frames = 0, NetworkTicks = 0, ScreenUpdates = 0;
    int32 Peers = 0, Assisted = 0;
    bool Limited = false, Visible = false, GamePaused = false, Saving = false, NeedRefresh = false;

    double Elapsed() const {
        return FMath::Max(0., (PausedAt ? PausedAt : Now()) - Started - TimePaused);
    }
} Run;

struct FResult {
    TWeakObjectPtr<UWorld> World;
    Outcome State = Outcome::None;
    double Added = 0, Elapsed = 0;
    bool Pending = false, Refresh = false;
} Last;

struct FFrame {
    double Start = 0, Work = 0;
    bool Stepped = false;
} Frame;

TWeakObjectPtr<UWorld> CommandWorld;
FProgressScreen Screen;
FGuestRefresh Refresh;

UWorld* GameWorld() {
    auto* Viewport = GEngine ? GEngine->GameViewport.Get() : nullptr;
    return Viewport ? Viewport->GetWorld() : nullptr;
}

bool Ready(UWorld* World) {
    return IsValid(World) && World->IsGameWorld() && World->HasBegunPlay() && !World->bIsTearingDown &&
        !World->IsInSeamlessTravel();
}

AFGPlayerController* LocalHost(UWorld* World) {
    if (!Ready(World) || (World->GetNetMode() != NM_Standalone && World->GetNetMode() != NM_ListenServer)) return nullptr;
    auto* Instance = World->GetGameInstance();
    auto* PC = Instance ? Cast<AFGPlayerController>(Instance->GetFirstLocalPlayerController()) : nullptr;
    return IsValid(PC) && PC->IsLocalPlayerController() && PC->GetWorld() == World ? PC : nullptr;
}

void Reply(UWorld* World, const FString& Message) {
    auto* Player = LocalHost(World);
    if (auto* Remote = Player ? Player->GetRemoteCallObjectOfClass<USMLRemoteCallObject>() : nullptr)
        Remote->SendChatMessage(Message, ChatColor);
}

void UpdatePeers(UWorld* World, double At) {
    auto* Driver = World->GetNetDriver();
    const int32 Count = Driver ? Driver->ClientConnections.Num() : 0;
    int32 Assisted = 0;
    if (Driver) {
        for (const auto& Connection : Driver->ClientConnections)
            if (WarpPeer(Connection)) ++Assisted;
    }
    // A joining connection counts before its player or mod list is available.
    const bool Limited = Count != Assisted;
    Run.Credit = Limited && Run.Limited ?
        FMath::Min(WarpTiming::MaxGuestCredit, Run.Credit + (At - Run.CreditAt) * WarpTiming::MaxGuestRate) : 0.;
    if (Count != Run.Peers || Assisted != Run.Assisted)
        Note(FString::Printf(TEXT("peers=%d assisted=%d limited=%d"), Count, Assisted, int32(Limited)));
    Run.Peers = Count;
    Run.Assisted = Assisted;
    Run.Limited = Limited;
    Run.CreditAt = At;
}

void HideScreen() {
    Screen.Hide();
    Run.NextScreen = 0;
}

void OnNetworkDispatch(float) {
    if (!Run.Started || Run.PausedAt) return;
    const double At = Now();
    if (Run.LastNetworkTick) Run.MaxNetworkGap = FMath::Max(Run.MaxNetworkGap, At - Run.LastNetworkTick);
    Run.LastNetworkTick = At;
    ++Run.NetworkTicks;
}

void ResetRun() {
    if (auto* World = Run.World.Get(); World && Run.DispatchHandle.IsValid())
        World->OnTickDispatch().Remove(Run.DispatchHandle);
    HideScreen();
    Run = {};
}

void ClearWorld() {
    ResetRun();
    Last = {};
    Refresh = {};
    CommandWorld.Reset();
}

void Finish(Outcome State) {
    if (!Run.Started) return;
    Last = {Run.World, State, Run.Advanced, Run.Elapsed(), true, Run.NeedRefresh};
    Note(FString::Printf(TEXT("end reason=%s target=%.3f added=%.3f elapsed=%.3f steps=%llu batches=%llu ")
        TEXT("batch_time=%.3f frames=%llu dispatches=%llu max_dispatch_gap_ms=%.3f peers=%d assisted=%d ")
        TEXT("screen_updates=%llu updates=%llu scheduler=native factory_s=%.3f pipes_s=%.3f circuits_s=%.3f"),
        State == Outcome::Complete ? TEXT("complete") : TEXT("stopped"), Run.Requested, Last.Added, Last.Elapsed,
        Run.Steps, Run.Batches, Run.BatchTime, Run.Frames, Run.NetworkTicks, 1000 * Run.MaxNetworkGap,
        Run.Peers, Run.Assisted, Run.ScreenUpdates, Run.Updates, Run.FactoryTime, Run.PipeTime, Run.CircuitTime));
    ResetRun();
}

StartResult Begin(const WarpPanel::Options& Options) {
    auto* World = GameWorld();
    if (!LocalHost(World) || !IsValid(AFGBuildableSubsystem::Get(World)) ||
        !FMath::IsFinite(Options.duration) || Options.duration < 0) return StartResult::Unavailable;
    if (Run.Started || Last.Pending) return StartResult::Busy;
    if (World->IsPaused()) return StartResult::Paused;
    Run = {};
    Run.World = World;
    Run.Requested = Options.duration;
    Run.Started = Run.LastProgress = Run.CreditAt = Now();
    Run.Visible = Options.visible;
    if (World->GetNetDriver()) Run.DispatchHandle = World->OnTickDispatch().AddStatic(&OnNetworkDispatch);
    UpdatePeers(World, Run.Started);
    Note(FString::Printf(TEXT("start target=%.3f visible=%d net_mode=%d peers=%d assisted=%d world_time=%.3f"),
        Run.Requested, int32(Run.Visible), int32(World->GetNetMode()), Run.Peers, Run.Assisted, World->GetTimeSeconds()));
    const TCHAR* Key = WarpSettings::Get().shortcutLabel.c_str();
    Reply(World, Run.Requested > 0 ?
        FString::Printf(TEXT("Factory warp started | Target %.2f factory min | %s stops"), Run.Requested / 60, Key) :
        FString::Printf(TEXT("Continuous factory warp started | %s pauses or resumes"), Key));
    return StartResult::Started;
}

bool CanControl() {
    auto* World = GameWorld();
    return Run.Started && World == Run.World.Get() && LocalHost(World);
}

void Stop() {
    if (CanControl()) Finish(Outcome::Stopped);
}

void TogglePause() {
    if (!CanControl() || Run.Requested > 0) return;
    const double At = Now();
    Run.Credit = 0;
    Run.LastNetworkTick = 0;
    if (Run.PausedAt) {
        Run.TimePaused += At - Run.PausedAt;
        Run.PausedAt = 0;
        Run.LastProgress = Run.CreditAt = At;
        Note(FString::Printf(TEXT("resume added=%.3f elapsed=%.3f"), Run.Advanced, Run.Elapsed()));
    } else {
        Run.PausedAt = At;
        HideScreen();
        Note(FString::Printf(TEXT("pause added=%.3f elapsed=%.3f"), Run.Advanced, Run.Elapsed()));
    }
}

void SetRendering(bool Enabled) {
    if (!CanControl()) return;
    Run.Visible = Enabled;
    if (Enabled) HideScreen();
}

WarpPanel::Snapshot PanelStatus() {
    WarpPanel::Snapshot State;
    auto* World = GameWorld();
    if (LocalHost(World)) State.access = WarpPanel::Access::Host;
    else if (Ready(World) && World->GetNetMode() == NM_Client) State.access = WarpPanel::Access::Guest;
    if (World && Run.World.Get() == World) {
        State.active = true;
        State.paused = Run.PausedAt != 0;
        State.gamePaused = Run.GamePaused;
        State.saving = Run.Saving;
        State.limited = Run.Limited;
        State.peers = Run.Peers;
        State.target = Run.Requested;
        State.advanced = Run.Advanced;
        State.elapsed = Run.Elapsed();
    }
    if (World && Last.World.Get() == World) {
        State.lastOutcome = Last.State;
        State.lastAdvanced = Last.Added;
        State.lastElapsed = Last.Elapsed;
    }
    return State;
}

void UpdateScreen(UWorld* World, double At) {
    if (!Run.Started || Run.Visible || Run.GamePaused || Run.PausedAt) {
        HideScreen();
        return;
    }
    if (At < Run.NextScreen) return;
    Run.NextScreen = At + 0.2;
    const auto& T = WarpPanel::CurrentText();
    const bool Timed = Run.Requested > 0;
    const double Elapsed = Run.Elapsed();
    const double Rate = Run.Advanced / FMath::Max(Elapsed, 0.001);
    const FString Heading = Timed ?
        FString::Printf(TEXT("%.1f%%"), FMath::Min(99.9, 100 * Run.Advanced / Run.Requested)) : FString(T.continuous);
    const FString Amount = Timed ?
        FString::Printf(TEXT("%.2f / %.2f"), Run.Advanced / 60, Run.Requested / 60) :
        FString::Printf(TEXT("%.2f"), Run.Advanced / 60);
    const TCHAR* Status = Run.Saving ? T.saving : At - Run.LastProgress > 2 ? T.waitingForFactory : TEXT("");
    const FString Caption = FString::Printf(TEXT("%s  ·  %s\n%s  %s %s\n%s  %.2f %s  ·  +%.1f×\n%s\n%s  ·  %s\n\n%s"),
        T.category, *Heading, T.factoryAdded, *Amount, T.minute, T.elapsed, Elapsed / 60, T.minute, Rate,
        Status, WarpSettings::Get().shortcutLabel.c_str(), Timed ? T.stop : T.pause, T.overlayHint);
    if (Screen.Present(World, Caption)) ++Run.ScreenUpdates;
    else {
        HideScreen();
        Run.Visible = true;
        Note(TEXT("No viewport available, keeping the scene visible."));
    }
}

// After the ordinary factory tick, all the game's native worker groups have
// joined. Submit extra time on this same game thread, in the original order.
void AfterFactory(FFactoryTickFunction* Tick, float Delta, ELevelTick Type, ENamedThreads::Type,
                  const FGraphEventRef&) {
    if (!IsInGameThread() || !Run.Started || Frame.Stepped || !Frame.Start || Type != LEVELTICK_All ||
        !FMath::IsFinite(Delta) || Delta <= 0 || !Tick || !IsValid(Tick->Target)) return;
    auto* World = Run.World.Get();
    auto* Factory = Tick->Target;
    if (!World || World != Factory->GetWorld() || World != GameWorld() || !LocalHost(World)) return;
    Frame.Stepped = true;
    if (Run.PausedAt || Run.GamePaused || World->IsPaused()) return;
    const auto* Save = UFGSaveSession::Get(World);
    Run.Saving = Save && Save->HasSaveGameOperationPending();
    if (Run.Saving) return;

    UpdatePeers(World, Now());
    if (Run.Limited && Run.Credit <= 0) return;
    const auto* Settings = GetDefault<UFGFactoryTickSettings>();
    const float MaxDelta = Settings->mMaxFactoryDeltaTime;
    if (!FMath::IsFinite(MaxDelta) || MaxDelta <= 0 || Settings->mMaxSubsteps < 1) {
        Note(TEXT("Factory timing settings unavailable"));
        Finish(Outcome::Stopped);
        return;
    }
    auto* Pipes = AFGPipeSubsystem::Get(World);
    auto* Circuits = AFGCircuitSubsystem::Get(World);
    if (!IsValid(Pipes) || !IsValid(Circuits)) return;
    const bool Networked = World->GetNetMode() == NM_ListenServer;
    const bool Pair = WarpTiming::CanPair(Run.Peers, MaxDelta, Settings->mMaxSubsteps);
    const double Start = Now();
    const double Deadline = WarpBudget::Deadline(Start, Frame.Start, Run.BaseCost, Run.SubstepCost,
        Run.Visible, Networked, Run.Peers != 0);
    const double NetworkDeadline = Run.Peers && Run.LastNetworkTick ? Run.LastNetworkTick + 0.12 : DBL_MAX;
    double At = Start;
    bool Stepped = false, Complete = false;
    while (!Stepped || At + (Pair && !Run.Visible ? 2 : 1) * Run.SubstepCost < Deadline) {
        if (At + Run.SubstepCost >= NetworkDeadline) break;
        const bool Room = !Run.Visible || (Run.SubstepCost > 0 && At + 2 * Run.SubstepCost < Deadline);
        const auto Step = WarpTiming::Next(MaxDelta, Pair && Room, Run.Requested > 0 ? Run.Requested - Run.Advanced : DBL_MAX);
        if (Step.Seconds <= 0 || (Run.Limited && Run.Credit < Step.Seconds)) break;

        Factory->TickFactory(Step.Seconds, Type);
        const double FactoryEnd = Now();
        FFactoryWarpSimulation::TickPipes(*Pipes, Step.Seconds);
        const double PipesEnd = Now();
        Circuits->Tick(Step.Seconds);
        const double End = Now();
        Run.FactoryTime += FactoryEnd - At;
        Run.PipeTime += PipesEnd - FactoryEnd;
        Run.CircuitTime += End - PipesEnd;
        const double Cost = (End - At) / Step.Substeps;
        Run.SubstepCost = Run.SubstepCost ? 0.9 * Run.SubstepCost + 0.1 * Cost : Cost;
        Run.Advanced += Step.Seconds;
        if (Run.Limited) Run.Credit -= Step.Seconds;
        else if (Run.Assisted) Run.NeedRefresh = true;
        Run.Steps += Step.Substeps;
        ++Run.Updates;
        At = Run.LastProgress = End;
        Stepped = true;
        if (Run.Requested > 0 && Run.Requested - Run.Advanced <= 1.e-6) {
            Complete = true;
            break;
        }
        if (Save && Save->HasSaveGameOperationPending()) { Run.Saving = true; break; }
    }
    if (Stepped) {
        Frame.Work = At - Start;
        Run.BatchTime += Frame.Work;
        ++Run.Batches;
    }
    if (Complete) Finish(Outcome::Complete);
}

void BeginFrame() {
    Frame = {Now()};
    auto* World = GameWorld();
    if (Run.Started && (Run.World.Get() != World || !LocalHost(World))) {
        Note(TEXT("warp ended on world change"));
        ClearWorld();
        return;
    }
    if (Run.Started) {
        Run.GamePaused = World->IsPaused();
        if (!Run.PausedAt) ++Run.Frames;
    }
}

void EndFrame() {
    const double At = Now();
    auto* World = GameWorld();
    if (Run.Started && (!World || Run.World.Get() != World)) ClearWorld();
    if (Run.Started) {
        if (Frame.Work > 0) Run.BaseCost = 0.9 * Run.BaseCost + 0.1 * FMath::Max(0., At - Frame.Start - Frame.Work);
        if (Run.PausedAt && Run.NeedRefresh) {
            Refresh.Send(World);
            Run.NeedRefresh = false;
        }
    }
    Frame.Start = 0;
    if (World && CommandWorld.Get() != World && LocalHost(World)) {
        if (auto* Manager = World->GetSubsystem<USubsystemActorManager>()) {
            if (auto* Commands = Manager->GetSubsystemActor<AChatCommandSubsystem>()) {
                Commands->RegisterCommand(TEXT("FactoryTickWarp"), AFactoryWarpCommand::StaticClass());
                CommandWorld = World;
                Note(TEXT("SML registered /tick"));
            }
        }
    }
    UpdateScreen(World, At);
    if (Last.World.Get() != World || !World) Last = {};
    if (Last.Pending) {
        Last.Pending = false;
        if (Last.Refresh) Refresh.Send(World);
        Reply(World, FString::Printf(TEXT("Factory warp %s | +%.2f factory min | %.2f real min"),
            Last.State == Outcome::Complete ? TEXT("complete 100%") : TEXT("stopped"), Last.Added / 60, Last.Elapsed / 60));
    }
    Refresh.Tick(World, At);
    static const WarpPanel::Controls Controls{
        PanelStatus, Begin, Stop, TogglePause, SetRendering, WarpTiming::ParseMinutes
    };
    WarpPanel::Update(Controls, At, Screen.IsOpen());
}

uint32 KeyboardChord(const FKeyEvent& Event) {
    const FKey Key = Event.GetKey();
    if (Key.IsModifierKey() || Key.IsGamepadKey() || Key.IsMouseButton()) return 0;
    uint32 Code = Event.GetKeyCode();
    if (!Code) {
        const uint32 *VirtualKey = nullptr, *Character = nullptr;
        FInputKeyManager::Get().GetCodesFromKey(Key, VirtualKey, Character);
        if (VirtualKey) Code = *VirtualKey;
        else if (Key == EKeys::Tilde) Code = 0xc0;
        else if (Character && FChar::IsAlnum(static_cast<TCHAR>(*Character)))
            Code = FChar::ToUpper(static_cast<TCHAR>(*Character));
    }
    if (!Code || Code > 255) return 0;
    return Code | (Event.IsControlDown() ? FMP_KEY_CTRL : 0) | (Event.IsAltDown() ? FMP_KEY_ALT : 0) |
        (Event.IsShiftDown() ? FMP_KEY_SHIFT : 0) | (Event.IsCommandDown() ? FMP_KEY_WIN : 0);
}

class FWarpShortcut final : public IInputProcessor {
    FKey Held;
public:
    void Tick(float, FSlateApplication&, TSharedRef<ICursor>) override {}
    bool HandleKeyDownEvent(FSlateApplication& App, const FKeyEvent& Event) override {
        if (Event.IsRepeat()) return Held == Event.GetKey();
        const uint32 Chord = WarpSettings::Get().shortcut;
        if (KeyboardChord(Event) != Chord || App.AnyMenusVisible() || !WarpPanel::CanUseShortcut(Chord)) return false;
        // The older panel API only tells us whether the panel is open.
        auto* Viewport = GEngine ? GEngine->GameViewport.Get() : nullptr;
        if (!Viewport || !Viewport->Viewport ||
            (!Viewport->Viewport->HasFocus() && !Viewport->Viewport->HasMouseCapture()) ||
            (Viewport->ViewportConsole && Viewport->ViewportConsole->ConsoleActive())) return false;
        for (auto Widget = App.GetKeyboardFocusedWidget(); Widget; Widget = Widget->GetParentWidget()) {
            const FName Kind = Widget->GetType();
            if (Kind == TEXT("SEditableText") || Kind == TEXT("SMultiLineEditableText") || Kind == TEXT("SInputKeySelector")) return false;
        }
        auto* Player = LocalHost(GameWorld());
        if (!Player || Player->IsPauseMenuOpen() || Player->ShouldShowMouseCursor()) return false;
        if (Run.Started) {
            if (Run.Requested > 0) Stop();
            else TogglePause();
        } else if (Begin({0, WarpSettings::Get().renderScene}) != StartResult::Started) return false;
        Held = Event.GetKey();
        return true;
    }
    bool HandleKeyUpEvent(FSlateApplication&, const FKeyEvent& Event) override {
        if (Held != Event.GetKey()) return false;
        Held = FKey();
        return true;
    }
};
}

void Note(const FString& Message) {
    UE_LOG(LogFactoryTickWarp, Display, TEXT("%s"), *Message);
    if (!DiagnosticPath.IsEmpty()) {
        const FString Line = FString::Printf(TEXT("%.3f %s"), Now(), *Message) + LINE_TERMINATOR;
        FFileHelper::SaveStringToFile(Line, *DiagnosticPath, FFileHelper::EEncodingOptions::ForceUTF8WithoutBOM,
            &IFileManager::Get(), FILEWRITE_Append);
    }
}

EExecutionStatus HandleCommand(UCommandSender* Sender, const TArray<FString>& Args) {
    if (!IsValid(Sender)) return EExecutionStatus::UNCOMPLETED;
    auto* Player = Sender->GetPlayer();
    if (!IsValid(Player) || Player != LocalHost(GameWorld())) {
        Sender->SendChatMessage(TEXT("Only the local host can control factory warp."), FLinearColor::Red);
        Note(TEXT("guest command denied"));
        return EExecutionStatus::INSUFFICIENT_PERMISSIONS;
    }
    if (Args.IsEmpty() || Args[0].Equals(TEXT("status"), ESearchCase::IgnoreCase)) {
        if (!Run.Started) Sender->SendChatMessage(TEXT("Factory warp idle. Use /tick warp [minutes or forever] [visible]."));
        else {
            const double Elapsed = Run.Elapsed();
            const FString Target = Run.Requested > 0 ? FString::Printf(TEXT(" / %.2f"), Run.Requested / 60) : FString();
            Sender->SendChatMessage(FString::Printf(TEXT("Factory warp %s | %.2f%s factory min | %.2f real min | +%.2f× avg"),
                Run.PausedAt ? TEXT("paused") : Run.Saving ? TEXT("saving") : TEXT("running"), Run.Advanced / 60,
                *Target, Elapsed / 60, Run.Advanced / FMath::Max(0.001, Elapsed)), ChatColor);
        }
        return EExecutionStatus::COMPLETED;
    }
    if (Args[0].Equals(TEXT("stop"), ESearchCase::IgnoreCase)) {
        if (Run.Started) Stop();
        else Sender->SendChatMessage(TEXT("Factory warp is idle."));
        return EExecutionStatus::COMPLETED;
    }
    WarpPanel::Options Options;
    bool HasDuration = false;
    if (!Args[0].Equals(TEXT("warp"), ESearchCase::IgnoreCase)) return EExecutionStatus::BAD_ARGUMENTS;
    for (int32 I = 1; I < Args.Num(); ++I) {
        const auto& Word = Args[I];
        if (Word.Equals(TEXT("visible"), ESearchCase::IgnoreCase) && !Options.visible) Options.visible = true;
        else if (!HasDuration) {
            HasDuration = true;
            if (!Word.Equals(TEXT("forever"), ESearchCase::IgnoreCase)) {
                Options.duration = WarpTiming::ParseMinutes(*Word);
                if (Options.duration < 0.06) return EExecutionStatus::BAD_ARGUMENTS;
            }
        } else return EExecutionStatus::BAD_ARGUMENTS;
    }
    Options.visible |= WarpSettings::Get().renderScene;
    const auto Result = Begin(Options);
    if (Result == StartResult::Started) return EExecutionStatus::COMPLETED;
    Sender->SendChatMessage(Result == StartResult::Busy ? TEXT("A factory warp is already active.") :
        Result == StartResult::Paused ? TEXT("Resume the game first.") : TEXT("Load a world first."), FLinearColor::Red);
    return EExecutionStatus::UNCOMPLETED;
}

class FFactoryTickWarpModule final : public IModuleInterface {
    TSharedPtr<FWarpShortcut> Shortcut;
    FDelegateHandle FactoryHandle, MessageHandle, StartHandle, EndHandle, CleanupHandle;
public:
    void StartupModule() override {
#if !WITH_EDITOR
        if (IsRunningCommandlet() || !FSlateApplication::IsInitialized()) return;
        FParse::Value(FCommandLine::Get(), TEXT("FactoryTickWarpLog="), DiagnosticPath);
        WarpSettings::Load();
        Shortcut = MakeShared<FWarpShortcut>();
        FSlateApplication::Get().RegisterInputPreProcessor(Shortcut);
        FFactoryTickFunction Sample;
        FactoryHandle = SUBSCRIBE_METHOD_VIRTUAL_AFTER(FFactoryTickFunction::ExecuteTick, &Sample, &AfterFactory);
        MessageHandle = SUBSCRIBE_UOBJECT_METHOD(USMLRemoteCallObject, SendChatMessage_Implementation,
            [](auto& Scope, USMLRemoteCallObject* Remote, const FString& Message, const FLinearColor&) {
                if (Refresh.Receive(Remote, Message)) Scope.Cancel();
            });
        StartHandle = FCoreDelegates::OnBeginFrame.AddStatic(&BeginFrame);
        EndHandle = FCoreDelegates::OnEndFrame.AddStatic(&EndFrame);
        CleanupHandle = FWorldDelegates::OnWorldCleanup.AddLambda([](UWorld* World, bool, bool) {
            if (World == Run.World.Get() || World == Last.World.Get() || World == Refresh.World.Get() ||
                World == CommandWorld.Get()) ClearWorld();
        });
        Note(TEXT("Factory Tick Warp 0.7.0 ready (SML native module)"));
#endif
    }

    void ShutdownModule() override {
#if !WITH_EDITOR
        if (!Shortcut) return;
        FCoreDelegates::OnBeginFrame.Remove(StartHandle);
        FCoreDelegates::OnEndFrame.Remove(EndHandle);
        FWorldDelegates::OnWorldCleanup.Remove(CleanupHandle);
        if (FSlateApplication::IsInitialized()) FSlateApplication::Get().UnregisterInputPreProcessor(Shortcut);
        Shortcut.Reset();
        UNSUBSCRIBE_UOBJECT_METHOD(USMLRemoteCallObject, SendChatMessage_Implementation, MessageHandle);
        UNSUBSCRIBE_METHOD(FFactoryTickFunction::ExecuteTick, FactoryHandle);
        ClearWorld();
        WarpPanel::Shutdown();
#endif
    }
};
}

IMPLEMENT_MODULE(FactoryWarp::FFactoryTickWarpModule, FactoryTickWarp)
