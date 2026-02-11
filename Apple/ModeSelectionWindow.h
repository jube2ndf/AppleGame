#include <SFML/Graphics.hpp>
#include <memory>
#include "GameState.h"
#include "IWindow.h"


using namespace sf;
#pragma once
class ModeSelectionWindow: public IWindow
{
private:
	sf::Text Lable;	

	sf::Text Mode1;
	sf::Text Mode2;
	sf::Text Mode3;
	sf::Text CastomMode;
	sf::Text Exit;

	sf::Text AppleCount;

	sf::Text SpeedEdit;

	Models::GameState gameMode {5, true};

public:
	ModeSelectionWindow();
	~ModeSelectionWindow()
	{

	}
	// Унаследовано через IWindow
	std::unique_ptr<IWindow> UpDate(sf::RenderWindow& window) override;
	void Draw(sf::RenderWindow& window) override;
};

