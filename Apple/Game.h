#pragma once
#include "PlayerHero.h"
#include "WorldObjects.h"
#include "GameState.h"
namespace Models {
	class GameApple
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

	public:
		GameApple();
		GameApple(int mode);
		GameApple(GameState game);

		void ReStartGame();
		bool Update(RenderWindow& window);
		void Draw(RenderWindow& window);
	};
}


