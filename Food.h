#pragma once
#include "Renderer.h"
#include "Snake.h"

class Food {
public:
    Food(int screenWidth, int screenHeight);
    
    void Respawn(const Snake& snake);
    void Render(Renderer& renderer);
    
    Vector2 GetPosition() const { return mPosition; }

private:
    Vector2 mPosition;
    int mScreenWidth;
    int mScreenHeight;
};
