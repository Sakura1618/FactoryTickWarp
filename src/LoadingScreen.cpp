#include "LoadingScreen.h"
#include "Bindings.h"
#include <array>

using native::Address;

bool LoadingScreen::Bind(HMODULE engine, HMODULE factory) noexcept {
    const auto core = native::Module(L"Core");
    const auto objects = native::Module(L"CoreUObject");
    const auto umg = native::Module(L"UMG");
    if (!native::MatchesImage(core, ABI::CoreIdentity) || !native::MatchesImage(objects, ABI::CoreUObjectIdentity) ||
        !native::MatchesImage(umg, ABI::UMGIdentity)) return false;

    worldViewport_ = Address<decltype(worldViewport_)>(engine, ABI::WorldViewport);
    widgetClass_ = Address<decltype(widgetClass_)>(factory, ABI::LoadingScreenClass);
    newParameters_ = Address<decltype(newParameters_)>(objects, ABI::NewObjectParameters);
    construct_ = Address<decltype(construct_)>(objects, ABI::ConstructObject);
    setWeak_ = Address<decltype(setWeak_)>(objects, ABI::SetWeakObject);
    getWeak_ = Address<decltype(getWeak_)>(objects, ABI::GetWeakObject);
    pinWeak_ = Address<decltype(pinWeak_)>(objects, ABI::PinWeakObject);
    releaseStrong_ = Address<decltype(releaseStrong_)>(objects, ABI::ReleaseStrongObject);
    takeWidget_ = Address<decltype(takeWidget_)>(umg, ABI::TakeWidget);
    setVisibility_ = Address<decltype(setVisibility_)>(umg, ABI::SetWidgetVisibility);
    addWidget_ = Address<decltype(addWidget_)>(engine, ABI::AddViewportWidget);
    removeWidget_ = Address<decltype(removeWidget_)>(engine, ABI::RemoveViewportWidget);
    makeText_ = Address<decltype(makeText_)>(core, ABI::TextFromLiteral);
    setText_ = Address<decltype(setText_)>(factory, ABI::LoadingScreenText);
    return true;
}

bool LoadingScreen::Present(const void* world, const wchar_t* text) {
    void* viewport = worldViewport_(world);
    if (widget_ && viewport != getWeak_(&viewport_)) Hide();
    if (!viewport) return false;
    const bool attach = !widget_;
    if (attach) {
        // Build the game's own UMG wrapper and pin it for the life of the overlay.
        alignas(16) std::array<std::uint8_t, 128> parameters{};
        newParameters_(parameters.data(), widgetClass_());
        constexpr std::uint32_t transient = 0x40;  // RF_Transient
        native::Write(parameters.data(), ABI::ObjectFlags, transient);
        void* object = construct_(parameters.data());
        if (!object) return false;
        WeakObject weak;
        setWeak_(&weak, &object);
        pinWeak_(&weak, &widget_);
        if (!widget_) return false;
        setWeak_(&viewport_, &viewport);
        constexpr std::uint8_t hitTestInvisible = 3;
        setVisibility_(widget_, hitTestInvisible);
    }

    Text label;
    makeText_(&label, text);
    setText_(widget_, &label);
    if (label.data) {
        using Release = void (*)(void*);
        const auto* vtable = native::Read<void* const*>(label.data, 0);
        reinterpret_cast<Release>(vtable[2])(label.data);
    }
    if (attach) {
        WidgetRef widget;
        takeWidget_(widget_, &widget);
        // MSVC passes the by-value TSharedRef indirectly. The native callee releases it.
        addWidget_(viewport, &widget, 10000);
    }
    return true;
}

void LoadingScreen::Hide() {
    if (!widget_) return;
    if (void* viewport = getWeak_(&viewport_)) {
        WidgetRef widget;
        takeWidget_(widget_, &widget);
        removeWidget_(viewport, &widget);
    }
    releaseStrong_(widget_);
    widget_ = nullptr;
    viewport_ = {};
}
