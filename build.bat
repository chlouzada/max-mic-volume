@echo off
echo Compiling mmv.exe...
gcc main.c -o mmv.exe -lole32 -luuid -mwindows
if %errorlevel% equ 0 (
    echo Compilation successful!
) else (
    echo Compilation failed!
)
pause
