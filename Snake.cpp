#include "Snake.h"
#include <cmath>
#include <algorithm>

static const int TILE_SIZE = 20;

Snake::Snake(int startX, int startY) : mDirection({1, 0}), mGrew(false) {
    mBody.push_back({startX, startY});
    mBody.push_back({startX - 1, startY});
    mBody.push_back({startX - 2, startY});
    mPoppedTail = {startX - 2, startY};
}

void Snake::Update() {
    if (!mInputQueue.empty()) {
        mDirection = mInputQueue.front();
        mInputQueue.pop_front();
    }

    Vector2 newHead = mBody.front();
    newHead.x += mDirection.x;
    newHead.y += mDirection.y;

    mBody.push_front(newHead);

    if (!mGrew) {
        mPoppedTail = mBody.back();
        mBody.pop_back();
    } else {
        mPoppedTail = mBody.back(); // If grew, tail stays same, but for algo consistency we can use back
        mGrew = false;
    }
}

void Snake::Render(Renderer& renderer) {
    Render(renderer, 0.0f);
}

void Snake::Render(Renderer& renderer, float fraction) {
    if (mBody.empty()) return;

    auto gridToScreen = [](float val) {
        return static_cast<int>(val * TILE_SIZE + TILE_SIZE / 2);
    };

    auto drawSegment = [&](float x1, float y1, float x2, float y2) {
        int sx1 = gridToScreen(x1);
        int sy1 = gridToScreen(y1);
        int sx2 = gridToScreen(x2);
        int sy2 = gridToScreen(y2);
        int r = TILE_SIZE / 2;
        
        if (std::abs(sx1 - sx2) < 1 && std::abs(sy1 - sy2) < 1) return;

        if (std::abs(sx1 - sx2) > std::abs(sy1 - sy2)) { // Horizontal
            int x = std::min(sx1, sx2);
            int y = sy1 - r;
            int w = std::abs(sx1 - sx2);
            int h = TILE_SIZE;
            renderer.DrawRect(x, y, w, h, 0, 255, 0);
        } else { // Vertical
            int x = sx1 - r;
            int y = std::min(sy1, sy2);
            int w = TILE_SIZE;
            int h = std::abs(sy1 - sy2);
            renderer.DrawRect(x, y, w, h, 0, 255, 0);
        }
    };

    // 1. Head
    Vector2 headCurrent = mBody[0];
    Vector2 headPrev = (mBody.size() > 1) ? mBody[1] : headCurrent;
    
    float headX = headPrev.x + (headCurrent.x - headPrev.x) * fraction;
    float headY = headPrev.y + (headCurrent.y - headPrev.y) * fraction;
    
    renderer.DrawCircle(gridToScreen(headX), gridToScreen(headY), TILE_SIZE / 2, 0, 255, 0);
    
    if (mBody.size() > 1) {
        drawSegment(headX, headY, headPrev.x, headPrev.y);
    }

    // 2. Body Joints
    for (size_t i = 1; i < mBody.size(); ++i) {
        renderer.DrawCircle(gridToScreen(mBody[i].x), gridToScreen(mBody[i].y), TILE_SIZE / 2, 0, 255, 0);
        
        if (i < mBody.size() - 1) {
            drawSegment(mBody[i].x, mBody[i].y, mBody[i+1].x, mBody[i+1].y);
        }
    }

    // 3. Tail
    Vector2 tailCurrent = mBody.back();
    Vector2 tailPrev = mPoppedTail;
    
    float tailX = tailPrev.x + (tailCurrent.x - tailPrev.x) * fraction;
    float tailY = tailPrev.y + (tailCurrent.y - tailPrev.y) * fraction;
    
    drawSegment(mBody.back().x, mBody.back().y, tailX, tailY);
    renderer.DrawCircle(gridToScreen(tailX), gridToScreen(tailY), TILE_SIZE / 2, 0, 255, 0);
}

void Snake::SetDirection(int x, int y) {
    Vector2 targetDir = {x, y};
    Vector2 lastPendingDir = mInputQueue.empty() ? mDirection : mInputQueue.back();

    // Prevent reversing direction
    if (targetDir.x == -lastPendingDir.x && targetDir.y == -lastPendingDir.y) return;
    
    // Prevent duplicate directions (optional but good)
    if (targetDir.x == lastPendingDir.x && targetDir.y == lastPendingDir.y) return;

    if (mInputQueue.size() < 2) {
        mInputQueue.push_back(targetDir);
    }
}

bool Snake::CheckCollision() const {
    const Vector2& head = mBody.front();
    
    // Self collision
    for (size_t i = 1; i < mBody.size(); ++i) {
        if (head.x == mBody[i].x && head.y == mBody[i].y) {
            return true;
        }
    }
    return false;
}

void Snake::Grow() {
    mGrew = true;
}
