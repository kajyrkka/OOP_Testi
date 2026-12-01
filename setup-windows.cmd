@echo off
rem Kurssirepon kayttoonotto (Windows). Aja kerran kloonauksen jalkeen:
rem     .\setup-windows.cmd      (tai tuplaklikkaa tiedostoa)
rem Tekee: origin -> upstream (opettajan repo), origin = oma GitHub-repo, git-asetukset, push.
setlocal
rem Messages are ASCII on purpose (no umlauts): cmd shows a UTF-8 file garbled, and
rem "chcp 65001" would break "set /p". Typed names with umlauts still work fine.
cd /d "%~dp0"

set "TEACHER_REPO=t33bu/oop_tehtavat"

where git >nul 2>nul || (set "MSG=git puuttuu. Asenna Git for Windows: https://git-scm.com/download/win" & goto :fail)
git rev-parse --git-dir >nul 2>nul || (set "MSG=Tama kansio ei ole git-repo. Kloonaa ensin: git clone https://github.com/%TEACHER_REPO%.git" & goto :fail)

set "NAME="
set "EMAIL="
rem "-" = not set. (Never leave these undefined: %ORIGIN:...% below would break the script.)
set "ORIGIN=-"
set "UPSTREAM=-"
for /f "delims=" %%U in ('git config --get remote.origin.url') do set "ORIGIN=%%U"
for /f "delims=" %%U in ('git config --get remote.upstream.url') do set "UPSTREAM=%%U"

rem Jo tehty?
if not "%UPSTREAM%"=="-" if not "%ORIGIN%"=="-" (
    call :pullpush
    echo Repo on jo otettu kayttoon:
    git remote -v
    echo.
    echo Uudet tehtavat: git pull --no-edit    Oma tyo GitHubiin: git push
    set "RESULT=0"
    goto :end
)

rem 1. Opettajan repo = upstream
rem    Substring test, not "find": Git's Unix find can shadow the Windows one on PATH.
if "%UPSTREAM%"=="-" (
    if "%ORIGIN:t33bu/oop_tehtavat=%"=="%ORIGIN%" (set "MSG=origin ei ole opettajan repo. Kloonaa https://github.com/%TEACHER_REPO%.git ja aja skripti siina kansiossa." & goto :fail)
    git remote rename origin upstream || (set "MSG=origin -> upstream epaonnistui." & goto :fail)
)
echo OK: opettajan repo = upstream

rem 2. Nimi ja sahkoposti, jos puuttuvat
git config user.name >nul || (
    set /p "NAME=Nimesi (esim. Etunimi Sukunimi): "
    if not defined NAME (set "MSG=Nimi puuttuu." & goto :fail)
    call git config --global user.name "%%NAME%%"
)
git config user.email >nul || (
    set /p "EMAIL=Sahkopostisi: "
    if not defined EMAIL (set "MSG=Sahkoposti puuttuu." & goto :fail)
    call git config --global user.email "%%EMAIL%%"
)

rem 3. Oma repo = origin
set "GHUSER="
set /p "GHUSER=GitHub-tunnuksesi: "
if not defined GHUSER (set "MSG=GitHub-tunnus puuttuu." & goto :fail)
set "GHUSER=%GHUSER: =%"
set "GHUSER=%GHUSER:@=%"
if not defined GHUSER (set "MSG=GitHub-tunnus puuttuu." & goto :fail)
set "REPO=oop_tehtavat"
set /p "REPO=Oman repon nimi [oop_tehtavat]: "
set "REPO=%REPO: =%"
set "URL=https://github.com/%GHUSER%/%REPO%.git"

git remote add origin %URL% || (set "MSG=origin-etarepon lisaaminen epaonnistui." & goto :fail)

rem 4. Ensimmainen push
echo.
echo Lahetetaan koodi repoon %URL% ...
echo (Git saattaa avata selaimen GitHubiin kirjautumista varten.)
git push origin main
if errorlevel 1 (
    git remote remove origin
    echo.
    echo VIRHE: push epaonnistui. Tarkista:
    echo   - Onko repo https://github.com/%GHUSER%/%REPO% luotu GitHubissa ja kirjoititko tunnuksen oikein?
    echo   - Onko repo taysin tyhja ^(ei README-, .gitignore- tai license-tiedostoa^)?
    echo   - Kirjauduitko oikealla GitHub-tunnuksella?
    echo Korjaa ja aja skripti uudelleen: .\setup-windows.cmd
    set "RESULT=1"
    goto :end
)

call :pullpush

echo.
echo Valmis! Etarepot:
git remote -v
echo.
echo Jatkossa:
echo     git pull --no-edit    hakee uudet tehtavat opettajan reposta
echo     git push              lahettaa tyosi omaan repoosi
set "RESULT=0"
goto :end

rem Plain "git pull" fetches from the teacher (upstream), plain "git push" goes to own repo (origin).
:pullpush
git config branch.main.remote upstream
git config branch.main.merge refs/heads/main
git config remote.pushDefault origin
git config pull.rebase false
exit /b 0

:fail
echo.
echo VIRHE: %MSG%
set "RESULT=1"

:end
pause
exit /b %RESULT%
