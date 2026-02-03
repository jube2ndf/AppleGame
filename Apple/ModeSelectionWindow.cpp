#include "ModeSelectionWindow.h"
#include "Settings.h"
#include "Game.h"
#include <iostream>


void ModeSelectionWindow::CenterText(sf::Text& text, float x, float y)
{
    sf::FloatRect bounds = text.getLocalBounds();

    text.setOrigin(
        bounds.left + bounds.width / 2.0f,
        bounds.top + bounds.height / 2.0f
    );

    text.setPosition(x, y);
}

ModeSelectionWindow::ModeSelectionWindow()
{
    float startY = 50.f;
    float spacing = 50.f;
    float centerX = AppleSettings::WINDOW_WIDTH / 2.f;

    if (!font.loadFromFile(AppleSettings::ResourcesPath + "arial.ttf")) {
        std::cout << "Cannot find arial.ttf! Place font file in project folder." << std::endl;
    }

    this->Lable.setFillColor(sf::Color::Black);
    this->Lable.setString("Select Game Mode(Enter number) and enter a space");
    this->Lable.setCharacterSize(30);
    this->Lable.setFont(font);

    this->Mode1.setFillColor(sf::Color::Red);
    this->Mode1.setString("1) 20 apples and with modified speed");
    this->Mode1.setCharacterSize(30);
    this->Mode1.setFont(font);

    this->Mode2.setFillColor(sf::Color::Green);
    this->Mode2.setString("2) 20 apples, but without modified speed");
    this->Mode2.setCharacterSize(30);
    this->Mode2.setFont(font);

    this->Mode3.setFillColor(sf::Color::Red);
    this->Mode3.setString("3) 50 apples with modified speed");
    this->Mode3.setCharacterSize(30);
    this->Mode3.setFont(font);

    this->CastomMode.setFillColor(sf::Color::Black);
    this->CastomMode.setString("Fine-tuning the game mode");
    this->CastomMode.setCharacterSize(30);
    this->CastomMode.setFont(font);

    this->AppleCount.setFillColor(sf::Color::Blue);
    this->AppleCount.setString("4) Finite number of apples");
    this->AppleCount.setCharacterSize(30);
    this->AppleCount.setFont(font);

    this->SpeedEdit.setFillColor(sf::Color::Red);
    this->SpeedEdit.setString("5) With acceleration of the player movement");
    this->SpeedEdit.setCharacterSize(30);
    this->SpeedEdit.setFont(font);

    CenterText(this->Lable, centerX, 20);

    CenterText(this->Mode1, centerX, startY);
    CenterText(this->Mode2, centerX, startY + spacing);
    CenterText(this->Mode3, centerX, startY + spacing * 2);
    CenterText(this->CastomMode, centerX, startY + spacing * 3);
    CenterText(this->AppleCount, centerX, startY + spacing * 4);
    CenterText(this->SpeedEdit, centerX, startY + spacing * 5);

}


Models::GameState ModeSelectionWindow::Update(sf::RenderWindow& window)
{
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == Event::Closed || Keyboard::isKeyPressed(Keyboard::Escape)) {
            window.close();
        }
        else if (event.type == Event::KeyPressed)
        {
            switch (event.key.code)
            {
            case sf::Keyboard::Num1: {
                this->gameMode.setMode(AppleSettings::GameModeFlags::MODE_APPLES_20);
                this->gameMode.setMode(AppleSettings::GameModeFlags::MODE_APPLES_50, false);
                this->gameMode.setMode(AppleSettings::GameModeFlags::MODE_CHANGED_SPEED);
                break;
            }
            case sf::Keyboard::Num2: {
                this->gameMode.setMode(AppleSettings::GameModeFlags::MODE_APPLES_50, false);
                this->gameMode.setMode(AppleSettings::GameModeFlags::MODE_APPLES_20);
                this->gameMode.setMode(AppleSettings::GameModeFlags::MODE_CHANGED_SPEED, false);
                break;
            }
            case sf::Keyboard::Num3: {
                this->gameMode.setMode(AppleSettings::GameModeFlags::MODE_APPLES_50);
                this->gameMode.setMode(AppleSettings::GameModeFlags::MODE_APPLES_20, false);
                this->gameMode.setMode(AppleSettings::GameModeFlags::MODE_CHANGED_SPEED);
                break;
            }
            case sf::Keyboard::Num5: {
                this->gameMode.setMode(AppleSettings::GameModeFlags::MODE_CHANGED_SPEED, 
                    !this->gameMode.hasMode(AppleSettings::GameModeFlags::MODE_CHANGED_SPEED));

                if (this->gameMode.hasMode(AppleSettings::GameModeFlags::MODE_CHANGED_SPEED) == false) {
                    this->gameMode.setMode(AppleSettings::GameModeFlags::MODE_APPLES_20);
                    this->gameMode.setMode(AppleSettings::GameModeFlags::MODE_APPLES_50, false);
                }
                break;
            }
            case sf::Keyboard::Num4: {
                this->gameMode.setMode(AppleSettings::GameModeFlags::MODE_INFINITE_APPLES,
                    !this->gameMode.hasMode(AppleSettings::GameModeFlags::MODE_INFINITE_APPLES));
                break;
            }
            case sf::Keyboard::Space: {
                this->gameMode.isGameOver = false;
                return this->gameMode;
            }
            case sf::Keyboard::Escape: {
                window.close();
                break;
            }
            default:
                break;
            }
        }
    }
    // (flags & required) == required

    if (this->gameMode.hasMode(AppleSettings::GameModeFlags::MODE_APPLES_20)
        && this->gameMode.hasMode(AppleSettings::GameModeFlags::MODE_CHANGED_SPEED)) {
        this->Mode1.setFillColor(sf::Color::Blue);
    }
    else {
        this->Mode1.setFillColor(sf::Color::Red);
    }

    if (this->gameMode.hasMode(AppleSettings::GameModeFlags::MODE_APPLES_20)
        && this->gameMode.hasMode(AppleSettings::GameModeFlags::MODE_CHANGED_SPEED) == 0) {
        this->Mode2.setFillColor(sf::Color::Blue);
    }
    else {
        this->Mode2.setFillColor(sf::Color::Red);
    }

    if (this->gameMode.hasMode(AppleSettings::GameModeFlags::MODE_APPLES_50)
        && this->gameMode.hasMode(AppleSettings::GameModeFlags::MODE_CHANGED_SPEED)) {
        this->Mode3.setFillColor(sf::Color::Blue);
    }
    else {
        this->Mode3.setFillColor(sf::Color::Red);
    }

    if (this->gameMode.hasMode(AppleSettings::GameModeFlags::MODE_CHANGED_SPEED)) {
        this->SpeedEdit.setString("5) With acceleration of the player's movement");
        this->SpeedEdit.setFillColor(sf::Color::Blue);
    }
    else {
        this->SpeedEdit.setString("5) Without accelerating the player's movement");
        this->SpeedEdit.setFillColor(sf::Color::Red);
    }

    if (this->gameMode.hasMode(AppleSettings::GameModeFlags::MODE_INFINITE_APPLES)) {
        this->AppleCount.setFillColor(sf::Color::Blue);
    }
    else {
        this->AppleCount.setFillColor(sf::Color::Red);
    }
    this->gameMode.isGameOver = true;
    return this->gameMode;
}

void ModeSelectionWindow::Draw(sf::RenderWindow& window)
{
    window.draw(this->Lable);
    window.draw(this->Mode1);
    window.draw(this->Mode2);
    window.draw(this->Mode3);
    window.draw(this->CastomMode);
    window.draw(this->AppleCount);
    window.draw(this->SpeedEdit);
}
