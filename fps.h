#pragma once
#include "game.h"

struct Fps{
    double current_time;
    double last_time;
    double elapsed_time;
    int fps;
};

bool fps_new(struct Fps **fps);
float fps_update(struct Fps *f);