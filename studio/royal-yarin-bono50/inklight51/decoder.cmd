@echo off
setlocal
call "PROGRAM_FILES (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
cl.exe /nologo /std:c++20 /O2 /utf-8 /EHsc /MT /W3 decode.cpp /link mfplat.lib mfreadwrite.lib mfuuid.lib ole32.lib /OUT:decode.exe
exit /b %errorlevel%
