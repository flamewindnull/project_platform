#pragma once
#include "game.h"
#include "load_tileset.h"

struct Tile {
    int tile_type;
    bool is_solid;
    int image_num;
};


struct Level {
    SDL_Texture *tileset;
    SDL_FRect *rects;
    SDL_Renderer *renderer;
    struct Tile *tiles;
    int rows;
    int columns;
    int scale;
    float piece_size;
};

bool level_new(struct Level **level, SDL_Renderer *renderer);
void level_draw(struct Level *level);
bool level_load(struct Level *level);