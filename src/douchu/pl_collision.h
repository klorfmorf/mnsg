#ifndef PL_COLLISION_H
#define PL_COLLISION_H

#include "common.h"
#include "structs.h"

int pl_collision_probe_ground(Task *task, Vec3f *pos, Vec3f *move);

extern int g_pl_collision_fall_check_on;

#endif  // PL_COLLISION_H
