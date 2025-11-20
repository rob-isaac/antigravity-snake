#pragma once
#include <deque>
#include "Renderer.h"

struct Vector2 {
    int x, y;
};

class Snake {
public:
    Snake(int startX, int startY);
    
    void Update();
    void Render(Renderer& renderer);
    
    void SetDirection(int x, int y);
    Vector2 GetHead() const { return mBody.front(); }
    bool CheckCollision() const;
    void Grow();
    
    const std::deque<Vector2>& GetBody() const { return mBody; }

    // For interpolation
    void Render(Renderer& renderer, float fraction);

private:
    std::deque<Vector2> mBody;
    Vector2 mDirection;
    std::deque<Vector2> mInputQueue;
    bool mGrew;
    Vector2 mPoppedTail; // For interpolation
};
