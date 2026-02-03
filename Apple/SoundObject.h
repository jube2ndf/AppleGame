#pragma once
#include <string>
#include <SFML/Audio.hpp>
#include <map>

class SoundObject
{
protected:
	std::string soundFilePath;
	sf::SoundBuffer buffer;
	sf::Sound player;
public:
	SoundObject(std::string file);
	void Play() const;
	bool IsFinished();
};

