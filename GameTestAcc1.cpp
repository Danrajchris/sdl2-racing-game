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
    SDL_Texture* carTex = IMG_LoadTexture(renderer, "sprites/F1.png");


    if (!track || !carTex) {
        std::cout << "Texture load error\n";
        return 1;
    }

    // Car state
    float carX = 680;
    float carY = 510;
    float speed = 0.0f;
    float angle = 0.0f; 
    
    const float ACCEL = 0.2f;
    const float BRAKE = 0.3f;
    const float MAX_SPEED = 3.0f;
    const float FRICTION = 0.02f;
    
    bool running = true;
    SDL_Event e;

    Uint32 lastTime = SDL_GetTicks();


    while (running) {


        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT)
                running = false;
        }

         Uint32 now = SDL_GetTicks();
         float delta = (now - lastTime) / 1000.0f;   // convert ms → seconds
         lastTime = now;


        const Uint8* keys = SDL_GetKeyboardState(NULL);

        // ACCELERATE (A key)
        if (keys[SDL_SCANCODE_A]) {
            speed += ACCEL;
            if (speed > MAX_SPEED)
                speed = MAX_SPEED;
        }

        // BRAKE / REVERSE (S key)
        if (keys[SDL_SCANCODE_S]) {
            speed -= BRAKE;
            if (speed < -MAX_SPEED / 2)
                speed = -MAX_SPEED / 2; // reverse slower
        }
        // Steering only works when moving
        if (fabs(speed) > 0.05f) {
            if (keys[SDL_SCANCODE_LEFT]) {
                angle -= 120.0f * delta;   // degrees per second
            }
            if (keys[SDL_SCANCODE_RIGHT]) {
                angle += 120.0f * delta;
            }
        }


        // FRICTION (when no keys pressed)
        if (!keys[SDL_SCANCODE_A] && !keys[SDL_SCANCODE_S]) {
            if (speed > 0) speed -= FRICTION;
            if (speed < 0) speed += FRICTION;
            if (fabs(speed) < 0.01f) speed = 0;
        }

        // MOVE CAR 
        // MOVEMENT (frame‑independent)
        // --- MOVEMENT ---
        float rad = angle * (3.14159f / 180.0f);

        carX += cos(rad) * speed * delta * 60.0f;
        carY += sin(rad) * speed * delta * 60.0f;

        SDL_Rect dst = { (int)(carX - 32), (int)(carY - 32), 64, 64 };
        
        // RENDER
        SDL_RenderClear(renderer);
        SDL_RenderCopy(renderer, track, NULL, NULL);
        SDL_RenderCopyEx(renderer, carTex, NULL, &dst, angle + 90.0f, NULL, SDL_FLIP_NONE);
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyTexture(track);
    SDL_DestroyTexture(carTex);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    IMG_Quit();
    SDL_Quit();
    return 0;
}