#ifndef PL_SE_H
#define PL_SE_H

#include "common.h"
#include "structs.h"

void pl_se_play_voice(Task *task, unsigned short index);
void pl_se_play_anim_sounds(Task *task, unsigned char index);
void pl_se_play_random_sound(Task *task, int index);

#endif  // PL_SE_H
