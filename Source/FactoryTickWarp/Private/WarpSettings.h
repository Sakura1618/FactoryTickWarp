#pragma once
#include <cstdint>
#include <string>

namespace WarpSettings {

inline constexpr const wchar_t* ShortcutKeys[] = {
    L"F1", L"F2", L"F3", L"F4", L"F5", L"F6",
    L"F7", L"F8", L"F9", L"F10", L"F11", L"F12",
};

struct Values {
    uint32_t shortcut = 0x76; // F7
    std::wstring shortcutLabel = L"F7";
    bool renderScene = false;
};

void Load();
const Values& Get();
bool SetShortcut(uint32_t chord);
bool SetRendering(bool enabled);

}
