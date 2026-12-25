@echo off
setlocal
python -X utf8 -B -u "%~dp0toolchain.py" native %*
exit /b %ERRORLEVEL%
