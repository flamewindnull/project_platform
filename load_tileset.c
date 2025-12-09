#include "load_tileset.h"

bool load_tileset(SDL_Renderer *renderer, SDL_Texture **image, char *filepath, SDL_FRect **rects, int width, int height){

    *image = IMG_LoadTexture(renderer, filepath);
    float img_width;
    float img_height;
    SDL_GetTextureSize(*image, &img_width, &img_height);

    int columns = (img_width / width);
    int rows = (img_height / height);
    int max_tiles = (rows * columns);
    SDL_SetTextureScaleMode(*image, SDL_SCALEMODE_NEAREST);

    if(*rects){
        free(*rects);
        *rects = NULL;
    }

    *rects = calloc(max_tiles, sizeof(SDL_Rect));
    if(!*rects){
        printf("Error calloc rects\n");
        return false;
    }   

    for(int selected_row=0; selected_row<rows; selected_row++){
        for(int selected_column=0; selected_column<columns; selected_column++){
            int tile_index = selected_row * columns + selected_column;
            (*rects)[tile_index].x = (float)(selected_column * width);
            (*rects)[tile_index].y = (float)(selected_row * height);
            (*rects)[tile_index].w = (float)width;
            (*rects)[tile_index].h = (float)height;
        }
    }
    printf("Tileset loaded!\n");
    return true;



}