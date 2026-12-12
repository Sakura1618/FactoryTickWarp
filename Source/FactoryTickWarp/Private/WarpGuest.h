#pragma once

#include "CoreMinimal.h"
class UNetConnection;

class USMLRemoteCallObject;
namespace FactoryWarp {
struct FGuestRefresh {
    TWeakObjectPtr<UWorld> World;
    float Through = 0;
    double Received = 0;
    double RequestedAt = 0;
    int32 Next = 0;
    int32 Requested = 0;

    void Send(UWorld* HostWorld);
    void Tick(UWorld* Current, double Now);
    bool Receive(USMLRemoteCallObject* Remote, const FString& Message);
};
USMLRemoteCallObject* WarpPeer(const UNetConnection* Connection);
}
