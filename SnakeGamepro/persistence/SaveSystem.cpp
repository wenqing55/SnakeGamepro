#include "SaveSystem.h"
#include <fstream>
#include <iostream>

bool SaveSystem::saveScore(int score, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Failed to save score: cannot open file" << std::endl;
        return false;
    }
    file << score;
    return true;
}

int SaveSystem::loadScore(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Failed to load score: file not found, return 0" << std::endl;
        return 0;
    }
    int score = 0;
    file >> score;
    // 异常处理：存档损坏时返回0
    if (file.fail()) {
        std::cerr << "Save file corrupted, return 0" << std::endl;
        return 0;
    }
    return score;
}