#pragma once
#include "CoreMinimal.h"
#include "WarpPanel.h"
#include "UObject/StrongObjectPtr.h"

class SWidget;
class UFGLoadingScreen;
class UGameViewportClient;
class UCommandSender;
enum class EExecutionStatus : uint8;

namespace FactoryWarp {
EExecutionStatus HandleCommand(UCommandSender* Sender, const TArray<FString>& Arguments);
void Note(const FString& Message);

class FProgressScreen {
    TWeakObjectPtr<UGameViewportClient> Viewport;
    TStrongObjectPtr<UFGLoadingScreen> Widget;
    TSharedPtr<SWidget> Overlay;
    bool WasDisabled = false;
public:
    bool Present(UWorld* World, const FString& Text);
    void Hide();
    bool IsOpen() const { return Overlay.IsValid(); }
};
}
