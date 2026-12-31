# FPC for HarmonyOS 

FPC3.3.1（1228）

1. 解压本文件到磁盘根目录，以管理员权限执行控制台cmd，进入 Lazarus48_fpc331 目录

2. 编辑 build.bat 文件，将 NATIVE_OHOS_SDK 环境设为你的 HarmonyOS SDK native 目录

3. 运行 Build.bat 执行交叉编译(大约需要几分钟)
   直到 ok 编译完成（ohos-x86_64/aarch64）。

Lazarus48_fpc331/build.bat

```
@echo off
setlocal

rem ==================================================================
rem  Cross-compile FPC 3.3.1 for OpenHarmony (host: win64/x86_64)
rem  Targets: ohos/x86_64 and ohos/aarch64, then rebuild Lazarus.
rem
rem  Output:
rem    %FPCBASE%\fpc\bin\x86_64-win64\ppcrossx64.exe
rem    %FPCBASE%\fpc\bin\x86_64-win64\ppcrossa64.exe
rem    OpenHarmony units under %FPCBASE%\fpc\units
rem
rem  NOTE:
rem  - FPC must always be the NATIVE bootstrap compiler (ppcx64.exe).
rem    Do NOT pass ppcrossx64.exe / ppcrossa64.exe here: GNU make
rem    propagates command line variables to every recursive make,
rem    including the native win64/x86_64 bootstrap stage, which must
rem    be compiled with the native compiler.
rem  - Use crossall + crossinstall instead of compiler_cycle.
rem  - Creating the <arch>-ohos-* links with mklink needs Windows
rem    Developer Mode or Administrator rights.
rem ==================================================================

set NATIVE_OHOS_SDK=F:/Huawei/DevEcoStudio/sdk/default/openharmony/native
set FPCBASE=%~dp0
set FPCBASE=%FPCBASE:~0,-1%

set LLVMDIR=%NATIVE_OHOS_SDK%/llvm
set SYSROOT=%NATIVE_OHOS_SDK%/sysroot
set FPC_BIN=%FPCBASE%\fpc\bin\x86_64-win64
set PATH=%FPC_BIN%;%PATH%

if not exist "%FPC_BIN%\ppcx64.exe" (
    echo ERROR: native bootstrap compiler not found: "%FPC_BIN%\ppcx64.exe"
    goto :error
)
if not exist "%FPCBASE%\fpcsrc\Makefile" (
    echo ERROR: FPC source tree not found in "%FPCBASE%\fpcsrc"
    goto :error
)

rem ==================================================================
rem  1) Regenerate makefiles (source tree is patched for OHOS)
rem ==================================================================
cd /d "%FPCBASE%\fpcsrc"
if errorlevel 1 goto :error

rem ==================================================================
rem  2) Build and install native FPC (win64/x86_64) with ppcx64.exe
rem ==================================================================
make clean all install INSTALL_PREFIX=%FPCBASE%\fpc FPC=%FPC_BIN%\ppcx64.exe
if errorlevel 1 goto :error

rem ==================================================================
rem  3) Cross build: ohos/x86_64
rem ==================================================================
set OHOS_ARCH=x86_64
call :setup_ohos_toolchain
if errorlevel 1 goto :error

make crossall OS_TARGET=ohos CPU_TARGET=%OHOS_ARCH% FPC=%FPC_BIN%\ppcx64.exe OPT="-O- -fPIC -O2" CROSSOPT=" -O- -Sg -Cg -O2 -Ur -dohos -Fl%SYSROOT%/usr/lib -k--sysroot=%SYSROOT%" INSTALL_PREFIX=%FPCBASE%\fpc
if errorlevel 1 goto :error

make crossinstall OS_TARGET=ohos CPU_TARGET=%OHOS_ARCH% FPC=%FPC_BIN%\ppcx64.exe OPT="-O- -fPIC -O2" CROSSOPT=" -O- -Sg -Cg -O2 -Ur -dohos -Fl%SYSROOT%/usr/lib -k--sysroot=%SYSROOT%" INSTALL_PREFIX=%FPCBASE%\fpc
if errorlevel 1 goto :error

rem ==================================================================
rem  4) Cross build: ohos/aarch64
rem ==================================================================
set OHOS_ARCH=aarch64
call :setup_ohos_toolchain
if errorlevel 1 goto :error

make crossall OS_TARGET=ohos CPU_TARGET=%OHOS_ARCH% FPC=%FPC_BIN%\ppcx64.exe OPT="-O- -fPIC -O2" CROSSOPT=" -O- -Sg -Cg -O2 -Ur -dohos -Fl%SYSROOT%/usr/lib -k--sysroot=%SYSROOT%" INSTALL_PREFIX=%FPCBASE%\fpc
if errorlevel 1 goto :error

make crossinstall OS_TARGET=ohos CPU_TARGET=%OHOS_ARCH% FPC=%FPC_BIN%\ppcx64.exe OPT="-O- -fPIC -O2" CROSSOPT=" -O- -Sg -Cg -O2 -Ur -dohos -Fl%SYSROOT%/usr/lib -k--sysroot=%SYSROOT%" INSTALL_PREFIX=%FPCBASE%\fpc
if errorlevel 1 goto :error

rem ==================================================================
rem  5) Fix install paths in fpc.cfg / fp.cfg
rem     MUST run before rebuilding Lazarus: the compiler finds units
rem     like fcl-db (db.ppu) only through the -Fu paths in fpc.cfg.
rem ==================================================================
for %%F in (fpc.cfg fp.cfg) do (
    if exist "%FPC_BIN%\%%F" (
        powershell -NoProfile -Command "$p = '%FPC_BIN%\%%F'; (Get-Content -LiteralPath $p -Raw).Replace('D:\fpcupdeluxe34_new\', '%FPCBASE%\') | Set-Content -LiteralPath $p -NoNewline"
        if errorlevel 1 goto :error
    ) else (
        echo WARNING: "%FPC_BIN%\%%F" not found, skipped
    )
)

rem ==================================================================
rem  6) Rebuild Lazarus (native IDE)
rem ==================================================================
cd /d "%FPCBASE%\lazarus"
if errorlevel 1 goto :error

make clean all FPC=%FPC_BIN%\ppcx64.exe FPC_DIR=%FPCBASE%\fpcsrc OPT="-O- -fPIC -O2"
if errorlevel 1 goto :error

rem ==================================================================
rem  7) Desktop shortcut + start Lazarus
rem ==================================================================
set "TARGET_LNK=%USERPROFILE%\Desktop\OHOS - Lazarus 4.8.lnk"
set "EXE_PATH=%FPCBASE%\lazarus\startlazarus.exe"
powershell -NoProfile -Command "$ws = New-Object -ComObject WScript.Shell; $s = $ws.CreateShortcut('%TARGET_LNK%'); $s.TargetPath = '%EXE_PATH%'; $s.Save()"
if errorlevel 1 goto :error

echo.
echo === OpenHarmony cross build finished successfully ===
start "" "%EXE_PATH%"
endlocal
exit /b 0

rem ==================================================================
rem  Helper: create <arch>-ohos-* toolchain wrappers in %FPC_BIN%
rem ==================================================================
:setup_ohos_toolchain
del /q "%FPC_BIN%\%OHOS_ARCH%-ohos-*.*" 2>nul
mklink "%FPC_BIN%\%OHOS_ARCH%-ohos-clang.exe" "%LLVMDIR%\bin\clang.exe"
if errorlevel 1 goto :error
copy /y "%FPCBASE%\fpcsrc\batchlauncher.exe" "%FPC_BIN%\%OHOS_ARCH%-ohos-as.exe" >nul
if errorlevel 1 goto :error
@echo "%LLVMDIR%\bin\clang.exe" -c -x assembler --target=%OHOS_ARCH%-linux-ohos --sysroot=%SYSROOT% -D__MUSL__ %%* > "%FPC_BIN%\%OHOS_ARCH%-ohos-as.bat"
mklink "%FPC_BIN%\%OHOS_ARCH%-ohos-ld.exe" "%LLVMDIR%\bin\ld.lld.exe"
if errorlevel 1 goto :error
mklink "%FPC_BIN%\%OHOS_ARCH%-ohos-ar.exe" "%LLVMDIR%\bin\llvm-ar.exe"
if errorlevel 1 goto :error
mklink "%FPC_BIN%\%OHOS_ARCH%-ohos-nm.exe" "%LLVMDIR%\bin\llvm-nm.exe"
if errorlevel 1 goto :error
mklink "%FPC_BIN%\%OHOS_ARCH%-ohos-objdump.exe" "%LLVMDIR%\bin\llvm-objdump.exe"
if errorlevel 1 goto :error
mklink "%FPC_BIN%\%OHOS_ARCH%-ohos-strip.exe" "%LLVMDIR%\bin\llvm-strip.exe"
if errorlevel 1 goto :error
exit /b 0

:error
echo.
echo *** BUILD FAILED ***
endlocal
exit /b 1
```

