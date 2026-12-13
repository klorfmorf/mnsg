#ifndef ATK_MAIN_H
#define ATK_MAIN_H

#include "common.h"
#include "structs.h"

typedef struct FrameAnimSolidWork {
    /* 0x00 */ PlayerAnimFrame *frames;
    /* 0x04 */ short timer;
    /* 0x06 */ unsigned char index;
    /* 0x07 */ unsigned char unk_07[5];
    /* 0x0C */ float vel_x;
    /* 0x10 */ float vel_y;
    /* 0x14 */ float vel_z;
} FrameAnimSolidWork;  // size = 0x18

#define FRAME_ANIM_SOLID_WORK(obj) ((FrameAnimSolidWork *)(obj)->work)

void atk_main_frames_start(ObjSolid *obj, unsigned short segment, PlayerAnimFrame *frames);
void atk_main_frames_step_model(ObjSolid *obj, unsigned short segment);
void atk_main_frames_step(ObjSolid *obj, unsigned short segment, PlayerAnimFrame *frames,
                          unsigned char *index, short *timer);
void atk_main_start(Task *task, unsigned char kind);
int atk_main_count(Task *task, unsigned char kind);
int atk_main_get_state(Task *task, unsigned char kind);
Task *atk_main_find(Task *task, unsigned char kind);
void atk_main_end_all(Task *task, int delay);
void atk_main_end_marked(Task *task, int delay);
void atk_main_holder_step(Task *task, Obj *obj);
Task *atk_main_koban_throw(Task *, unsigned char);
void atk_main_chain_kiseru_latch(Task *effect, Task *player, Task *target);
unsigned short atk_main_camera_view_angle(Task *, float *, float *, float *);

extern TaskFunc g_atk_main_task_funcs[];
extern Gfx g_atk_main_xlu_env_dl[];

#endif  // ATK_MAIN_H
