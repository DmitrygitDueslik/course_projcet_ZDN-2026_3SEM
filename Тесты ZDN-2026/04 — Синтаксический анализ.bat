@echo off
setlocal
if "%~1"=="" (
    powershell.exe -NoLogo -NoProfile -ExecutionPolicy Bypass -File "%~dp0run-tests.ps1" -Step 4
) else (
    powershell.exe -NoLogo -NoProfile -ExecutionPolicy Bypass -File "%~dp0run-tests.ps1" -Step 4 -Exe "%~1"
)
set "ZDN_TEST_STATUS=%ERRORLEVEL%"
if not "%ZDN_TEST_NO_PAUSE%"=="1" pause
exit /b %ZDN_TEST_STATUS%
