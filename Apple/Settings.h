#pragma once
#include <string>

namespace AppleSettings {
	const int         WINDOW_WIDTH  = 800;
	const int         WINDOW_HEIGHT = 600;

	const std::string ResourcesPath = "Resources\\";
	const std::string ResourcesSoundPath = "Resources\\Sounds\\";

	const float       SPEED_PLAYER			= 100.f;         // speed pxl per second
	const float       SPEED_UP_VALUE_PLAYER = 10.f;
	const int         PLAYER_SIZE			= 25;
	
	const int         COUNT_APLLES  = 10;
	const int         APPLE_SIZE    = 25;

	const int         COUNT_ROCK = 10;
	const int         ROCK_SIZE  = 25;

	// ‘лаги дл€ режимов игры (используем степени двойки)
	enum GameModeFlags {
		MODE_APPLES_20 = 1 << 0,       // 00001 - 20 €блок
		MODE_APPLES_50 = 1 << 1,       // 00010 - 50 €блок
		MODE_CHANGED_SPEED = 1 << 2,   // 00100 - изменение скорости
		MODE_INFINITE_APPLES = 1 << 3, // 01000 - бесконечные €блоки
	};
	const int GAME_MODE_1 = MODE_APPLES_20 | MODE_CHANGED_SPEED;
	const int GAME_MODE_2 = MODE_APPLES_20;
	const int GAME_MODE_3 = MODE_APPLES_50 | MODE_CHANGED_SPEED;
}
