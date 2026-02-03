#include "InteractiveObject.h"
#include "Settings.h"



Models::InteractiveObject::InteractiveObject(std::string fileSprite, std::string fileSound, int sizeSprite)
	: GameObject(fileSprite, sizeSprite),
	SoundObject(fileSound)
{
}

Models::InteractiveObject::InteractiveObject(std::string fileSprite, std::string fileSound, int sizeSprite, Vector2f position)
	: GameObject(fileSprite, sizeSprite, position),
	SoundObject(fileSound)
{
}
