#pragma once
#include "PlayerHero.h"
#include "WorldObjects.h"
#include "GameState.h"
#include "IWindow.h"
namespace Models {
	class GameApple: public IWindow
	{
	private:
		/// <summary>
		/// Game Interactive objects
		/// </summary>
		std::unique_ptr<WorldObjects> _apples;
		std::unique_ptr<WorldObjects> _rocks;
		PlayerHero hero;

		/// <summary>
		/// Game state
		/// </summary>
		GameState state;
		Clock clock;
		Time LastTime = clock.restart();

		/// <summary>
		/// Window game text
		/// </summary>
		Font font;
		Text textEndGame;
		Text counter;

		void UpDateRecord();

	public:
		GameApple();
		GameApple(int mode);
		GameApple(GameState game);

		void ReStartGame();
		std::unique_ptr<IWindow> UpDate(sf::RenderWindow& window) override;
		void Draw(sf::RenderWindow& window) override;
		bool GameOver();
	};
}


