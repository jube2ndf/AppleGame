#pragma once
#include <SFML/Graphics.hpp>
#include "GameObject.h"
#include "SoundObject.h"

namespace Models {
	using namespace sf;
	class InteractiveObject : public Models::GameObject, public SoundObject
	{
	private:
		
	public:
		InteractiveObject(std::string fileSprite, std::string fileSound, int sizeSprite);
		InteractiveObject(std::string fileSprite, std::string fileSound, int sizeSprite, Vector2f position);
	};
}


