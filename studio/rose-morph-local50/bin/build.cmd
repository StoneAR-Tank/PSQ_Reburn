@echo off
setlocal
set "SRC=%~dp0"
call "PROGRAM_FILES (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
pushd "%SRC%"
if "%~1"=="code" goto code
if "%~1"=="pack" goto pack
for %%f in (mannequin silhouette background patio mote) do (
  fxc.exe /nologo /Ges /O3 /T vs_5_0 /E %%f /Fo %%f.cso "%SRC%studio.hlsl" || exit /b 2
)
for %%f in (portrait paper painted masonry fire bright blurX blurY finish) do (
  fxc.exe /nologo /Ges /O3 /T ps_5_0 /E %%f /Fo %%f.cso "%SRC%studio.hlsl" || exit /b 3
)
:pack
rc.exe /nologo /fo pack.res "%SRC%studio.rc" || exit /b 4
if "%~1"=="data" exit /b 0
:code
cl.exe /nologo /O2 /fp:precise /MT /EHsc /std:c++20 /utf-8 /W3 /DUNICODE /D_UNICODE /DNOMINMAX /DWIN32_LEAN_AND_MEAN /I"%SRC%." "%SRC%main.cpp" pack.res d3d11.lib dxgi.lib d2d1.lib dwrite.lib windowscodecs.lib user32.lib shell32.lib ole32.lib gdi32.lib xaudio2.lib winmm.lib /link /SUBSYSTEM:WINDOWS /OPT:REF /OPT:ICF /OUT:PSQ-Morph-Preview.exe
set result=%errorlevel%
popd
exit /b %result%

