#pragma once
#include "main.h"
#include "load_tileset.h"
#include "collision.h"

struct Player{
    SDL_Renderer *renderer;
    SDL_Texture *texture;
    SDL_FRect *src_rects;
    struct Entity entity;
    const bool *keystate;
    bool enable_jump;
    bool ground;
    bool jumping;
    float scale;
    int currenttime;
    int previoustime;
};

#define PLAYER_WIDTH 32
#define PLAYER_HEIGHT 32
#define PLAYER_ACCEL (float)2
#define JUMP_ACCEL (float)20
#define JUMP_DECEL (float)2
#define GRAVITY (float)2
#define MAX_SPEED 20

// Add somewhere in your config:
#define PLAYER_MAX_SPEED 300.0f     // px/s, tune to taste
#define PLAYER_FRICTION  2000.0f    // px/s^2, how fast you slow when no input


bool player_new(struct Player **player, SDL_Renderer *renderer);
void player_draw(struct Player *player);
void player_update(struct Player *player, const struct Level *level, float dt);