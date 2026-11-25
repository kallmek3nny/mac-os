@echo off
setlocal
cd /d "%~dp0"
where py >nul 2>nul
if errorlevel 1 goto python
py -3 "%~dp0check-openssh-progress.py"
if errorlevel 1 goto failed
exit /b 0
:python
python "%~dp0check-openssh-progress.py"
if errorlevel 1 goto failed
exit /b 0
:failed
echo Please send back the error above.
pause
exit /b 1
