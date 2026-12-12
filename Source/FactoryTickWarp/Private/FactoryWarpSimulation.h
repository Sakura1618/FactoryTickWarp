#pragma once

#include "FGPipeSubsystem.h"
#include "FGConveyorChainSubsystem.h"
#include "FGConveyorChainActor.h"

// AccessTransformers.ini grants just this helper the two friend declarations.
// Both launcher variants compile these member accesses against their own headers.
class FFactoryWarpSimulation
{
public:
    static void TickPipes(AFGPipeSubsystem& Pipes, float Seconds) {
        Pipes.SimulatePipeNetworks(Seconds);
    }

    static void CatchUp(AFGConveyorChainSubsystem& Chains) {
        Chains.SetClientFactoryTickTime(Chains.GetServerFactoryTickTime());
        Chains.mClientTickDebt = 0.f;
    }

    static bool QueueUpdates(AFGConveyorChainSubsystem& Chains, int32& Next, int32& Requested) {
        if (Chains.mChainsNeedingItemUpdate.Num() + Chains.mPendingItemUpdateRequest.Num() >= 128) return false;
        const int32 End = FMath::Min(Next + 32, Chains.mConveyorChains.Num());
        for (; Next < End; ++Next) {
            AFGConveyorChainActor* Chain = Chains.mConveyorChains[Next];
            if (IsValid(Chain) && Chain->HasBuildChainSegments() && Chains.NotifyChainNeedsItemUpdate(Chain)) ++Requested;
        }
        return Next >= Chains.mConveyorChains.Num() && Chains.mPendingItemUpdateRequest.IsEmpty() &&
            Chains.mChainsNeedingItemUpdate.IsEmpty();
    }
};
