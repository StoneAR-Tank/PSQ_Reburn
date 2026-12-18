@echo off
call "%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
cd /d "%~dp0"
cl /nologo /std:c++20 /EHsc /utf-8 /I "..\psq-settings59\native" home.cpp && home.exe && cl /nologo /std:c++20 /EHsc /utf-8 /I "..\psq-settings59\native" settings.cpp && settings.exe
