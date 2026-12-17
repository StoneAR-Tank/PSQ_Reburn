@echo off
setlocal
pushd "%~dp0" || exit /b 1
call "%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
set "DEPS=%USERPROFILE%\Documents\Codex\psq04-build\packages\d"
set "TK=%DEPS%\directxtk\24.2.0\f6fb9eaf439246fdb823f48a8816ec0c"
set "XM=%DEPS%\directxmath\2024.02\b43cee1705a040bdb171c586b0ad9685"
cl /nologo /std:c++latest /MD /EHsc /O2 /utf-8 /Zc:preprocessor /I source /I "%TK%\include" /I "%XM%\include\directxmath" /Fe"validation\review\renderer.exe" /Fo"validation\review\review.obj" review.cpp d3d11.lib dxgi.lib d3dcompiler.lib dxguid.lib gdiplus.lib ole32.lib "%TK%\lib\DirectXTK.lib" /link /INCREMENTAL:NO
exit /b %errorlevel%
