#pragma once
#include "game.h"
#include "main.h"


void check_left(struct Entity *entity, struct Level *level);
void check_right(struct Entity *entity, struct Level *level);
void check_top(struct Entity *entity, struct Level *level);
bool check_bottom(struct Entity *entity, struct Level *level);