#include <stdio.h>

#define SDL_MAIN_HANDLED
#include "SDL2/SDL.h"

typedef uint32_t u32;
typedef int32_t  i32;

int windowWidth = 800;
int windowHeight = 600;

int main() {
    SDL_Init(SDL_INIT_EVERYTHING);

    SDL_Window* window = SDL_CreateWindow(
        NULL,
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED, 
        windowWidth,
        windowHeight,
        0
    );

    if(window == NULL) {
        fprintf(stderr, "Error createing SDL window");
        return -1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, 0);
    if(renderer == NULL) {
        fprintf(stderr, "Error createing SDL renderer");
        return -1;
    }

    u32* colorBuffer = (u32*) malloc(sizeof(u32) * windowWidth * windowHeight);
    SDL_Texture* colorBufferTex = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_ARGB8888,
        SDL_TEXTUREACCESS_STREAMING,
        windowWidth,
        windowHeight
    );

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


        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        for(int i = 0; i < windowWidth * windowHeight; i++) {
            colorBuffer[i] = 0xFFFFFF00;
        }

        SDL_UpdateTexture(
            colorBufferTex,
            NULL,
            colorBuffer,
            (int)(windowWidth * sizeof(u32))
        );
        SDL_RenderCopy(renderer, colorBufferTex, NULL, NULL);

        SDL_RenderPresent(renderer);
    }

    free(colorBuffer);
    SDL_DestroyTexture(colorBufferTex);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}