#include <iostream>
#include <fstream>
#include <filesystem>
#include <ctime>
#include <string>
#include <vector>
#include "commands.hpp"
#include "date.hpp"

int main(int argc, char* argv[]) {

    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <command> [arguments...]\n";
        return 1;
    }
    std::string command = argv[1];
    std::vector<std::string> args;
    for (int i = 2; i < argc; ++i) {
        args.push_back(argv[i]);
    }
    if (command == "mdir") {
        if (args.empty()) {
            std::string dirname = date();
            mdir(dirname);
            status();
            return 0;
        }
        std::string dirname = argv[2];
        return mdir(dirname);
        return status();
    

    }

    else if (command == "rem-all") {
         if (argc < 3) {
            std::cerr << "Usage: " << argv[0] << " rem-all <dirname>\n";
            return 1;
        }
        return rem_cm(args);
    }
    else if (command == "help") {
        if (argc > 2) {
            std::cerr << "help doesn`t have arguments" << std::endl;
            return 1;
        }
        return printHelp();
    }
    else if (command == "info") {
        if (argc > 2) {
            return 1;
        }
        std::cout << "OCV - Open Control Version" << std::endl;
        std::cout << date2() << std::endl;
        std::cout << "Type help for more info" << std::endl;
        return 0;
    }
    else if (command == "commit") {
        if (argc < 3) {
            std::cerr << "Usage: " << argv[0] << " commit <dirname>\n";
            return 1; 
        }
        return commit(args);
    }
    else {
        std::cerr << "unknown command: " << command << std::endl;
        std::cerr << "type help for help" << std::endl;
        return 1;
    }
    return 0;
}
    