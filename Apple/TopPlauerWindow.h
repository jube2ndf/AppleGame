#pragma once
#include "IWindow.h"
#include <unordered_map>
#include <random>

class TopPlauerWindow: public IWindow
{
private:
	sf::Font font;
	sf::Text Top;
	sf::Text Exit;
	std::vector<sf::Text> tirList{5};
public:	
	static void insertionSort(std::vector<std::pair<std::string, int>>& arr);
	static std::unordered_map<std::string, int> SeedTopPlayers();
	static std::unordered_map<std::string, int> TopPlayer;

	TopPlauerWindow();
	// Унаследовано через IWindow
	std::unique_ptr<IWindow> UpDate(sf::RenderWindow& window) override;
	void Draw(sf::RenderWindow& window) override;
};

