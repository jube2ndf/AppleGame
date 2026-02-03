#include "GameObject.h"
#include <cassert>


void Models::GameObject::LoadTexture(std::string file)
{
	this->_appleTexture = std::make_unique<sf::Texture>();
	assert(this->_appleTexture->loadFromFile(file));
}

Models::GameObject::GameObject(std::string file)
{
	LoadTexture(file);
}

Models::GameObject::GameObject(std::string file, int spriteSize): GameObject(file)
{
	this->_appleSprite.setTexture(*(this->_appleTexture));
	sf::FloatRect spriteRect = this->_appleSprite.getLocalBounds();
	this->_appleSprite.setScale({ spriteSize / spriteRect.width,
						spriteSize / spriteRect.height });
}

Models::GameObject::GameObject(std::string file, int spriteSize, Vector2f position)
	: GameObject(file, spriteSize)
{
	this->_appleSprite.setPosition(position);
}

void Models::GameObject::setPosition(Vector2f newPosition)
{
	this->_appleSprite.setPosition(newPosition);
}

const sf::Sprite& Models::GameObject::GetObjectSprite()
{
	return this->_appleSprite;
}

void Models::GameObject::DrawObject(RenderWindow& win)
{
	win.draw(this->_appleSprite);
}

