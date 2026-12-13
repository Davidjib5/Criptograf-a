@echo off
setlocal
rem Para recompilar desde PowerShell o CMD, sin abrir WSL
set "vswhere=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%vswhere%" goto falta_cpp

set "vs="
for /f "usebackq delims=" %%I in ("%TEMP%\NUL") do rem
for /f "usebackq delims=" %%I in (`"%vswhere%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "vs=%%I"
if not defined vs goto falta_cpp

rem pushd tambien funciona si teneis la carpeta en una ruta de red
pushd "%~dp0" || exit /b 1
call "%vs%\Common7\Tools\VsDevCmd.bat" -no_logo -arch=x64 -host_arch=x64
if errorlevel 1 goto error

if not exist "build\windows" mkdir "build\windows"
cd /d "build\windows" || goto error

set "opciones=/nologo /std:c++17 /EHsc /utf-8 /W4 /O2 /MT /I..\..\include"
set "nucleo=..\..\src\shamir.cpp ..\..\src\modular.cpp ..\..\src\validaciones.cpp"
if /i "%~1"=="test" goto pruebas

cl %opciones% ..\..\src\main.cpp ..\..\src\interfaz.cpp %nucleo% /Fe:shamir.exe
if errorlevel 1 goto error
echo.
echo Listo en build\windows\shamir.exe
popd
exit /b 0

:pruebas
cl %opciones% ..\..\tests\test_shamir.cpp %nucleo% /Fe:test_shamir.exe
if errorlevel 1 goto error
test_shamir.exe
if errorlevel 1 goto error
popd
exit /b 0

:falta_cpp
echo Para compilar instala Visual Studio o Build Tools con las herramientas de C++ para escritorio
exit /b 1

:error
popd
exit /b 1
