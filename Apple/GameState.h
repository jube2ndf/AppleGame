#pragma once
namespace Models {
    class GameState
    {
    public:
        unsigned int gameMode;
        bool isGameOver = false;
        int countEatApple = 0;
        GameState(unsigned int mode, bool gameover);

        GameState(unsigned int mode);

        GameState();

        bool hasMode(unsigned int flag) const;

        void setMode(unsigned int flag, bool enabled = true);
    };
}

