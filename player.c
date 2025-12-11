#include "player.h"

bool player_new(struct Player **player, SDL_Renderer *renderer){
    *player = calloc(1, sizeof(struct Player));
    if(!*player){
        fprintf(stderr, "Unable to calloc player.\n");
        return false;
    }

    struct Player *p = *player;
    p->renderer = renderer;
    p->scale = 4.0;

    if(!load_tileset(p->renderer, &p->texture, "assets/char.png", &p->src_rects, PLAYER_WIDTH, PLAYER_HEIGHT)){
        SDL_Log("Error loading player tileset: %s", SDL_GetError());
        return false;
    }

    p->entity.x = PLAYER_SPAWN;
    p->entity.x_vel = 0;
    p->entity.x_off = 12;
    p->entity.y = PLAYER_SPAWN;
    p->entity.y_vel = 0;
    p->entity.y_off = 4;
    p->entity.w = PLAYER_WIDTH;
    p->entity.h = PLAYER_HEIGHT;
    p->entity.rest_start = 0;
    p->entity.rest_finish = 1;
    p->entity.walk_start = 16;
    p->entity.walk_end = 19;
    p->entity.jump = 42;
    p->entity.flip = SDL_FLIP_HORIZONTAL;
    p->keystate = SDL_GetKeyboardState(NULL);
    p->entity.image_num = 0;
    p->previoustime = SDL_GetTicks();

    return true;
}


void player_free(struct Player **player){
    if(*player){
        struct Player *p = *player;
        if(p->renderer){
            SDL_DestroyRenderer(p->renderer);
            p->renderer = NULL;
        }
        if(p->src_rects){
            free(p->src_rects);
            p->src_rects = NULL;
        }
        if(p->texture){
            SDL_DestroyTexture(p->texture);
            p->texture = NULL;
        }

        free(p);
        p = NULL;
        *player = NULL;
        printf("Free'd player.\n");
    }

}



void player_update(struct Player *player, const struct Level *level, float dt){
    bool player_moving = false;
    player->currenttime = SDL_GetTicks();
    if(player->keystate[SDL_SCANCODE_LEFT] || player->keystate[SDL_SCANCODE_A]){
        player_moving = true;
        if(player->entity.x_vel > 0){
            player->entity.x_vel -= PLAYER_ACCEL * dt * 2;
        }else{
            player->entity.x_vel -= PLAYER_ACCEL * dt;
        }
        player->entity.flip = SDL_FLIP_HORIZONTAL;
    }

    if(player->keystate[SDL_SCANCODE_RIGHT] || player->keystate[SDL_SCANCODE_D]){
        player_moving = true;
        if(player->entity.x_vel < 0){
            player->entity.x_vel += PLAYER_ACCEL * dt * 2;
        }else{
            player->entity.x_vel += PLAYER_ACCEL * dt;
        }
        player->entity.flip = SDL_FLIP_NONE;
    }

    if(player->keystate[SDL_SCANCODE_UP] || player->keystate[SDL_SCANCODE_W]){
        if(player->enable_jump){
            player->entity.y_vel -= JUMP_ACCEL;
            player->jumping = true;
            player->ground = false;
            player->enable_jump = false;
        }
    } else {
        if(player->ground){
            player->enable_jump = true;
        }
        player->jumping = false;
    }

    if(player->jumping){
        player->entity.y_vel += JUMP_DECEL * dt;
    }else{
        player->entity.y_vel += GRAVITY * dt;
    }

    if(!player_moving){
        if(player->entity.x_vel > PLAYER_ACCEL * dt){
            player->entity.x_vel -= PLAYER_ACCEL * dt;
        } else if (player->entity.x_vel < -PLAYER_ACCEL * dt){
            player->entity.x_vel += PLAYER_ACCEL * dt;
        } else {
            player->entity.x_vel = 0;
        }
    }





    player->entity.x += player->entity.x_vel * dt;

    if(player->entity.x_vel > 0){
        check_right(&player->entity, level);
    }else if(player->entity.x_vel < 0){
        check_left(&player->entity, level);
    }
    
    if (player->entity.y_vel > FALL_VEL) {
            player->entity.y_vel = FALL_VEL;
        }

    player->entity.y += player->entity.y_vel * dt;

    if(player->entity.y_vel < 0){
        check_top(&player->entity, level);
    }else if(player->entity.y_vel > 0){
        if(check_bottom(&player->entity, level)){
            player->ground = true;
        } else {
            player->ground = false;
            player->enable_jump = false;
        }
    }

    if(player->currenttime > player->previoustime + 200 && player->ground && !player_moving){
        if(player->entity.image_num == 0){
            player->entity.image_num = 1;
        }else{
            player->entity.image_num = 0;
        }
        player->previoustime = player->currenttime;
    }else if(!player->ground || player_moving){
        player->entity.image_num = 0;
    }


}

float player_pos(struct Player *player){
    return(player->entity.x + (player->entity.w / 2)) * player->scale;
}


void player_draw(struct Player *player, float camera, struct Particle *particle){
    SDL_FRect rect = {player->entity.x * player->scale, player->entity.y * player->scale,
    PLAYER_WIDTH * player->scale, PLAYER_HEIGHT * player->scale};
    printf("Player's x position: %f\n", (rect.x));
    if(player->jumping){
        particle_process(particle, &rect);
    }
    rect.x += camera;
    SDL_RenderTextureRotated(player->renderer, player->texture, &player->src_rects[player->entity.image_num], &rect, 0, NULL, player->entity.flip);
}