@echo off
setlocal
set "ALSOFT_DRIVERS=null"
pushd "%~dp0"
if errorlevel 1 exit /b 1
"Debug-Test\simple game.exe" %*
set "result=%errorlevel%"
popd
exit /b %result%
