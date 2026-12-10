#pragma once

#include "Native.h"

class LoadingScreen {
public:
    bool Bind(HMODULE engine, HMODULE factory) noexcept;
    bool Present(const void* world, const wchar_t* text);
    void Hide();

private:
    struct WeakObject { int index{}, serial{}; };
    struct WidgetRef { void* widget{}; void* controller{}; };
    struct Text { void* data{}; std::uint32_t flags{}; };

    void* (*worldViewport_)(const void*){};
    void* (*widgetClass_)(){};
    void* (*newParameters_)(void*, const void*){};
    void* (*construct_)(const void*){};
    void (*setWeak_)(WeakObject*, void* const*){};
    void* (*getWeak_)(const WeakObject*){};
    void* (*pinWeak_)(const WeakObject*, void**){};
    void (*releaseStrong_)(const void*){};
    void* (*takeWidget_)(void*, WidgetRef*){};
    void (*setVisibility_)(void*, std::uint8_t){};
    void (*addWidget_)(void*, WidgetRef*, int){};
    void (*removeWidget_)(void*, WidgetRef*){};
    void* (*makeText_)(Text*, const wchar_t*){};
    void (*setText_)(void*, const Text*){};
    void* widget_{};
    WeakObject viewport_{};
};
