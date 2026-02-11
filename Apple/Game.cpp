#include "Game.h"
#include <iostream>
#include "Settings.h"
#include "ModeSelectionWindow.h"
#include "MainMenu.h"
#include "TopPlauerWindow.h"


namespace Models {

	enum class DirectionGame
	{
		Left,
		Right,
		Up,
		Down,
		Empty
	};

	
	std::map<DirectionGame, const Vector2f> MovementDictionary{
	std::pair<DirectionGame, Vector2f>{DirectionGame::Down, Vector2f{0,1}},
	{DirectionGame::Up, Vector2f{0,-1}},
	{DirectionGame::Left, Vector2f{-1, 0}},
	{DirectionGame::Right, Vector2f{1,0}},
	{DirectionGame::Empty, Vector2f{0,0}}
	};

	std::map<DirectionGame, float> MovementToAngleDictionary{
			std::pair<DirectionGame, float>{DirectionGame::Down, 90.0f},
			{DirectionGame::Up, -90.0f},
			{DirectionGame::Left, 180.0f},
			{DirectionGame::Right, 0.0f},
			{DirectionGame::Empty, 0.0f}
	};

	std::map < Keyboard::Key, DirectionGame > ControlMovementDictionary{
		std::pair<Keyboard::Key, DirectionGame>{Keyboard::S,  DirectionGame::Down},
		{ Keyboard::W,  DirectionGame::Up },
		{ Keyboard::A, DirectionGame::Left },
		{ Keyboard::D, DirectionGame::Right }
	};

	bool static checkCollision(const Sprite& sprite1, const Sprite& sprite2) {
		FloatRect bounds1 = sprite1.getGlobalBounds();
		FloatRect bounds2 = sprite2.getGlobalBounds();

		if (!bounds1.intersects(bounds2)) {
			return false;
		}

		return true;
	}

	static Vector2f generateXY(float spriteSize) {
		float x = static_cast<float>(rand()) / RAND_MAX *
			(AppleSettings::WINDOW_WIDTH - spriteSize * 2) + spriteSize;
		float y = static_cast<float>(rand()) / RAND_MAX *
			(AppleSettings::WINDOW_HEIGHT - spriteSize * 2) + spriteSize;
		return Vector2f(x, y);
	}


	static bool checkCollision(const Sprite& sprite, WorldObjects &list) {
		bool flagCollisionRock = false;
		for (int iter = 0; iter < list.Size(); iter++) {
			if (checkCollision(sprite, list.operator[](iter).GetObjectSprite())) {
				return true;
			}
		}
		return false;
	}


	
	void GameApple::UpDateRecord()
	{
		if (!TopPlauerWindow::TopPlayer.contains("Player")) {
			TopPlauerWindow::TopPlayer["Player"] = this->state.countEatApple;
		}
		else if(TopPlauerWindow::TopPlayer["Player"] < this->state.countEatApple){
			TopPlauerWindow::TopPlayer["Player"] = this->state.countEatApple;
		}
	}

	GameApple::GameApple(): GameApple(0)
	{
	}

	GameApple::GameApple(int mode): GameApple(GameState(mode))
	{

	}

	GameApple::GameApple(GameState game)
	{
		if (!font.loadFromFile(AppleSettings::ResourcesPath + "arial.ttf")) {
			std::cout << "Cannot find arial.ttf! Place font file in project folder." << std::endl;
		}
		if (game.hasMode(AppleSettings::GameModeFlags::MODE_APPLES_20)) {
			this->_apples = std::make_unique<WorldObjects>(
						AppleSettings::ResourcesPath + "Apple.png",
						AppleSettings::ResourcesSoundPath + "AppleEat.ogg", 
						AppleSettings::APPLE_SIZE,
						20
					);
		}
		else if(game.hasMode(AppleSettings::GameModeFlags::MODE_APPLES_50)){
			this->_apples = std::make_unique<WorldObjects>(
				AppleSettings::ResourcesPath + "Apple.png",
				AppleSettings::ResourcesSoundPath + "AppleEat.ogg",
				AppleSettings::APPLE_SIZE,
				50
			);
		}
		
		this->_rocks = std::make_unique<WorldObjects>(
			AppleSettings::ResourcesPath + "Rock.png",
			AppleSettings::ResourcesSoundPath + "Death.ogg",
			AppleSettings::ROCK_SIZE,
			AppleSettings::COUNT_ROCK
		);
		this->hero = PlayerHero();

		this->textEndGame.setStyle(Text::Bold);
		this->counter.setFont(font);
		this->textEndGame.setFont(font);

		this->counter.setCharacterSize(25);
		this->counter.setPosition(0, 0);

		this->textEndGame.setCharacterSize(50);
		this->state = game;
		GameApple::ReStartGame();
	}

	void GameApple::ReStartGame()
	{
		hero.ResetHero();
		for (int i = 0; i < this->_rocks.get()->Size(); i++) {
			this->_rocks.get()->operator[](i).setPosition(generateXY(AppleSettings::ROCK_SIZE));
		}
		for (int i = 0; i < this->_apples.get()->Size(); i++) {
			bool flagCollisionRock = false;
			this->_apples.get()->operator[](i).setPosition(generateXY(AppleSettings::APPLE_SIZE));
			do {
				flagCollisionRock = false;
				if (checkCollision(this->_apples.get()->operator[](i).GetObjectSprite(), (*_rocks))) {
					flagCollisionRock = true;
					this->_apples.get()->operator[](i).setPosition(generateXY(AppleSettings::APPLE_SIZE));
				}
			} while (flagCollisionRock);
		}
		this->state.isGameOver = false;
		this->state.countEatApple = 0;
	}

	std::unique_ptr<IWindow> GameApple::UpDate(RenderWindow& window)
	{
		Event event;
		FloatRect global = hero.GetGlobalBounds();
		if (this->state.isGameOver == false
			&& (hero.Position().x + global.width / 2 > AppleSettings::WINDOW_WIDTH
				|| hero.Position().y + global.height / 2 > AppleSettings::WINDOW_HEIGHT
				|| hero.Position().x - global.width / 2 < 0
				|| hero.Position().y - global.height / 2 < 0)) {
			this->state.isGameOver = true;
			hero.Stop();
		}

		while (window.pollEvent(event)) {
			if (event.type == Event::Closed)
			{
				this->UpDateRecord();
				window.close();
			}
			if(Keyboard::isKeyPressed(Keyboard::Escape)) {
				this->UpDateRecord();
				return std::make_unique<ModeSelectionWindow>();
			}
			else if (event.type == Event::KeyPressed
				&& ControlMovementDictionary.count(event.key.code) != 0) {
				DirectionGame move = ControlMovementDictionary[event.key.code];
				hero.SetVectorPlayerMove(MovementDictionary[move], MovementToAngleDictionary[move]);
			}
			else if (this->state.isGameOver == true
				&& event.type == Event::KeyPressed
				&& event.key.code == Keyboard::Space)
			{
				this->ReStartGame();
				this->UpDateRecord();
				return nullptr;
			}
		}

		if (!this->state.isGameOver) {

			hero.MovePosition(LastTime);

			for (int i = 0; i < this->_apples.get()->Size(); i++) {
				if (checkCollision(hero.GetSprite(), this->_apples.get()->operator[](i).GetObjectSprite())) {
					if (this->state.hasMode(AppleSettings::MODE_CHANGED_SPEED)) {
						this->hero.UpDateSpeed();
					}
					this->_apples.get()->operator[](i).Play();
					if (this->state.hasMode(AppleSettings::MODE_INFINITE_APPLES)) {
						this->_apples.get()->operator[](i).setPosition(generateXY(AppleSettings::APPLE_SIZE));
					}
					else {
						this->_apples.get()->Remove(i);
					}
					++this->state.countEatApple;
				}
			}
			if (this->_apples.get()->Size() == 0) {
				hero.Stop();
				this->state.isGameOver = true;
			}

			for (int i = 0; i < this->_rocks.get()->Size(); i++) {
				if (checkCollision(hero.GetSprite(), this->_rocks.get()->operator[](i).GetObjectSprite())) {
					this->state.isGameOver = true;
					this->_rocks.get()->operator[](i).Play();
					this->hero.Stop();
				}
			}
		}
		return nullptr;
	}

	void GameApple::Draw(RenderWindow& window)
	{
		textEndGame.setPosition(
			(window.getSize().x - textEndGame.getLocalBounds().width) / 2,
			(window.getSize().y - textEndGame.getLocalBounds().height) / 2
		);
		
		this->_rocks->Draw(window);
		this->_apples->Draw(window);
		
		hero.DrowHero(window);
		counter.setString("Press ESC to exit. Score: " + std::to_string(this->state.countEatApple));
		window.draw(counter);
		if (this->state.isGameOver)
		{
			if(_apples.get()->Size() != 0) {
				this->textEndGame.setString("Game Over! \n Press Spase to restart");
				Color colorGameOverText = (int)LastTime.asMicroseconds() % 2 == 0 ? Color::Red : Color::Yellow;
				textEndGame.setFillColor(colorGameOverText);
				window.draw(textEndGame);
			}else {
				this->textEndGame.setString("You won! \n Press Spase to restart");
				Color colorGameOverText = (int)LastTime.asMicroseconds() % 2 == 0 ? Color::Green : Color::Red;
				textEndGame.setFillColor(colorGameOverText);
				window.draw(textEndGame);
			} 
		}
		LastTime = clock.restart();
	}
	bool GameApple::GameOver()
	{
		return this->state.isGameOver;
	}
}
