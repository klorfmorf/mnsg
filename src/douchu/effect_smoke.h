#ifndef EFFECT_SMOKE_H
#define EFFECT_SMOKE_H

#include "common.h"
#include "structs.h"

void effect_smoke_trail_init(Task *parent, unsigned char kind);
void effect_smoke_trail_main(Task *task, ObjSolid *obj);
void effect_smoke_trail_2_init(Task *parent, unsigned char kind);
void effect_smoke_trail_2_main(Task *task, ObjSolid *obj);
void effect_smoke_puffs_init(Task *parent, unsigned char kind);
void effect_smoke_puffs_main(Task *task, ObjSolid *obj);
void effect_smoke_ring_init(Task *parent, unsigned char kind);
void effect_smoke_ring_main(Task *task, ObjSolid *obj);
void effect_smoke_ring_2_init(Task *parent, unsigned char kind);
void effect_smoke_ring_2_main(Task *task, ObjSolid *obj);

#endif  // EFFECT_SMOKE_H
