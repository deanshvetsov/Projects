#include "Board.h"

#include <algorithm>
#include <random>
#include <ctime>

Board::Board(int cols, int rows, int mines)
    : m_cols(cols),
      m_rows(rows),
      m_mines(mines),
      m_tiles(static_cast<std::size_t>(cols * rows)) {
    reset();
}

void Board::reset() {
    // Starting a completely fresh board state
    m_gameOver = false;
    m_won = false;
    m_flagsPlaced = 0;
    // Clearing every tile back to default
    std::fill(m_tiles.begin(), m_tiles.end(), TileInfo{});
    // Randomly scatter mines across the grid.
    placeMinesRandom();

    // After mines are placed, computing how many mines touch each non-mine tile
    for (int r = 0; r < m_rows; ++r) {
        for (int c = 0; c < m_cols; ++c) {
            if (!m_tiles[index(c, r)].hasMine) {
                m_tiles[index(c, r)].adjacentMines = countAdjacent(c, r);
            }
        }
    }
}

bool Board::inBounds(int col, int row) const {
    // Simple bounds check so that I don't repeat this logic everywhere
    return col >= 0 && col < m_cols && row >= 0 && row < m_rows;
}

TileInfo Board::getTile(int col, int row) const {
    if (!inBounds(col, row)) {
        return TileInfo{};
    }
    return m_tiles[index(col, row)];
}

void Board::placeMinesRandom() {
    const int total = m_cols * m_rows;
    // Fix: make sure to not place two mines together
    std::vector<int> indices(total);
    for (int i = 0; i < total; ++i) {
        indices[i] = i;
    }

    std::mt19937 rng(static_cast<unsigned int>(std::time(nullptr)));
    std::shuffle(indices.begin(), indices.end(), rng);

    // Turning the first m_mines shuffled spots into mines.
    for (int i = 0; i < m_mines && i < total; ++i) {
        m_tiles[indices[i]].hasMine = true;
    }
}

int Board::countAdjacent(int col, int row) const {
    int count = 0;
    for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
            if (dc == 0 && dr == 0) continue;
            int nc = col + dc;
            int nr = row + dr;
            if (inBounds(nc, nr) && m_tiles[index(nc, nr)].hasMine) {
                ++count;
            }
        }
    }
    return count;
}

void Board::toggleFlag(int col, int row) {
    // Ignoring clicks that are outside the board and after the game is over
    if (!inBounds(col, row) || m_gameOver) return;

    TileInfo& t = m_tiles[index(col, row)];
    // Here goes the cannot flag option for revealed tiles
    if (t.revealed) return;

    // Required logic: unflag if it was flagged, otherwise flag it but don't let the number of flags go more than the number of mines
    if (t.flagged) {
        t.flagged = false;
        --m_flagsPlaced;
    } else if (m_flagsPlaced < m_mines) {
        t.flagged = true;
        ++m_flagsPlaced;
    }
}

void Board::reveal(int col, int row) {
    if (!inBounds(col, row) || m_gameOver) return;

    TileInfo& t = m_tiles[index(col, row)];

    if (t.revealed || t.flagged) return;

    t.revealed = true;

    // Double check: Hitting a mine should end the game immediately
    if (t.hasMine) {
        m_gameOver = true;
        m_won = false;
        return;
    }

    // If this tile has no neighboring mines, spread out like classic Minesweeper
    if (t.adjacentMines == 0) {
        floodReveal(col, row);
    }

    // After revealing, checking that all safe spaces are open
    if (allSafeRevealed()) {
        m_gameOver = true;
        m_won = true;
    }
}

void Board::floodReveal(int col, int row) {
    for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
            if (dc == 0 && dr == 0) continue;
            int nc = col + dc;
            int nr = row + dr;
            if (!inBounds(nc, nr)) continue;

            TileInfo& t = m_tiles[index(nc, nr)];

            if (t.revealed || t.flagged || t.hasMine) continue;

            t.revealed = true;

            if (t.adjacentMines == 0) {
                floodReveal(nc, nr);
            }
        }
    }
}

bool Board::allSafeRevealed() const {
    // Fix: Until all safe are open, game should not end
    for (const auto& t : m_tiles) {
        if (!t.hasMine && !t.revealed) {
            return false;
        }
    }
    return true;
}
