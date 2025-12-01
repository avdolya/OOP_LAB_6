#include "../include/observer.h"
#include <iostream>
#include <fstream>

void ConsoleObserver::onFight(const std::string& event) {
    std::cout << event << std::endl;
}

FileObserver::FileObserver(const std::string& filename) {
    this->filename = filename;
}

void FileObserver::onFight(const std::string& event) {
    std::ofstream file(filename, std::ios::app);
    if (file.is_open()) {
        file << event << std::endl;
        file.close();
    }
}