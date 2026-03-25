@echo off
set "APP_PATH=%~dp0mmv.exe"
set "SHORTCUT_NAME=mmv.lnk"
set "STARTUP=%APPDATA%\Microsoft\Windows\Start Menu\Programs\Startup"

powershell -command "$s=(New-Object -COM WScript.Shell).CreateShortcut('%STARTUP%\%SHORTCUT_NAME%');$s.TargetPath='%APP_PATH%';$s.WorkingDirectory='%~dp0';$s.Save()"
echo Done
pause
