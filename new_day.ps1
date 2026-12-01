# new_day.ps1 -- Advent of Code 2026 helper (PowerShell version of new_day.sh)
#
# Usage (from the repo root, in the PowerShell terminal in VS Code):
#   .\new_day.bat 2      # creates day02/
#   .\new_day.ps1 2      # same, direct call
#
# Or run new_day.bat with the same argument (it calls this script).
#
# - Day number must be 1-25; the folder is zero-padded (2 -> day02).
# - An existing folder is reported and never overwritten.
# - Copies template/main.cpp into the new folder and creates empty
#   input.txt and sample.txt, exactly like new_day.sh does.
# NOTE: ASCII-only so Windows PowerShell 5.1 reads it regardless of encoding.

param(
    [Parameter(Position = 0)]
    [string]$Day
)

$ErrorActionPreference = 'Stop'
$root = $PSScriptRoot

if ([string]::IsNullOrEmpty($Day) -or ($Day -notmatch '^[0-9]{1,2}$')) {
    Write-Host "Usage: .\new_day.ps1 <day>"
    Write-Host "  e.g. .\new_day.ps1 2   (creates day02/)"
    exit 1
}

$n = [int]$Day
if ($n -lt 1 -or $n -gt 25) {
    Write-Host "Error: day must be 1-25: '$Day'" -ForegroundColor Red
    exit 1
}

$d = "day{0:D2}" -f $n
$dayDir = Join-Path $root $d

if (Test-Path $dayDir) {
    Write-Host "$d already exists" -ForegroundColor Red
    exit 1
}

$template = Join-Path $root 'template\main.cpp'
if (-not (Test-Path $template)) {
    Write-Host "Error: template/main.cpp not found." -ForegroundColor Red
    exit 1
}

New-Item -ItemType Directory -Path $dayDir | Out-Null
Copy-Item $template (Join-Path $dayDir 'main.cpp')
New-Item -ItemType File -Path (Join-Path $dayDir 'input.txt') | Out-Null
New-Item -ItemType File -Path (Join-Path $dayDir 'sample.txt') | Out-Null
Write-Host "created $d"
Write-Host "Next: paste your input into $d/input.txt, then solve in $d/main.cpp."
