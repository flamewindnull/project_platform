#pragma once
#include "game.h"

struct Fps{
    Uint64 last_time;
    Uint64 current_time;
    float elapsed_time;
};

bool fps_new(struct Fps **fps);
float fps_update(struct Fps *f);