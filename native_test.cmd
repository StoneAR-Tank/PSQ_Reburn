@echo off
setlocal
pushd "%~dp0"
call "%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
cl /nologo /std:c++latest /EHsc /permissive- /utf-8 /O2 /W4 /Zc:preprocessor /I validation /I sexlab\native /Fo"validation\tide.obj" /Fe"validation\tide.exe" native_lab.cpp || exit /b 1
validation\tide.exe
exit /b %ERRORLEVEL%
