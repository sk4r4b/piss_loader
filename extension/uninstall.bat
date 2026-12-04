@echo off
rem
rem remove the native host registration
rem
for %%R in (
    "Google\Chrome"
    "Chromium"
    "BraveSoftware\Brave"
    "Microsoft\Edge"
) do (
    reg delete "HKCU\Software\%%~R\NativeMessagingHosts\piss_loader" /f >nul 2>&1
    echo removed: %%~R
)
