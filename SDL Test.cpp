#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>
#include <iostream>
#include "Drawing.h"

const int frameRateCap = 60;

int main()
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0) { std::cerr << "SDL Library initialization error: " << SDL_GetError() << "\n"; return -1; }
    SDL_Window* window = SDL_CreateWindow("SDL Test", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, Drawing::windowWidth, Drawing::windowHeight, SDL_WINDOW_SHOWN);
    if (window == nullptr) { std::cerr << "SDL Window Creation Error: " << SDL_GetError() << "\n"; SDL_Quit(); return -2; }
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

    bool running = true;
    SDL_Event event;

    Drawing::ClearBuffer();
    Drawing::DrawInit();
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = false;
        }

        SDL_Texture* frameTexture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, Drawing::windowWidth, Drawing::windowHeight);
        SDL_UpdateTexture(frameTexture, NULL, Drawing::frameBuffer, Drawing::windowWidth * sizeof(uint32_t));

        SDL_RenderClear(renderer);
        SDL_RenderCopy(renderer, frameTexture, NULL, NULL);
        SDL_RenderPresent(renderer);
        SDL_Delay(1.0/frameRateCap*1000);
        SDL_DestroyTexture(frameTexture);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}