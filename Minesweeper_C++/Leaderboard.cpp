#include "Leaderboard.h"

#include <SFML/Graphics.hpp>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <vector>
#include <algorithm>

namespace
{
    struct Entry
    {
        int         timeSeconds{};
        std::string name;
        bool        isNew{false};
    };

    std::string leaderboardPath()
    {
        return "files/leaderboard.txt";
    }

    // Need to fix: Time is displayed as a three digit timer
    std::string formatTime(int totalSeconds)
    {
        if (totalSeconds < 0) totalSeconds = 0;
        int minutes = totalSeconds / 60;
        int seconds = totalSeconds % 60;

        std::ostringstream oss;
        oss << std::setw(2) << std::setfill('0') << minutes
            << ':' << std::setw(2) << std::setfill('0') << seconds;
        return oss.str();
    }

    int parseTime(const std::string& mmss)
    {
        int m = 0, s = 0;
        char colon = ':';
        std::istringstream iss(mmss);
        iss >> m >> colon >> s;
        if (!iss || colon != ':')
            return 0;
        return m * 60 + s;
    }

    // Loading the 5 existing names and results for the leaderboard
    std::vector<Entry> loadEntries()
    {
        std::vector<Entry> entries;
        std::ifstream in(leaderboardPath());

        if (!in)
        {
            entries.push_back({parseTime("07:01"), "Alex",  false});
            entries.push_back({parseTime("09:04"), "Bruce", false});
            entries.push_back({parseTime("10:03"), "Carl",  false});
            entries.push_back({parseTime("11:24"), "Dan",   false});
            entries.push_back({parseTime("12:15"), "Eve",   false});
            return entries;
        }

        std::string line;
        while (std::getline(in, line))
        {
            if (line.empty())
                continue;

            std::string timeStr;
            std::string name;

            std::stringstream ss(line);
            if (!std::getline(ss, timeStr, ',')) continue;
            if (!std::getline(ss, name))        continue;

            // Fix: Clean up any unnecessary white space
            while (!name.empty() && (name.back() == ' ' || name.back() == '\r' || name.back() == '\n'))
                name.pop_back();

            entries.push_back({parseTime(timeStr), name, false});
        }

        // Keeping the best 5, if more than 5 entries
        if (entries.size() > 5)
        {
            std::sort(entries.begin(), entries.end(),
                      [](const Entry& a, const Entry& b)
                      {
                          return a.timeSeconds < b.timeSeconds;
                      });
            entries.resize(5);
        }

        return entries;
    }

    // Rewriting the leaderboard
    void saveEntries(const std::vector<Entry>& entries)
    {
        std::ofstream out(leaderboardPath(), std::ios::trunc);
        if (!out) return;

        for (const auto& e : entries)
        {
            out << formatTime(e.timeSeconds) << ',' << e.name << '\n';
        }
    }

    // Building the text that shows ranks, times and names
    std::string buildBodyString(const std::vector<Entry>& entries,
                                int highlightIndex)
    {
        std::ostringstream oss;

        for (std::size_t i = 0; i < entries.size(); ++i)
        {
            const auto& e = entries[i];
            oss << (i + 1) << ".\t"
                << formatTime(e.timeSeconds) << "  "
                << e.name;

            if (static_cast<int>(i) == highlightIndex)
            {
                oss << '*';
            }

            oss << "\n\n";
        }

        return oss.str();
    }
}

void showLeaderboardWindow(const std::string& playerName,
                           int elapsedSeconds,
                           bool checkNewRecord)
{
    const float L_WIDTH  = 400.f;
    const float L_HEIGHT = 400.f;

    std::vector<Entry> entries = loadEntries();

    int highlightIndex = -1;

    if (checkNewRecord)
    {
        // Check this: It should check if it belongs to the top 5 games
        Entry candidate{elapsedSeconds, playerName, true};

        // Logic: sorting needs to be by the lower time, meaning better score
        std::sort(entries.begin(), entries.end(),
                  [](const Entry& a, const Entry& b)
                  {
                      return a.timeSeconds < b.timeSeconds;
                  });

        bool beatsSomeone = false;
        std::size_t insertPos = entries.size();

        if (entries.size() < 5)
        {
            // If less than 5 games, any game can join the top 5
            beatsSomeone = true;
            insertPos = entries.size();
        }
        else
        {
            // Otherwise, check if the new time is better looking
            for (std::size_t i = 0; i < entries.size(); ++i)
            {
                if (candidate.timeSeconds < entries[i].timeSeconds)
                {
                    beatsSomeone = true;
                    insertPos = i;
                    break;
                }
            }
        }

        if (beatsSomeone)
        {
            if (insertPos > entries.size()) insertPos = entries.size();
            entries.insert(entries.begin() + static_cast<long>(insertPos), candidate);

            if (entries.size() > 5)
                entries.resize(5);

            highlightIndex = static_cast<int>(insertPos);

            // Fix: need to save the updated leaderboard
            std::vector<Entry> plain = entries;
            for (auto& e : plain) e.isNew = false;
            saveEntries(plain);
        }
        else
        {
            highlightIndex = -1;
        }
    }

    sf::RenderWindow window(
        sf::VideoMode({static_cast<unsigned int>(L_WIDTH),
                       static_cast<unsigned int>(L_HEIGHT)}),
        "Minesweeper",
        sf::Style::Titlebar | sf::Style::Close
    );

    sf::Font font;
    if (!font.openFromFile("files/font.ttf"))
    {
        return;
    }

    sf::Text title(font, "LEADERBOARD", 20);
    title.setFillColor(sf::Color::White);
    title.setStyle(sf::Text::Bold | sf::Text::Underlined);

    // Manual positioning that roughly centers the title
    title.setPosition(sf::Vector2f{
        L_WIDTH  / 2.f - 80.f,
        L_HEIGHT / 2.f - 120.f
    });

    std::string bodyStr = buildBodyString(entries, highlightIndex);
    sf::Text body(font, bodyStr, 18);
    body.setFillColor(sf::Color::White);
    body.setStyle(sf::Text::Bold);

    body.setPosition(sf::Vector2f{
        L_WIDTH  / 2.f - 90.f,
        L_HEIGHT / 2.f - 20.f
    });

    while (window.isOpen())
    {
        while (const auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            // Closing the leaderboard with a click or a key press
            if (event->is<sf::Event::MouseButtonPressed>() ||
                event->is<sf::Event::KeyPressed>())
            {
                window.close();
            }
        }

        window.clear(sf::Color(0, 0, 200)); // blue background

        window.draw(title);
        window.draw(body);

        window.display();
    }
}
