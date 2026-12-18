@echo off
setlocal
call "%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
cd /d "%~dp0" || exit /b 1
if not exist test mkdir test
cl /nologo /EHsc /utf-8 /std:c++20 /Fe:test\panel-test.exe /Fo:test\panel-test.obj sample.cpp || exit /b 1
test\panel-test.exe
