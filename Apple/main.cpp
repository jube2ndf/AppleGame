#include <SFML/Graphics.hpp>
#include "Settings.h"
#include "Game.h"
#include "ModeSelectionWindow.h"
using namespace sf;


int main() {
	srand((int)time(0));
	RenderWindow window(VideoMode(AppleSettings::WINDOW_WIDTH, AppleSettings::WINDOW_HEIGHT), 
						"AppleGame", 
						Style::Default);
	ModeSelectionWindow menu = ModeSelectionWindow();
	while (window.isOpen()) {
		Models::GameState mode = menu.Update(window);
		if (!mode.isGameOver) {
			Models::GameApple game = Models::GameApple::GameApple(mode);
			do
			{
				window.clear(Color::Green);
				game.Draw(window);
				window.display();
			} while (game.Update(window));
		}
		
		window.clear(Color::Green);
		menu.Draw(window);
		window.display();
	}
	return 0;
}