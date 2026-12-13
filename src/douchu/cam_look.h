#ifndef CAM_LOOK_H
#define CAM_LOOK_H

#include "common.h"
#include "structs.h"

typedef struct LightSolidWork {
    /* 0x00 */ unsigned short look_yaw;
    /* 0x02 */ unsigned short look_pitch;
    /* 0x04 */ float start_view[3];
    /* 0x10 */ unsigned short start_yaw;
    /* 0x12 */ unsigned short start_look_scale;
} LightSolidWork;  // size = 0x14

#define LIGHT_SOLID_WORK(obj) ((LightSolidWork *)(obj)->work)

void cam_look_task_late(Task *task, ObjSolid *obj);
void cam_look_joy_cam_hide_model(void);

#endif  // CAM_LOOK_H
