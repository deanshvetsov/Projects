#include <fstream>
#include <string>
#include <iostream>
#include "WelcomeWindow.h"
#include "GameWindow.h"

// Reading board size and mine count from config.cfg, or using defaults.
void loadConfig(int &cols, int &rows, int &mines) {
    std::ifstream in("files/config.cfg");
    if (!in) {
        std::cerr << "config.cfg is missing, need to check the path\n";
        cols = 25;
        rows = 16;
        mines = 50;
        return;
    }
    in >> cols >> rows >> mines;
}

int main() {
    int cols, rows, mines;
    loadConfig(cols, rows, mines);

    unsigned int width  = cols * 32;


    unsigned int height = rows * 32 + 100;

    std::string playerName;
    bool ok = runWelcomeWindow(width, height, playerName);
    if (!ok) {
        return 0;
    }

    std::cout << "Player name: [" << playerName << "]\n";

    runGameWindow(width, height, cols, rows, mines, playerName);

    return 0;
}

