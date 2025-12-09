#include "level.h"

bool level_new(struct Level **level, SDL_Renderer *renderer){
    *level = calloc(1, sizeof(struct Level));
    if(!*level){
        printf("Error calloc level.\n");
        return false;
    }

    struct Level *l = *level;
    
    l->renderer = renderer;  

    load_tileset(l->renderer, &l->tileset, "assets/dungeon.png", &l->rects, PIECE_SIZE, PIECE_SIZE);

    l->scale = 4;
    l->rows = WINDOW_HEIGHT / (PIECE_SIZE * l->scale);
    l->columns = 100;
    l->piece_size = PIECE_SIZE * l->scale;

    if(!level_load(l, renderer)){
        SDL_Log("Error loading Level: %s", SDL_GetError());
        return false;
    }
    return true;
}


float level_width(struct Level *level){
    return(float)level->columns * level->piece_size;
}

bool level_load(struct Level *level, SDL_Renderer *renderer){
    level->tiles = calloc(1, sizeof(struct Tile) * level->rows * level->columns);
    SDL_FRect frect = {0,0,0,0};
    TTF_Font *font = TTF_OpenFont("fonts/Minecraft.ttf", 20);
    if(!font){
        SDL_Log("Error getting font: %s", SDL_GetError());
        return false;
    }

    SDL_Surface *surf = TTF_RenderText_Blended(font, "hold w to glide", 0, (SDL_Color){255,255,255,255});
    TTF_CloseFont(font);
    if(!surf){
        SDL_Log("Error applying text to surface: %s", SDL_GetError());
        return false;
    }
    frect.w = surf->w;
    frect.h = surf->h;



    if(level->tiles == NULL){
        fprintf(stderr, "Error in calloc of tiles.\n");
        return false;
    }
    for(int selected_row=0; selected_row<level->rows; selected_row++){
        for(int selected_column=0; selected_column<level->columns; selected_column++){
            if(selected_row > 4 && selected_column < 6){
                level->tiles[selected_row * level->columns + selected_column].image_num = 90;
                level->tiles[selected_row * level->columns + selected_column].is_solid = true;
            }else if(selected_row == 4 && selected_column == 4){
                level->tiles[selected_row * level->columns + selected_column].image_num = 115;
                level->tiles[selected_row * level->columns + selected_column].is_dynamic_text = true;
                frect.y = level->piece_size * (selected_row - 1);
                frect.x = level->piece_size * (selected_column - 1);
                level->tiles[selected_row * level->columns + selected_column].text = calloc(1, sizeof(struct Text));
                level->tiles[selected_row * level->columns + selected_column].text->renderer = renderer;
                level->tiles[selected_row * level->columns + selected_column].text->rect = frect;
                level->tiles[selected_row * level->columns + selected_column].text->texture = SDL_CreateTextureFromSurface(level->tiles[selected_row * level->columns + selected_column].text->renderer, surf);
                level->tiles[selected_row * level->columns + selected_column].text->is_hovering = false;
            }else{
                level->tiles[selected_row * level->columns + selected_column].image_num = 132;
            }
            
        }
    }

    SDL_DestroySurface(surf);
    surf = NULL;




    printf("level loaded!\n");
    return true;

}

void level_free(struct Level **level){
    if(*level){
        struct Level *l = *level;
        if(l->rects){
            free(l->rects);
            l->rects = NULL;
        }
        if(l->tileset){
            SDL_DestroyTexture(l->tileset);
            l->tileset = NULL;
        }
        l->renderer = NULL;

        free(l);
        l = NULL;
        *level = NULL;

        printf("Cleaned up level!\n");
    }

}

void level_update(struct Level *level){
    
}

void level_draw(struct Level *level, float camera){
    SDL_FRect dst_rect = {0, 0, level->piece_size, level->piece_size};
    int image;
    for(int selected_row=0; selected_row<level->rows; selected_row++){
        dst_rect.y = (float)level->piece_size * selected_row;
        for(int selected_column=0; selected_column<level->columns; selected_column++){
            if(level->tiles[selected_row * level->columns + selected_column].is_dynamic_text && level->tiles[selected_row * level->columns + selected_column].text->is_hovering){
                SDL_RenderTexture(level->tiles[selected_row * level->columns + selected_column].text->renderer, level->tiles[selected_row * level->columns + selected_column].text->texture, NULL, &level->tiles[selected_row * level->columns + selected_column].text->rect);
            }
            dst_rect.x = (float)level->piece_size * selected_column + camera;
            image = level->tiles[selected_row * level->columns + selected_column].image_num;
            SDL_RenderTexture(level->renderer, level->tileset, &level->rects[image], &dst_rect);
        }
    }
}

