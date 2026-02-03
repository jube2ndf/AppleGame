#include "WorldObjects.h"
#include "Settings.h"


using namespace sf;

namespace Models {
	WorldObjects::WorldObjects(std::string fileSprite, std::string fileSound, int sizeSprite, int countElement)
	{
		this->_size = countElement;
		for (int i = 0; i < countElement; i++) {
			this->items.emplace_back(InteractiveObject(fileSprite, fileSound, sizeSprite));
		}
	}

	InteractiveObject& WorldObjects::operator[](int i)
	{
		if (i < 0 || i > items.size()) {
			throw new std::out_of_range("");
		}
		return items[i];
	}

	void WorldObjects::Remove(int index)
	{
		items.erase(items.begin() + index);
		this->_size--;
	}

	

	void WorldObjects::Draw(RenderWindow& window) {
		for (InteractiveObject& item : this->items) {
			item.DrawObject(window);
		}
	}

	int WorldObjects::Size() const
	{
		return this->_size;
	}
}

