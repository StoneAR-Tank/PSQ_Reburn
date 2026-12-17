@echo off
setlocal
pushd "%~dp0"
call "%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
cl /nologo /std:c++latest /EHsc /permissive- /utf-8 /O2 /W4 /Zc:preprocessor /I sexlab\native /I ..\psq-bcng-138-20261101\native\src /Fo"validation\\" /Fe"validation\morph-lab.exe" morph_tests.cpp vendor\pugixml.cpp || exit /b 1
validation\morph-lab.exe
exit /b %ERRORLEVEL%
