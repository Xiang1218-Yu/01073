@echo off
setlocal EnableDelayedExpansion

echo ========================================
echo    Gomoku - Full Auto Build (Windows)
echo ========================================
echo.

cd /d "%~dp0"

set TOOLS_DIR=%~dp0tools
set QT_VERSION=6.5.3
set CMAKE_VERSION=3.28.1

if not exist "%TOOLS_DIR%" mkdir "%TOOLS_DIR%"

:: ========== Download Function via PowerShell ==========
:: We'll use PowerShell to download files since it's always available on Windows 10/11

:: ========== Install CMake ==========
echo [1/5] Checking CMake...

set CMAKE_EXE=%TOOLS_DIR%\cmake\bin\cmake.exe
if exist "%CMAKE_EXE%" (
    echo OK: CMake already installed
    goto :cmake_done
)

where cmake >nul 2>&1
if %errorlevel% equ 0 (
    set CMAKE_EXE=cmake
    echo OK: CMake found in PATH
    goto :cmake_done
)

echo Downloading CMake %CMAKE_VERSION%...
set CMAKE_URL=https://github.com/Kitware/CMake/releases/download/v%CMAKE_VERSION%/cmake-%CMAKE_VERSION%-windows-x86_64.zip
set CMAKE_ZIP=%TOOLS_DIR%\cmake.zip

powershell -Command "& {[Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12; Invoke-WebRequest -Uri '%CMAKE_URL%' -OutFile '%CMAKE_ZIP%'}"

if not exist "%CMAKE_ZIP%" (
    echo ERROR: Failed to download CMake
    goto :end
)

echo Extracting CMake...
powershell -Command "Expand-Archive -Path '%CMAKE_ZIP%' -DestinationPath '%TOOLS_DIR%' -Force"
move "%TOOLS_DIR%\cmake-%CMAKE_VERSION%-windows-x86_64" "%TOOLS_DIR%\cmake" >nul 2>&1
del "%CMAKE_ZIP%" >nul 2>&1

set CMAKE_EXE=%TOOLS_DIR%\cmake\bin\cmake.exe
echo OK: CMake installed

:cmake_done

:: ========== Install MinGW ==========
echo.
echo [2/5] Checking MinGW compiler...

set MINGW_DIR=%TOOLS_DIR%\mingw64
set GXX_EXE=%MINGW_DIR%\bin\g++.exe

if exist "%GXX_EXE%" (
    echo OK: MinGW already installed
    goto :mingw_done
)

where g++ >nul 2>&1
if %errorlevel% equ 0 (
    echo OK: G++ found in PATH
    set MINGW_DIR=
    goto :mingw_done
)

echo Downloading MinGW-w64...
:: Using GitHub release of MinGW-w64
set MINGW_URL=https://github.com/niXman/mingw-builds-binaries/releases/download/13.2.0-rt_v11-rev0/x86_64-13.2.0-release-posix-seh-ucrt-rt_v11-rev0.7z
set MINGW_7Z=%TOOLS_DIR%\mingw.7z

powershell -Command "& {[Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12; Invoke-WebRequest -Uri '%MINGW_URL%' -OutFile '%MINGW_7Z%'}"

if not exist "%MINGW_7Z%" (
    echo Trying alternative MinGW source...
    set MINGW_URL=https://mirrors.tuna.tsinghua.edu.cn/osdn/mingw/68260/x86_64-8.1.0-release-posix-seh-rt_v6-rev0.7z
    powershell -Command "& {Invoke-WebRequest -Uri '%MINGW_URL%' -OutFile '%MINGW_7Z%'}"
)

if not exist "%MINGW_7Z%" (
    echo ERROR: Failed to download MinGW
    goto :end
)

:: Need 7-zip to extract, download portable version
echo Downloading 7-Zip...
set SEVENZIP_URL=https://www.7-zip.org/a/7zr.exe
set SEVENZIP_EXE=%TOOLS_DIR%\7zr.exe
powershell -Command "& {Invoke-WebRequest -Uri '%SEVENZIP_URL%' -OutFile '%SEVENZIP_EXE%'}"

echo Extracting MinGW (this may take a while)...
"%SEVENZIP_EXE%" x "%MINGW_7Z%" -o"%TOOLS_DIR%" -y >nul

del "%MINGW_7Z%" >nul 2>&1
echo OK: MinGW installed

:mingw_done

:: ========== Install Qt ==========
echo.
echo [3/5] Checking Qt 6...

set QT_DIR=%TOOLS_DIR%\Qt\%QT_VERSION%\mingw_64
set QMAKE_EXE=%QT_DIR%\bin\qmake.exe

if exist "%QMAKE_EXE%" (
    echo OK: Qt already installed
    goto :qt_done
)

:: Check system Qt
for %%V in (6.8.0 6.7.2 6.7.0 6.6.0 6.5.3 6.5.0) do (
    for %%C in (mingw_64 mingw1310_64 mingw1120_64) do (
        if exist "C:\Qt\%%V\%%C\bin\qmake.exe" (
            set QT_DIR=C:\Qt\%%V\%%C
            echo OK: Qt found at !QT_DIR!
            goto :qt_done
        )
    )
)

echo Downloading Qt %QT_VERSION% (this will take several minutes)...
echo Using China mirror for faster download...

:: Install Python if needed for aqtinstall
where python >nul 2>&1
if %errorlevel% neq 0 (
    echo Installing embedded Python...
    set PYTHON_URL=https://www.python.org/ftp/python/3.11.7/python-3.11.7-embed-amd64.zip
    set PYTHON_ZIP=%TOOLS_DIR%\python.zip
    set PYTHON_DIR=%TOOLS_DIR%\python
    
    powershell -Command "& {[Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12; Invoke-WebRequest -Uri '%PYTHON_URL%' -OutFile '%PYTHON_ZIP%'}"
    powershell -Command "Expand-Archive -Path '%PYTHON_ZIP%' -DestinationPath '%PYTHON_DIR%' -Force"
    del "%PYTHON_ZIP%" >nul 2>&1
    
    :: Fix embedded Python to allow pip
    echo Lib>> "%PYTHON_DIR%\python311._pth"
    echo Lib\site-packages>> "%PYTHON_DIR%\python311._pth"
    echo import site>> "%PYTHON_DIR%\python311._pth"
    mkdir "%PYTHON_DIR%\Lib\site-packages" >nul 2>&1
    
    :: Install pip
    set GET_PIP_URL=https://bootstrap.pypa.io/get-pip.py
    powershell -Command "& {[Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12; Invoke-WebRequest -Uri '%GET_PIP_URL%' -OutFile '%TOOLS_DIR%\get-pip.py'}"
    "%PYTHON_DIR%\python.exe" "%TOOLS_DIR%\get-pip.py" --no-warn-script-location
    
    set PYTHON_EXE=%PYTHON_DIR%\python.exe
) else (
    set PYTHON_EXE=python
)

echo Installing aqtinstall...
"%PYTHON_EXE%" -m pip install aqtinstall -i https://pypi.tuna.tsinghua.edu.cn/simple --quiet

echo.
echo Downloading Qt %QT_VERSION% from Tsinghua mirror...
echo Please wait, this is about 500MB...
echo.

:: Try official Qt mirror first (most reliable)
"%PYTHON_EXE%" -m aqt install-qt windows desktop %QT_VERSION% win64_mingw -O "%TOOLS_DIR%\Qt"

if %errorlevel% neq 0 (
    echo Official mirror failed, trying with base URL...
    "%PYTHON_EXE%" -m aqt install-qt windows desktop %QT_VERSION% win64_mingw -O "%TOOLS_DIR%\Qt" --base https://download.qt.io
)

if not exist "%QMAKE_EXE%" (
    echo ERROR: Failed to install Qt
    echo.
    echo Please manually download Qt from:
    echo https://mirrors.tuna.tsinghua.edu.cn/qt/official_releases/online_installers/
    goto :end
)

echo OK: Qt installed

:qt_done

:: ========== Setup PATH ==========
echo.
echo [4/5] Setting up environment...

set "PATH=%QT_DIR%\bin;%PATH%"
if defined MINGW_DIR (
    set "PATH=%MINGW_DIR%\bin;%PATH%"
)
if exist "%TOOLS_DIR%\cmake\bin" (
    set "PATH=%TOOLS_DIR%\cmake\bin;%PATH%"
)

echo PATH configured

:: ========== Build ==========
echo.
echo [5/5] Building project...

cd /d "%~dp0gomoku"
if not exist build mkdir build
cd build

echo Running CMake...
"%CMAKE_EXE%" .. -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="%QT_DIR%" -DCMAKE_MAKE_PROGRAM="%MINGW_DIR%\bin\mingw32-make.exe"

if %errorlevel% neq 0 (
    echo.
    echo ERROR: CMake configuration failed!
    goto :end
)

echo.
echo Compiling (this may take a minute)...
"%CMAKE_EXE%" --build . --config Release

if %errorlevel% neq 0 (
    echo.
    echo ERROR: Build failed!
    goto :end
)

echo.
echo ========================================
echo    SUCCESS! Starting game...
echo ========================================
echo.

:: Copy Qt DLLs if needed
if exist "%QT_DIR%\bin\Qt6Core.dll" (
    copy "%QT_DIR%\bin\Qt6Core.dll" . >nul 2>&1
    copy "%QT_DIR%\bin\Qt6Gui.dll" . >nul 2>&1
    copy "%QT_DIR%\bin\Qt6Widgets.dll" . >nul 2>&1
)
if defined MINGW_DIR (
    copy "%MINGW_DIR%\bin\libgcc_s_seh-1.dll" . >nul 2>&1
    copy "%MINGW_DIR%\bin\libstdc++-6.dll" . >nul 2>&1
    copy "%MINGW_DIR%\bin\libwinpthread-1.dll" . >nul 2>&1
)

:: Create platforms folder for Qt
if not exist "platforms" mkdir platforms
if exist "%QT_DIR%\plugins\platforms\qwindows.dll" (
    copy "%QT_DIR%\plugins\platforms\qwindows.dll" platforms\ >nul 2>&1
)

if exist gomoku.exe (
    start "" gomoku.exe
    echo Game started successfully!
) else (
    echo ERROR: Executable not found!
)

:end
echo.
echo Press any key to exit...
pause >nul
