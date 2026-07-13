// Author: Zachary Broveak
// Having a persistant element object in the game loop allows an explosion, for example,
// to be displayed across multiple frames
#include "persistants.h"
#include "fb.h"
#include "gl.h"
#include "draw.h"
#include "malloc.h"
#include "persistants_rb_queue.h"

persistants_obj* persistants_init(draw_type_t type, color_t color, int frames, int x, int y) {
    persistants_obj* persistants = (persistants_obj *) malloc(sizeof(persistants_obj));

    persistants->type = type;
    persistants->color = color;
    persistants->frames = frames;
    persistants->x = x;
    persistants->y = y;

    return persistants;
}
