#ifndef CAM_MAIN_H
#define CAM_MAIN_H

#include "common.h"
#include "structs.h"

Task *cam_main_get_camera(Task *);
void cam_main_task_start(void);
void cam_main_reset_to_stage(unsigned char);
void cam_main_ease_fov(Task *task, AnimeCamera *motion);
signed char cam_main_rail_move(Task *task, AnimeCamera *key);
void cam_main_set_mode(Task *task, unsigned char mode);

extern unsigned char g_cam_main_rail_key_count;
extern CameraMode g_cam_main_modes[18];
extern AnimeCamera g_cam_main_camera[];
extern AnimeCamera g_cam_main_light_camera;

#endif  // CAM_MAIN_H
