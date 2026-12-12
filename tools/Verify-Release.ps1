#requires -Version 7.2
[CmdletBinding()]
param(
    [Parameter(Mandatory)][string]$Archive,
    [string]$PluginRoot = (Split-Path -Parent $PSScriptRoot)
)
$ErrorActionPreference = 'Stop'
$source = Get-Content -LiteralPath "$PluginRoot/FactoryTickWarp.uplugin" -Raw | ConvertFrom-Json
$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
$vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
$dumpbin = Get-ChildItem "$vs/VC/Tools/MSVC/*/bin/Hostx64/x64/dumpbin.exe" |
    Sort-Object FullName -Descending | Select-Object -First 1 -ExpandProperty FullName
if (!$dumpbin) { throw 'The MSVC x64 dumpbin tool is required to check module imports.' }
$archivePath = (Resolve-Path -LiteralPath $Archive).Path
$zip = [IO.Compression.ZipFile]::OpenRead($archivePath)
try {
    $files = @{}
    foreach ($entry in $zip.Entries) {
        $path = $entry.FullName
        if ($path -cnotmatch '^Windows/' -or $path -match '(^|/)\.\.(/|$)|:|//|\\' -or $files.ContainsKey($path)) {
            throw "Duplicate or unexpected archive entry $path"
        }
        $files[$path] = $entry
    }
    function Read-WarpJson([string]$Path) {
        if (!$files.ContainsKey($Path)) { throw "Missing $Path" }
        $reader = [IO.StreamReader]::new($files[$Path].Open())
        try { $reader.ReadToEnd() | ConvertFrom-Json } finally { $reader.Dispose() }
    }
    $packaged = Read-WarpJson 'Windows/FactoryTickWarp.uplugin'
    if ($packaged.SemVersion -ne $source.SemVersion -or $packaged.GameVersion -ne $source.GameVersion -or
        $packaged.VersionName -ne $packaged.SemVersion -or $packaged.Version -ne [int]$packaged.SemVersion.Split('.')[0] -or
        $packaged.RequiredOnRemote -ne $false -or $packaged.Modules.Count -ne 1 -or
        $packaged.Modules[0].Type -ne 'ClientOnly' -or $packaged.Modules[0].Name -ne 'FactoryTickWarp') {
        throw 'Unexpected descriptor or version in the Windows target.'
    }
    foreach ($dep in 'FactoryModPanel','SML','Wwise') {
        $ref = @($packaged.Plugins | Where-Object Name -EQ $dep)
        if ($ref.Count -ne 1 -or !$ref[0].Enabled -or $ref[0].Optional -or
            ($dep -eq 'Wwise' -and !$ref[0].BasePlugin) -or
            ($dep -eq 'SML' -and $ref[0].SemVersion -ne '3.12.1') -or
            ($dep -eq 'FactoryModPanel' -and $ref[0].SemVersion -ne '>=0.1.9')) { throw "Invalid dependency $dep" }
    }
    $binaries = [ordered]@{}
    $base = 'Windows/Binaries/Win64'
    foreach ($target in 'FactoryGameSteam','FactoryGameEGS') {
        $manifest = Read-WarpJson "$base/$target-Win64-Shipping.modules"
        $dll = "$target-FactoryTickWarp-Win64-Shipping.dll"
        if ($manifest.BuildId -cne 'SML' -or $manifest.Modules.FactoryTickWarp -cne $dll -or !$files.ContainsKey("$base/$dll")) {
            throw "Invalid $target manifest or missing DLL"
        }
        $temp = [IO.Path]::GetTempFileName()
        try {
            [IO.Compression.ZipFileExtensions]::ExtractToFile($files["$base/$dll"],$temp,$true)
            $imports = & $dumpbin /nologo /dependents $temp
            if ($LASTEXITCODE) { throw "Cannot read imports of $dll" }
            $names = @($imports | ForEach-Object { $_.Trim() } | Where-Object { $_ -like '*.dll' })
            foreach ($link in 'Core','CoreUObject','Engine','FactoryGame','SML','FactoryModPanel','Slate','UMG') {
                if ($names -cnotcontains "$target-$link-Win64-Shipping.dll") { throw "$dll missing $link dependency" }
            }
            foreach ($name in $names) {
                if ($name -like 'FactoryGame*' -and !$name.StartsWith("$target-")) { throw "Wrong store import $name" }
            }
            $binaries[$dll] = (Get-FileHash -LiteralPath $temp).Hash
        } finally { Remove-Item -LiteralPath $temp -ErrorAction SilentlyContinue }
    }
    if (($binaries.Values | Select-Object -Unique).Count -ne 2) { throw 'Platform DLLs must be distinct.' }
    $expected = @('Windows/FactoryTickWarp.uplugin','Windows/LICENSE')
    foreach ($target in 'FactoryGameSteam','FactoryGameEGS') {
        $expected += "$base/$target-FactoryTickWarp-Win64-Shipping.dll","$base/$target-Win64-Shipping.modules"
    }
    foreach ($ext in 'pak','ucas','utoc') { $expected += "Windows/Content/Paks/Windows/FactoryTickWarpFactoryGame-Windows.$ext" }
    if (Compare-Object -CaseSensitive ($expected | Sort-Object) ($files.Keys | Sort-Object)) {
        throw 'Unexpected payload. Check Windows target files and the complete Alpakit container set.'
    }
    [pscustomobject]@{Mod='FactoryTickWarp'; Version=$packaged.SemVersion; Binaries=$binaries
        SHA256=(Get-FileHash -LiteralPath $archivePath).Hash; Files=$files.Count}
} finally { $zip.Dispose() }
