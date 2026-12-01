# NOCTRA Factory Sample Downloader
# Downloads free/CC0/CC-BY drum samples from 0x808 (MIT license)
# Sources and license details: docs/audit/ASSET_LICENSES.md
#
# Usage: .\scripts\download_samples.ps1
# Output: Resources/Samples/<category>/<kit>/  (WAV files)

$ErrorActionPreference = "Stop"

$RAW_BASE = "https://raw.githubusercontent.com/averagenative/0x808/main/samples"
$OUT_BASE = Join-Path $PSScriptRoot ".." "Resources" "Samples"

function Download-Kit {
    param(
        [string]$SrcDir,    # e.g. "808"
        [string]$DestDir,   # e.g. "Classic/TR-808"
        [string[]]$Files    # list of filenames
    )
    $dest = Join-Path $OUT_BASE $DestDir
    $null = New-Item -Path $dest -ItemType Directory -Force
    foreach ($f in $Files) {
        $url     = "$RAW_BASE/$SrcDir/$f"
        $outFile = Join-Path $dest $f
        if (-not (Test-Path $outFile)) {
            Write-Host "  Downloading $SrcDir/$f ..."
            try {
                Invoke-WebRequest -Uri $url -OutFile $outFile -UseBasicParsing -TimeoutSec 30
            } catch {
                Write-Warning "  SKIP (download failed): $url"
            }
        } else {
            Write-Host "  Already exists: $f"
        }
    }
}

Write-Host "=== NOCTRA Sample Downloader ==="
Write-Host "Output: $OUT_BASE"
Write-Host ""

# ─── TR-808 (Roland TR-808, royalty-free) ────────────────────────────────────
Write-Host "[1/9] TR-808 ..."
Download-Kit -SrcDir "808" -DestDir "Classic/TR-808" -Files @(
    "01.BD.808.wav", "01.CB.808.wav", "01.CH.808.wav", "01.CL.808.wav",
    "01.CP.808.wav", "01.CY.808.wav", "01.HC.808.wav", "01.HT.808.wav",
    "01.LC.808.wav", "01.LT.808.wav", "01.MA.808.wav", "01.MC.808.wav",
    "01.MT.808.wav", "01.OH.808.wav", "01.RS.808.wav", "01.SD5.808.wav",
    "03.BD.808.wav", "03.CH.808.wav", "03.CP.808.wav", "03.OH.808.wav",
    "03.SD5.808.wav", "05.BD.808.wav", "05.CH.808.wav", "05.CP.808.wav",
    "05.OH.808.wav", "05.SD5.808.wav"
)

# ─── TR-909 (Roland TR-909, royalty-free) ────────────────────────────────────
Write-Host "[2/9] TR-909 ..."
Download-Kit -SrcDir "909" -DestDir "Classic/TR-909" -Files @(
    "clap1.wav", "clap2.wav", "cymbal.wav",
    "hihat-closed-1.wav", "hihat-closed-2.wav",
    "hihat-open-1.wav", "hihat-open-2.wav",
    "kick-2.wav", "kick.wav", "ride.wav", "rim.wav",
    "snare-short.wav", "snare.wav",
    "tom-h.wav", "tom-l.wav", "tom-m.wav"
)

# ─── TR-505 (Roland TR-505, royalty-free) ────────────────────────────────────
Write-Host "[3/9] TR-505 ..."
Download-Kit -SrcDir "505" -DestDir "Classic/TR-505" -Files @(
    "tr505-clap.wav", "tr505-conga-h.wav", "tr505-conga-l.wav",
    "tr505-cowb-h.wav", "tr505-cowb-l.wav", "tr505-crash.wav",
    "tr505-hihat-closed.wav", "tr505-hihat-open.wav",
    "tr505-kick.wav", "tr505-ride.wav", "tr505-rim.wav", "tr505-snare.wav",
    "tr505-timbal.wav", "tr505-tom-h.wav", "tr505-tom-l.wav", "tr505-tom-m.wav"
)

# ─── 808 Synth (808-style synthesized, royalty-free) ─────────────────────────
Write-Host "[4/9] 808-Synth ..."
Download-Kit -SrcDir "808-synth" -DestDir "Classic/808-Synth" -Files @(
    "808-clap.wav", "808-snap.wav",
    "808-sub-kick-long.wav", "808-sub-kick-short.wav", "808-sub-kick.wav",
    "808-tom-high.wav", "808-tom-low.wav", "808-tom-mid.wav"
)

# ─── MRK-2 (royalty-free) ────────────────────────────────────────────────────
Write-Host "[5/9] MRK-2 ..."
Download-Kit -SrcDir "mrk2" -DestDir "Classic/MRK-2" -Files @(
    "block.wav", "bongo.wav", "clave.wav",
    "cymball-long.wav", "cymball-short.wav",
    "hihat-closed.wav", "hihat-open.wav",
    "kick.wav", "snare.wav", "tom.wav"
)

# ─── Percussion (royalty-free) ───────────────────────────────────────────────
Write-Host "[6/9] Percussion ..."
Download-Kit -SrcDir "percussion" -DestDir "Misc/Percussion" -Files @(
    "clap.wav", "clave.wav", "rimshot.wav",
    "shaker-long.wav", "shaker.wav", "tambourine.wav"
)

# ─── Kicks (royalty-free) ────────────────────────────────────────────────────
Write-Host "[7/9] Kicks/Snares/HiHats ..."
Download-Kit -SrcDir "kicks"  -DestDir "Misc/Kicks"  -Files @("kick.wav")
Download-Kit -SrcDir "snares" -DestDir "Misc/Snares" -Files @("snare.wav")
Download-Kit -SrcDir "hihats" -DestDir "Misc/HiHats" -Files @("hihat.wav")

# ─── CR-78 (Public Domain) ───────────────────────────────────────────────────
Write-Host "[8/9] CR-78 (via GitHub API) ..."
try {
    $cr78Files = (Invoke-RestMethod -Uri "https://api.github.com/repos/averagenative/0x808/contents/samples/cr-78-real" -UseBasicParsing -TimeoutSec 20) |
        Where-Object { $_.type -eq "file" -and $_.name -match "\.wav$" } |
        Select-Object -ExpandProperty name
    Download-Kit -SrcDir "cr-78-real" -DestDir "Classic/CR-78" -Files $cr78Files
} catch {
    Write-Warning "CR-78 download skipped: $_"
}

# ─── LinnDrum (Public Domain) ────────────────────────────────────────────────
Write-Host "[9/9] LinnDrum (via GitHub API) ..."
try {
    $lmFiles = (Invoke-RestMethod -Uri "https://api.github.com/repos/averagenative/0x808/contents/samples/linndrum" -UseBasicParsing -TimeoutSec 20) |
        Where-Object { $_.type -eq "file" -and $_.name -match "\.wav$" } |
        Select-Object -ExpandProperty name
    Download-Kit -SrcDir "linndrum" -DestDir "Classic/LinnDrum" -Files $lmFiles
} catch {
    Write-Warning "LinnDrum download skipped: $_"
}

Write-Host ""
Write-Host "=== Done! ==="
$total = (Get-ChildItem -Recurse -Filter "*.wav" -Path $OUT_BASE -ErrorAction SilentlyContinue).Count
Write-Host "Total WAV files downloaded: $total"
