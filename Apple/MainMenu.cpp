#include "MainMenu.h"
#include "Settings.h"
#include "ModeSelectionWindow.h"
#include "Game.h"
#include <iostream>
#include "TopPlauerWindow.h"

MainMenu::MainMenu()
{
    if (!font.loadFromFile(AppleSettings::ResourcesPath + "arial.ttf")) {
        std::cout << "Cannot find arial.ttf! Place font file in project folder." << std::endl;
    }

    this->StartGame.setFillColor(sf::Color::Black);
    this->StartGame.setString("1) Start game");
    this->StartGame.setCharacterSize(30);
    this->StartGame.setFont(font);

    this->TopPlayers.setFillColor(sf::Color::Black);
    this->TopPlayers.setString("2) Top Players");
    this->TopPlayers.setCharacterSize(30);
    this->TopPlayers.setFont(font);

    this->Exit.setFillColor(sf::Color::Black);
    this->Exit.setString("3) Exit");
    this->Exit.setCharacterSize(30);
    this->Exit.setFont(font);

    float startY = 50.f;
    float spacing = 50.f;
    float centerX = AppleSettings::WINDOW_WIDTH / 2.f;

    CenterText(this->StartGame, centerX, 20);
    CenterText(this->TopPlayers, centerX, startY);
    CenterText(this->Exit, centerX, startY + spacing);
}

std::unique_ptr<IWindow> MainMenu::UpDate(sf::RenderWindow& win)
{
    sf::Event event;
    while (win.pollEvent(event)) {
        if (event.type == sf::Event::Closed || sf::Keyboard::isKeyPressed(sf::Keyboard::Escape)) {
            win.close();
        }
        else if (event.type == sf::Event::KeyPressed)
        {
            switch (event.key.code)
            {
                case sf::Keyboard::Num1: {
                    return std::make_unique<ModeSelectionWindow>();
                }
                case sf::Keyboard::Num2: {
                    return std::make_unique<TopPlauerWindow>();
                }
                case sf::Keyboard::Num3: {
                    win.close();
                }
            }
        }
    }
    return nullptr;
}

void MainMenu::Draw(sf::RenderWindow& win)
{
    win.draw(this->Exit);
    win.draw(this->StartGame);
    win.draw(this->TopPlayers);

}
