#include "Renderer.h"
#include <iostream>
#include <cmath>

Renderer::Renderer() : mWindow(nullptr), mRenderer(nullptr), mFont(nullptr) {}

Renderer::~Renderer() {
    Shutdown();
}

bool Renderer::Initialize() {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "SDL_Init Error: " << SDL_GetError() << std::endl;
        return false;
    }

    if (TTF_Init() != 0) {
        std::cerr << "TTF_Init Error: " << TTF_GetError() << std::endl;
        return false;
    }

    mWindow = SDL_CreateWindow("Snake Game", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                               mScreenWidth, mScreenHeight, SDL_WINDOW_SHOWN);
    if (!mWindow) {
        std::cerr << "SDL_CreateWindow Error: " << SDL_GetError() << std::endl;
        return false;
    }

    mRenderer = SDL_CreateRenderer(mWindow, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!mRenderer) {
        std::cerr << "SDL_CreateRenderer Error: " << SDL_GetError() << std::endl;
        return false;
    }

    return true;
}

void Renderer::Shutdown() {
    if (mFont) {
        TTF_CloseFont(mFont);
        mFont = nullptr;
    }
    if (mRenderer) {
        SDL_DestroyRenderer(mRenderer);
        mRenderer = nullptr;
    }
    if (mWindow) {
        SDL_DestroyWindow(mWindow);
        mWindow = nullptr;
    }
    TTF_Quit();
    SDL_Quit();
}

void Renderer::Clear() {
    SDL_SetRenderDrawColor(mRenderer, 0, 0, 0, 255);
    SDL_RenderClear(mRenderer);
}

void Renderer::Present() {
    SDL_RenderPresent(mRenderer);
}

void Renderer::DrawRect(int x, int y, int w, int h, int r, int g, int b, int a) {
    SDL_Rect rect = {x, y, w, h};
    SDL_SetRenderDrawColor(mRenderer, r, g, b, a);
    SDL_RenderFillRect(mRenderer, &rect);
}

void Renderer::DrawCircle(int cx, int cy, int radius, int r, int g, int b, int a) {
    SDL_SetRenderDrawColor(mRenderer, r, g, b, a);
    for (int dy = -radius; dy <= radius; dy++) {
        int dx = static_cast<int>(std::sqrt(radius * radius - dy * dy));
        SDL_RenderDrawLine(mRenderer, cx - dx, cy + dy, cx + dx, cy + dy);
    }
}

void Renderer::DrawText(const std::string& text, int x, int y, int fontSize, int r, int g, int b) {
    // Note: In a real app, you'd cache fonts. For simplicity, we might open/close or just keep one open.
    // Let's assume we load a default font if not loaded, or fail gracefully.
    // For this simple example, let's try to load a system font or just skip if no font.
    // Actually, let's try to load a font in Initialize if we can find one, or just not draw text if we can't.
    // Since we don't have a guaranteed font path, we might need to ask the user or look in common places.
    // For now, I'll skip text implementation details to avoid crashing on missing font, 
    // or I'll try a common path like /usr/share/fonts/truetype/dejavu/DejaVuSans.ttf
    
    static bool fontLoaded = false;
    if (!mFont && !fontLoaded) {
        mFont = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", fontSize);
        if (!mFont) {
             // Try another common one
             mFont = TTF_OpenFont("/usr/share/fonts/truetype/freefont/FreeSans.ttf", fontSize);
        }
        fontLoaded = true;
    }

    if (!mFont) return;

    SDL_Color color = {static_cast<Uint8>(r), static_cast<Uint8>(g), static_cast<Uint8>(b), 255};
    SDL_Surface* surface = TTF_RenderText_Solid(mFont, text.c_str(), color);
    if (surface) {
        SDL_Texture* texture = SDL_CreateTextureFromSurface(mRenderer, surface);
        if (texture) {
            SDL_Rect destRect = {x, y, surface->w, surface->h};
            SDL_RenderCopy(mRenderer, texture, nullptr, &destRect);
            SDL_DestroyTexture(texture);
        }
        SDL_FreeSurface(surface);
    }
}
