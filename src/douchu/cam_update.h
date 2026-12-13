#ifndef CAM_UPDATE_H
#define CAM_UPDATE_H

#include "common.h"
#include "structs.h"

typedef struct CameraSolidWork {
    /* 0x0 */ float offset[2];
    /* 0x8 */ float player_dist;
} CameraSolidWork;  // size = 0xC

#define CAMERA_SOLID_WORK(obj) ((CameraSolidWork *)(obj)->work)

void cam_update_task_update(Task *task, ObjSolid *obj);
void cam_update_set_pitch(Task *task, AnimeCamera *motion);
void cam_update_clamp_pitch(unsigned short *angle);

extern unsigned short g_cam_update_pitch_target;
extern unsigned char g_cam_update_mode_request;

#endif  // CAM_UPDATE_H
