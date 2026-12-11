#requires -Version 7.0
param(
    [string]$GameRoot,
    [string]$PanelInclude = "$PSScriptRoot\vendor\FactoryModPanel"
)

$ErrorActionPreference = 'Stop'
if (!$GameRoot) {
    throw "Specify the Satisfactory install directory with -GameRoot '<path>'."
}

$profilePath = Join-Path $PSScriptRoot 'profiles\steam-523335.json'
$profile = Get-Content -LiteralPath $profilePath -Raw | ConvertFrom-Json
$bindings = @('#pragma once', '#include <cstdint>', 'namespace ABI {')
foreach ($component in $profile.components.PSObject.Properties) {
    $file = Join-Path $GameRoot $component.Value.path
    if (!(Test-Path -LiteralPath $file -PathType Leaf)) {
        throw "Missing game binary: $file. Use Steam CL 523335 with SML 3.12.1 installed."
    }
    if ((Get-FileHash -LiteralPath $file -Algorithm SHA256).Hash -ne $component.Value.sha256) {
        throw "Unsupported game binary: $file. Use Steam CL 523335 with SML 3.12.1."
    }
    $bindings += 'inline constexpr char {0}Identity[] = "{1}";' -f $component.Name,$component.Value.rsds
}
foreach ($binding in $profile.bindings.PSObject.Properties) {
    $bindings += "inline constexpr std::uintptr_t $($binding.Name) = $($binding.Value);"
}
$bindings += '}'

$panel = (Resolve-Path -LiteralPath $PanelInclude).Path
$headers = 'FactoryModPanel.h','FactoryModPanelClient.h','FactoryModPanelKeys.h'
foreach ($header in $headers) {
    if (!(Test-Path -LiteralPath (Join-Path $panel $header) -PathType Leaf)) {
        throw "Missing $header in the Factory Mod Panel headers directory: $panel."
    }
}

$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
if (!(Test-Path -LiteralPath $vswhere -PathType Leaf)) { throw 'Visual Studio x64 C++ Build Tools are required.' }
$vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if (!$vs) { throw 'Visual Studio x64 C++ Build Tools are required.' }

$mod = 'FactoryTickWarp'
$prefix = 'FactoryGameSteam'
$dll = "$prefix-$mod-Win64-Shipping.dll"
$work = Join-Path $PSScriptRoot ".work\build-$([Guid]::NewGuid().ToString('N'))"
$stage = Join-Path $work "package\$mod"
$bin = Join-Path $stage 'Binaries\Win64'
$dist = Join-Path $PSScriptRoot 'dist'
New-Item -ItemType Directory -Path $bin,$dist -Force | Out-Null
$bindings | Set-Content -LiteralPath (Join-Path $work 'Bindings.h') -Encoding Ascii
foreach ($header in $headers) { Copy-Item -LiteralPath (Join-Path $panel $header) -Destination $work }

$compile = @"
@echo off
call "%FTW_BUILD_VCVARS%" >nul || exit /b 1
set "MINHOOK=..\..\vendor\minhook"
cl /nologo /c /O2 /MT /W4 /I"%MINHOOK%\include" "%MINHOOK%\src\buffer.c" "%MINHOOK%\src\hook.c" "%MINHOOK%\src\trampoline.c" "%MINHOOK%\src\hde\hde64.c" || exit /b 1
cl /nologo /std:c++20 /utf-8 /EHsc /O2 /MT /W4 /WX /wd4191 /LD /I. /I"%MINHOOK%\include" "..\..\src\Module.cpp" "..\..\src\MachineGroups.cpp" "..\..\src\LoadingScreen.cpp" "..\..\src\WarpPanel.cpp" "..\..\src\WarpSettings.cpp" "..\..\src\WarpText.cpp" buffer.obj hook.obj trampoline.obj hde64.obj /link /Brepro /OUT:"package\$mod\Binaries\Win64\$dll" /IMPLIB:"$mod.lib" shell32.lib user32.lib
"@
$compile | Set-Content -LiteralPath (Join-Path $work 'compile.cmd') -Encoding Ascii
$previousVcvars = $env:FTW_BUILD_VCVARS
Push-Location $work
try {
    $env:FTW_BUILD_VCVARS = Join-Path $vs 'VC\Auxiliary\Build\vcvars64.bat'
    & cmd.exe /d /c compile.cmd
    if ($LASTEXITCODE -ne 0) { throw "Factory Tick Warp compilation failed with exit code $LASTEXITCODE." }
} finally {
    Pop-Location
    $env:FTW_BUILD_VCVARS = $previousVcvars
}

[ordered]@{ BuildId = 'SML'; Modules = @{ $mod = $dll } } | ConvertTo-Json |
    Set-Content -LiteralPath (Join-Path $bin "$prefix-Win64-Shipping.modules") -Encoding Ascii
$descriptor = Join-Path $PSScriptRoot "$mod.uplugin"
$version = (Get-Content -LiteralPath $descriptor -Raw | ConvertFrom-Json).SemVersion
Copy-Item -LiteralPath $descriptor,(Join-Path $PSScriptRoot 'LICENSE') -Destination $stage
Copy-Item -LiteralPath "$PSScriptRoot\vendor\minhook\LICENSE.txt" -Destination "$stage\LICENSE-MinHook.txt"
Copy-Item -LiteralPath "$PSScriptRoot\vendor\FactoryModPanel\LICENSE" -Destination "$stage\LICENSE-FactoryModPanel.txt"

function New-ModArchive([string]$EntryRoot, [string]$Destination) {
    $temp = "$Destination.$([Guid]::NewGuid().ToString('N')).tmp"
    try {
        $archive = [IO.Compression.ZipFile]::Open($temp, 'Create')
        try {
            foreach ($file in Get-ChildItem -LiteralPath $stage -Recurse -File) {
                $relative = [IO.Path]::GetRelativePath($stage, $file.FullName).Replace('\', '/')
                [IO.Compression.ZipFileExtensions]::CreateEntryFromFile(
                    $archive, $file.FullName, "$EntryRoot/$relative", 'Optimal'
                ) | Out-Null
            }
        } finally {
            $archive.Dispose()
        }
        [IO.File]::Move($temp, $Destination, $true)
    } finally {
        if (Test-Path -LiteralPath $temp) { Remove-Item -LiteralPath $temp }
    }
    Get-FileHash -LiteralPath $Destination -Algorithm SHA256
}

New-ModArchive -EntryRoot $mod -Destination (Join-Path $dist "$mod-$version-Steam-523335.zip")
# SMR extracts this target into the plugin's install directory.
New-ModArchive -EntryRoot 'Windows' -Destination (Join-Path $dist "$mod.zip")
