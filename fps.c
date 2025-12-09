#include "fps.h"

bool fps_new(struct Fps **fps){
    *fps = calloc(1, sizeof(struct Fps));
    if(*fps == NULL){
        fprintf(stderr, "Error calloc of fps: %s", *fps);
        return false;
    }

    struct Fps *f = *fps;
    f->last_time = SDL_GetTicks();
    f->current_time = 0;
    f->elapsed_time = 0;
    return true;
    f->fps = 0;

}

void fps_free(struct Fps **fps){

}

float fps_update(struct Fps *f){

    f->current_time = (double)SDL_GetTicks();
    if(f->current_time == 1000){
        printf("fps: %d\n", f->fps);
        f->fps = 0;
    }
    const float deltaTime = (float)((f->current_time - f->last_time) / 1000.0);

    f->last_time = f->current_time;
    f->fps++;
    return deltaTime;
}