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
    l->columns = WINDOW_WIDTH / (PIECE_SIZE * l->scale);
    printf("Rows:%d\nColumns:%d\n", l->rows, l->columns);
    l->piece_size = PIECE_SIZE * l->scale;

    if(!level_load(l)){
        SDL_Log("Error loading Level: %s", SDL_GetError());
        return false;
    }

    srand(time(NULL));
    return true;
}

bool level_load(struct Level *level){
    level->tiles = calloc(1, sizeof(struct Tile) * level->rows * level->columns);
    if(level->tiles == NULL){
        fprintf(stderr, "Error in calloc of tiles.\n");
        return false;
    }
    for(int selected_row=0; selected_row<level->rows; selected_row++){
        for(int selected_column=0; selected_column<level->columns; selected_column++){
            if(selected_row == 7 && selected_column == 7){
                level->tiles[selected_row * level->columns + selected_column].image_num = 90;
                level->tiles[selected_row * level->columns + selected_column].is_solid = true;
            }else if(selected_row == 8 && (selected_column > 5 && selected_column <= 7)){
                level->tiles[selected_row * level->columns + selected_column].image_num = 90;
                level->tiles[selected_row * level->columns + selected_column].is_solid = true;
            }else if(selected_row == 9 && (selected_column > 4 && selected_column <= 7)){
                level->tiles[selected_row * level->columns + selected_column].image_num = 90;
                level->tiles[selected_row * level->columns + selected_column].is_solid = true;
            }else{
                level->tiles[selected_row * level->columns + selected_column].image_num = 132;
            }
            
        }
    }

    for(int selected_row=0; selected_row<level->rows; selected_row++){
        for(int selected_column=0; selected_column<level->columns; selected_column++){
            if(selected_row == 7 && selected_column == 9){
                level->tiles[selected_row * level->columns + selected_column].image_num = 90;
                level->tiles[selected_row * level->columns + selected_column].is_solid = true;
            }else if(selected_row == 8 && (selected_column >= 9 && selected_column <= 10)){
                level->tiles[selected_row * level->columns + selected_column].image_num = 90;
                level->tiles[selected_row * level->columns + selected_column].is_solid = true;
            }else if(selected_row == 9 &&  (selected_column >= 9 && selected_column <= 11)){
                level->tiles[selected_row * level->columns + selected_column].image_num = 90;
                level->tiles[selected_row * level->columns + selected_column].is_solid = true;
            }
        }
    }




    for(int selected_column = 0; selected_column<level->columns; selected_column++){
        level->tiles[10 * level->columns + selected_column].image_num = 0;
        level->tiles[10 * level->columns + selected_column].is_solid = true;
    }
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

void level_draw(struct Level *level){
    SDL_FRect dst_rect = {0, 0, level->piece_size, level->piece_size};
    for(int selected_row=0; selected_row<level->rows; selected_row++){
        dst_rect.y = (float)level->piece_size * selected_row;
        for(int selected_column=0; selected_column<level->columns; selected_column++){
            dst_rect.x = (float)level->piece_size * selected_column;
            int image = level->tiles[selected_row * level->columns + selected_column].image_num;
            SDL_RenderTexture(level->renderer, level->tileset, &level->rects[image], &dst_rect);
        }
    }
}

