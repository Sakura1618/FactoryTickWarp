#pragma once

#include "CoreMinimal.h"
#include "Command/ChatCommandInstance.h"
#include "FactoryWarpCommand.generated.h"

UCLASS(NotBlueprintable, Transient)
class AFactoryWarpCommand final : public AChatCommandInstance
{
    GENERATED_BODY()
public:
    AFactoryWarpCommand();
    virtual EExecutionStatus ExecuteCommand_Implementation(UCommandSender* Sender,
        const TArray<FString>& Arguments, const FString& Label) override;
};
