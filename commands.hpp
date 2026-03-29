#include <iostream>
#include <fstream>
#include <filesystem>
#include <vector>
#pragma once

//std::string choose;
void exists();

void cant();

void created();

int printHelp();

int rem_cm(const std::vector<std::string>& args);

int status();

int mdir(const std::string& dirname);

int commit(const std::vector<std::string>& args);


