@echo off
setlocal
call "%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
pushd "%~dp0"
cl /nologo /EHsc /std:c++20 /utf-8 layout-test.cpp /Felayout-test.exe || exit /b 1
layout-test.exe
exit /b %ERRORLEVEL%
