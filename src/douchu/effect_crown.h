#ifndef EFFECT_CROWN_H
#define EFFECT_CROWN_H

#include "common.h"
#include "structs.h"

void effect_crown_init(Task *task, unsigned char kind);
void effect_crown_follow(Task *task, ObjSolid *obj);
void effect_crown_rise_init(Task *task, unsigned char kind);
void effect_crown_rise_step(Task *task, ObjSolid *obj);
void effect_crown_null_init(Task *task, unsigned char kind);
void effect_crown_null_task(Task *task, ObjSolid *obj);

#endif  // EFFECT_CROWN_H
