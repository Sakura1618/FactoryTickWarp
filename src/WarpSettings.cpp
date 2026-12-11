#include "Native.h"
#include "WarpSettings.h"
#include "FactoryModPanelKeys.h"
#include <filesystem>
#include <iterator>
#include <shellapi.h>
#include <shlobj.h>

namespace WarpSettings {
namespace {

namespace fs = std::filesystem;
constexpr wchar_t Section[] = L"Warp";
constexpr wchar_t Shortcut[] = L"Shortcut";
constexpr wchar_t RenderScene[] = L"RenderScene";
fs::path configPath;
Values values;

fs::path FindConfigPath() {
    fs::path userDir, overridePath;
    int count{};
    if (auto** args = CommandLineToArgvW(GetCommandLineW(), &count)) {
        constexpr std::wstring_view configOption = L"-FactoryTickWarpConfig=";
        constexpr std::wstring_view userOption = L"-UserDir=";
        for (int i = 1; i < count; ++i) {
            const std::wstring_view argument(args[i]);
            if (argument.starts_with(configOption)) overridePath = argument.substr(configOption.size());
            if (argument.starts_with(userOption)) userDir = argument.substr(userOption.size());
        }
        LocalFree(args);
    }
    if (!overridePath.empty()) return overridePath;
    if (userDir.empty()) {
        wchar_t local[MAX_PATH]{};
        if (FAILED(SHGetFolderPathW(nullptr, CSIDL_LOCAL_APPDATA, nullptr, SHGFP_TYPE_CURRENT, local))) return {};
        userDir = fs::path(local) / L"FactoryGame";
    }
    return userDir / L"Saved" / L"Config" / L"Windows" / L"FactoryTickWarp.ini";
}

bool Save(const wchar_t* key, const wchar_t* value) {
    if (configPath.empty()) return false;
    std::error_code error;
    fs::create_directories(configPath.parent_path(), error);
    return !error && WritePrivateProfileStringW(Section, key, value, configPath.c_str());
}

}

void Load() {
    values = {};
    const auto path = FindConfigPath();
    configPath.clear();
    if (path.empty()) return;
    std::error_code error;
    configPath = fs::absolute(path, error);
    if (error) return;

    wchar_t value[96]{};
    GetPrivateProfileStringW(Section, Shortcut, L"", value, static_cast<DWORD>(std::size(value)), configPath.c_str());
    if (const auto chord = FmpKeys::Parse(value)) {
        values.shortcut = chord;
        values.shortcutLabel = FmpKeys::Format(chord);
    }
    GetPrivateProfileStringW(Section, RenderScene, L"0", value, static_cast<DWORD>(std::size(value)), configPath.c_str());
    values.renderScene = std::wcscmp(value, L"1") == 0 || _wcsicmp(value, L"true") == 0;
}

const Values& Get() { return values; }

bool SetShortcut(uint32_t chord) {
    const auto label = FmpKeys::Format(chord);
    if (label.empty() || !Save(Shortcut, label.c_str())) return false;
    values.shortcut = chord;
    values.shortcutLabel = label;
    return true;
}

bool SetRendering(bool enabled) {
    if (!Save(RenderScene, enabled ? L"1" : L"0")) return false;
    values.renderScene = enabled;
    return true;
}

}
