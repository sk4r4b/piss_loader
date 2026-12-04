@echo off
rem
rem piss_loader native host installer (windows)
rem registers the host manifest via registry (required on windows)
rem double-click friendly: prompts for the extension id if not given
rem
setlocal
set "EXTDIR=%~dp0"
set "MANIFEST=%EXTDIR%com.piss.loader.json"

set "EXTID=%~1"
if "%EXTID%"=="" (
    echo enter the extension id from edge://extensions (load unpacked first)
    set /p EXTID="id: "
)
if "%EXTID%"=="" (
    echo [error] no extension id given
    pause
    exit /b 1
)

if not exist "%MANIFEST%" (
    echo [error] %MANIFEST% not found
    pause
    exit /b 1
)
if not exist "%EXTDIR%piss.exe" (
    echo [warn] piss.exe not found in %EXTDIR%
)

rem bake the real extension id into allowed_origins
powershell -NoProfile -Command "$f='%MANIFEST%'; (Get-Content $f -Raw) -replace 'chrome-extension://[^/]*/', 'chrome-extension://%EXTID%/' | Set-Content $f -NoNewline"

rem HKCU\<browser>\NativeMessagingHosts\<host-name> -> manifest path
for %%R in (
    "Google\Chrome"
    "Chromium"
    "BraveSoftware\Brave"
    "Microsoft\Edge"
) do (
    reg add "HKCU\Software\%%~R\NativeMessagingHosts\piss_loader" /ve /t REG_SZ /d "%MANIFEST%" /f >nul
    echo registered: %%~R
)

echo done. restart edge, then reload the extension.
pause
endlocal
