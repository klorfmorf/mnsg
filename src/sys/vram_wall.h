#ifndef VRAM_WALL_H
#define VRAM_WALL_H

#include "common.h"
#include "structs.h"

ColHit func_8002EB10(float x, float y, float top, float z, float radius);
void func_80030688(float *max_a, float *min_a, float *max_b, float *min_b, ColHit *ray);

#endif  // VRAM_WALL_H
