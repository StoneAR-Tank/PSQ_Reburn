@echo off
setlocal
call "%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
cl /nologo /std:c++latest /utf-8 /EHsc /I..\..\..\..\sexlab\native /I. ..\..\test\native.cpp /Fenative.exe || exit /b 1
native.exe || exit /b 1
