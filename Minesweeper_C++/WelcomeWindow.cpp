#include <string>
#include <cctype>
#include <SFML/Graphics.hpp>
#include "WelcomeWindow.h"

// Center text, didn't work, make sure the proper one from the TA's
void setText(sf::Text& text, float x, float y) {
    sf::FloatRect textRect = text.getLocalBounds();
    sf::Vector2f newOrigin(
        textRect.position.x + textRect.size.x / 2.0f,
        textRect.position.y + textRect.size.y / 2.0f
    );
    text.setOrigin(newOrigin);
    text.setPosition(sf::Vector2f(x, y));
}

// Formating the name
// First letter should always be capitalise, and lowercase after it
std::string formattedName(const std::string& raw) {
    if (raw.empty()) {
        return raw;
    }

    std::string result = raw;

    // Lower-casing everything at first
    for (char& c : result) {
        c = static_cast<char>(
            std::tolower(static_cast<unsigned char>(c))
        );
    }

    // Capitalizing only the first letter
    result[0] = static_cast<char>(
        std::toupper(static_cast<unsigned char>(result[0]))
    );

    return result;
}

// returns true if user entered a name and pressed Enter
// returns false if user closed the window
bool runWelcomeWindow(unsigned int width,
                      unsigned int height,
                      std::string& outName)
{
    sf::RenderWindow window(
        sf::VideoMode({width, height}),
        "Minesweeper - Welcome",
        sf::Style::Close
    );

    window.setFramerateLimit(60);

    // background color (blue)
    sf::Color bgColor(0, 0, 128);

    sf::Font font;
    if (!font.openFromFile("files/font.ttf")) {
        // if font fails to load, just quit
        return false;
    }

    // Welcome Window sectiom goes here
    sf::Text title(font, "WELCOME TO MINESWEEPER!", 24);
    title.setFillColor(sf::Color::White);
    title.setStyle(sf::Text::Bold | sf::Text::Underlined);
    setText(title, width / 2.0f, height / 2.0f - 150);

    // Enter your name section goes here
    sf::Text prompt(font, "Enter your name:", 20);
    prompt.setFillColor(sf::Color::White);
    prompt.setStyle(sf::Text::Bold);
    setText(prompt, width / 2.0f, height / 2.0f - 75);

    // Text for name with the use of cursor
    sf::Text nameText(font, "", 18);
    nameText.setFillColor(sf::Color::Yellow);
    nameText.setStyle(sf::Text::Bold);

    std::string typedRaw;

    while (window.isOpen()) {

        while (const auto event = window.pollEvent()) {

            // Closing the window
            if (event->is<sf::Event::Closed>()) {
                window.close();
                return false;
            }

            // Entering the text
            if (const auto* textEntered = event->getIf<sf::Event::TextEntered>()) {
                char32_t code = textEntered->unicode;

                if (code == 8) { // backspace usage
                    if (!typedRaw.empty()) {
                        typedRaw.pop_back();
                    }
                }
                else if (code == 13 || code == 10) {
                }
                else if (code < 128) {
                    char c = static_cast<char>(code);
                    if (std::isalpha(static_cast<unsigned char>(c)) &&
                        typedRaw.size() < 10)
                    {
                        c = static_cast<char>(
                            std::tolower(static_cast<unsigned char>(c))
                        );
                        typedRaw.push_back(c);
                    }
                }
            }

            // Pressing a key functionality, check for correctness!
            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (keyPressed->code == sf::Keyboard::Key::Enter) {
                    if (!typedRaw.empty()) {
                        outName = formattedName(typedRaw);
                        window.close();
                        return true;
                    }
                }
            }
        }

        // Updating the name text after each frame
        std::string displayName = formattedName(typedRaw) + "|";
        nameText.setString(displayName);
        setText(nameText, width / 2.0f, height / 2.0f - 45);

        window.clear(bgColor);
        window.draw(title);
        window.draw(prompt);
        window.draw(nameText);
        window.display();
    }

    return false;
}
