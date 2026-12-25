@echo off
setlocal
if "%~1"=="" exit /b 1
if not exist "%~1" mkdir "%~1"
if not defined PSQ_TOOLCHAIN_READY exit /b 2
cl /nologo /std:c++latest /EHsc /permissive- /utf-8 /O2 /W4 /Zc:preprocessor /I "%PSQ_DEPS%\vendor" /Fo"%~1\dsr52.obj" /Fe"%~1\dsr52.exe" "%~dp0lab.cpp" || exit /b 1
"%~1\dsr52.exe" %2
exit /b %ERRORLEVEL%
