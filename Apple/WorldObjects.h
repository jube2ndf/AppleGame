#pragma once
#include "InteractiveObject.h"
namespace Models {
	class WorldObjects
	{
	private:
		std::vector<InteractiveObject> items = std::vector<InteractiveObject>();
		int _size;
	public:
		WorldObjects(std::string fileSprite, std::string fileSound, int sizeSprite, int countElement);
		InteractiveObject& operator[](int i);
		void Remove(int index);
		void Draw(RenderWindow& window);
		int Size() const;
	};
}


