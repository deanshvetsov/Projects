#pragma once
#include <string>

// Opening and running the leaderboard window.
void showLeaderboardWindow(const std::string& playerName,
                           int elapsedSeconds,
                           bool checkNewRecord);
