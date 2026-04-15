#ifndef SAVESYSTEM_H
#define SAVESYSTEM_H

#include <string>

class SaveSystem {
public:
    static bool saveScore(int score, const std::string& filename = "snake_score.txt");
    static int loadScore(const std::string& filename = "snake_score.txt");
};

#endif // SAVESYSTEM_H