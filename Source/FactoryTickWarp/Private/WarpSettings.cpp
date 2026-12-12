#include "WarpSettings.h"
#include "FactoryModPanelKeys.h"
#include "Misc/CommandLine.h"
#include "Misc/ConfigCacheIni.h"
#include "Misc/Paths.h"
#include "HAL/FileManager.h"

namespace WarpSettings {
namespace {
FString ConfigPath;
FConfigFile SettingsFile;
Values State;

bool Save(const TCHAR* Key, const TCHAR* Value) {
    if (ConfigPath.IsEmpty()) return false;
    IFileManager::Get().MakeDirectory(*FPaths::GetPath(ConfigPath), true);
    SettingsFile.SetString(TEXT("Warp"), Key, Value);
    if (SettingsFile.Write(ConfigPath, false)) return true;
    SettingsFile.Empty();
    SettingsFile.Read(ConfigPath);
    return false;
}
}

void Load() {
    State = {};
    if (!FParse::Value(FCommandLine::Get(), TEXT("FactoryTickWarpConfig="), ConfigPath)) {
        ConfigPath = FPaths::Combine(FPaths::GeneratedConfigDir(), TEXT("FactoryTickWarp.ini"));
    }
    ConfigPath = FPaths::ConvertRelativePathToFull(ConfigPath);
    SettingsFile.Read(ConfigPath);
    FString Text;
    if (SettingsFile.GetString(TEXT("Warp"), TEXT("Shortcut"), Text)) {
        if (const auto Chord = FmpKeys::Parse(*Text)) {
            State.shortcut = Chord;
            State.shortcutLabel = FmpKeys::Format(Chord);
        }
    }
    if (SettingsFile.GetString(TEXT("Warp"), TEXT("RenderScene"), Text)) State.renderScene = Text.ToBool();
}

const Values& Get() { return State; }

bool SetShortcut(uint32_t Chord) {
    const auto Label = FmpKeys::Format(Chord);
    if (Label.empty() || !Save(TEXT("Shortcut"), Label.c_str())) return false;
    State.shortcut = Chord;
    State.shortcutLabel = Label;
    return true;
}

bool SetRendering(bool Enabled) {
    if (!Save(TEXT("RenderScene"), Enabled ? TEXT("1") : TEXT("0"))) return false;
    State.renderScene = Enabled;
    return true;
}
}
