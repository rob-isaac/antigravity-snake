#include "Food.h"
#include <cstdlib>
#include <ctime>

static const int TILE_SIZE = 20;

Food::Food(int screenWidth, int screenHeight) 
    : mScreenWidth(screenWidth), mScreenHeight(screenHeight) {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    mPosition = {0, 0}; // Will be set by Respawn
}

void Food::Respawn(const Snake& snake) {
    bool onSnake = true;
    while (onSnake) {
        // Grid dimensions
        int gridW = mScreenWidth / TILE_SIZE;
        int gridH = mScreenHeight / TILE_SIZE;
        
        mPosition.x = std::rand() % gridW;
        mPosition.y = std::rand() % gridH;
        
        onSnake = false;
        for (const auto& segment : snake.GetBody()) {
            if (segment.x == mPosition.x && segment.y == mPosition.y) {
                onSnake = true;
                break;
            }
        }
    }
}

void Food::Render(Renderer& renderer) {
    renderer.DrawRect(mPosition.x * TILE_SIZE, mPosition.y * TILE_SIZE, TILE_SIZE, TILE_SIZE, 255, 0, 0);
}
