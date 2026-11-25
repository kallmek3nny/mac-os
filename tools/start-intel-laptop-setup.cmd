@echo off
setlocal
cd /d "%~dp0"
where py >nul 2>nul
if errorlevel 1 goto try_python
py -3 "%~dp0setup-intel-laptop.py"
if errorlevel 1 goto failed
exit /b 0

:try_python
where python >nul 2>nul
if errorlevel 1 goto no_python
python "%~dp0setup-intel-laptop.py"
if errorlevel 1 goto failed
exit /b 0

:no_python
echo Python 3.8 or newer is required on the laptop.
echo Install it from https://www.python.org/downloads/windows/
echo Then double-click START-HERE.cmd again.
pause
exit /b 1

:failed
echo.
echo Setup did not finish. Send back the error shown above or any report ZIP it created.
echo If Python is missing, install it from https://www.python.org/downloads/windows/
pause
exit /b 1
