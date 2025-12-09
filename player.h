#pragma once
#include "main.h"
#include "load_tileset.h"
#include "collision.h"
#include "level.h"
#include "particles.h"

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
#define PLAYER_ACCEL (float)100
#define JUMP_ACCEL (float)30
#define JUMP_DECEL (float)50
#define GRAVITY (float)400
#define MAX_SPEED 500
#define FALL_VEL 400
#define PLAYER_SPAWN 30

float player_pos(struct Player *player);
bool player_new(struct Player **player, SDL_Renderer *renderer);
void player_draw(struct Player *player, float camera, struct Particle *particle);
void player_update(struct Player *player, const struct Level *level, float dt);