@echo off
setlocal
pushd "%~dp0"
call "%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
cl /nologo /std:c++20 /EHsc /utf-8 overlay-test.cpp || exit /b 1
overlay-test.exe || exit /b 1
cl /nologo /std:c++20 /EHsc /utf-8 queue.cpp || exit /b 1
queue.exe || exit /b 1
