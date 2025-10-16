#pragma once
#include "main.h"
#include "init_sdl.h"
#include "level.h"
#include "player.h"
#include "fps.h"

struct Game{
    SDL_Window *window;
    SDL_Texture *background;
    SDL_Renderer *renderer;
    bool is_running;
    struct Level *l;
    struct Player *p;
    struct Fps *fps;
    SDL_Event event;
    float dt;
};

bool game_new(struct Game **game);
void game_free(struct Game **game);
bool game_run(struct Game *g);
