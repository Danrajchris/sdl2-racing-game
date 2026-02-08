#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <iostream>

const int WINDOW_WIDTH = 1280;
const int WINDOW_HEIGHT = 720;

int main(int argc, char* argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "SDL Init Error: " << SDL_GetError() << "\n";
        return 1;
    }

    if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG)) {
        std::cerr << "IMG Init Error: " << IMG_GetError() << "\n";
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow("Car on Track",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    SDL_Texture* track = IMG_LoadTexture(renderer, "monza_gp.png");
    SDL_Texture* sheet = IMG_LoadTexture(renderer, "F1.png");

    if (!track || !sheet) {
        std::cerr << "Texture load error: " << IMG_GetError() << "\n";
        return 1;
    }

    // Define sprite size (adjust to match your cleaned-up sheet)
    const int SPRITE_W = 64;
    const int SPRITE_H = 64;

    // Gold car: column 2, row 1
    SDL_Rect goldSrc = {
      0,
      0,
        SPRITE_W,
        SPRITE_H
    };

    // Position on track
    int carX = 680;
    int carY = 500;

    SDL_Rect dst = {
        carX - SPRITE_W / 2,
        carY - SPRITE_H / 2,
        SPRITE_W,
        SPRITE_H
    };


    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT)
                running = false;
        }

        SDL_RenderClear(renderer);
        SDL_RenderCopy(renderer, track, nullptr, nullptr);

        // Rotate car 90 degrees clockwise
        SDL_RenderCopyEx(renderer, sheet, &goldSrc, &dst, 90.0, nullptr, SDL_FLIP_NONE);

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyTexture(track);
    SDL_DestroyTexture(sheet);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    IMG_Quit();
    SDL_Quit();

    return 0;
}