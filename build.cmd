@echo off
setlocal
cd /d "%~dp0"
if not exist build mkdir build
set "finder=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%finder%" goto missing
for /f "usebackq tokens=*" %%V in (`"%finder%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "vs=%%V"
if not defined vs goto missing
call "%vs%\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
set "flags=/nologo /std:c++17 /EHsc /utf-8 /W3 /Fo:build\"
set "backend=src\utils\library.cpp src\utils\storage.cpp src\utils\player.cpp src\algorithms\search.cpp"
if /i "%~1"=="test" goto test
cl %flags% src\main.cpp src\utils\console.cpp %backend% /Fe:build\MusicLibrary.exe
exit /b %errorlevel%

:test
cl %flags% tests\dsa_demo.cpp /Fe:build\dsa_demo.exe || exit /b 1
build\dsa_demo.exe >build\dsa_demo.log || exit /b 1
echo DSA demo completed. See build\dsa_demo.log.
if not exist tests\library_test.cpp exit /b 0
cl %flags% /DSILENT_TEST tests\library_test.cpp %backend% /Fe:build\library_test.exe || exit /b 1
build\library_test.exe
exit /b %errorlevel%

:missing
echo Install Visual Studio Build Tools with Desktop development with C++.
exit /b 1
