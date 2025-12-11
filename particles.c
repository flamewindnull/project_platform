#include "particles.h"

bool particle_init(struct Particle **particle, SDL_Renderer *renderer){
    *particle = calloc(MAX_PARTICLES, sizeof(struct Particle));
    if(!*particle){
        fprintf(stderr, "Error calloc particles.\n");
        return false;
    }

    SDL_Texture *temp_tex = IMG_LoadTexture(renderer, "assets/particle_image.png");
    for(int x=0; x<MAX_PARTICLES; x++){
        (*particle)[x].tex = temp_tex;
        (*particle)[x].active = false;
    }
    return true;
}

void spawn_particles(struct Particle *particle){

}


void particle_process(struct Particle *particle, SDL_FRect *entity_rect){
    for(int x=0; x<MAX_PARTICLES;x++){
        if(!particle[x].active){
            particle[x].colour = (SDL_Color){rand() % 255 + 1, rand() % 255 + 1, rand() % 255 + 1, 255};
            particle[x].x = (entity_rect->x + 30) + (float)(rand() % 5 + 1);
            particle[x].y = entity_rect->y + (entity_rect->h - 10) - (float)(rand() % 5 + 1);
            particle[x].lifetime = 10 + x * 2;
            particle[x].active = true;
            return;
        }
    }
}


void destroy_particles(struct Particle *particle){
    if(particle->lifetime == -1){
        return;
    }
    particle->lifetime--;
    if(particle->lifetime <= 0){
        particle->lifetime = -1;
        particle->active = false;
    }
}

void update_particles(struct Particle *particle){
}


void particle_draw(struct Particle *particle, SDL_Renderer *renderer, float camera){
    for(int x=0; x<MAX_PARTICLES; x++){
        if(particle[x].active){
            SDL_FRect rect = {particle[x].x + camera, particle[x].y + camera, 2, 2};
            SDL_RenderTexture(renderer, particle[x].tex, NULL, &rect);
            destroy_particles(&particle[x]);
        }
    }
}