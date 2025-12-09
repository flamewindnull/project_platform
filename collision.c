#include "collision.h"

void check_left(struct Entity *entity, struct Level *level){
    unsigned top = (entity->y + entity->y_off) / PIECE_SIZE;
    unsigned center = (entity->y + PIECE_SIZE) / PIECE_SIZE;
    unsigned bottom = (entity->y + entity->h - 1) / PIECE_SIZE;
    unsigned left = (entity->x + entity->x_off) / PIECE_SIZE;
    unsigned right = (unsigned)(entity->x + (entity->w - entity->x_off)) / PIECE_SIZE;
    if(entity->x + entity->x_off < 0){
        entity->x = 0 - entity->x_off;
        entity->x_vel = 0;
        return;
    }

    if(top < level->rows && bottom < level->rows){
        if(level->tiles[top * level->columns + left].is_dynamic_text){
            level->tiles[top * level->columns + left].text->is_hovering = true;
        }else if(level->tiles[top * level->columns + right + 1].is_dynamic_text && level->tiles[top * level->columns + right + 1].text->is_hovering){
            level->tiles[top * level->columns + right + 1].text->is_hovering = false;
        }
        if(level->tiles[top * level->columns + left].is_solid){
            entity->x = (float)(left + 1) * PIECE_SIZE - entity->x_off;
            entity->x_vel = 0;
            return;
        }
        if(entity->h > PIECE_SIZE){
            if(level->tiles[center * level->columns + left].is_dynamic_text){
                level->tiles[center * level->columns + left].text->is_hovering = true;
            }else if(level->tiles[center * level->columns + right + 1].is_dynamic_text && level->tiles[center * level->columns + right + 1].text->is_hovering){
                level->tiles[center * level->columns + right + 1].text->is_hovering = false;
            }
        if(level->tiles[center * level->columns + left].is_solid){
            entity->x = (float)(left + 1) * PIECE_SIZE - entity->x_off;
            entity->x_vel = 0;
            return;
            }   
        }
        if(level->tiles[bottom * level->columns + left].is_dynamic_text){
            level->tiles[bottom * level->columns + left].text->is_hovering = true;
        }else if(level->tiles[bottom * level->columns + right + 1].is_dynamic_text && level->tiles[bottom * level->columns + right + 1].text->is_hovering){
            level->tiles[bottom * level->columns + right + 1].text->is_hovering = false;
        }
        if(level->tiles[bottom * level->columns + left].is_solid){
        entity->x = (float)(left + 1) * PIECE_SIZE - entity->x_off;
        entity->x_vel = 0;
        return; 
        }
    }
}

void check_right(struct Entity *entity, struct Level *level){
    unsigned top = (entity->y + entity->y_off) / PIECE_SIZE;
    unsigned center = (entity->y + PIECE_SIZE) / PIECE_SIZE;
    unsigned bottom = (entity->y + entity->h - 1) / PIECE_SIZE;
    unsigned right = (unsigned)(entity->x + (entity->w - entity->x_off)) / PIECE_SIZE;
    unsigned left = (entity->x + entity->x_off) / PIECE_SIZE;
    if(right >= level->columns){
        entity->x = (float)(right) * PIECE_SIZE - (entity->w - entity->x_off);
        entity->x_vel = 0;
        return;
    }

    if(top < level->rows && bottom < level->rows){
        if(level->tiles[top * level->columns + right].is_dynamic_text){
            level->tiles[top * level->columns + right].text->is_hovering = true;
        }else if(level->tiles[top * level->columns + (left - 1)].is_dynamic_text && level->tiles[top * level->columns + (left - 1)].text->is_hovering){
            level->tiles[top * level->columns + (left - 1)].text->is_hovering = false;
        }
        if(level->tiles[top * level->columns + right].is_solid){
            entity->x = (float)(right) * PIECE_SIZE - (entity->w - entity->x_off);
            entity->x_vel = 0;
            return;
        }
        if(entity->h > PIECE_SIZE){
            if(level->tiles[center * level->columns + right].is_dynamic_text){
                level->tiles[center * level->columns + right].text->is_hovering = true;
            }else if(level->tiles[center * level->columns + (left - 1)].is_dynamic_text && level->tiles[center * level->columns + (left - 1)].text->is_hovering){
                level->tiles[center * level->columns + (left - 1)].text->is_hovering = false;
            }
            if(level->tiles[center * level->columns + right].is_solid){
                entity->x = (float)(right) * PIECE_SIZE - (entity->w - entity->x_off);
                entity->x_vel = 0;
                return;
            }
        }
        if(level->tiles[bottom * level->columns + right].is_dynamic_text){
            level->tiles[bottom * level->columns + right].text->is_hovering = true;
        }else if(level->tiles[bottom * level->columns + (left - 1)].is_dynamic_text && level->tiles[bottom * level->columns + (left - 1)].text->is_hovering){
            level->tiles[bottom * level->columns + (left - 1)].text->is_hovering = false;
        }
        if(level->tiles[bottom * level->columns + right].is_solid){
            entity->x = (float)(right) * PIECE_SIZE - (entity->w - entity->x_off);
            entity->x_vel = 0;
            return;
        }
    }
}

void check_top(struct Entity *entity, struct Level *level){
    unsigned top = (entity->y + entity->y_off) / PIECE_SIZE;
    unsigned left = (entity->x + entity->x_off) / PIECE_SIZE;
    unsigned middle = (entity->x + PIECE_SIZE) / PIECE_SIZE;
    unsigned right = (unsigned)(entity->x + (entity->w - entity->x_off - 2)) / PIECE_SIZE;

    if(top < level->columns && right < level->columns){
        if(level->tiles[top * level->columns + left].is_solid){
            entity->y = (float)(top + 1) * PIECE_SIZE - entity->y_off;
            entity->y_vel = 0;
            entity->jump = false;
            return;
        }
        if(entity->w > PIECE_SIZE){
            if(level->tiles[top * level->columns + middle].is_solid){
                entity->y = (float)(top + 1) * PIECE_SIZE - entity->y_off;
                entity->y_vel = 0;
                entity->jump = false;
                return;
        }
    }
        if(level->tiles[top * level->columns + right].is_solid){
            entity->y = (float)(top + 1) * PIECE_SIZE - entity->y_off;
            entity->y_vel = 0;
            entity->jump = false;         
            return;
        }
    }
}

bool check_bottom(struct Entity *entity, struct Level *level){
    unsigned bottom = (entity->y + entity->h) / PIECE_SIZE;
    unsigned left = (unsigned)(entity->x + entity->x_off) / PIECE_SIZE;
    unsigned middle = (entity->x + (PIECE_SIZE)) / PIECE_SIZE;
    unsigned right = (unsigned)(entity->x + (entity->w - entity->x_off - 2)) / PIECE_SIZE;

    if(bottom == level->rows + 2){
        entity->y = PLAYER_SPAWN;
        entity->x = PLAYER_SPAWN;
        entity->y_vel = 0;
        return true;
    }

    if(bottom < level->rows && right < level->columns){
        if(level->tiles[bottom * level->columns + left].is_solid){
            entity->y = (float)bottom * PIECE_SIZE - entity->h;
            entity->y_vel = 0;
            return true;
        }

        if(entity->w > PIECE_SIZE){
            if(level->tiles[bottom * level->columns + middle].is_solid){
                entity->y = (float)bottom * PIECE_SIZE - entity->h;
                entity->y_vel = 0;
                return true;
            }
            
        }
        if(level->tiles[bottom * level->columns + right].is_solid){
            entity->y = (float)bottom * PIECE_SIZE - entity->h;
            entity->y_vel = 0;
            return true;
        }
    }
    return false;
}

