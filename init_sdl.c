#include "init_sdl.h"

bool game_init_sdl(struct Game *g){
    if(!SDL_Init(SDL_INIT_VIDEO)){
        SDL_Log("Error initializing video: %s", SDL_GetError());
        return false;
    }

    if(!TTF_Init()){
        SDL_Log("Error initializing TTF: %s", SDL_GetError());
        return false;
    }

    g->window = SDL_CreateWindow("FarFly v0.1", WINDOW_WIDTH, WINDOW_HEIGHT, 0);
    if(!g->window){
        SDL_Log("Error creating window: %s", SDL_GetError());
        return false;
    }

    g->renderer = SDL_CreateRenderer(g->window, NULL);

    if(!g->renderer){
        SDL_Log("Error creating renderer: %s", SDL_GetError());
        return false;
    }

    if(!SDL_SetRenderVSync(g->renderer, 1)){
        SDL_Log("Error enabling vsync for renderer: %s", SDL_GetError());
        return false;
    }

    return true;
}