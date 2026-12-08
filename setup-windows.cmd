@echo off
rem Kurssirepon kayttoonotto (Windows). Aja kerran kloonauksen jalkeen:
rem     .\setup-windows.cmd      (tai tuplaklikkaa tiedostoa)
rem Tekee: origin -> upstream (opettajan repo), origin = oma GitHub-repo, git-asetukset, push.
rem Toisella koneella (oman repon klooni): lisaa opettajan repon upstreamiksi.
setlocal
rem Messages are ASCII on purpose (no umlauts): cmd shows a UTF-8 file garbled, and
rem "chcp 65001" would break "set /p". Typed names with umlauts still work fine.
cd /d "%~dp0"

rem Teacher repo. If it is renamed, change the substring test in step 1 too:
rem cmd cannot put a variable inside %ORIGIN:...=%.
set "TEACHER_REPO=t33bu/oop_tehtavat"
set "DEFAULT_REPO=oop_tehtavat"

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
    echo Uudet tehtavat: git pull    Oma tyo GitHubiin: git push
    set "RESULT=0"
    goto :end
)

rem 1. Opettajan repo = upstream
set "OWN_CLONE="
if not "%UPSTREAM%"=="-" goto :upstream_ok
if "%ORIGIN%"=="-" (set "MSG=Kansiolla ei ole etarepoa. Kloonaa https://github.com/%TEACHER_REPO%.git ja aja skripti siina kansiossa." & goto :fail)
rem Substring test (ignores case), not "find": Git's Unix find can shadow the Windows one on PATH.
if "%ORIGIN:t33bu/oop_tehtavat=%"=="%ORIGIN%" goto :own_clone
git remote rename origin upstream || (set "MSG=origin -> upstream epaonnistui." & goto :fail)
goto :upstream_ok

:own_clone
rem origin is some other repo: normally the student's own repo, cloned on a second computer.
rem Keep it as origin and add the teacher's repo as upstream.
git remote add upstream https://github.com/%TEACHER_REPO%.git || (set "MSG=upstream-etarepon lisaaminen epaonnistui." & goto :fail)
set "OWN_CLONE=1"

:upstream_ok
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

rem Toinen kone: oma repo on jo origin, ei pushia.
if defined OWN_CLONE (
    call :pullpush
    echo OK: oma repo = origin
    goto :done
)

rem 3. Oma repo = origin
rem Each %VAR:x=y% needs VAR defined: on an undefined VAR cmd returns junk text, not "".
rem Quotes are removed first, so the value is safe inside "..." even with & or ^ in it.
set "GHUSER="
set /p "GHUSER=GitHub-tunnuksesi: "
if not defined GHUSER (set "MSG=GitHub-tunnus puuttuu." & goto :fail)
set "GHUSER=%GHUSER:"=%"
if not defined GHUSER (set "MSG=GitHub-tunnus puuttuu." & goto :fail)
set "GHUSER=%GHUSER: =%"
if not defined GHUSER (set "MSG=GitHub-tunnus puuttuu." & goto :fail)
set "GHUSER=%GHUSER:@=%"
if not defined GHUSER (set "MSG=GitHub-tunnus puuttuu." & goto :fail)
rem Allowed characters only: the loop body runs if any other character is left.
rem The leading x (also a delimiter) keeps a value starting with ; from being skipped as a comment.
for /f "delims=xABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwyz0123456789-" %%X in ("x%GHUSER%") do (set "MSG=GitHub-tunnuksessa saa olla vain kirjaimia, numeroita ja viivoja. Anna pelkka tunnus, ei repon osoitetta." & goto :fail)

set "REPO=%DEFAULT_REPO%"
set /p "REPO=Oman repon nimi [%DEFAULT_REPO%]: "
set "REPO=%REPO:"=%"
if not defined REPO set "REPO=%DEFAULT_REPO%"
set "REPO=%REPO: =%"
if not defined REPO set "REPO=%DEFAULT_REPO%"
if /i "%REPO:~-4%"==".git" set "REPO=%REPO:~0,-4%"
if not defined REPO set "REPO=%DEFAULT_REPO%"
for /f "delims=xABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwyz0123456789._-" %%X in ("x%REPO%") do (set "MSG=Repon nimessa saa olla vain kirjaimia, numeroita seka merkkeja . _ -" & goto :fail)
set "URL=https://github.com/%GHUSER%/%REPO%.git"

git remote add origin "%URL%" || (set "MSG=origin-etarepon lisaaminen epaonnistui." & goto :fail)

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
    echo   - Kysyttiinko salasanaa? GitHub ei hyvaksy tavallista salasanaa. Asenna Git for Windows
    echo     uudelleen oletusasetuksilla: siina tuleva Git Credential Manager kirjautuu selaimella.
    echo Korjaa ja aja skripti uudelleen: .\setup-windows.cmd
    set "RESULT=1"
    goto :end
)

call :pullpush

:done
echo.
echo Valmis! Etarepot:
git remote -v
echo.
echo Jatkossa:
echo     git pull              hakee uudet tehtavat opettajan reposta
echo     git push              lahettaa tyosi omaan repoosi
set "RESULT=0"
goto :end

rem Plain "git pull" fetches from the teacher (upstream), plain "git push" goes to own repo (origin).
:pullpush
git config branch.main.remote upstream
git config branch.main.merge refs/heads/main
git config remote.pushDefault origin
git config pull.rebase false
rem No editor pops up for the merge message: "git pull" works without --no-edit.
rem (Side effect: "git commit" without -m aborts; use -m or Qt Creator.)
git config core.editor true
exit /b 0

:fail
echo.
echo VIRHE: %MSG%
set "RESULT=1"

:end
pause
exit /b %RESULT%
