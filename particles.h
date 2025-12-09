#pragma once
#include "game.h"

struct Particle{
    float x;
    float y;
    float x_vel;
    float y_vel;
    SDL_Texture *tex;
    SDL_Color colour;
    int lifetime;
    bool active;
};

#define MAX_PARTICLES 200
bool init_particles(struct Particle **particle, SDL_Renderer *renderer);
void process_particles(struct Particle *particle, SDL_FRect *entity_rect);
void destroy_particles(struct Particle *particle);
void draw_particles(struct Particle *particle, SDL_Renderer *renderer);
void update_particles(struct Particle *particle);