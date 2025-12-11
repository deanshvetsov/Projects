#ifndef GAME_WINDOW_H
#define GAME_WINDOW_H

#include <string>
#include "Board.h"
#include <SFML/Graphics.hpp>

// Opening and running the Game Window
bool runGameWindow(unsigned int width,
                   unsigned int height,
                   int cols,
                   int rows,
                   int mineCount,
                   const std::string& playerName);

#endif // GAME_WINDOW_H