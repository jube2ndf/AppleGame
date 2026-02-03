#pragma once
#include <SFML/Graphics.hpp>
namespace Models {
	using namespace sf;
	class GameObject
	{
	protected:
		std::shared_ptr<sf::Texture> _appleTexture = nullptr;
		Sprite _appleSprite;
		Vector2f _applePosition;

		void LoadTexture(std::string file);

	public:
		GameObject(std::string file);
		GameObject(std::string file, int spriteSize);
		GameObject(std::string file, int spriteSize, Vector2f position);

		void setPosition(Vector2f newPosition);
		const Sprite& GetObjectSprite();
		void DrawObject(RenderWindow& win);
	};
}


