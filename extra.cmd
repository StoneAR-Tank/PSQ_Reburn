@echo off
setlocal
call "%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
set "_CL_=/Z7 /utf-8"
python -X utf8 -u "%~dp0extra.py" %*
exit /b %ERRORLEVEL%

