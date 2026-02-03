#pragma once
#include <SFML/Graphics.hpp>

namespace Models{

	using namespace sf;
	
	class PlayerHero
	{
	private:
		std::unique_ptr<Texture> herotexture;
		Sprite herosprite;
		float playerSpeed;
		Vector2f vectorPlayerMove;
		
		void UpSpeed(float value);
	public:
		
		PlayerHero();
		void EatApple();
		void ResetHero();
		void MovePosition(Time LastTime);
		void UpDateSpeed();
		void Stop();
		void SetVectorPlayerMove(Vector2f vec, float Rotation);
		void DrowHero(RenderWindow& window);
		FloatRect GetGlobalBounds();
		Vector2f Position();
		const Sprite& GetSprite();
	};
}



