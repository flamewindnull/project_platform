#pragma once

#include "SDL3/SDL.h"
#include "SDL3_image/SDL_image.h"
#include "SDL3_ttf/SDL_ttf.h"
#include "SDL3_mixer/SDL_mixer.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct Entity{
    float x;
    float x_vel;
    float x_off;
    float y;
    float y_vel;
    float y_off;
    float w;
    float h;
    float jump;
    unsigned walk_start;
    unsigned walk_end;
    unsigned rest;
    float walk;
    unsigned image_num;
    unsigned rest_start;
    unsigned rest_finish;
    SDL_FlipMode flip;
};



#define PIECE_SIZE 16
#define WINDOW_WIDTH 1280
#define WINDOW_HEIGHT 720