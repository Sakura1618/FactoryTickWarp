#include "WarpGuest.h"
#include "WarpRuntime.h"
#include "FactoryWarpSimulation.h"
#include "FGPlayerController.h"
#include "Engine/NetConnection.h"
#include "Engine/NetDriver.h"
#include "Engine/World.h"
#include "Player/SMLRemoteCallObject.h"

namespace FactoryWarp {
namespace {
constexpr TCHAR RefreshPrefix[] = TEXT("[FactoryTickWarp/v1] conveyors ");
}

USMLRemoteCallObject* WarpPeer(const UNetConnection* Connection) {
    auto* Player = Connection ? Cast<AFGPlayerController>(Connection->PlayerController) : nullptr;
    auto* Remote = Player ? Player->GetRemoteCallObjectOfClass<USMLRemoteCallObject>() : nullptr;
    return Remote && Remote->IsClientModInstalled(TEXT("FactoryTickWarp")) ? Remote : nullptr;
}

void FGuestRefresh::Send(UWorld* HostWorld) {
    auto* Driver = HostWorld->GetNetDriver();
    auto* Chains = AFGConveyorChainSubsystem::Get(HostWorld);
    if (!Driver || !Chains) return;
    const FString Message = FString::Printf(TEXT("%s%.9g"), RefreshPrefix, Chains->GetServerFactoryTickTime());
    for (const auto& Connection : Driver->ClientConnections) {
        if (auto* Peer = WarpPeer(Connection)) {
            Peer->SendChatMessage(Message, FLinearColor::White);
        }
    }
}

bool FGuestRefresh::Receive(USMLRemoteCallObject* Remote, const FString& Message) {
    if (!IsInGameThread() || !Message.StartsWith(RefreshPrefix, ESearchCase::CaseSensitive)) return false;
    UWorld* Current = Remote->GetWorld();
    if (!Current || Current->GetNetMode() != NM_Client) return false;
    const FString Field = Message.Mid(UE_ARRAY_COUNT(RefreshPrefix) - 1);
    float Value = 0;
    if (Field.IsEmpty() || Field.Len() > 24 || !LexTryParseString(Value, *Field) ||
        !FMath::IsFinite(Value) || Value < 0) return true;
    *this = {};
    World = Current;
    Through = Value;
    Received = FPlatformTime::Seconds();
    Note(FString::Printf(TEXT("guest refresh signal through=%.3f"), Through));
    return true;
}

void FGuestRefresh::Tick(UWorld* Current, double Now) {
    if (!Received) return;
    if (!Current || Current != World.Get() || Current->GetNetMode() != NM_Client) { *this = {}; return; }
    auto* Chains = AFGConveyorChainSubsystem::Get(Current);
    if (!Chains) return;
    const float Server = Chains->GetServerFactoryTickTime();
    const float Client = Chains->GetClientFactoryTickTime();
    if (!RequestedAt) {
        if (Server + 0.001f < Through && Now - Received < 1.5) return;
        if (!FMath::IsFinite(Server) || !FMath::IsFinite(Client) || Server <= 0 || Server - Client < 0.2f) {
            *this = {};
            return;
        }
        FFactoryWarpSimulation::CatchUp(*Chains);
        RequestedAt = Now;
        Note(FString::Printf(TEXT("guest conveyor clock rebased lag_before=%.3f"), Server - Client));
    }
    if (FFactoryWarpSimulation::QueueUpdates(*Chains, Next, Requested)) {
        Note(FString::Printf(TEXT("guest refresh drained elapsed=%.3f lag=%.3f requested=%d"),
            Now - RequestedAt, Server - Client, Requested));
        *this = {};
    }
}
}
