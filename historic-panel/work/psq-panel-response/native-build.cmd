@echo off
setlocal
call "%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
set "PSQBUILD=%USERPROFILE%\TOOLS_ROOT\psq04-build"
set "XMAKE_GLOBALDIR=%PSQBUILD%\xmake-global"
set "XMAKE_PKG_INSTALLDIR=%PSQBUILD%\packages"
set "_CL_=/Z7 /utf-8"
set "VSLANG=1033"
cd /d "%PSQBUILD%\source" || exit /b 1
"%PSQBUILD%\xmake\xmake.exe" -y -j 8 PSQAppearance >"%~dp0native.log" 2>&1 || exit /b 1
copy /y "build\windows\x64\release\PSQAppearance.dll" "%~dp0PSQAppearance.dll" >nul

