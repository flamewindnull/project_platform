#pragma once
#include "game.h"
#include "load_tileset.h"
#include "particles.h"

struct Tile {
    int tile_type;
    bool is_solid;
    bool is_dynamic_text;
    int image_num;
    struct Text *text;
};

struct Text {
    SDL_Renderer *renderer;
    SDL_Texture *texture;
    SDL_FRect rect;
    bool is_hovering;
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
float level_width(struct Level *level);
bool level_new(struct Level **level, SDL_Renderer *renderer);
void level_draw(struct Level *level, float camera);
bool level_load(struct Level *level, SDL_Renderer *renderer);