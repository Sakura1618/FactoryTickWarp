#requires -Version 7.2
[CmdletBinding()]
param(
    [Parameter(Mandatory)][string]$Project,
    [string]$EngineRoot
)
$ErrorActionPreference = 'Stop'
# When building inside this lab, never compile against a stale game or overwrite a past release.
$labGuard = Join-Path $PSScriptRoot '../LabRuntime/latest.py'
$labDev = Test-Path -LiteralPath $labGuard -PathType Leaf
if ($labDev) {
    $check = & python -B -X utf8 $labGuard --online --projects
    if ($LASTEXITCODE -or !$check) { throw 'Current public game build could not be confirmed.' }
    $activeCL = ($check | ConvertFrom-Json).cl
    $labOutput = Join-Path $PSScriptRoot ".work/current/$activeCL"
}
$projectFile = (Resolve-Path -LiteralPath $Project).Path
$starter = Split-Path -Parent $projectFile
$association = (Get-Content -LiteralPath $projectFile -Raw | ConvertFrom-Json).EngineAssociation
if ($association -ne '5.6.1-CSS') { throw "Expected a 5.6.1-CSS Starter, found $association" }
if (!$EngineRoot) {
    $EngineRoot = (Get-ItemProperty 'HKCU:/SOFTWARE/Epic Games/Unreal Engine/Builds' -ErrorAction SilentlyContinue).$association
}
if (!$EngineRoot) { throw 'Specify -EngineRoot for the Coffee Stain Unreal Engine build.' }
$engine = (Resolve-Path -LiteralPath $EngineRoot).Path
$version = Get-Content -LiteralPath (Join-Path $engine 'Engine/Build/Build.version') -Raw | ConvertFrom-Json
if ("$($version.MajorVersion).$($version.MinorVersion).$($version.PatchVersion)" -ne '5.6.1' -or
    $version.BranchName -notlike '*5.6.1-CSS*' -or $version.Changelist -lt 87) { throw 'Expected CSS engine 5.6.1 build 87 or newer.' }
$sml = Get-Content -LiteralPath (Join-Path $starter 'Mods/SML/SML.uplugin') -Raw | ConvertFrom-Json
$panel = Get-Content -LiteralPath (Join-Path $starter 'Mods/FactoryModPanel/FactoryModPanel.uplugin') -Raw | ConvertFrom-Json
$wwise = Get-Content -LiteralPath (Join-Path $starter 'Plugins/Wwise/Wwise.uplugin') -Raw | ConvertFrom-Json
if ($sml.SemVersion -ne '3.12.1') { throw 'Use the SML 3.12.1 Starter.' }
if ([version]$panel.SemVersion.Split('+')[0] -lt [version]'0.3.2' -or
    !(Test-Path -LiteralPath (Join-Path $starter 'Mods/FactoryModPanel/Source/FactoryModPanel/Public/FactoryModPanelKeys.h'))) {
    throw 'Build with the Factory Mod Panel 0.3.2 source and its API v4 headers in Mods/FactoryModPanel.'
}
$plugin = Join-Path $starter 'Mods/FactoryTickWarp'
$descriptor = Get-Content -LiteralPath (Join-Path $PSScriptRoot 'FactoryTickWarp.uplugin') -Raw | ConvertFrom-Json
$release = $descriptor.SemVersion
$batch = Join-Path $engine 'Engine/Build/BatchFiles'
$work = [IO.Directory]::CreateDirectory((Join-Path $PSScriptRoot ('.work/build-' + [Guid]::NewGuid().ToString('N')))).FullName

function Mount-WarpSource {
    if ([IO.Path]::GetFullPath($plugin) -eq $PSScriptRoot) { return }
    $marker = Join-Path $plugin '.factorytickwarp-source'
    if (Test-Path -LiteralPath $plugin) {
        if ((Get-Item -LiteralPath $plugin).LinkType -or !(Test-Path -LiteralPath $marker) -or
            (Get-Content -LiteralPath $marker -Raw).Trim() -ne $PSScriptRoot) {
            throw "Existing plugin at $plugin. Run its build script in place or choose a separate Starter."
        }
    } else {
        New-Item -ItemType Directory -Path $plugin | Out-Null
        Set-Content -LiteralPath $marker -Value $PSScriptRoot
    }
    foreach ($dir in 'Source','Config') {
        $link = Join-Path $plugin $dir
        $target = Join-Path $PSScriptRoot $dir
        if (!(Test-Path -LiteralPath $link)) {
            New-Item -ItemType Junction -Path $link -Target $target | Out-Null
        } elseif ((Get-Item -LiteralPath $link).LinkTarget -ne $target) {
            throw "Unexpected plugin source directory $link"
        }
    }
    Copy-Item -LiteralPath "$PSScriptRoot/FactoryTickWarp.uplugin","$PSScriptRoot/LICENSE" -Destination $plugin -Force
}

function Invoke-WarpBuild([string]$Program, [string[]]$Arguments, [string]$Log) {
    & (Join-Path $batch $Program) @Arguments 2>&1 | Tee-Object -FilePath (Join-Path $work $Log) | Out-Host
    if ($LASTEXITCODE) { throw "$Program failed ($LASTEXITCODE). See $work/$Log" }
}

function Get-WarpInputs {
    $entries = [ordered]@{}
    foreach ($name in 'FactoryTickWarp.uplugin','LICENSE','build.ps1','CHANGELOG.md','README.md','README.zh-CN.md','.gitignore') {
        $entries[$name] = (Get-FileHash -LiteralPath (Join-Path $PSScriptRoot $name)).Hash
    }
    foreach ($dir in 'Source','Config','tests','tools','docs') {
        foreach ($file in Get-ChildItem -File -Recurse -LiteralPath (Join-Path $PSScriptRoot $dir) | Sort-Object FullName) {
            $rel = [IO.Path]::GetRelativePath($PSScriptRoot,$file.FullName).Replace('\','/')
            if ($rel -notmatch '\.(cpp|h|cs|ini|ps1|md|svg|png)$') { throw "Unexpected source file $rel" }
            $entries[$rel] = (Get-FileHash -LiteralPath $file.FullName).Hash
        }
    }
    return $entries
}

# Keep the exact staged content. Only the root directory changes for manual installation.
function New-WarpManualZip([string]$InputZip, [string]$OutputZip) {
    $inputArchive = [IO.Compression.ZipFile]::OpenRead($InputZip)
    try {
        $outputArchive = [IO.Compression.ZipFile]::Open($OutputZip, 'Create')
        try {
            foreach ($file in $inputArchive.Entries) {
                if (!$file.Name) { continue }
                $path = $file.FullName.Replace('\','/') -creplace '^Windows/','FactoryTickWarp/'
                $entry = $outputArchive.CreateEntry($path, 'Optimal')
                $source = $file.Open()
                try {
                    $dest = $entry.Open()
                    try { $source.CopyTo($dest) } finally { $dest.Dispose() }
                } finally { $source.Dispose() }
            }
        } finally { $outputArchive.Dispose() }
    } finally { $inputArchive.Dispose() }
}

$null = [IO.Directory]::CreateDirectory((Join-Path $starter 'Saved'))
$lock = [IO.File]::Open((Join-Path $starter 'Saved/.factorymodpanel-build.lock'),'OpenOrCreate','ReadWrite','None')
$previousModulePath = $env:PSModulePath
try {
    # UBT calls Windows PowerShell for the Starter's Wwise patch checks.
    $env:PSModulePath = "$env:SystemRoot\System32\WindowsPowerShell\v1.0\Modules;$env:ProgramFiles\WindowsPowerShell\Modules"
    $inputs = Get-WarpInputs
    Mount-WarpSource
    Invoke-WarpBuild 'Build.bat' @('FactoryEditor','Win64','Development',"-Project=$projectFile",'-WaitMutex') 'editor.log'
    Invoke-WarpBuild 'RunUAT.bat' @("-ScriptsForProject=$projectFile",'PackagePlugin',"-Project=$projectFile",
        '-DLCName=FactoryTickWarp','-platform=Win64','-clientconfig=Shipping','-build','-merge','-nodebuginfo',
        '-nocompileeditor','-installed','-utf8output') 'release.log'
    $smr = Join-Path $work 'FactoryTickWarp.zip'
    Copy-Item -LiteralPath (Join-Path $starter 'Saved/ArchivedPlugins/FactoryTickWarp/FactoryTickWarp.zip') -Destination $smr
    $verified = & "$PSScriptRoot/tools/Verify-Release.ps1" -Archive $smr -PluginRoot $PSScriptRoot
    $manual = Join-Path $work "FactoryTickWarp-$release-Windows.zip"
    New-WarpManualZip $smr $manual
    if ((Get-WarpInputs | ConvertTo-Json -Compress) -cne ($inputs | ConvertTo-Json -Compress)) { throw 'Source changed during the build.' }
    $sourceZip = Join-Path $work "FactoryTickWarp-$release-source.zip"
    $archive = [IO.Compression.ZipFile]::Open($sourceZip, 'Create')
    try {
        foreach ($name in $inputs.Keys) {
            [IO.Compression.ZipFileExtensions]::CreateEntryFromFile($archive,(Join-Path $PSScriptRoot $name),$name,'Optimal') | Out-Null
        }
    } finally { $archive.Dispose() }
    $receipt = [ordered]@{
        Mod='FactoryTickWarp'; Version=$release; GameCL=$descriptor.GameVersion.TrimStart('>','='); GameVersion=$descriptor.GameVersion; EngineAssociation=$association
        EngineBuild=$version; SML=$sml.SemVersion; PanelBuild=$panel.SemVersion; Wwise=$wwise.VersionName
        Targets=@('FactoryGameSteam','FactoryGameEGS'); Binaries=$verified.Binaries
        SourceSHA256=(Get-FileHash -LiteralPath $sourceZip).Hash; SourceFiles=$inputs.Count
        SmrZIP=$verified.SHA256; ManualZIP=(Get-FileHash -LiteralPath $manual).Hash
    }
    $receipt | ConvertTo-Json -Depth 6 | Set-Content -LiteralPath "$work/build-receipt.json" -Encoding utf8
    $dest = if ($labDev) { Join-Path $labOutput $release } else { Join-Path $PSScriptRoot "dist/$release" }
    $dist = [IO.Directory]::CreateDirectory($dest).FullName
    Copy-Item -LiteralPath $sourceZip,$smr,$manual,"$work/build-receipt.json" -Destination $dist -Force
    Copy-Item -LiteralPath $smr,$manual -Destination (Split-Path -Parent $dist) -Force
    Get-ChildItem -LiteralPath $dist -File | Select-Object Name,Length
    Write-Host "Build logs: $work"
} finally {
    $env:PSModulePath = $previousModulePath
    $lock.Dispose()
}
