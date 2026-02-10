@echo off
echo 正在查找Visual Studio开发环境...

rem 尝试查找VS开发环境
set VS_PATH=
for /f "usebackq tokens=*" %%i in (`"vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath"`) do set VS_PATH=%%i

if "%VS_PATH%"=="" (
    echo 错误: 未找到Visual Studio开发环境
    echo 请确保已安装Visual Studio并包含C++开发工具
    exit /b 1
)

echo 找到Visual Studio安装路径: %VS_PATH%

rem 设置开发环境
call "%VS_PATH%\VC\Auxiliary\Build\vcvarsall.bat" x64

echo 编译命令行参数解析器...
cl /EHsc /std:c++20 /I. "1.命令行参数解析器.cpp" ArgParser.cpp /Fe:ArgParserDemo.exe

if %errorlevel% equ 0 (
    echo 编译成功!
    echo 可执行文件: ArgParserDemo.exe
) else (
    echo 编译失败!
    exit /b 1
)