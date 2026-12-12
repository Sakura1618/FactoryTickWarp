using System.IO;
using UnrealBuildTool;

public class FactoryTickWarp : ModuleRules
{
    public FactoryTickWarp(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PrivateDependencyModuleNames.AddRange(new[] {
            "Core", "CoreUObject", "Engine", "DeveloperSettings", "FactoryGame",
            "SML", "FactoryModPanel", "InputCore", "Slate", "SlateCore", "UMG",
            "ApplicationCore", "AkAudio"
        });
        RuntimeDependencies.Add("$(PluginDir)/LICENSE", StagedFileType.NonUFS);
    }
}
