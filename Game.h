#pragma once
#include "Renderer.h"
#include "Snake.h"
#include "Food.h"

class Game {
public:
    Game();
    ~Game();

    bool Initialize();
    void RunLoop();
    void Shutdown();

private:
    void ProcessInput();
    void UpdateGame();
    void GenerateOutput(float fraction);

    Renderer mRenderer;
    Snake mSnake;
    Food mFood;
    bool mIsRunning;
    int mScore;
    Uint32 mTicksCount;
    float mAccumulator;
};
