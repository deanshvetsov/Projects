#ifndef BOARD_H
#define BOARD_H

#include <vector>

struct TileInfo {
    bool hasMine{false};
    bool revealed{false};
    bool flagged{false};
    int adjacentMines{0};
};

// Class for the main board implementation
class Board {
public:
    Board(int cols, int rows, int mines);

    int getCols() const { return m_cols; }
    int getRows() const { return m_rows; }

    TileInfo getTile(int col, int row) const;

    void reveal(int col, int row);
    void toggleFlag(int col, int row);

    bool inBounds(int col, int row) const;

    bool isGameOver() const { return m_gameOver; }
    bool hasWon() const { return m_won; }
    int remainingMines() const { return m_mines - m_flagsPlaced; }

    void reset();

private:
    int m_cols;
    int m_rows;
    int m_mines;

    int m_flagsPlaced{0};
    bool m_gameOver{false};
    bool m_won{false};

    std::vector<TileInfo> m_tiles; // tiles on board should use formula: size = cols * rows

    int index(int col, int row) const { return row * m_cols + col; }

    void placeMinesRandom();
    int countAdjacent(int col, int row) const;
    void floodReveal(int col, int row);
    bool allSafeRevealed() const;
};

#endif // BOARD_H
