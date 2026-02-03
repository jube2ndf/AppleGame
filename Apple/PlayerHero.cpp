#include "PlayerHero.h"
#include "Settings.h"
#include <cassert>
namespace Models {
	using namespace sf;

	void PlayerHero::UpSpeed(float value)
	{
		this->playerSpeed += value;
	}

	PlayerHero::PlayerHero()
	{
		this->herotexture = std::make_unique<Texture>();
		playerSpeed = AppleSettings::SPEED_PLAYER;
		vectorPlayerMove = Vector2f(0, 0);
		assert(herotexture->loadFromFile(AppleSettings::ResourcesPath + "Pac_Man.png"));
		herosprite.setTexture(*herotexture);
		herosprite.setPosition(400, 300);
		sf::FloatRect bounds = herosprite.getLocalBounds();
		herosprite.setOrigin(bounds.width / 2, bounds.height / 2);
		sf::FloatRect spriteRect = herosprite.getLocalBounds();
		sf::Vector2f scale = { AppleSettings::PLAYER_SIZE / spriteRect.width,
								AppleSettings::PLAYER_SIZE / spriteRect.height };
		herosprite.setScale(scale);
	}

	void PlayerHero::EatApple()
	{
		playerSpeed += AppleSettings::SPEED_UP_VALUE_PLAYER;
	}

	void PlayerHero::ResetHero()
	{
		playerSpeed = AppleSettings::SPEED_PLAYER;
		herosprite.setPosition(AppleSettings::WINDOW_WIDTH / 2.0f, AppleSettings::WINDOW_HEIGHT / 2.0f);
		vectorPlayerMove = Vector2f(0, 0);
	}

	void PlayerHero::MovePosition(Time LastTime)
	{
		Vector2f moveValue = vectorPlayerMove * playerSpeed * LastTime.asSeconds();
		herosprite.setPosition(herosprite.getPosition() + moveValue);
	}

	void PlayerHero::UpDateSpeed()
	{
		UpSpeed(AppleSettings::SPEED_UP_VALUE_PLAYER);
	}

	void PlayerHero::Stop()
	{
		vectorPlayerMove = { 0,0 };
	}

	void PlayerHero::SetVectorPlayerMove(Vector2f vec, float Rotation)
	{
		vectorPlayerMove = vec;
		herosprite.setRotation(Rotation);
	}

	void PlayerHero::DrowHero(RenderWindow& window)
	{
		window.draw(herosprite);
	}

	sf::FloatRect PlayerHero::GetGlobalBounds()
	{
		return herosprite.getGlobalBounds();
	}

	sf::Vector2f PlayerHero::Position()
	{
		return herosprite.getPosition();
	}

	const sf::Sprite& PlayerHero::GetSprite()
	{
		return herosprite;
	}

}




