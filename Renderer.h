#pragma once
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <string>

class Renderer {
public:
    Renderer();
    ~Renderer();

    bool Initialize();
    void Shutdown();

    void Clear();
    void Present();

    void DrawRect(int x, int y, int w, int h, int r, int g, int b, int a = 255);
    void DrawCircle(int cx, int cy, int radius, int r, int g, int b, int a = 255);
    void DrawText(const std::string& text, int x, int y, int fontSize, int r, int g, int b);

    int GetScreenWidth() const { return mScreenWidth; }
    int GetScreenHeight() const { return mScreenHeight; }

private:
    SDL_Window* mWindow;
    SDL_Renderer* mRenderer;
    TTF_Font* mFont;

    const int mScreenWidth = 800;
    const int mScreenHeight = 600;
};
