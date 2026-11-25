@echo off
REM Runs laptop-cmd.ps1 on the laptop (Windows) over the agents' verified SSH and saves output to laptop-out.txt
cd /d "%~dp0"
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0run-laptop.ps1"
echo.
echo Done. Output saved to laptop-out.txt - go tell Quick.
pause
