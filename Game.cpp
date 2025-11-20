#include "Game.h"
#include <string>

static const int TILE_SIZE = 20;

Game::Game() : mSnake(10, 10), mFood(800, 600), mIsRunning(true), mScore(0), mTicksCount(0), mAccumulator(100.0f) {}

Game::~Game() {}

bool Game::Initialize() {
    if (!mRenderer.Initialize()) {
        return false;
    }
    mFood.Respawn(mSnake);
    mTicksCount = SDL_GetTicks();
    return true;
}

void Game::RunLoop() {
    const float STEP_TIME = 100.0f; // 100ms per step (10 FPS logic)

    while (mIsRunning) {
        ProcessInput();

        Uint32 currentTicks = SDL_GetTicks();
        float deltaTime = static_cast<float>(currentTicks - mTicksCount);

        mTicksCount = currentTicks;

        // Cap deltaTime to avoid spiral of death if game lags
        if (deltaTime > 250.0f) deltaTime = 250.0f;

        mAccumulator += deltaTime;

        while (mAccumulator >= STEP_TIME) {
            UpdateGame();
            mAccumulator -= STEP_TIME;
        }

        float fraction = mAccumulator / STEP_TIME;
        GenerateOutput(fraction);
    }
}

void Game::Shutdown() {
    mRenderer.Shutdown();
}

void Game::ProcessInput() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_QUIT:
                mIsRunning = false;
                break;
            case SDL_KEYDOWN:
                switch (event.key.keysym.sym) {
                    case SDLK_ESCAPE:
                        mIsRunning = false;
                        break;
                    case SDLK_w:
                    case SDLK_UP:
                        mSnake.SetDirection(0, -1);
                        break;
                    case SDLK_s:
                    case SDLK_DOWN:
                        mSnake.SetDirection(0, 1);
                        break;
                    case SDLK_a:
                    case SDLK_LEFT:
                        mSnake.SetDirection(-1, 0);
                        break;
                    case SDLK_d:
                    case SDLK_RIGHT:
                        mSnake.SetDirection(1, 0);
                        break;
                }
                break;
        }
    }
}

void Game::UpdateGame() {
    mSnake.Update();

    // Check Wall Collision
    Vector2 head = mSnake.GetHead();
    int gridW = mRenderer.GetScreenWidth() / TILE_SIZE;
    int gridH = mRenderer.GetScreenHeight() / TILE_SIZE;

    if (head.x < 0 || head.x >= gridW || head.y < 0 || head.y >= gridH) {
        mIsRunning = false; // Game Over
    }

    // Check Self Collision
    if (mSnake.CheckCollision()) {
        mIsRunning = false;
    }

    // Check Food Collision
    Vector2 foodPos = mFood.GetPosition();
    if (head.x == foodPos.x && head.y == foodPos.y) {
        mSnake.Grow();
        mScore += 10;
        mFood.Respawn(mSnake);
    }
}

void Game::GenerateOutput(float fraction) {
    mRenderer.Clear();
    
    mFood.Render(mRenderer);
    mSnake.Render(mRenderer, fraction);
    
    // Draw Score
    std::string scoreText = "Score: " + std::to_string(mScore);
    mRenderer.DrawText(scoreText, 10, 10, 24, 255, 255, 255);

    mRenderer.Present();
}
