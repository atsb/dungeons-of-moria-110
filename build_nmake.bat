@echo off
setlocal enabledelayedexpansion

REM Moria Version 1.10 (CAVE) - Self-Contained Windows NMAKE Build Script
REM Usage:
REM   build_nmake.bat [x64|x86|arm64] [all|clean]

set "ARCH=%~1"
if "%ARCH%"=="" set "ARCH=x64"

set "TARGET=%~2"
if "%TARGET%"=="" set "TARGET=all"

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
set "VSINSTALL="

if exist "%VSWHERE%" (
    for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do (
        set "VSINSTALL=%%i"
    )
)

if "%VSINSTALL%"=="" (
    if exist "C:\Program Files\Microsoft Visual Studio\18\Community" (
        set "VSINSTALL=C:\Program Files\Microsoft Visual Studio\18\Community"
    ) else if exist "C:\Program Files\Microsoft Visual Studio\2022\Enterprise" (
        set "VSINSTALL=C:\Program Files\Microsoft Visual Studio\2022\Enterprise"
    ) else if exist "C:\Program Files\Microsoft Visual Studio\2022\Community" (
        set "VSINSTALL=C:\Program Files\Microsoft Visual Studio\2022\Community"
    )
)

if "%VSINSTALL%"=="" (
    echo ERROR: Visual Studio installation not found.
    exit /b 1
)

set "VCVARS=%VSINSTALL%\VC\Auxiliary\Build\vcvarsall.bat"
if not exist "%VCVARS%" (
    echo ERROR: vcvarsall.bat not found at "%VCVARS%".
    exit /b 1
)

set "VCARCH=%ARCH%"
if /I "%ARCH%"=="arm64" (
    if /I not "%PROCESSOR_ARCHITECTURE%"=="ARM64" set "VCARCH=amd64_arm64"
)
if /I "%ARCH%"=="x86" (
    if /I not "%PROCESSOR_ARCHITECTURE%"=="AMD64" set "VCARCH=amd64_x86"
)

call "%VCVARS%" %VCARCH%
if errorlevel 1 exit /b 1

if "%ARCH%"=="x86" (
    set "TRIPLET=x86-windows"
) else if "%ARCH%"=="arm64" (
    set "TRIPLET=arm64-windows"
) else (
    set "TRIPLET=x64-windows"
)

if "%PDCURSES_DIR%"=="" (
    if exist "C:\vcpkg\installed\%TRIPLET%\include\curses.h" (
        set "PDCURSES_DIR=C:\vcpkg\installed\%TRIPLET%"
    ) else if exist "%VCPKG_INSTALLATION_ROOT%\installed\%TRIPLET%\include\curses.h" (
        set "PDCURSES_DIR=%VCPKG_INSTALLATION_ROOT%\installed\%TRIPLET%"
    ) else if exist "%VCPKG_ROOT%\installed\%TRIPLET%\include\curses.h" (
        set "PDCURSES_DIR=%VCPKG_ROOT%\installed\%TRIPLET%"
    )
)

if "%PDCURSES_DIR%"=="" (
    echo ERROR: PDCurses not found for triplet %TRIPLET%.
    echo Install it with: vcpkg install pdcurses:%TRIPLET%
    exit /b 1
)

set "TMPMAK=%TEMP%\moria110_nmake_%RANDOM%.mak"
>  "%TMPMAK%" echo CC      = cl
>> "%TMPMAK%" echo LD      = link
>> "%TMPMAK%" echo TARGET  = moria110.exe
>> "%TMPMAK%" echo OBJDIR  = build\%ARCH%
>> "%TMPMAK%" echo CFLAGS  = /nologo /TC /Za /W3 /O2 /D_CRT_SECURE_NO_WARNINGS /I"%PDCURSES_DIR%\include"
>> "%TMPMAK%" echo LDFLAGS = /nologo /LIBPATH:"%PDCURSES_DIR%\lib"
>> "%TMPMAK%" echo LIBS    = pdcurses.lib
>> "%TMPMAK%" echo OBJS    = $(OBJDIR)\main.obj $(OBJDIR)\tables.obj $(OBJDIR)\io.obj $(OBJDIR)\misc.obj $(OBJDIR)\death.obj $(OBJDIR)\help.obj $(OBJDIR)\desc.obj $(OBJDIR)\files.obj $(OBJDIR)\save.obj $(OBJDIR)\create.obj $(OBJDIR)\generate.obj $(OBJDIR)\moria.obj $(OBJDIR)\spells.obj $(OBJDIR)\wizard.obj $(OBJDIR)\creature.obj $(OBJDIR)\scrolls.obj $(OBJDIR)\potions.obj $(OBJDIR)\eat.obj $(OBJDIR)\wands.obj $(OBJDIR)\staffs.obj $(OBJDIR)\magic.obj $(OBJDIR)\prayer.obj
>> "%TMPMAK%" echo all: $(OBJDIR) $(TARGET)
>> "%TMPMAK%" echo $(OBJDIR):
>> "%TMPMAK%" echo 	@if not exist "$(OBJDIR)" mkdir "$(OBJDIR)"
>> "%TMPMAK%" echo {.}.c{$(OBJDIR)}.obj::
>> "%TMPMAK%" echo 	$(CC) $(CFLAGS) /c /Fo"$(OBJDIR)\\" $^<
>> "%TMPMAK%" echo $(TARGET): $(OBJS)
>> "%TMPMAK%" echo 	$(LD) $(LDFLAGS) /OUT:$(TARGET) $(OBJS) $(LIBS)
>> "%TMPMAK%" echo 	@if exist "%PDCURSES_DIR%\bin\pdcurses.dll" copy /Y "%PDCURSES_DIR%\bin\pdcurses.dll" . ^>nul
>> "%TMPMAK%" echo clean:
>> "%TMPMAK%" echo 	@if exist "$(TARGET)" del /Q "$(TARGET)"
>> "%TMPMAK%" echo 	@if exist "pdcurses.dll" del /Q "pdcurses.dll"
>> "%TMPMAK%" echo 	@if exist "build" rmdir /S /Q "build"

nmake /NOLOGO /F "%TMPMAK%" %TARGET%
set "RC=%errorlevel%"
if exist "%TMPMAK%" del /Q "%TMPMAK%"
exit /b %RC%
