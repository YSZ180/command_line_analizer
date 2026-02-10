@echo off
echo === 测试命令行参数解析器 ===
echo.

echo 1. 测试帮助功能:
echo [输出开始]
ArgParserDemo.exe -h
echo [输出结束]
echo.

echo 2. 测试版本信息:
echo [输出开始]
ArgParserDemo.exe --version
echo [输出结束]
echo.

echo 3. 测试短选项:
echo [输出开始]
ArgParserDemo.exe -f input.txt -o output.txt -V file1 file2
echo [输出结束]
echo.

echo 4. 测试长选项:
echo [输出开始]
ArgParserDemo.exe --file input.txt --output output.txt --verbose file1 file2
echo [输出结束]
echo.

echo 5. 测试错误情况 - 未知选项:
echo [输出开始]
ArgParserDemo.exe -x
echo [输出结束]
echo.

echo 6. 测试错误情况 - 缺少参数值:
echo [输出开始]
ArgParserDemo.exe -f
echo [输出结束]
echo.

echo === 测试完成 ===