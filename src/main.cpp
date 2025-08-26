#include <stdio.h>

#define SDL_MAIN_HANDLED
#include "SDL2/SDL.h"

int main() {
    SDL_Init(SDL_INIT_EVERYTHING);

    SDL_Window* window = SDL_CreateWindow(NULL, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 800, 600, 0);
    if(window == NULL) {
        fprintf(stderr, "Error createing SDL window");
        return -1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, 0);
    if(renderer == NULL) {
        fprintf(stderr, "Error createing SDL renderer");
        return -1;
    }

    bool running = true;
    SDL_Event event;

    while(running) {
        SDL_PollEvent(&event);

        switch(event.type) {

        case SDL_QUIT:
            running = false;
        break;

        case SDL_KEYDOWN:
            if(event.key.keysym.sym == SDLK_ESCAPE) {
                running = false;
            }
        break;
        }


        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        SDL_RenderClear(renderer);

        SDL_RenderPresent(renderer);
    }


    return 0;
}