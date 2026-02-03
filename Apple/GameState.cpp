#include "GameState.h"
using namespace Models;
Models::GameState::GameState(unsigned int mode, bool gameover) :
    gameMode(mode), isGameOver(gameover)
{
}
GameState::GameState(unsigned int mode) :
    gameMode(mode), isGameOver(false)
{
}

GameState::GameState() :
    gameMode(0), isGameOver(false)
{
}

bool GameState::hasMode(unsigned int flag) const
{
    return (gameMode & flag) != 0;
}

void GameState::setMode(unsigned int flag, bool enabled)
{
    if (enabled) {
        gameMode |= flag;
    }
    else {
        gameMode &= ~flag;
    }
}
