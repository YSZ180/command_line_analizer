// 1.命令行参数解析器.cpp: 定义应用程序的入口点。
//

#include "ArgParser.h"
#include <iostream>
#include <string>

using namespace std;

int main(int argc, char* argv[])
{
    try {
        ArgParser parser(argc, argv);
        
        // 添加支持的选项
        parser.addOption("h", "help", "显示帮助信息");
        parser.addOption("v", "version", "显示版本信息");
        parser.addOption("f", "file", "指定输入文件", true);
        parser.addOption("o", "output", "指定输出文件", true);
        parser.addOption("V", "verbose", "详细输出模式");
        
        parser.parse();
        
        // 处理选项
        if (parser.hasOption("help")) {
            parser.showHelp();
            return 0;
        }
        
        if (parser.hasOption("version")) {
            cout << "命令行参数解析器 v1.0.0" << endl;
            return 0;
        }
        
        if (parser.hasOption("file")) {
            string filename = parser.getOptionValue("file");
            cout << "输入文件: " << filename << endl;
        }
        
        if (parser.hasOption("output")) {
            string outputFile = parser.getOptionValue("output");
            cout << "输出文件: " << outputFile << endl;
        }
        
        if (parser.hasOption("verbose")) {
            cout << "详细模式已启用" << endl;
        }
        
        // 处理位置参数
        auto positionalArgs = parser.getPositionalArgs();
        if (!positionalArgs.empty()) {
            cout << "位置参数: ";
            for (const auto& arg : positionalArgs) {
                cout << arg << " ";
            }
            cout << endl;
        }
        
        if (positionalArgs.empty() && !parser.hasOption("help") && !parser.hasOption("version")) {
            cout << "没有提供参数。使用 -h 或 --help 查看帮助信息。" << endl;
        }
        
    } catch (const exception& e) {
        cerr << "错误: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}
