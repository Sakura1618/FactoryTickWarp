#include "Native.h"
#include "Bindings.h"
#include "MachineGroups.h"
#include "LoadingScreen.h"
#include "WarpPanel.h"
#include <MinHook.h>
#include <shellapi.h>
#include <share.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdarg>
#include <limits>
#include <new>

namespace {
using native::Address;
using native::Color;
using native::Now;
using native::ObjectArray;
using native::Read;
using native::String;
using native::Write;
using WarpPanel::SecondsPerMinute;
using WarpOptions = WarpPanel::Options;

constexpr int Standalone = 0;
constexpr int ListenServer = 2;
constexpr int RemoteClient = 3;
constexpr int FullWorldTick = 2;
constexpr float MaximumStep = 0.033f;
constexpr double ScreenInterval = 0.20;
constexpr double StopPollInterval = 0.016;
constexpr double MaxUnattendedBatch = 0.28;
constexpr double MaxDispatchDelay = 0.12;
constexpr double ExtraRateWithStockClients = 1.65;
constexpr double ExtraCreditLimit = 0.075;
constexpr float StockClientFrameRate = 60.0f;
constexpr wchar_t ModName[] = L"FactoryTickWarp";
constexpr std::wstring_view ResyncPrefix = L"[FactoryTickWarp/v1] conveyors ";
constexpr Color MessageColor{0.45f, 0.86f, 1.0f, 1.0f};
constexpr Color ErrorColor{1.0f, 0.50f, 0.35f, 1.0f};

using EngineTick = void (*)(void*, float, bool);
using FactoryExecute = void (*)(void*, float, int, int, const void*);
using FactoryTick = void (*)(void*, float, int);
using ViewportDraw = void (*)(void*, bool);
using SlateDraw = void (*)(void*, const std::uintptr_t*);
using TickRate = float (*)(const void*, float, bool);
using ActorTick = void (*)(void*, float);
using ChatCommand = void (*)(void*, const String&);
using ChatMessage = void (*)(void*, const String&, const Color&);
using Predicate = bool (*)(const void*);
using Getter = void* (*)(const void*);
using GetSingleton = void* (*)();
using GetRco = void* (*)(void*, const void* const*);
using NetMode = int (*)(const void*);
using HasMod = bool (*)(const void*, const String&);
using NotifyChain = bool (*)(void*, void*);
using IsA = bool (*)(void* const*, const void*);

struct Game {
    EngineTick originalEngine{};
    FactoryExecute originalFactory{};
    ViewportDraw originalViewport{};
    SlateDraw originalSlate{};
    TickRate originalTickRate{};
    ActorTick originalDispatch{};
    ChatCommand originalChat{};
    ChatMessage originalClientMessage{};
    FactoryTick factoryTick{};
    GetSingleton factorySettings{}, playerClass{}, rcoClass{};
    ActorTick simulatePipes{}, tickCircuits{};
    Getter actorWorld{}, engineWorld{}, firstPlayer{}, senderPlayer{};
    Getter pipeSubsystem{}, circuitSubsystem{}, saveSession{}, conveyorSubsystem{};
    Predicate isGameWorld{}, begunPlay{}, paused{}, seamlessTravel{}, localPlayer{}, hasSegments{};
    NetMode netMode{};
    NotifyChain requestChain{};
    GetRco getRco{};
    ChatMessage sendMessage{};
    HasMod hasRemoteMod{};
    IsA isA{};
} game;

struct Run {
    void* world{};
    const void* driver{};
    double requested{}, advanced{}, started{}, lastProgress{}, nextScreen{};
    double credit{}, creditAt{}, lastDispatch{}, maxDispatchGap{}, substepCost{};
    double previousBaseCost{0.006}, batchTime{}, factoryTime{}, pipeTime{}, circuitTime{};
    std::uint64_t steps{}, updates{}, batches{}, frames{}, dispatches{}, viewportSkips{}, slateSkips{}, screenDraws{};
    bool visible{}, paused{}, saving{}, usedFastWithPeers{}, limited{};
    int peers{}, assistedPeers{};
} run;

struct Frame {
    double started{}, addedWork{};
    bool inEngine{}, ranFactory{};
} frame;

struct Completion {
    void* world{};
    wchar_t text[240]{};
    bool refreshGuests{};
} completion;

struct LastRun {
    const void* world{};
    WarpPanel::Outcome outcome{};
    double advanced{}, elapsed{};
} lastRun;

struct ConveyorRefresh {
    void* world{};
    float through{};
    double receivedAt{}, requestedAt{};
    int nextChain{}, requested{};
    bool rebased{};
} refresh;

LoadingScreen loadingScreen;
bool screenAvailable{}, screenDue{};
DWORD gameThread{};
FILE* logFile{};
bool hooksStarted{}, stopHeld{};
void* currentEngine{};
native::Free unrealFree{};

bool OnGameThread() { return GetCurrentThreadId() == gameThread; }

void Log(const wchar_t* format, ...) {
    wchar_t message[768]{};
    va_list arguments;
    va_start(arguments, format);
    _vsnwprintf_s(message, std::size(message), _TRUNCATE, format, arguments);
    va_end(arguments);
    OutputDebugStringW(message);
    if (logFile) {
        std::fwprintf(logFile, L"%.3f %ls\n", Now(), message);
        std::fflush(logFile);
    }
}

bool ReadyWorld(const void* world) {
    return world && game.isGameWorld(world) && game.begunPlay(world) && !game.seamlessTravel(world);
}

bool Authority(const void* world) {
    if (!ReadyWorld(world)) return false;
    const int mode = game.netMode(world);
    return mode == Standalone || mode == ListenServer;
}

void* PlayerFromRco(void* remote) {
    const void* sender = Read<void*>(remote, ABI::SenderOffset);
    return sender ? game.senderPlayer(sender) : nullptr;
}

void* RemoteCallObject(void* player) {
    if (!player || !game.isA(&player, game.playerClass())) return nullptr;
    const void* remoteClass = game.rcoClass();
    return remoteClass ? game.getRco(player, &remoteClass) : nullptr;
}

void Reply(void* remote, const wchar_t* text, bool error = false) {
    if (remote) game.sendMessage(remote, String(text), error ? ErrorColor : MessageColor);
}

void ReplyToHost(void* world, const wchar_t* text) {
    if (void* player = game.firstPlayer(world); player && game.localPlayer(player)) {
        Reply(RemoteCallObject(player), text);
    }
}

bool ShowingWarpScreen() { return run.world && !run.visible && !run.paused; }

double ProgressPercent() {
    return run.requested > 0 ? std::clamp(100 * run.advanced / run.requested, 0.0, 100.0) : 0;
}

void FormatProgress(wchar_t (&text)[288], double elapsed) {
    const double minutes = run.advanced / SecondsPerMinute;
    const double realMinutes = elapsed / SecondsPerMinute;
    const double rate = run.advanced / std::max(elapsed, 0.001);
    if (run.requested > 0) {
        swprintf_s(text, L"Factory warp %.1f%% | %.2f / %.2f factory min | %.2f real min | +%.1f× avg",
            std::min(99.9, ProgressPercent()), minutes, run.requested / SecondsPerMinute, realMinutes, rate);
    } else {
        swprintf_s(text, L"Factory warp running continuously | %.2f factory min | %.2f real min | +%.1f× avg",
            minutes, realMinutes, rate);
    }
}

void UpdateWarpScreen(double now) {
    if (!ShowingWarpScreen()) {
        loadingScreen.Hide();
        screenDue = false;
        run.nextScreen = 0;
        return;
    }
    if (!screenAvailable || now < run.nextScreen) return;
    run.nextScreen = now + ScreenInterval;
    const double elapsed = now - run.started;
    const double minutes = run.advanced / SecondsPerMinute;
    const double realMinutes = elapsed / SecondsPerMinute;
    const double rate = run.advanced / std::max(elapsed, 0.001);
    const wchar_t* status = run.saving ? L"Saving  ·  F7 stops warp" :
        (now - run.lastProgress > 2 ? L"Waiting for factory updates  ·  F7 stops warp" : L"F7  Stop warp");

    wchar_t label[448]{};
    if (run.requested > 0) {
        const double percent = std::min(99.9, ProgressPercent());
        constexpr int segments = 20;
        const int filled = static_cast<int>(percent * segments / 100);
        wchar_t bar[segments + 1]{};
        std::fill_n(bar, filled, L'━');
        std::fill(bar + filled, bar + segments, L'─');
        swprintf_s(label, L"Factory Tick Warp  ·  %.1f%%\n%ls\nFactory time added  %.2f / %.2f min\n"
            L"Real elapsed  %.2f min    +%.1f× avg\n%ls",
            percent, bar, minutes, run.requested / SecondsPerMinute, realMinutes, rate, status);
    } else {
        swprintf_s(label, L"Factory Tick Warp  ·  Running continuously\nFactory time added  %.2f min\n"
            L"Real elapsed  %.2f min    +%.1f× avg\n%ls",
            minutes, realMinutes, rate, status);
    }
    if (loadingScreen.Present(run.world, label)) {
        screenDue = true;
    } else {
        loadingScreen.Hide();
        run.visible = true;
        screenDue = false;
        Log(L"Warp loading screen could not open. Keeping the scene visible.");
    }
}

ObjectArray Connections(const void* world) {
    const void* driver = Read<void*>(world, ABI::WorldNetDriver);
    return driver ? Read<ObjectArray>(driver, ABI::ClientConnections) : ObjectArray{};
}

void* PeerWithMod(const void* connection) {
    if (!connection) return nullptr;
    void* player = Read<void*>(connection, ABI::ConnectionActor);
    void* remote = RemoteCallObject(player);
    return remote && game.hasRemoteMod(remote, String(ModName)) ? remote : nullptr;
}

void UpdatePeers(const void* world, double now) {
    const auto clients = Connections(world);
    int assisted = 0;
    if (clients.Valid()) {
        for (int index = 0; index < clients.count; ++index) {
            if (PeerWithMod(clients.data[index])) ++assisted;
        }
    }
    const int count = clients.Valid() ? clients.count : 1;
    const bool limited = assisted != count;
    if (limited && run.limited) {
        run.credit = std::min(ExtraCreditLimit, run.credit + (now - run.creditAt) * ExtraRateWithStockClients);
    } else if (limited) {
        run.credit = 0;
    }
    if (count != run.peers || assisted != run.assistedPeers) {
        Log(L"peers=%d assisted=%d limited=%d", count, assisted, limited);
    }
    run.creditAt = now;
    run.limited = limited;
    run.peers = count;
    run.assistedPeers = assisted;
}

void EndRun(const wchar_t* reason, bool sendCompletion = true) {
    if (!run.world) return;
    const double elapsed = Now() - run.started;
    Log(L"end reason=%ls target=%.3f added=%.3f elapsed=%.3f steps=%llu batches=%llu batch_time=%.3f frames=%llu "
        L"dispatches=%llu max_dispatch_gap_ms=%.3f viewport_skips=%llu slate_skips=%llu peers=%d assisted=%d screen_draws=%llu "
        L"updates=%llu scheduled_passes=%llu factory_s=%.3f pipes_s=%.3f circuits_s=%.3f",
        reason, run.requested, run.advanced, elapsed, run.steps, run.batches, run.batchTime, run.frames, run.dispatches,
        1000 * run.maxDispatchGap, run.viewportSkips, run.slateSkips, run.peers, run.assistedPeers, run.screenDraws,
        run.updates, MachineGroups::ScheduledPasses(), run.factoryTime, run.pipeTime, run.circuitTime);
    if (sendCompletion) {
        completion.world = run.world;
        completion.refreshGuests = run.usedFastWithPeers;
        const bool finished = std::wcscmp(reason, L"complete") == 0;
        lastRun = {run.world, finished ? WarpPanel::Outcome::Complete : WarpPanel::Outcome::Stopped,
                   run.advanced, elapsed};
        swprintf_s(completion.text, L"Factory warp %ls | +%.2f factory min | %.2f real min",
            finished ? L"complete 100%" : L"stopped", run.advanced / SecondsPerMinute, elapsed / SecondsPerMinute);
    }
    loadingScreen.Hide();
    screenDue = false;
    run = {};
}

void PublishCompletion(void* world) {
    if (world != completion.world || !Authority(world)) {
        completion = {};
        return;
    }
    ReplyToHost(world, completion.text);
    if (completion.refreshGuests) {
        const auto clients = Connections(world);
        const void* conveyor = game.conveyorSubsystem(world);
        if (clients.Valid() && conveyor) {
            wchar_t signal[96]{};
            swprintf_s(signal, L"%.*ls%.9g", static_cast<int>(ResyncPrefix.size()), ResyncPrefix.data(),
                static_cast<double>(Read<float>(conveyor, ABI::ConveyorServerTime)));
            for (int index = 0; index < clients.count; ++index) {
                if (void* remote = PeerWithMod(clients.data[index])) Reply(remote, signal);
            }
        }
    }
    completion = {};
}

std::wstring_view TakeWord(std::wstring_view& line) {
    constexpr std::wstring_view spaces = L" \t\r\n";
    const auto start = line.find_first_not_of(spaces);
    if (start == std::wstring_view::npos) {
        line = {};
        return {};
    }
    line.remove_prefix(start);
    const auto end = line.find_first_of(spaces);
    const auto word = line.substr(0, end);
    line.remove_prefix(word.size());
    return word;
}

bool Equal(std::wstring_view a, std::wstring_view b) {
    return a.size() == b.size() && _wcsnicmp(a.data(), b.data(), a.size()) == 0;
}

double ParseMinutes(std::wstring_view word) {
    if (word.empty() || word.size() > 18) return 0;
    double minutes = 0;
    double weight = 0;
    for (wchar_t character : word) {
        if (character == L'.' && weight == 0) { weight = 1; continue; }
        if (character < L'0' || character > L'9') return 0;
        const int digit = character - L'0';
        if (weight > 0) {
            weight *= 0.1;
            minutes += digit * weight;
        } else {
            minutes = minutes * 10 + digit;
        }
    }
    return minutes * SecondsPerMinute;
}

bool ReadWarpOptions(std::wstring_view line, WarpOptions& result) {
    bool durationSet = false;
    for (auto word = TakeWord(line); !word.empty(); word = TakeWord(line)) {
        if (Equal(word, L"visible") && !result.visible) {
            result.visible = true;
        } else if (!durationSet && Equal(word, L"forever")) {
            durationSet = true;
        } else if (!durationSet) {
            result.duration = ParseMinutes(word);
            if (result.duration < 0.001 * SecondsPerMinute) return false;
            durationSet = true;
        } else {
            return false;
        }
    }
    return true;
}

WarpPanel::StartResult BeginWarp(void* world, void* player, void* remote, const WarpOptions& options) {
    using WarpPanel::StartResult;
    if (!Authority(world) || !player || !game.localPlayer(player)) return StartResult::Unavailable;
    if (run.world || completion.world) return StartResult::Busy;
    if (game.paused(world)) return StartResult::Paused;

    run = {};
    MachineGroups::BeginRun();
    run.world = world;
    run.driver = Read<void*>(world, ABI::WorldNetDriver);
    run.requested = options.duration;
    run.started = run.lastProgress = run.creditAt = Now();
    run.visible = options.visible || !screenAvailable;
    UpdatePeers(world, run.started);
    stopHeld = (GetAsyncKeyState(VK_F7) & 0x8000) != 0;
    Log(L"start target=%.3f visible=%d net_mode=%d peers=%d assisted=%d world_time=%.3f",
        run.requested, run.visible, game.netMode(world), run.peers, run.assistedPeers,
        Read<double>(world, ABI::WorldTime));
    if (run.requested > 0) {
        wchar_t starting[192]{};
        swprintf_s(starting, L"Factory warp started | Target %.2f factory min | F7 stops",
            run.requested / SecondsPerMinute);
        Reply(remote, starting);
    } else {
        Reply(remote, L"Continuous factory warp started | F7 stops");
    }
    return StartResult::Started;
}

void HandleChat(void* remote, const String& command) {
    if (!OnGameThread()) { game.originalChat(remote, command); return; }
    auto line = command.View();
    const auto commandName = TakeWord(line);
    if (!Equal(commandName, L"tick") && !Equal(commandName, L"factorytickwarp:tick")) {
        game.originalChat(remote, command);
        return;
    }

    void* player = PlayerFromRco(remote);
    void* world = player ? game.actorWorld(player) : nullptr;
    if (!Authority(world) || !game.localPlayer(player)) {
        Reply(remote, L"Only the local host can control factory warp.", true);
        Log(L"guest command denied");
        return;
    }

    const auto action = TakeWord(line);
    if (action.empty() || Equal(action, L"status")) {
        wchar_t status[288]{};
        if (run.world == world) {
            FormatProgress(status, Now() - run.started);
            Reply(remote, status);
        } else {
            Reply(remote, L"Factory warp idle. Use /tick warp [minutes or forever] [visible].");
        }
        return;
    }
    if (Equal(action, L"stop")) {
        if (run.world == world) EndRun(L"stopped");
        else Reply(remote, L"Factory warp is idle.");
        return;
    }

    WarpOptions options;
    if (!Equal(action, L"warp") || !ReadWarpOptions(line, options)) {
        Reply(remote, L"Usage: /tick warp [minutes or forever] [visible]", true);
        return;
    }
    switch (BeginWarp(world, player, remote, options)) {
    case WarpPanel::StartResult::Busy:
        Reply(remote, L"A factory warp is already running or finishing.", true);
        break;
    case WarpPanel::StartResult::Paused:
        Reply(remote, L"Resume the game to start a factory warp.", true);
        break;
    case WarpPanel::StartResult::Unavailable:
        Reply(remote, L"Only the local host can control factory warp.", true);
        break;
    case WarpPanel::StartResult::Started:
        break;
    }
}

void* PanelWorld() { return currentEngine ? game.engineWorld(currentEngine) : nullptr; }

void* LocalHost(void* world) {
    if (!Authority(world)) return nullptr;
    void* player = game.firstPlayer(world);
    return player && game.localPlayer(player) ? player : nullptr;
}

WarpPanel::Snapshot PanelStatus() {
    using WarpPanel::Access;
    WarpPanel::Snapshot state;
    void* world = PanelWorld();
    if (LocalHost(world)) {
        state.access = Access::Host;
    } else if (ReadyWorld(world) && game.netMode(world) == RemoteClient) {
        state.access = Access::Guest;
    }
    if (world && run.world == world) {
        state.active = true;
        state.paused = run.paused;
        state.saving = run.saving;
        state.limited = run.limited;
        state.peers = run.peers;
        state.target = run.requested;
        state.advanced = run.advanced;
        state.elapsed = Now() - run.started;
    }
    if (world && lastRun.world == world) {
        state.lastOutcome = lastRun.outcome;
        state.lastAdvanced = lastRun.advanced;
        state.lastElapsed = lastRun.elapsed;
    }
    return state;
}

WarpPanel::StartResult BeginFromPanel(const WarpOptions& options) {
    void* world = PanelWorld();
    void* player = LocalHost(world);
    return BeginWarp(world, player, RemoteCallObject(player), options);
}

void StopFromPanel() {
    void* world = PanelWorld();
    if (world && run.world == world && LocalHost(world)) EndRun(L"stopped");
}

bool StopPressed() {
    const bool down = (GetAsyncKeyState(VK_F7) & 0x8000) != 0;
    const bool pressed = down && !stopHeld;
    stopHeld = down;
    if (!pressed) return false;
    DWORD owner{};
    GetWindowThreadProcessId(GetForegroundWindow(), &owner);
    return owner == GetCurrentProcessId();
}

double BatchDeadline(double now, bool networked) {
    if (!run.peers && !run.visible) {
        // Put most of the wall time into native substeps, even if the regular world frame is expensive.
        return now + std::clamp(12 * run.previousBaseCost, 0.08, MaxUnattendedBatch);
    }
    const double framePeriod = networked ? 1.0 / 30 : 1.0 / 20;
    const double slice = framePeriod - std::max(0.005, run.previousBaseCost + 0.002);
    return std::max(now + 0.006, std::min(now + slice, frame.started + framePeriod - 0.002));
}

void ExecuteFactory(void* tick, float delta, int type, int thread, const void* event) {
    game.originalFactory(tick, delta, type, thread, event);
    if (!OnGameThread() || !run.world || !frame.inEngine || frame.ranFactory ||
        type != FullWorldTick || !std::isfinite(delta) || delta <= 0.0f) return;

    void* factory = Read<void*>(tick, ABI::FactoryTarget);
    if (!factory || game.actorWorld(factory) != run.world) return;
    frame.ranFactory = true;
    void* world = run.world;
    if (run.paused || game.paused(world) || game.seamlessTravel(world)) return;
    const void* save = game.saveSession(world);
    run.saving = save && Read<bool>(save, ABI::SavePending);
    if (run.saving) return;

    const bool networked = game.netMode(world) == ListenServer;
    UpdatePeers(world, Now());
    if (run.limited && run.credit <= 0) return;

    const void* settings = game.factorySettings();
    const float maxDelta = settings ? Read<float>(settings, ABI::MaxDelta) : 0;
    const int maxSubsteps = settings ? Read<int>(settings, ABI::MaxSubsteps) : 0;
    if (!std::isfinite(maxDelta) || maxDelta <= 0 || maxSubsteps < 1) {
        EndRun(L"stopped (factory settings unavailable)");
        return;
    }
    // Factory and pipe ticks both subdivide this interval inside the engine.
    // Never cross its configured clamp or let a native substep exceed 33 ms.
    const float singleStep = std::min(maxDelta, MaximumStep);
    const bool canPair = !run.peers && maxSubsteps >= 2 && maxDelta <= MaximumStep;
    const int preferredSubsteps = canPair && !run.visible ? 2 : 1;
    void* pipe = game.pipeSubsystem(world);
    void* circuit = game.circuitSubsystem(world);
    if (!pipe || !circuit) return;

    const double batchStart = Now();
    const double deadline = BatchDeadline(batchStart, networked);
    const double dispatchDeadline = networked && run.peers && run.lastDispatch ?
        run.lastDispatch + MaxDispatchDelay : std::numeric_limits<double>::infinity();
    double now = batchStart;
    double nextStopPoll = frame.started + StopPollInterval;
    bool stepped = false;
    const wchar_t* endReason = nullptr;
    while (!stepped || now + preferredSubsteps * run.substepCost < deadline) {
        if (now + run.substepCost >= dispatchDeadline) break;
        if (now >= nextStopPoll) {
            if (StopPressed()) { endReason = L"stopped"; break; }
            nextStopPoll = now + StopPollInterval;
        }
        // In the visible scene, learn the price of one substep before pairing
        // and keep single updates available for the end of the frame budget.
        const bool roomForPair = !run.visible || (run.substepCost > 0 && now + 2 * run.substepCost < deadline);
        const float step = canPair && roomForPair ? 2 * singleStep : singleStep;
        const float dt = run.requested > 0 ?
            static_cast<float>(std::min<double>(step, run.requested - run.advanced)) : step;
        if (run.limited && run.credit < dt) break;
        const int substeps = dt > maxDelta ? 2 : 1;

        // The native parallel groups complete before another phase can touch their state.
        // The small saves finish an entire substep in well under a millisecond.
        const bool balanceMachines = !run.peers && run.substepCost >= 0.001;
        MachineGroups::Tick(game.factoryTick, factory, dt, type, balanceMachines);
        const double factoryEnd = Now();
        game.simulatePipes(pipe, dt);
        const double pipeEnd = Now();
        game.tickCircuits(circuit, dt);
        const double end = Now();
        run.factoryTime += factoryEnd - now;
        run.pipeTime += pipeEnd - factoryEnd;
        run.circuitTime += end - pipeEnd;
        const double cost = (end - now) / substeps;
        now = end;
        stepped = true;
        run.substepCost = run.substepCost == 0 ? cost : 0.90 * run.substepCost + 0.10 * cost;
        run.advanced += dt;
        if (run.limited) run.credit -= dt;
        if (!run.limited && run.assistedPeers) run.usedFastWithPeers = true;
        run.steps += substeps;
        ++run.updates;
        run.lastProgress = end;
        if (run.requested > 0 && run.requested - run.advanced <= 0.000001) {
            endReason = L"complete";
            break;
        }
    }
    if (stepped) {
        const double spent = now - batchStart;
        frame.addedWork += spent;
        run.batchTime += spent;
        ++run.batches;
    }
    if (endReason) EndRun(endReason);
}

void Dispatch(void* driver, float delta) {
    if (OnGameThread() && run.world && driver == run.driver) {
        const double now = Now();
        if (run.lastDispatch) run.maxDispatchGap = std::max(run.maxDispatchGap, now - run.lastDispatch);
        run.lastDispatch = now;
        ++run.dispatches;
    }
    game.originalDispatch(driver, delta);
}

void DrawViewports(void* engine, bool present) {
    if (OnGameThread() && ShowingWarpScreen() && game.engineWorld(engine) == run.world) {
        ++run.viewportSkips;
        return;
    }
    game.originalViewport(engine, present);
}

void DrawSlate(void* slate, const std::uintptr_t* window) {
    // The all-window call passes a null TSharedPtr. Always let targeted draws release their reference.
    if (OnGameThread() && ShowingWarpScreen() && window && !window[0] && !window[1]) {
        if (!screenDue) { ++run.slateSkips; return; }
        screenDue = false;
        ++run.screenDraws;
    }
    game.originalSlate(slate, window);
}

float GetTickRate(const void* engine, float delta, bool smooth) {
    if (OnGameThread() && ShowingWarpScreen()) {
        // Time credit limits the speed with stock clients. Waiting for credit at 60 Hz avoids a busy loop.
        return run.limited ? StockClientFrameRate : 0.0f;
    }
    return game.originalTickRate(engine, delta, smooth);
}

void ReceiveChat(void* remote, const String& text, const Color& color) {
    if (!OnGameThread() || !text.View().starts_with(ResyncPrefix)) {
        game.originalClientMessage(remote, text, color);
        return;
    }
    void* player = PlayerFromRco(remote);
    void* world = player ? game.actorWorld(player) : nullptr;
    if (!ReadyWorld(world) || game.netMode(world) != RemoteClient) return;
    const auto field = text.View().substr(ResyncPrefix.size());
    if (field.empty() || field.size() > 24) return;
    wchar_t value[25]{};
    std::copy(field.begin(), field.end(), value);
    wchar_t* end{};
    const float through = std::wcstof(value, &end);
    if (end != value + field.size() || !std::isfinite(through) || through < 0) return;
    refresh = {world, through, Now()};
    Log(L"guest refresh signal through=%.3f", static_cast<double>(through));
}

void RefreshConveyors(void* world, double now) {
    if (world != refresh.world || !ReadyWorld(world) || game.netMode(world) != RemoteClient) {
        refresh = {};
        return;
    }
    void* subsystem = game.conveyorSubsystem(world);
    if (!subsystem) return;
    const float server = Read<float>(subsystem, ABI::ConveyorServerTime);
    const float client = Read<float>(subsystem, ABI::ConveyorClientTime);
    if (!refresh.rebased) {
        if (server + 0.001f < refresh.through && now - refresh.receivedAt < 1.5) return;
        if (!std::isfinite(server) || !std::isfinite(client) || server <= 0 || server - client < 0.2f) {
            refresh = {};
            return;
        }
        Write(subsystem, ABI::ConveyorClientTime, server);
        Write(subsystem, ABI::ConveyorDebt, 0.0f);
        refresh.rebased = true;
        refresh.requestedAt = now;
        Log(L"guest conveyor clock rebased lag_before=%.3f", server - client);
    }

    // Use native item snapshots in small batches so a large factory cannot monopolize a guest frame.
    const auto chains = Read<ObjectArray>(subsystem, ABI::ConveyorChains);
    const auto queued = Read<ObjectArray>(subsystem, ABI::ConveyorQueued);
    const auto pending = Read<ObjectArray>(subsystem, ABI::ConveyorPending);
    if (!chains.Valid() || !queued.Valid() || !pending.Valid()) { refresh = {}; return; }
    if (refresh.nextChain < chains.count) {
        if (queued.count + pending.count >= 128) return;
        const int limit = std::min(chains.count, refresh.nextChain + 32);
        for (; refresh.nextChain < limit; ++refresh.nextChain) {
            void* chain = chains.data[refresh.nextChain];
            if (chain && game.actorWorld(chain) == world && game.hasSegments(chain) && game.requestChain(subsystem, chain)) {
                ++refresh.requested;
            }
        }
        return;
    }
    if (!queued.count && !pending.count) {
        Log(L"guest refresh drained elapsed=%.3f lag=%.3f requested=%d", now - refresh.requestedAt,
            server - client, refresh.requested);
        refresh = {};
    }
}

void TickEngine(void* engine, float delta, bool idle) {
    if (!OnGameThread() || frame.inEngine) { game.originalEngine(engine, delta, idle); return; }
    currentEngine = engine;
    frame = {Now(), 0, true, false};
    if (run.world) {
        if (StopPressed()) EndRun(L"stopped");
        void* world = game.engineWorld(engine);
        if (run.world && (world != run.world || !Authority(world))) EndRun(L"stopped (world changed)", false);
        if (run.world) {
            run.paused = game.paused(world);
            const auto* driver = Read<void*>(world, ABI::WorldNetDriver);
            if (driver != run.driver) {
                run.driver = driver;
                run.lastDispatch = 0;
            }
            ++run.frames;
        }
    }
    game.originalEngine(engine, delta, idle);
    frame.inEngine = false;

    const double now = Now();
    if (run.world) {
        if (game.engineWorld(engine) != run.world) {
            EndRun(L"stopped (world changed)", false);
        } else {
            const double base = std::max(0.0, now - frame.started - frame.addedWork);
            run.previousBaseCost = 0.90 * run.previousBaseCost + 0.10 * base;
        }
    }
    UpdateWarpScreen(now);
    if (completion.world) PublishCompletion(game.engineWorld(engine));
    if (refresh.world) RefreshConveyors(game.engineWorld(engine), now);
    if (lastRun.world && game.engineWorld(engine) != lastRun.world) lastRun = {};
    static const WarpPanel::Controls panel{PanelStatus, BeginFromPanel, StopFromPanel, ParseMinutes};
    WarpPanel::Update(panel, now, ShowingWarpScreen());
}

void OpenLog() {
    wchar_t path[1024]{};
    HMODULE self{};
    if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
        GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, reinterpret_cast<LPCWSTR>(&OpenLog), &self)) {
        const auto size = GetModuleFileNameW(self, path, static_cast<DWORD>(std::size(path)));
        if (size && size < std::size(path)) {
            for (int index = 0; index < 3; ++index) {
                auto* slash = std::wcsrchr(path, L'\\');
                if (!slash) break;
                *slash = 0;
            }
            wcscat_s(path, L"\\FactoryTickWarp.log");
        } else {
            path[0] = 0;
        }
    }
    int argc{};
    wchar_t** args = CommandLineToArgvW(GetCommandLineW(), &argc);
    constexpr std::wstring_view logOption = L"-FactoryTickWarpLog=";
    if (args) {
        for (int index = 1; index < argc; ++index) {
            const std::wstring_view argument(args[index]);
            if (argument.starts_with(logOption) && argument.size() - logOption.size() < std::size(path)) {
                wcscpy_s(path, args[index] + logOption.size());
            }
        }
        LocalFree(args);
    }
    if (*path) logFile = _wfsopen(path, L"w, ccs=UTF-8", _SH_DENYWR);
}

template <class F>
bool AddHook(HMODULE image, std::uintptr_t rva, F hook, F& original) {
    void* entry = Address<void*>(image, rva);
    if (MH_CreateHook(entry, reinterpret_cast<void*>(hook), reinterpret_cast<void**>(&original)) != MH_OK) {
        Log(L"hook unavailable at RVA 0x%llx", static_cast<unsigned long long>(rva));
        return false;
    }
    return true;
}

void Stop() {
    WarpPanel::Shutdown();
    loadingScreen.Hide();
    screenDue = false;
    run = {};
    completion = {};
    refresh = {};
    lastRun = {};
    currentEngine = nullptr;
    if (hooksStarted) {
        MH_DisableHook(MH_ALL_HOOKS);
        MH_Uninitialize();
        hooksStarted = false;
    }
    if (logFile) { std::fclose(logFile); logFile = nullptr; }
}

void Start() {
    gameThread = GetCurrentThreadId();
    OpenLog();
    const auto engine = native::Module(L"Engine");
    const auto factory = native::Module(L"FactoryGame");
    const auto slate = native::Module(L"Slate");
    const auto sml = native::Module(L"SML");
    const auto coreUObject = native::Module(L"CoreUObject");
    if (!native::MatchesImage(engine, ABI::EngineIdentity) || !native::MatchesImage(factory, ABI::FactoryGameIdentity) ||
        !native::MatchesImage(slate, ABI::SlateIdentity) || !native::MatchesImage(sml, ABI::SMLIdentity) || !coreUObject) {
        Log(L"Factory Tick Warp disabled: requires Steam CL 523335 and SML 3.12.1.");
        return;
    }

    game.isA = reinterpret_cast<IsA>(GetProcAddress(coreUObject, "?IsA@FObjectPtr@@QEBA_NPEBVUClass@@@Z"));
    if (!game.isA) { Log(L"Factory Tick Warp disabled: missing object type check."); return; }
    game.actorWorld = Address<Getter>(engine, ABI::ActorWorld);
    game.engineWorld = Address<Getter>(engine, ABI::GameWorld);
    game.firstPlayer = Address<Getter>(engine, ABI::FirstPlayer);
    game.localPlayer = Address<Predicate>(engine, ABI::IsLocal);
    game.isGameWorld = Address<Predicate>(engine, ABI::IsGameWorld);
    game.begunPlay = Address<Predicate>(engine, ABI::HasBegunPlay);
    game.paused = Address<Predicate>(engine, ABI::IsPaused);
    game.seamlessTravel = Address<Predicate>(engine, ABI::SeamlessTravel);
    game.netMode = Address<NetMode>(engine, ABI::WorldNetMode);
    game.factorySettings = Address<GetSingleton>(factory, ABI::FactorySettings);
    game.factoryTick = Address<FactoryTick>(factory, ABI::TickFactory);
    game.pipeSubsystem = Address<Getter>(factory, ABI::PipeSubsystem);
    game.circuitSubsystem = Address<Getter>(factory, ABI::CircuitSubsystem);
    game.simulatePipes = Address<ActorTick>(factory, ABI::SimulatePipes);
    game.tickCircuits = Address<ActorTick>(factory, ABI::TickCircuits);
    game.saveSession = Address<Getter>(factory, ABI::SaveSession);
    game.conveyorSubsystem = Address<Getter>(factory, ABI::GetConveyor);
    game.hasSegments = Address<Predicate>(factory, ABI::ChainHasSegments);
    game.requestChain = Address<NotifyChain>(factory, ABI::RequestChain);
    game.playerClass = Address<GetSingleton>(factory, ABI::PlayerClass);
    game.getRco = Address<GetRco>(factory, ABI::GetRemoteCallObject);
    game.rcoClass = Address<GetSingleton>(sml, ABI::RemoteCallClass);
    game.senderPlayer = Address<Getter>(sml, ABI::SenderPlayer);
    game.sendMessage = Address<ChatMessage>(sml, ABI::SendChat);
    game.hasRemoteMod = Address<HasMod>(sml, ABI::HasRemoteMod);
    screenAvailable = loadingScreen.Bind(engine, factory);
    if (!screenAvailable) Log(L"Warp loading screen unavailable. Keeping the scene visible.");

    hooksStarted = MH_Initialize() == MH_OK;
    if (!hooksStarted) { Log(L"Factory Tick Warp disabled: MinHook initialization failed."); return; }
    const bool ready = AddHook(factory, ABI::EngineTick, &TickEngine, game.originalEngine) &&
        AddHook(factory, ABI::ExecuteFactory, &ExecuteFactory, game.originalFactory) &&
        AddHook(engine, ABI::RedrawViewports, &DrawViewports, game.originalViewport) &&
        AddHook(slate, ABI::SlateDraw, &DrawSlate, game.originalSlate) &&
        AddHook(factory, ABI::MaxTickRate, &GetTickRate, game.originalTickRate) &&
        AddHook(engine, ABI::NetDispatch, &Dispatch, game.originalDispatch) &&
        AddHook(sml, ABI::ChatCommand, &HandleChat, game.originalChat) &&
        AddHook(sml, ABI::ReceiveChat, &ReceiveChat, game.originalClientMessage);
    if (ready && !MachineGroups::Install(factory)) {
        Log(L"Using stock machine scheduling for this session.");
    }
    if (!ready || MH_EnableHook(MH_ALL_HOOKS) != MH_OK) {
        Log(L"Factory Tick Warp disabled: failed to install game hooks.");
        Stop();
        return;
    }
    Log(L"Factory Tick Warp ready (CL 523335, SML 3.12.1) screen=%d", screenAvailable);
}

class WarpModule final : public native::ModuleInterface {
public:
    void StartupModule() override { Start(); }
    void ShutdownModule() override { Stop(); }
    static void operator delete(void* pointer) noexcept { unrealFree(pointer); }
};

}  // namespace

extern "C" __declspec(dllexport) native::ModuleInterface* InitializeModule() {
    const auto core = native::Module(L"Core");
    if (!core) return nullptr;
    const auto allocate = reinterpret_cast<native::Alloc>(GetProcAddress(core, "?Malloc@FMemory@@SAPEAX_KI@Z"));
    unrealFree = reinterpret_cast<native::Free>(GetProcAddress(core, "?Free@FMemory@@SAXPEAX@Z"));
    if (!allocate || !unrealFree) return nullptr;
    return ::new (allocate(sizeof(WarpModule), alignof(WarpModule))) WarpModule;
}

extern "C" __declspec(dllexport) void ThisIsAnUnrealEngineModule() {}
