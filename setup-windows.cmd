<# :
@echo off
rem Kurssirepon kayttoonotto (Windows). Aja kerran kloonauksen jalkeen:
rem     .\setup-windows.cmd      (tai tuplaklikkaa tiedostoa)
rem
rem This file is both a batch file and a PowerShell script: cmd runs these lines,
rem which start PowerShell on this same file; PowerShell sees them as a comment.
rem Keep this batch part ASCII-only and the file without a BOM.
set "OOP_SETUP_FILE=%~f0"
powershell -NoProfile -ExecutionPolicy Bypass -Command "Invoke-Expression (Get-Content -LiteralPath $env:OOP_SETUP_FILE -Raw -Encoding UTF8)"
set "RESULT=%ERRORLEVEL%"
if not defined OOP_NO_PAUSE pause
exit /b %RESULT%
#>

# --- PowerShell part ---
# Tekee: origin -> upstream (opettajan repo), origin = oma GitHub-repo, git-asetukset, push.
# Works in Windows PowerShell 5.1 (the default on every Windows) and PowerShell 7.

$TeacherRepo = 't33bu/oop_tehtavat'
$DefaultRepoName = 'oop_tehtavat'

$ErrorActionPreference = 'Continue'
# git prints UTF-8; without this, Windows PowerShell shows ä/ö in git's output garbled.
try { [Console]::OutputEncoding = [Text.Encoding]::UTF8 } catch { }
Set-Location -LiteralPath (Split-Path -Parent $env:OOP_SETUP_FILE)

function Stop-WithError([string]$Message) {
    Write-Host ''
    Write-Host "VIRHE: $Message" -ForegroundColor Red
    exit 1
}

function Get-GitOutput {
    # Runs git with the given arguments; returns its output, or '' on error.
    $out = & git @args 2>$null
    if ($LASTEXITCODE -ne 0 -or $null -eq $out) { return '' }
    return ("$out").Trim()
}

if (-not (Get-Command git -ErrorAction SilentlyContinue)) {
    Stop-WithError 'git puuttuu. Asenna Git for Windows: https://git-scm.com/download/win'
}
& git rev-parse --git-dir *> $null
if ($LASTEXITCODE -ne 0) {
    Stop-WithError "Tämä kansio ei ole git-repo. Kloonaa ensin: git clone https://github.com/$TeacherRepo.git"
}

$originUrl = Get-GitOutput config --get remote.origin.url
$upstreamUrl = Get-GitOutput config --get remote.upstream.url

# Already done?
if ($upstreamUrl -and $originUrl) {
    Write-Host 'Repo on jo otettu käyttöön:'
    & git remote -v
    exit 0
}

# 1. Teacher's repo becomes "upstream".
if (-not $upstreamUrl) {
    if ($originUrl -notlike "*$TeacherRepo*") {
        Stop-WithError "origin ei ole opettajan repo ($originUrl). Kloonaa https://github.com/$TeacherRepo.git ja aja skripti siinä kansiossa."
    }
    & git remote rename origin upstream
    if ($LASTEXITCODE -ne 0) { Stop-WithError 'origin -> upstream epäonnistui.' }
}
Write-Host 'OK: opettajan repo = upstream' -ForegroundColor Green

# 2. Name and e-mail for commits, if not set yet.
if (-not (Get-GitOutput config user.name)) {
    $name = (Read-Host 'Nimesi (esim. Etunimi Sukunimi)').Trim()
    if (-not $name) { Stop-WithError 'Nimi puuttuu.' }
    & git config --global user.name $name
}
if (-not (Get-GitOutput config user.email)) {
    $email = (Read-Host 'Sähköpostisi').Trim()
    if (-not $email) { Stop-WithError 'Sähköposti puuttuu.' }
    & git config --global user.email $email
}
Write-Host "OK: git-käyttäjä = $(Get-GitOutput config user.name) <$(Get-GitOutput config user.email)>" -ForegroundColor Green

# 3. Own repo becomes "origin".
$user = (Read-Host 'GitHub-tunnuksesi') -replace '[\s@]', ''
if (-not $user) { Stop-WithError 'GitHub-tunnus puuttuu.' }
$repo = (Read-Host "Oman repon nimi [$DefaultRepoName]") -replace '\s', ''
if (-not $repo) { $repo = $DefaultRepoName }
$url = "https://github.com/$user/$repo.git"

& git remote add origin $url
if ($LASTEXITCODE -ne 0) { Stop-WithError 'origin-etärepon lisääminen epäonnistui.' }
& git config pull.rebase false

# 4. First push.
Write-Host ''
Write-Host "Lähetetään koodi repoon $url ..."
Write-Host '(Git saattaa avata selaimen GitHubiin kirjautumista varten.)'
& git push -u origin main
if ($LASTEXITCODE -ne 0) {
    & git remote remove origin
    Write-Host ''
    Write-Host 'VIRHE: push epäonnistui. Tarkista:' -ForegroundColor Red
    Write-Host "  - Onko repo https://github.com/$user/$repo luotu GitHubissa ja kirjoititko tunnuksen oikein?"
    Write-Host '  - Onko repo täysin tyhjä (ei README-, .gitignore- tai license-tiedostoa)?'
    Write-Host '  - Kirjauduitko oikealla GitHub-tunnuksella?'
    Write-Host 'Korjaa ja aja skripti uudelleen: .\setup-windows.cmd'
    exit 1
}

Write-Host ''
Write-Host 'Valmis! Etärepot:' -ForegroundColor Green
& git remote -v
Write-Host ''
Write-Host 'Uudet tehtävät haet jatkossa komennoilla:'
Write-Host '    git pull --no-edit upstream main'
Write-Host '    git push'
exit 0
