#include "GameWindow.h"
#include "Board.h"
#include "Leaderboard.h"

#include <SFML/Graphics.hpp>
#include <string>
#include <sstream>
#include <iomanip>

// Helper: convert tile coordinates to pixel position using tile size
static sf::Vector2f tileToPixel(int col, int row, float tileSize) {
    return sf::Vector2f{
        col * tileSize,
        row * tileSize
    };
}

// Helper: format counter as three digits
static std::string formatCounter(int value) {
    std::ostringstream oss;
    oss << std::setw(3) << std::setfill('0') << value;
    return oss.str();
}

// Game window display
bool runGameWindow(unsigned int width,
                   unsigned int height,
                   int cols,
                   int rows,
                   int mineCount,
                   const std::string& playerName) {
    // Constants for size and bottom panel
    const float TILE_SIZE           = 32.f;
    const float PANEL_HEIGHT        = 100.f;
    const float COUNTER_BOX_WIDTH   = 72.f;
    const float COUNTER_BOX_HEIGHT  = 48.f;

    const unsigned int windowWidth  = width;
    const unsigned int windowHeight = height;

    sf::RenderWindow window(
        sf::VideoMode({windowWidth, windowHeight}),
        "Minesweeper",
        sf::Style::Close
    );
    window.setFramerateLimit(60);

    Board board(cols, rows, mineCount);

    // Font goes here
    sf::Font font;
    if (!font.openFromFile("files/font.ttf")) {
        return false;
    }

    const float panelY = rows * TILE_SIZE;

    sf::Text nameText(font, "Player: " + playerName, 18);
    nameText.setFillColor(sf::Color::White);
    nameText.setPosition(sf::Vector2f{10.f, panelY + 10.f});

    sf::Text minesText(font, "000", 32);
    minesText.setFillColor(sf::Color::Red);

    sf::Text timerText(font, "000", 32);
    timerText.setFillColor(sf::Color::Red);

    // Fix: timer and counter should have a black block on the background
    sf::RectangleShape minesBox(
        sf::Vector2f{COUNTER_BOX_WIDTH, COUNTER_BOX_HEIGHT});
    minesBox.setFillColor(sf::Color::Black);
    minesBox.setPosition(sf::Vector2f{
        10.f,
        panelY + (PANEL_HEIGHT - COUNTER_BOX_HEIGHT) / 2.f
    });

    sf::RectangleShape timerBox(
        sf::Vector2f{COUNTER_BOX_WIDTH, COUNTER_BOX_HEIGHT});
    timerBox.setFillColor(sf::Color::Black);
    timerBox.setPosition(sf::Vector2f{
        static_cast<float>(windowWidth) - COUNTER_BOX_WIDTH - 10.f,
        panelY + (PANEL_HEIGHT - COUNTER_BOX_HEIGHT) / 2.f
    });

    // Fix: align the numbers inside the black blocks
    minesText.setPosition(
        sf::Vector2f{
            minesBox.getPosition().x + 8.f,
            minesBox.getPosition().y + 6.f
        }
    );
    timerText.setPosition(
        sf::Vector2f{
            timerBox.getPosition().x + 8.f,
            timerBox.getPosition().y + 6.f
        }
    );

    // Loading all the textures
    sf::Texture tileHiddenTex;
    sf::Texture tileRevealedTex;
    sf::Texture mineTex;
    sf::Texture flagTex;
    sf::Texture faceHappyTex;
    sf::Texture faceWinTex;
    sf::Texture faceLoseTex;
    sf::Texture debugTex;
    sf::Texture pauseTex;
    sf::Texture playTex;
    sf::Texture leaderboardTex;

    if (!tileHiddenTex.loadFromFile("files/images/tile_hidden.png")) return false;
    if (!tileRevealedTex.loadFromFile("files/images/tile_revealed.png")) return false;
    if (!mineTex.loadFromFile("files/images/mine.png")) return false;
    if (!flagTex.loadFromFile("files/images/flag.png")) return false;
    if (!faceHappyTex.loadFromFile("files/images/face_happy.png")) return false;
    if (!faceWinTex.loadFromFile("files/images/face_win.png")) return false;
    if (!faceLoseTex.loadFromFile("files/images/face_lose.png")) return false;
    if (!debugTex.loadFromFile("files/images/debug.png")) return false;
    if (!pauseTex.loadFromFile("files/images/pause.png")) return false;
    if (!playTex.loadFromFile("files/images/play.png")) return false;
    if (!leaderboardTex.loadFromFile("files/images/leaderboard.png")) return false;

    // Fix: all numbers should have different colors
    sf::Texture numberTextures[8];
    for (int i = 0; i < 8; ++i) {
        std::string path = "files/images/number_" + std::to_string(i + 1) + ".png";
        if (!numberTextures[i].loadFromFile(path)) {
            return false;
        }
    }

    // Face will go here
    sf::Sprite faceSprite(faceHappyTex);
    float faceX = windowWidth / 2.f - static_cast<float>(faceHappyTex.getSize().x) / 2.f;
    float faceY = panelY + (PANEL_HEIGHT - static_cast<float>(faceHappyTex.getSize().y)) / 2.f;
    faceSprite.setPosition(sf::Vector2f{faceX, faceY});

    // Check: bottoms for features should be grouped together near the timer
    const float buttonY       = faceY;
    const float buttonSpacing = 6.f;

    sf::Sprite leaderSprite(leaderboardTex);
    float leaderX = timerBox.getPosition().x
                    - static_cast<float>(leaderboardTex.getSize().x)
                    - 10.f;
    leaderSprite.setPosition(sf::Vector2f{leaderX, buttonY});

    sf::Sprite pauseSprite(pauseTex);
    float pauseX = leaderX
                   - static_cast<float>(pauseTex.getSize().x)
                   - buttonSpacing;
    pauseSprite.setPosition(sf::Vector2f{pauseX, buttonY});

    sf::Sprite debugSprite(debugTex);
    float debugX = pauseX
                   - static_cast<float>(debugTex.getSize().x)
                   - buttonSpacing;
    debugSprite.setPosition(sf::Vector2f{debugX, buttonY});

    bool faceHovered   = false;
    bool debugMode     = false;
    bool isPaused      = false;
    bool showingLeader = false;

    // Timer state (integer seconds + fractional carry)
    sf::Clock gameClock;
    int   elapsedSeconds = 0;
    float elapsedCarry   = 0.f;
    bool  timerStarted   = false;
    bool  timerRunning   = false;

    // Initial timer text
    timerText.setString(formatCounter(elapsedSeconds));

    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
                return true;
            }

            if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
                const auto& pos = mouse->position;
                int mx = pos.x;
                int my = pos.y;

                sf::Vector2f clickPoint(
                    static_cast<float>(mx),
                    static_cast<float>(my)
                );

                // Clicking is face is reseting the whole game
                sf::FloatRect faceBounds = faceSprite.getGlobalBounds();
                if (faceBounds.contains(clickPoint)) {
                    board.reset();
                    faceSprite.setTexture(faceHappyTex, true);
                    debugMode     = false;
                    isPaused      = false;
                    showingLeader = false;

                    timerStarted   = false;
                    timerRunning   = false;
                    elapsedSeconds = 0;
                    elapsedCarry   = 0.f;
                    gameClock.restart();
                    timerText.setString(formatCounter(elapsedSeconds));
                    continue;
                }

                // Fix: while leaderboard is open, other bottoms should not work
                if (showingLeader) {
                    continue;
                }

                // Pause / play will go here
                if (!board.isGameOver()) {
                    sf::FloatRect pauseBounds = pauseSprite.getGlobalBounds();
                    if (pauseBounds.contains(clickPoint)) {
                        if (!isPaused) {
                            isPaused     = true;
                            timerRunning = false;
                        } else {
                            isPaused = false;
                            if (timerStarted && !board.isGameOver()) {
                                timerRunning = true;
                                gameClock.restart();
                            }
                        }
                        pauseSprite.setTexture(isPaused ? playTex : pauseTex, true);
                        continue;
                    }
                }

                // Leaderboard will go here
                sf::FloatRect leaderBounds = leaderSprite.getGlobalBounds();
                if (leaderBounds.contains(clickPoint)) {
                    bool wasRunning = timerRunning;
                    timerRunning    = false;
                    showingLeader   = true;
                    showLeaderboardWindow(playerName, elapsedSeconds, false);
                    showingLeader = false;
                    if (wasRunning && timerStarted && !board.isGameOver() && !isPaused) {
                        timerRunning = true;
                        gameClock.restart();
                    }
                    continue;
                }

                // Debug will go here
                if (!board.isGameOver() && !isPaused) {
                    sf::FloatRect debugBounds = debugSprite.getGlobalBounds();
                    if (debugBounds.contains(clickPoint)) {
                        debugMode = !debugMode;
                        continue;
                    }
                }

                // Check: board cannot be pressed if the game is paused
                if (isPaused || board.isGameOver()) {
                    continue;
                }

                // Clicking in the grid area
                if (my >= 0 && my < static_cast<int>(rows * TILE_SIZE)) {
                    int col = mx / static_cast<int>(TILE_SIZE);
                    int row = my / static_cast<int>(TILE_SIZE);

                    if (board.inBounds(col, row)) {

                        // Starting timer on the first left–click
                        if (!timerStarted && mouse->button == sf::Mouse::Button::Left) {
                            timerStarted = true;
                            timerRunning = true;
                            elapsedCarry = 0.f;
                            gameClock.restart();
                        }

                        if (mouse->button == sf::Mouse::Button::Left) {
                            board.reveal(col, row);
                        } else if (mouse->button == sf::Mouse::Button::Right) {
                            board.toggleFlag(col, row);
                        }

                        if (board.isGameOver()) {
                            timerRunning = false;
                            if (board.hasWon()) {
                                faceSprite.setTexture(faceWinTex, true);
                                showLeaderboardWindow(playerName, elapsedSeconds, true);
                            } else {
                                faceSprite.setTexture(faceLoseTex, true);
                            }
                        }
                    }
                }
            }
        }
            // Timer counting will go here
            if (timerRunning && timerStarted && !board.isGameOver()) {
                float delta = gameClock.restart().asSeconds();
                elapsedCarry += delta;
                if (elapsedCarry >= 1.f) {
                    int whole = static_cast<int>(elapsedCarry);
                    elapsedSeconds += whole;
                    elapsedCarry   -= static_cast<float>(whole);
                    timerText.setString(formatCounter(elapsedSeconds));
                }
            }

            int remaining = board.remainingMines();
            minesText.setString(formatCounter(remaining));

            window.clear(sf::Color(192, 192, 192));

            // Drawing tiles
            for (int r = 0; r < rows; ++r) {
                for (int c = 0; c < cols; ++c) {
                    TileInfo info = board.getTile(c, r);
                    sf::Vector2f pos = tileToPixel(c, r, TILE_SIZE);

                    // Check: when pause is pressed, the board should have grey tiles
                    if (isPaused || showingLeader) {
                        sf::Sprite tileSprite(tileRevealedTex);
                        tileSprite.setPosition(pos);
                        window.draw(tileSprite);
                        continue;
                    }

                    sf::Sprite tileSprite(tileHiddenTex);

                    if (!info.revealed) {
                        tileSprite.setTexture(tileHiddenTex, true);
                        tileSprite.setPosition(pos);
                        window.draw(tileSprite);

                        if (info.flagged) {
                            sf::Sprite flagSprite(flagTex);
                            flagSprite.setPosition(pos);
                            window.draw(flagSprite);
                        }

                        if (debugMode && info.hasMine && !board.isGameOver()) {
                            sf::Sprite mineSprite(mineTex);
                            mineSprite.setPosition(pos);
                            window.draw(mineSprite);
                        }
                    } else {
                        if (info.hasMine) {
                            tileSprite.setTexture(tileRevealedTex, true);
                            tileSprite.setPosition(pos);
                            window.draw(tileSprite);

                            sf::Sprite mineSprite(mineTex);
                            mineSprite.setPosition(pos);
                            window.draw(mineSprite);
                        } else {
                            if (info.adjacentMines == 0) {
                                tileSprite.setTexture(tileRevealedTex, true);
                                tileSprite.setPosition(pos);
                                window.draw(tileSprite);
                            } else {
                                int idx = info.adjacentMines - 1;
                                if (idx >= 0 && idx < 8) {
                                    tileSprite.setTexture(numberTextures[idx], true);
                                } else {
                                    tileSprite.setTexture(tileRevealedTex, true);
                                }
                                tileSprite.setPosition(pos);
                                window.draw(tileSprite);
                            }
                        }
                    }
                }
            }

            // Fix: the bottom area should be white
            sf::RectangleShape panelBg(
                sf::Vector2f{
                    static_cast<float>(windowWidth),
                    PANEL_HEIGHT
                }
            );
            panelBg.setFillColor(sf::Color::White);
            panelBg.setPosition(sf::Vector2f{0.f, panelY});
            window.draw(panelBg);

            window.draw(minesBox);
            window.draw(timerBox);
            window.draw(minesText);
            window.draw(timerText);
            window.draw(faceSprite);
            window.draw(debugSprite);
            window.draw(pauseSprite);
            window.draw(leaderSprite);

            window.display();
        }

        return true;
}
