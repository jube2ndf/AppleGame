#include "TopPlauerWindow.h"
#include <random>
#include "Settings.h"
#include <iostream>
#include "ModeSelectionWindow.h"
#include "MainMenu.h"



std::unordered_map<std::string, int> TopPlauerWindow::SeedTopPlayers() {
    std::unordered_map<std::string, int> tempMap;
    std::string names[] = { "Alice", "Bob", "Charlie", "Diana", "Edward", "Frank", "George", "Hannah", "Ivan", "Jack" };

    // Инициализируем генератор случайных чисел один раз
    // static гарантирует, что srand вызовется только единожды
    static bool seeded = false;
    if (!seeded) {
        std::srand(static_cast<unsigned int>(std::time(nullptr)));
        seeded = true;
    }

    for (const std::string& name : names) {
        tempMap[name] = std::rand() % 100;
    }
    return tempMap;
}

// Инициализируем статическое поле результатом работы функции
//std::unordered_map<std::string, int> TopPlauerWindow::TopPlayer = SeedTopPlayers();

void TopPlauerWindow::insertionSort(std::vector<std::pair<std::string, int>>& arr)
{
    if (arr.empty()) return;

    for (int i = 1; i < arr.size(); i++) {
        std::pair<std::string, int> item = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j].second < item.second) {
            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = item;
    }
}

inline std::unordered_map<std::string, int> TopPlauerWindow::TopPlayer = TopPlauerWindow::SeedTopPlayers();

TopPlauerWindow::TopPlauerWindow()
{
    float startY = 50.f;
    float spacing = 50.f;
    float centerX = AppleSettings::WINDOW_WIDTH / 2.f;

    if (!font.loadFromFile(AppleSettings::ResourcesPath + "arial.ttf")) {
        std::cout << "Cannot find arial.ttf! Place font file in project folder." << std::endl;
    }

    this->Top.setFillColor(sf::Color::Black);
    this->Top.setString("Top");
    this->Top.setCharacterSize(30);
    this->Top.setFont(font);
    CenterText(this->Top, centerX, startY);

    std::vector<std::pair<std::string, int>> sortedPlayers(TopPlayer.begin(), TopPlayer.end());
    insertionSort(sortedPlayers);
    for (int i = 0; i < this->tirList.size(); i++) {
        this->tirList[i].setFillColor(sf::Color::Black);
        this->tirList[i].setString(std::to_string(i + 1) + ") " + sortedPlayers[i].first + ": " + std::to_string(sortedPlayers[i].second));
        this->tirList[i].setCharacterSize(30);
        this->tirList[i].setFont(font);
        CenterText(this->tirList[i], centerX, startY*(i+2));
    }

    this->Exit.setFillColor(sf::Color::Black);
    this->Exit.setString("1) Return to main menu");
    this->Exit.setCharacterSize(30);
    this->Exit.setFont(font);
    CenterText(this->Exit, centerX, startY * (this->tirList.size() + 2));
    
}

std::unique_ptr<IWindow> TopPlauerWindow::UpDate(sf::RenderWindow& window)
{
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
        }
        else if (event.type == sf::Event::KeyPressed)
        {
            switch (event.key.code)
            {
            case sf::Keyboard::Num1: {
                return std::make_unique<MainMenu>();
            }
            }
        }
    }
    return nullptr;
}

void TopPlauerWindow::Draw(sf::RenderWindow& window)
{
    window.draw(this->Top);
    window.draw(this->Exit);
    for (int i = 0; i < this->tirList.size(); i++) {
        window.draw(this->tirList[i]);
    }
}
