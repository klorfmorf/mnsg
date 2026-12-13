#ifndef EFFECT_AFTERLINE_H
#define EFFECT_AFTERLINE_H

#include "common.h"
#include "structs.h"

void effect_afterline_init(Task *player, unsigned char kind);
void effect_afterline_main(Task *task, ObjSolid *obj);

#endif  // EFFECT_AFTERLINE_H
