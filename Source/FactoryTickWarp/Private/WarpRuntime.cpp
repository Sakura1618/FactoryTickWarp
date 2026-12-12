#include "WarpRuntime.h"
#include "Engine/GameViewportClient.h"
#include "Engine/World.h"
#include "UI/FGLoadingScreenWidgetWrapper.h"
#include "Widgets/SWidget.h"

namespace FactoryWarp {
bool FProgressScreen::Present(UWorld* World, const FString& Text) {
    UGameViewportClient* Client = World->GetGameViewport();
    if (Viewport.Get() != Client) Hide();
    if (!IsValid(Client)) return false;
    if (!Overlay) {
        Widget.Reset(NewObject<UFGLoadingScreen>(Client, NAME_None, RF_Transient));
        if (!Widget.IsValid()) return false;
        Widget->SetVisibility(ESlateVisibility::HitTestInvisible);
        Overlay = Widget->TakeWidget();
        Viewport = Client;
        WasDisabled = Client->bDisableWorldRendering;
        Client->AddViewportWidgetContent(Overlay.ToSharedRef(), 10000);
        Client->bDisableWorldRendering = true;
        Note(TEXT("loading screen attached"));
    }
    Widget->SetStatusText(FText::FromString(Text));
    return true;
}

void FProgressScreen::Hide() {
    if (Overlay) {
        if (UGameViewportClient* Client = Viewport.Get()) {
            Client->RemoveViewportWidgetContent(Overlay.ToSharedRef());
            Client->bDisableWorldRendering = WasDisabled;
        }
        Note(TEXT("loading screen detached"));
    }
    Overlay.Reset();
    Widget.Reset();
    Viewport.Reset();
}
}
