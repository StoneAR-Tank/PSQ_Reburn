@echo off
setlocal
python -X utf8 -B -u "%~dp0toolchain.py" build %*
exit /b %ERRORLEVEL%
