#include <cstdio>
#include "ArgParser.h"

int main() {
    std::cout << "程序开始执行..." << std::endl;
    
    // 简单测试
    std::vector<std::string> testArgs = {"test", "-h"};
    ArgParser parser(testArgs);
    parser.addOption("h", "help", "显示帮助信息");
    
    std::cout << "准备解析参数..." << std::endl;
    parser.parse();
    
    std::cout << "显示帮助信息..." << std::endl;
    parser.showHelp();
    
    std::cout << "程序执行完成!" << std::endl;
    return 0;
}