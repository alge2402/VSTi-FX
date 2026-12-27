# The migration engine owns the mutex for every call into this file.
function Get-ItemMap([string]$Path) {
    Assert-PlainPath $Path
    if (Test-Path -LiteralPath $Path -PathType Leaf) {
        return @{ '.' = (Get-FileHash -LiteralPath $Path -Algorithm SHA256).Hash }
    }
    return Get-FileMap $Path
}

function Save-Journal($Data, [string]$Journal) {
    $tmp = "$Journal.tmp"
    Assert-PlainPath $tmp
    $bytes = [Text.UTF8Encoding]::new($false).GetBytes(($Data | ConvertTo-Json -Depth 10))
    $stream = [IO.File]::Open($tmp, 'Create', 'Write', 'None')
    try {
        $stream.Write($bytes, 0, $bytes.Length)
        $stream.Flush($true)
    } finally { $stream.Dispose() }
    if ([IO.File]::Exists($Journal)) {
        [IO.File]::Replace($tmp, $Journal, [NullString]::Value)
    } else {
        [IO.File]::Move($tmp, $Journal)
    }
    Add-Content -LiteralPath (Join-Path (Split-Path -Parent $Journal) 'steps.log') -Encoding UTF8 -Value (
        '{0:o} {1} {2}/{3} inFlight={4}' -f [DateTime]::UtcNow, $Data.State, $Data.Finished, $Data.Moves.Count, $Data.InFlight)
}

function Test-ItemMap([string]$Path, $Expected) {
    Assert-PlainPath $Path
    if ($null -eq $Expected) { return -not (Test-Path -LiteralPath $Path) }
    if (-not (Test-Path -LiteralPath $Path)) { return $false }
    return Test-FileMap (Get-ItemMap $Path) $Expected
}

function Move-JournalItem([string]$From, [string]$To, $Expected) {
    if (-not (Test-ItemMap $From $Expected) -or -not (Test-ItemMap $To $null)) {
        Stop-Localized "File state changed: $From" "Dateibestand hat sich geändert: $From"
    }
    if ([IO.Directory]::Exists($From)) { [IO.Directory]::Move($From, $To) }
    else { [IO.File]::Move($From, $To) }
}

function Set-Registration($Data) {
    $key = 'HKLM:\SOFTWARE\Microsoft\Windows\CurrentVersion\Uninstall\VSTi-FX'
    $registered = Get-ItemPropertyValue -LiteralPath $key -Name InstallLocation -ErrorAction SilentlyContinue
    if ($registered -and $registered -ne $Data.Target) {
        Stop-Localized 'The registered installation directory changed.' 'Das registrierte Installationsverzeichnis hat sich geändert.'
    }
    if ($Data.Mode -eq 'Uninstall') {
        if (Test-Path -LiteralPath $key) { Remove-Item -LiteralPath $key }
        return
    }
    if (-not (Test-Path -LiteralPath $key)) { $null = New-Item -Path $key }
    $values = @{
        DisplayName = 'VSTi-FX'; DisplayVersion = '0.3.0'; Publisher = 'VSTi-FX'
        InstallLocation = $Data.Target
        UninstallString = '"' + (Join-Path $Data.Target 'Uninstall.exe') + '"'
    }
    foreach ($entry in $values.GetEnumerator()) {
        $null = New-ItemProperty -LiteralPath $key -Name $entry.Key -Value $entry.Value -PropertyType String -Force
    }
    $null = New-ItemProperty -LiteralPath $key -Name Language -Value $Data.Language -PropertyType DWord -Force
    foreach ($name in @('NoModify', 'NoRepair')) {
        $null = New-ItemProperty -LiteralPath $key -Name $name -Value 1 -PropertyType DWord -Force
    }
}

function Assert-JournalPlan($Data, [string]$Backup) {
    $run = Split-Path -Leaf $Backup
    $invalid = $Data.Schema -ne 2 -or $run -cnotmatch '^[0-9a-f]{32}$' -or
        $Data.Target -ne $Target -or $Data.Mode -notin @('Setup', 'Update', 'Uninstall') -or
        $Data.State -notin @('Applying', 'RollingBack', 'Registering') -or
        $Data.Finished -isnot [int] -or $Data.Finished -lt 0 -or $Data.Finished -gt $Data.Moves.Count -or
        $Data.Language -notin @(1031, 1033) -or $Data.InFlight -isnot [bool]
    if ($invalid) { Stop-Localized 'Invalid migration journal.' 'Ungültiges Installationsjournal.' }
    $pending = Join-Path $Target ".vfx-$run"
    $scanRoots = @($Target, (Join-Path $env:CommonProgramFiles 'VST3'), (Join-Path $env:LOCALAPPDATA 'Programs\Common\VST3'))
    $oldIndex = 0
    $newIndex = 0
    foreach ($move in $Data.Moves) {
        foreach ($path in @($move.From, $move.To)) {
            if ($path -ne [IO.Path]::GetFullPath($path) -or $path -notmatch '^[a-zA-Z]:\\') {
                Stop-Localized 'Invalid path in migration journal.' 'Ungültiger Pfad im Installationsjournal.'
            }
            Assert-PlainPath $path
        }
        if ($move.Backup) {
            $id = ++$oldIndex
            $leaf = Split-Path -Leaf $move.From
            $parent = Split-Path -Parent $move.From
            $inScope = $false
            foreach ($root in $scanRoots) {
                if ($parent -eq $root -or $parent.StartsWith("$root\", [StringComparison]::OrdinalIgnoreCase)) { $inScope = $true }
            }
            $validName = $leaf.EndsWith('.vst3', [StringComparison]::OrdinalIgnoreCase) -or
                ($parent -eq $Target -and $leaf -in @('Documentation', 'Uninstall.exe'))
            if ($newIndex -or -not $inScope -or -not $validName -or
                $move.To -ne (Join-Path $parent ".vfx-$run-$id") -or $move.Backup -ne (Join-Path $Backup $id)) {
                Stop-Localized 'Invalid backup path in migration journal.' 'Ungültiger Sicherungspfad im Installationsjournal.'
            }
            if (-not (Test-ItemMap $move.Backup $move.Files)) {
                Stop-Localized "Backup verification failed: $($move.Backup)" "Sicherungsprüfung fehlgeschlagen: $($move.Backup)"
            }
        } else {
            $id = ++$newIndex
            $leaf = Split-Path -Leaf $move.To
            if ($Data.Mode -eq 'Uninstall' -or $move.From -ne (Join-Path $pending $id) -or
                (Split-Path -Parent $move.To) -ne $Target -or
                ($leaf -notin @('Documentation', 'Uninstall.exe') -and -not $allPlugins.ContainsKey($leaf))) {
                Stop-Localized 'Invalid destination in migration journal.' 'Ungültiges Ziel im Installationsjournal.'
            }
        }
        $hashes = @($move.Files.PSObject.Properties)
        if (-not $hashes.Count -or @($hashes | Where-Object Value -NotMatch '^[0-9a-fA-F]{64}$').Count) {
            Stop-Localized 'Invalid file checksums in migration journal.' 'Ungültige Dateiprüfsummen im Installationsjournal.'
        }
    }
}

function Test-Progress($Data, [int]$Finished) {
    $paths = @{}
    # Unseen sources exist initially. Unseen destinations are initially absent.
    foreach ($move in $Data.Moves) {
        if (-not $paths.ContainsKey($move.From)) { $paths[$move.From] = $move.Files }
        if (-not $paths.ContainsKey($move.To)) { $paths[$move.To] = $null }
    }
    for ($i = 0; $i -lt $Finished; $i++) {
        $move = $Data.Moves[$i]
        $paths[$move.From] = $null
        $paths[$move.To] = $move.Files
    }
    foreach ($path in $paths.Keys) {
        if (-not (Test-ItemMap $path $paths[$path])) { return $false }
    }
    return $true
}

function Clear-JournalScratch($Data, [string]$Backup) {
    # Never recursively remove live destinations. Terminal journals keep their verified backups.
    foreach ($move in $Data.Moves) {
        $scratch = if ($Data.State -eq 'Committed' -and $move.Backup) { $move.To }
                   elseif ($Data.State -eq 'RolledBack' -and -not $move.Backup) { $move.From }
        if ($scratch -and (Test-Path -LiteralPath $scratch)) {
            try {
                if (Test-ItemMap $scratch $move.Files) {
                    if ([IO.Directory]::Exists($scratch)) { [IO.Directory]::Delete($scratch, $true) }
                    else { [IO.File]::Delete($scratch) }
                }
            } catch { Add-Content -LiteralPath (Join-Path $Backup 'steps.log') -Value "Scratch retained: $scratch" }
        }
    }
    $pending = Join-Path $Target ('.vfx-' + (Split-Path -Leaf $Backup))
    if ((Test-Path -LiteralPath $pending -PathType Container) -and -not @(Get-ChildItem -LiteralPath $pending -Force).Count) {
        Assert-PlainPath $pending
        [IO.Directory]::Delete($pending)
    }
}

function Complete-Journal($Data, [string]$Journal, [string]$Backup) {
    if ($Data.Finished -ne $Data.Moves.Count -or $Data.InFlight -or -not (Test-Progress $Data $Data.Finished)) {
        Stop-Localized 'Final file verification failed.' 'Abschließende Dateiprüfung fehlgeschlagen.'
    }
    Set-Registration $Data
    $Data.State = 'Committed'
    Save-Journal $Data $Journal
    Clear-JournalScratch $Data $Backup
}

function Restore-Journal([string]$Journal) {
    Assert-PlainPath $Journal
    $data = Get-Content -LiteralPath $Journal -Raw -Encoding UTF8 | ConvertFrom-Json
    if ($data.State -in @('Committed', 'RolledBack')) { return }
    if (-not $data.PSObject.Properties['Schema'] -or $data.Schema -ne 2) {
        Stop-Localized "An earlier installer journal requires manual review: $Journal" "Ein Journal einer früheren Installerversion benötigt eine manuelle Prüfung: $Journal"
    }
    Assert-HostsClosed
    $backup = Split-Path -Parent $Journal
    Assert-JournalPlan $data $backup
    if ($data.State -eq 'Registering') {
        Complete-Journal $data $Journal $backup
        return
    }
    if (-not (Test-Progress $data $data.Finished)) {
        $alternate = $data.Finished
        if ($data.InFlight) {
            $alternate += $(if ($data.State -eq 'Applying') { 1 } else { -1 })
        }
        if ($alternate -eq $data.Finished -or $alternate -lt 0 -or $alternate -gt $data.Moves.Count -or
            -not (Test-Progress $data $alternate)) {
            Stop-Localized "Migration files differ from the journal: $Journal" "Die Installationsdateien weichen vom Journal ab: $Journal"
        }
        $data.Finished = $alternate
    }
    $data.State = 'RollingBack'
    $data.InFlight = $false
    Save-Journal $data $Journal
    while ($data.Finished -gt 0) {
        $move = $data.Moves[$data.Finished - 1]
        $data.InFlight = $true
        Save-Journal $data $Journal
        Move-JournalItem $move.To $move.From $move.Files
        $data.Finished--
        $data.InFlight = $false
        Save-Journal $data $Journal
    }
    $data.State = 'RolledBack'
    Save-Journal $data $Journal
    Clear-JournalScratch $data $backup
    Write-Output (Get-Localized "Interrupted installation rolled back: $backup" "Unterbrochene Installation zurückgesetzt: $backup")
}

function Invoke-Transaction($Changes) {
    $run = [Guid]::NewGuid().ToString('N')
    $backup = Join-Path $backupBase $run
    $journal = Join-Path $backup 'migration.json'
    $pending = Join-Path $Target ".vfx-$run"
    $moves = [Collections.Generic.List[object]]::new()
    Assert-PlainPath $backup
    $null = [IO.Directory]::CreateDirectory($backup)
    $index = 0
    foreach ($change in $Changes) {
        $id = ++$index
        $original = $change.Path
        $saved = Join-Path $backup $id
        $holding = Join-Path (Split-Path -Parent $original) ".vfx-$run-$id"
        $expected = $change.Files | ConvertTo-Json -Compress | ConvertFrom-Json
        if (-not (Test-ItemMap $original $expected)) {
            Stop-Localized "File state changed: $original" "Dateibestand hat sich geändert: $original"
        }
        Copy-Item -LiteralPath $original -Destination $saved -Recurse
        if (-not (Test-ItemMap $saved $expected)) {
            Stop-Localized "Backup verification failed: $saved" "Sicherungsprüfung fehlgeschlagen: $saved"
        }
        $moves.Add([pscustomobject]@{ From = $original; To = $holding; Backup = $saved; Files = $expected })
    }
    if ($Mode -ne 'Uninstall') {
        $null = [IO.Directory]::CreateDirectory($pending)
        $payload = foreach ($plugin in ($selectedPlugins.Values | Sort-Object name)) {
            $name = $plugin.name + '.vst3'
            [pscustomobject]@{ Name = $name; Path = (Join-Path $Stage "bundles\$name"); Files = $plugin.windows }
        }
        $payload = @($payload) + @(
            [pscustomobject]@{ Name = 'Documentation'; Path = (Join-Path $Stage 'Documentation'); Files = $docsManifest }
            [pscustomobject]@{ Name = 'Uninstall.exe'; Path = (Join-Path $Stage 'Uninstall.exe'); Files = ((Get-ItemMap (Join-Path $Stage 'Uninstall.exe')) | ConvertTo-Json | ConvertFrom-Json) }
        )
        $index = 0
        foreach ($item in $payload) {
            $to = Join-Path $pending (++$index)
            Copy-Item -LiteralPath $item.Path -Destination $to -Recurse
            if (-not (Test-ItemMap $to $item.Files)) {
                Stop-Localized "Payload verification failed: $($item.Name)" "Paketprüfung fehlgeschlagen: $($item.Name)"
            }
            $moves.Add([pscustomobject]@{ From = $to; To = (Join-Path $Target $item.Name); Backup = $null; Files = $item.Files })
        }
    }
    $data = [pscustomobject]@{
        Schema = 2; Mode = $Mode; Target = $Target; Language = $Language
        State = 'Applying'; Moves = $moves.ToArray(); Finished = 0; InFlight = $false
    }
    Assert-JournalPlan $data $backup
    if (-not (Test-Progress $data 0)) { Stop-Localized 'The installation files changed.' 'Der Installationsbestand hat sich geändert.' }
    Save-Journal $data $journal
    try {
        foreach ($move in $data.Moves) {
            $data.InFlight = $true
            Save-Journal $data $journal
            Move-JournalItem $move.From $move.To $move.Files
            $data.Finished++
            $data.InFlight = $false
            Save-Journal $data $journal
        }
        if (-not (Test-Progress $data $data.Finished)) {
            Stop-Localized 'Final file verification failed.' 'Abschließende Dateiprüfung fehlgeschlagen.'
        }
        $data.State = 'Registering'
        Save-Journal $data $journal
        Complete-Journal $data $journal $backup
    } catch {
        if ($data.State -eq 'Applying') { Restore-Journal $journal }
        throw
    }
    Write-Output (Get-Localized "Journal and backups: $backup" "Journal und Sicherungen: $backup")
}



