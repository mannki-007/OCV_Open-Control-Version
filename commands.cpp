#include <iostream>
#include <fstream>
#include <filesystem>
#include <vector>
#include "commands.hpp"
#include "date.hpp"
std::string choose;
int msg = 0;
void exists() {
    std::cerr << "already exists" << std::endl;
}
void cant() {
    std::cerr << "cannot be created" << std::endl;
}

void created() {
    std::cout << "created" << std::endl;
}
int printHelp() {
    std::cout << "mkdir     direction name" << std::endl;
    std::cout << "rem-all   remove direction with files or file" << std::endl;
    std::cout << "commit    save changes for current time. Saves into backups in home directory" << std::endl;
    std::cout << "info  shows info about programm" << std::endl;
    std::cout << "help  shows commands" << std::endl;
    return 0;
}

int rem_cm(const std::vector<std::string>& args) {
        
        std::string file_name = args[0];
        std::filesystem::path p(file_name);   
            if (std::filesystem::is_directory(file_name)) {
                std::cout << "Delete YES|NO" << std::endl;
                std::cin >> choose;
                if (choose == "YES" or choose == "y" or choose == "yes") {
                    std::error_code error;
                    std::filesystem::remove_all(file_name, error);
                    if (error) {
                        std::cerr << "ERROR: \n" << error.message() << std::endl;
                        return 1;
                    }
                    return 0;
                    }
                    else if (choose == "NO" or choose == "n" or choose == "no") {
                        return 0;
                    }
                    else {
                        std::cerr << "unknown command" << std::endl;
                        return 0;
                    }
        }
        else {
            std::cerr << "directory not found" << std::endl;
            return 0;
        }
    }

int status() {
    switch(msg) {
        case 1:
            created();
            break;
        case 2:
            cant();
            break;
        case 3:
            exists();
            break;
    }
    return 0;
}

int mdir(const std::string& dirname) {
    std::string currentDate = date();
    std::filesystem::path path(dirname);
    bool maked = std::filesystem::create_directories(path);
    if (maked == true) {
        msg = 1;
        return 0;
    } else {
        msg = 2;
        return 1;
    }

}

int commit(const std::vector<std::string>& args) {
    std::filesystem::path home = std::filesystem::path(getenv("HOME"));
    std::string dir = args[0];
    std::filesystem::path p(dir);
    std::error_code error;
    if (std::filesystem::is_directory(dir)) {
        if (!std::filesystem::is_empty(dir)) {
            if (!std::filesystem::is_directory(home / "backup")) {
                std::filesystem::path path(home / "backup");
                std::filesystem::create_directories(path);
            }
                std::filesystem::copy(dir,home / "backup" / (dir + "_" + date()), std::filesystem::copy_options::recursive | std::filesystem::copy_options::overwrite_existing);
                std::cout << "copied!" << std::endl;
                return 0;
        }
    }
    if (!std::filesystem::is_directory(dir)) {
        std::cerr << "directory doesnt exists!" << std::endl;
        return 1; 
    }
    if (std::filesystem::is_empty(dir)){  
        std::cerr << "directory is empty!" << std::endl;
        return 1;
    }

    if (error) {
        std::cerr << error << std::endl;
        return 1;
    }
        
    return 0;
}

int create(const std::vector<std::string>& args) {
    // std::ofstream file(file_path);
    std::string file = args[0];
    std::filesystem::path p(file);
}
