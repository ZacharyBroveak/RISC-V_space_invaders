// Author: Zachary Broveak
// File to house the shield object
#include "shield.h"
#include "draw.h"
#include "malloc.h"

shield_obj* shield_init(int x, int y) {
    shield_obj* shield = (shield_obj *) malloc(sizeof(shield_obj));

    shield->type = SHIELD_PRESTINE;
    shield->x = x;
    shield->y = y;

    return shield;
}
