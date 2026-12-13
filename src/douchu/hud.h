#ifndef HUD_H
#define HUD_H

#include "common.h"
#include "structs.h"

typedef struct HudWork {
    /* 0x00 */ int pool_swaps;
    /* 0x04 */ short last_pool;
} HudWork;  // size = 0x8

#define HUD_WORK(task) ((HudWork *)(task)->work.words)

void hud_create(Task *task, ObjSolid *obj);
void hud_show_flame(void);
void hud_hide_flame(void);

#endif  // HUD_H
