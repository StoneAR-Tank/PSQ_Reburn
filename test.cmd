@echo off
setlocal
if "%~1"=="" exit /b 2
call "%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" -vcvars_ver=14.44 >nul || exit /b 1
set PYTHONUTF8=1
python -B -u "%~dp0lab\test.py" "%~f1"
exit /b %ERRORLEVEL%
