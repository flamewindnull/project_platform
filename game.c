#include "game.h"

bool game_new(struct Game **game){
    *game = calloc(1, sizeof(struct Game));
    if (*game == NULL){
        printf("Error Calloc of new game: \n");
        return false;
    }
    struct Game *g = *game;

    if(!game_init_sdl(g)){
        return false;
    }

    if(!level_new(&g->l, g->renderer)){
        SDL_Log("Error creating level: %s", SDL_GetError());
        return false;
    }

    if(!particle_init(&g->particle, g->renderer)){
        SDL_Log("Error initializing particles: %s", SDL_GetError());
        return false;
    }

    if(!player_new(&g->p, g->renderer)){
        SDL_Log("Error creating player: %s", SDL_GetError());
        return false;
    }

    if(!fps_new(&g->fps)){
        SDL_Log("Error creating FPS: %s", SDL_GetError());
        return false;
    }


    g->is_running = true;
    return true;
}

void game_free(struct Game **game){
    if(*game){
        struct Game *g = *game;
        if(g->renderer){
            SDL_DestroyRenderer(g->renderer);
            g->renderer = NULL;
        }

        if(g->window){
            SDL_DestroyWindow(g->window);
            g->window = NULL;
        }

        SDL_Quit();

        free(g);
        g = NULL;
        *game = NULL;
        
        SDL_Log("Cleaned up!\n");
    }
}

void game_events(struct Game *g){
    while(SDL_PollEvent(&g->event)){
        switch(g->event.type){
            case SDL_EVENT_QUIT:
                g->is_running = false;
                break;
            case SDL_EVENT_KEY_DOWN:
                switch(g->event.key.scancode){
                    case SDL_SCANCODE_ESCAPE:
                    g->is_running = false;
                    break;
                }
        }
    }
}

void game_camera(struct Game *g){
    float player_x = player_pos(g->p);
    float h_w = (WINDOW_WIDTH / 2.0);
    float max_level = level_width(g->l);

    if(player_x > h_w){
        if(player_x < max_level - h_w){
            g->camera = h_w - player_x;
        }else{
            g->camera = h_w * 2 - max_level;
        }
    } else {
        g->camera = 0;
    }
    printf("camera: %f", g->camera);
}


void game_update(struct Game *g){
    player_update(g->p, g->l, g->dt);
    game_camera(g);
}

void game_draw(struct Game *g){
    SDL_RenderClear(g->renderer);
    level_draw(g->l, g->camera);
    particle_draw(g->particle, g->renderer, g->camera);
    player_draw(g->p, g->camera, g->particle);
    SDL_RenderPresent(g->renderer);
}


bool game_run(struct Game *g){
    while(g->is_running){
        g->dt = fps_update(g->fps);
        game_events(g);
        game_draw(g);
        game_update(g);
    }
    return true;
}