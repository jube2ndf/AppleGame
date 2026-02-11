#pragma once
#include <SFML/Graphics.hpp>
#include "IWindow.h"

class MainMenu: public IWindow
{
protected:
	sf::Font font;

	sf::Text StartGame;
	sf::Text TopPlayers;
	sf::Text Exit;

public:
	MainMenu();
	std::unique_ptr<IWindow> IWindow::UpDate(sf::RenderWindow& window) override;
	void IWindow::Draw(sf::RenderWindow& window) override;
};

