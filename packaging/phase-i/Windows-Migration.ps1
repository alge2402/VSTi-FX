param(
    [Parameter(Mandatory)][ValidateSet('Setup', 'Update', 'Uninstall')][string]$Mode,
    [Parameter(Mandatory)][ValidateSet('Review', 'Apply')][string]$Action,
    [Parameter(Mandatory)][string]$Target,
    [Parameter(Mandatory)][string]$Stage,
    [ValidateSet(1031, 1033)][int]$Language = 1033
)

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'
$selectedPlugins = @{}
$allPlugins = @{}
$byComponent = @{}
$backupBase = Join-Path $env:ProgramFiles 'VSTi-FX\Backups'
$planPath = Join-Path $Stage 'approved-plan.json'
$docsManifestPath = Join-Path $Stage 'documentation.json'
$script:localizedError = $null
function Get-Localized([string]$English, [string]$German) {
    if ($Language -eq 1031) { return $German }
    return $English
}
function Stop-Localized([string]$English, [string]$German) {
    $script:localizedError = Get-Localized $English $German
    throw $script:localizedError
}
. (Join-Path $Stage 'Windows-Journal.ps1')

function Assert-PlainPath([string]$Path) {
    for ($cursor = $Path; $cursor; $cursor = Split-Path -Parent $cursor) {
        if (Test-Path -LiteralPath $cursor) {
            $entry = Get-Item -LiteralPath $cursor -Force
            if ($entry.Attributes -band [IO.FileAttributes]::ReparsePoint) {
                Stop-Localized "Linked filesystem item: $cursor" "Verknüpfter Dateisystemeintrag: $cursor"
            }
        }
        if ([IO.Path]::GetPathRoot($cursor) -eq $cursor) { break }
    }
}

function Get-FileMap([string]$Root) {
    Assert-PlainPath $Root
    $map = @{}
    $pending = [Collections.Generic.Stack[string]]::new()
    $pending.Push($Root)
    while ($pending.Count) {
        $folder = $pending.Pop()
        $children = @(Get-ChildItem -LiteralPath $folder -Force)
        if (-not $children.Count) { Stop-Localized "Empty package directory: $folder" "Leerer Paketordner: $folder" }
        foreach ($child in $children) {
            if ($child.Attributes -band [IO.FileAttributes]::ReparsePoint) {
                Stop-Localized "Linked package item: $($child.FullName)" "Verknüpfter Paketinhalt: $($child.FullName)"
            }
            if ($child.PSIsContainer) {
                $pending.Push($child.FullName)
            } else {
                $relative = $child.FullName.Substring($Root.Length + 1).Replace('\', '/')
                $map[$relative] = (Get-FileHash -LiteralPath $child.FullName -Algorithm SHA256).Hash
            }
        }
    }
    return $map
}

function Test-FileMap($Actual, $Expected) {
    $properties = @($Expected.PSObject.Properties)
    if ($Actual.Count -ne $properties.Count) { return $false }
    foreach ($property in $properties) {
        if ($Actual[$property.Name] -ne $property.Value) { return $false }
    }
    return $true
}

function Assert-Unlocked([string]$Root) {
    foreach ($part in (Get-FileMap $Root).Keys) {
        $file = Join-Path $Root $part
        try {
            [IO.File]::Open($file, 'Open', 'Read', 'None').Dispose()
        } catch {
            Stop-Localized "File in use: $file" "Datei wird verwendet: $file"
        }
    }
}

function Assert-HostsClosed {
    $hosts = @('opendaw', 'mixcraft', 'mixcraft10', 'mixcraft9', 'reaper', 'protools',
        'studio one', 'fl64', 'ableton live*', 'cubase*', 'nuendo*', 'bitwigstudio',
        'audacity', 'cakewalk', 'ardour*', 'waveform*', 'vsthost', 'pluginval')
    $running = @(Get-Process -Name $hosts -ErrorAction SilentlyContinue | Select-Object -ExpandProperty ProcessName -Unique)
    if ($running.Count) { Stop-Localized "Save your project and close the host: $($running -join ', ')" "Projekt speichern und Host schließen: $($running -join ', ')" }
}

function Assert-NoLegacyMsi {
    $keys = @(
        'HKLM:\SOFTWARE\Microsoft\Windows\CurrentVersion\Uninstall\*',
        'HKLM:\SOFTWARE\WOW6432Node\Microsoft\Windows\CurrentVersion\Uninstall\*',
        'HKCU:\SOFTWARE\Microsoft\Windows\CurrentVersion\Uninstall\*'
    )
    $found = @(Get-ItemProperty -Path $keys -ErrorAction SilentlyContinue | Where-Object {
        $_.PSObject.Properties['DisplayName'] -and $_.DisplayName -match '^VSTi[\s-]*FX(?:\b|$)' -and
            (($_.PSObject.Properties['WindowsInstaller'] -and $_.WindowsInstaller -eq 1) -or
             ($_.PSObject.Properties['UninstallString'] -and $_.UninstallString -match '\bmsiexec(?:\.exe)?\b'))
    })
    if ($found.Count) {
        $description = @($found | ForEach-Object { "$($_.DisplayName) [$($_.PSChildName)]" }) -join ', '
        Stop-Localized "Remove the older MSI under Installed apps first: $description" "Zuerst das frühere MSI unter Installierte Apps entfernen: $description"
    }
}

function Find-Bundles([string]$Root, $Seen) {
    if (-not (Test-Path -LiteralPath $Root -PathType Container)) { return }
    Assert-PlainPath $Root
    foreach ($item in (Get-ChildItem -LiteralPath $Root -Force)) {
        if ($item.Extension -ieq '.vst3') {
            if ($Seen.Add($item.FullName)) { $item }
        } elseif ($item.PSIsContainer -and $item.Name -notlike '.vfx-*' -and
                  -not ($item.Attributes -band [IO.FileAttributes]::ReparsePoint)) {
            Find-Bundles $item.FullName $Seen
        }
    }
}

function Get-Changes {
    Assert-HostsClosed
    if ($Mode -ne 'Uninstall') { Assert-NoLegacyMsi }
    $targetExists = Test-Path -LiteralPath $Target -PathType Container
    $searchRoots = @($Target)
    if ($Mode -ne 'Uninstall') {
        $searchRoots += Join-Path $env:CommonProgramFiles 'VST3'
        $searchRoots += Join-Path $env:LOCALAPPDATA 'Programs\Common\VST3'
    }
    $seen = [Collections.Generic.HashSet[string]]::new([StringComparer]::OrdinalIgnoreCase)
    foreach ($root in ($searchRoots | Select-Object -Unique)) {
        foreach ($bundle in (Find-Bundles $root $seen)) {
            $canonical = $allPlugins[$bundle.Name]
            $inTarget = if ($bundle.PSIsContainer) { $bundle.Parent.FullName -eq $Target } else { $bundle.DirectoryName -eq $Target }
            if ($Mode -eq 'Uninstall' -and (-not $inTarget -or -not $canonical)) { continue }
            if ($canonical -and -not $selectedPlugins.ContainsKey($canonical.name)) { continue }
            $entry = $canonical
            if ($bundle.PSIsContainer -and -not ($bundle.Attributes -band [IO.FileAttributes]::ReparsePoint)) {
                $metadata = Join-Path $bundle.FullName 'Contents\Resources\moduleinfo.json'
                if ((Test-Path -LiteralPath $metadata -PathType Leaf) -and -not $entry) {
                    Assert-PlainPath $metadata
                    if ((Get-Item -LiteralPath $metadata).Length -lt 1048576) {
                        $content = Get-Content -LiteralPath $metadata -Raw
                        foreach ($match in [regex]::Matches($content, '(?i)"CID"\s*:\s*"([0-9a-f]{32})"')) {
                            $candidate = $byComponent[$match.Groups[1].Value]
                            if ($candidate -and $selectedPlugins.ContainsKey($candidate.name)) { $entry = $candidate; break }
                        }
                    }
                }
            }
            if (-not $entry) { continue }
            if (-not $bundle.PSIsContainer) { Stop-Localized "Unverified VST3 file: $($bundle.FullName)" "Unbekannte VST3-Datei: $($bundle.FullName)" }
            $map = Get-FileMap $bundle.FullName
            if (Test-FileMap $map $entry.windows) {
                if ($Mode -eq 'Setup' -and -not $inTarget) {
                    Stop-Localized "Duplicate VST3 bundle. Use Update: $($bundle.FullName)" "Doppeltes VST3-Bundle. Update verwenden: $($bundle.FullName)"
                }
                $version = '0.3.0'
            } elseif ($Mode -ne 'Uninstall' -and @($entry.legacy | Where-Object { Test-FileMap $map $_ }).Count) {
                if ($Mode -eq 'Setup') {
                    Stop-Localized "Earlier VST3 bundle detected. Use Update: $($bundle.FullName)" "VST3-Altversion erkannt. Update verwenden: $($bundle.FullName)"
                }
                $version = '0.1.0'
            } else {
                Stop-Localized "Unverified bundle with matching name or ID: $($bundle.FullName)" "Unbekanntes Bundle mit passendem Namen oder passender ID: $($bundle.FullName)"
            }
            Assert-Unlocked $bundle.FullName
            [pscustomobject]@{ Path = $bundle.FullName; Name = $entry.name; Version = $version; SuiteTarget = $inTarget; Files = $map }
        }
    }
    if ($targetExists) {
        $documentation = Join-Path $Target 'Documentation'
        if (Test-Path -LiteralPath $documentation) {
            $map = Get-FileMap $documentation
            $known = (Test-FileMap $map $docsManifest) -or
                ($previousDocs -and (Test-FileMap $map $previousDocs))
            if (-not $known) {
                Stop-Localized "Unverified documentation directory: $documentation" "Unbekannter Dokumentationsordner: $documentation"
            }
            Assert-Unlocked $documentation
            [pscustomobject]@{ Path = $documentation; Name = 'Documentation'; Version = '0.3.0'; SuiteTarget = $true; Files = $map }
        }
        $uninstaller = Join-Path $Target 'Uninstall.exe'
        if ($Mode -ne 'Uninstall' -and (Test-Path -LiteralPath $uninstaller)) {
            $key = 'HKLM:\SOFTWARE\Microsoft\Windows\CurrentVersion\Uninstall\VSTi-FX'
            $registered = Get-ItemPropertyValue -LiteralPath $key -Name InstallLocation -ErrorAction SilentlyContinue
            if ($registered -ne $Target -or -not (Test-Path -LiteralPath $uninstaller -PathType Leaf)) {
                Stop-Localized "Unverified uninstaller: $uninstaller" "Unbekanntes Deinstallationsprogramm: $uninstaller"
            }
            [pscustomobject]@{ Path = $uninstaller; Name = 'Uninstall.exe'; Version = '0.3.0'; SuiteTarget = $true; Files = (Get-ItemMap $uninstaller) }
        }
    }
}

$mutex = [Threading.Mutex]::new($false, 'Global\VSTi-FX-Installer')
$held = $false
try {
    try { $held = $mutex.WaitOne(0) } catch [Threading.AbandonedMutexException] { $held = $true }
    if (-not $held) { Stop-Localized 'Another installer is running.' 'Ein weiteres Installationsprogramm ist aktiv.' }
    if ($env:PROCESSOR_ARCHITECTURE -ne 'AMD64') { Stop-Localized 'Windows x64 (AMD64) is required.' 'Windows x64 (AMD64) erforderlich.' }
    $Target = [IO.Path]::GetFullPath($Target).TrimEnd('\')
    if ($Target -notmatch '^[a-zA-Z]:\\' -or (Split-Path -Leaf $Target) -ne 'VSTi-FX') {
        Stop-Localized 'Choose a dedicated local VSTi-FX directory.' 'Einen eigenen lokalen Ordner namens VSTi-FX wählen.'
    }
    Assert-PlainPath $Target
    Assert-PlainPath $backupBase
    $documentation = Get-Content -LiteralPath $docsManifestPath -Raw -Encoding UTF8 | ConvertFrom-Json
    $docsManifest = $documentation.Current
    $previousDocs = $documentation.Previous
    $plugins = Get-Content -LiteralPath (Join-Path $Stage 'release-inputs.json') -Raw | ConvertFrom-Json
    foreach ($plugin in $plugins) {
        $bundle = $plugin.name + '.vst3'
        $allPlugins[$bundle] = $plugin
        $byComponent[$plugin.component] = $plugin
        if ($Mode -eq 'Uninstall' -or (Test-Path -LiteralPath (Join-Path $Stage "bundles\$bundle") -PathType Container)) {
            $selectedPlugins[$plugin.name] = $plugin
        }
    }
    if (Test-Path -LiteralPath $backupBase -PathType Container) {
        foreach ($entry in @(Get-ChildItem -LiteralPath $backupBase -Directory)) {
            $previous = Join-Path $entry.FullName 'migration.json'
            if (Test-Path -LiteralPath $previous -PathType Leaf) { Restore-Journal $previous }
        }
    }
    if (-not $selectedPlugins.Count) { Stop-Localized 'Select at least one plug-in.' 'Mindestens ein Plugin auswählen.' }
    $changes = @(Get-Changes | Sort-Object Path)
    $fingerprint = [ordered]@{ Target = $Target; Changes = @($changes | Select-Object Path, Name, Version, SuiteTarget) } | ConvertTo-Json -Depth 5 -Compress
    if ($Action -eq 'Review') {
        Set-Content -LiteralPath $planPath -Value $fingerprint -Encoding UTF8
        $migration = @($changes | Where-Object { $_.Version -eq '0.1.0' -or -not $_.SuiteTarget })
        if ($migration.Count) {
            $duplicates = @($migration | Group-Object Name | Where-Object Count -GT 1).Count
            Write-Output (Get-Localized "$($migration.Count) earlier or duplicate bundles, $duplicates duplicate IDs" "$($migration.Count) Altversionen oder Duplikate, $duplicates doppelte IDs")
            $groups = $migration | Group-Object Name | ForEach-Object {
                ($_.Name -replace '^VSTi-FX ', '') + ' x' + $_.Count
            }
            Write-Output ($groups -join ', ')
            exit 10
        }
    } else {
        $approved = (Get-Content -LiteralPath $planPath -Raw).Trim()
        if ($approved -cne $fingerprint) { Stop-Localized 'The VST3 inventory changed. Restart the installer.' 'Der VST3-Bestand hat sich geändert. Installer erneut starten.' }
        Invoke-Transaction $changes
    }
    exit 0
} catch {
    # Known validation errors are localized. Raw operating-system details stay in the local diagnostic log.
    if (-not $script:localizedError) {
        $log = Join-Path $backupBase 'installer-errors.log'
        try {
            Assert-PlainPath $log
            $null = [IO.Directory]::CreateDirectory($backupBase)
            Add-Content -LiteralPath $log -Encoding UTF8 -Value ("{0:o} {1}/{2} {3} [{4}]" -f [DateTime]::UtcNow, $Mode, $Action, $_, $_.ScriptStackTrace)
        } catch { }
        $script:localizedError = Get-Localized "Installation could not continue. Diagnostic log: $log" "Die Installation konnte nicht fortgesetzt werden. Diagnoseprotokoll: $log"
    }
    Write-Output $script:localizedError
    exit 1
} finally {
    if ($held) { $mutex.ReleaseMutex() }
    $mutex.Dispose()
}
