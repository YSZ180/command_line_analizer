#include "ArgParser.h"
#include <iostream>
#include <vector>

int main() {
    // 测试1: 帮助信息
    std::cout << "=== 测试1: 帮助信息 ===" << std::endl;
    std::vector<std::string> testArgs1 = {"test_program", "-h"};
    ArgParser parser1(testArgs1);
    parser1.addOption("h", "help", "显示帮助信息");
    parser1.addOption("v", "version", "显示版本信息");
    parser1.addOption("f", "file", "指定输入文件", true);
    parser1.parse();
    parser1.showHelp();
    std::cout << std::endl;

    // 测试2: 版本信息
    std::cout << "=== 测试2: 版本信息 ===" << std::endl;
    std::vector<std::string> testArgs2 = {"test_program", "--version"};
    ArgParser parser2(testArgs2);
    parser2.addOption("h", "help", "显示帮助信息");
    parser2.addOption("v", "version", "显示版本信息");
    parser2.parse();
    if (parser2.hasOption("version")) {
        std::cout << "命令行参数解析器 v1.0.0" << std::endl;
    }
    std::cout << std::endl;

    // 测试3: 文件选项
    std::cout << "=== 测试3: 文件选项 ===" << std::endl;
    std::vector<std::string> testArgs3 = {"test_program", "-f", "input.txt", "--output", "output.txt", "file1", "file2"};
    ArgParser parser3(testArgs3);
    parser3.addOption("h", "help", "显示帮助信息");
    parser3.addOption("f", "file", "指定输入文件", true);
    parser3.addOption("o", "output", "指定输出文件", true);
    parser3.parse();
    
    if (parser3.hasOption("file")) {
        std::cout << "输入文件: " << parser3.getOptionValue("file") << std::endl;
    }
    if (parser3.hasOption("output")) {
        std::cout << "输出文件: " << parser3.getOptionValue("output") << std::endl;
    }
    auto positional = parser3.getPositionalArgs();
    if (!positional.empty()) {
        std::cout << "位置参数: ";
        for (const auto& arg : positional) {
            std::cout << arg << " ";
        }
        std::cout << std::endl;
    }

    return 0;
}