@echo off
call "%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
cd /d "%~dp0"
cl /nologo /std:c++20 /utf-8 /EHsc /I native test_settings.cpp /Fe:test_settings.exe && test_settings.exe
