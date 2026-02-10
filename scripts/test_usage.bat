@echo off
echo 测试命令行参数解析器
echo.

echo 1. 显示帮助信息:
CMakeTarget -h
echo.

echo 2. 显示版本信息:
CMakeTarget --version
echo.

echo 3. 使用短选项:
CMakeTarget -f input.txt -o output.txt -V file1 file2
echo.

echo 4. 使用长选项:
CMakeTarget --file input.txt --output output.txt --verbose file1 file2
echo.

echo 5. 混合使用选项:
CMakeTarget -f input.txt --output output.txt file1
echo.

echo 6. 错误情况 - 未知选项:
CMakeTarget -x
echo.

echo 7. 错误情况 - 缺少必需的值:
CMakeTarget -f
echo.

echo 测试完成