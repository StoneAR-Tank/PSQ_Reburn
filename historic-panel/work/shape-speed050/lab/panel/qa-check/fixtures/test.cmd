@echo off
setlocal
call "%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
cl /EHsc /nologo /std:c++latest /utf-8 /I"PSQ_WORK\work\shape-speed050\lab\panel\qa-check\live\sexlab\native" /Iqa qa\fixture.cpp /Foqa\fixture.obj /Feqa\fixture.exe || exit /b 1
