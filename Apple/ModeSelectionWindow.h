#include <SFML/Graphics.hpp>
#include <memory>
#include "GameState.h"


using namespace sf;
#pragma once
class ModeSelectionWindow
{
private:
	Font font;

	sf::Text Lable;	

	sf::Text Mode1;
	sf::Text Mode2;
	sf::Text Mode3;
	sf::Text CastomMode;

	sf::Text AppleCount;

	sf::Text SpeedEdit;

	Models::GameState gameMode {5, true};

	static void CenterText(sf::Text& text, float x, float y);

public:
	ModeSelectionWindow();
	~ModeSelectionWindow()
	{

	}
	// Унаследовано через IWindow
	Models::GameState Update(sf::RenderWindow& window);
	void Draw(sf::RenderWindow& window);
};

