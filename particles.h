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
bool particle_init(struct Particle **particle, SDL_Renderer *renderer);
void particle_process(struct Particle *particle, SDL_FRect *entity_rect);
void destroy_particles(struct Particle *particle);
void particle_draw(struct Particle *particle, SDL_Renderer *renderer, float camera);
void update_particles(struct Particle *particle);