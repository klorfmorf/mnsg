#ifndef CAM_MODE_H
#define CAM_MODE_H

#include "common.h"
#include "structs.h"

void cam_mode_key_move(Task *task, AnimeCamera *key);
void cam_mode_view_refresh(AnimeCamera *key);
unsigned short cam_mode_key_shift_view(Task *, AnimeCamera *, Vec3f *, Vec3f *, unsigned short);
void cam_mode_update_siro(Task *, ObjSolid *);
void cam_mode_update_heikou(Task *task, ObjSolid *obj);
void cam_mode_update_tou(Task *task, ObjSolid *obj);
void cam_mode_update_g_tou(Task *task, ObjSolid *obj);
void cam_mode_update_fixed(Task *task, ObjSolid *obj);
void cam_mode_update_rail(Task *task, ObjSolid *obj);
void cam_mode_update_swim(Task *task, ObjSolid *obj);
void cam_mode_update_joy_cam(Task *task, ObjSolid *obj);
unsigned short cam_mode_point_angle(Task *task, AnimeCamera *key);

extern Vec3f g_cam_mode_view_dir;
extern Vec3f g_cam_mode_eye_offset;
extern float g_cam_mode_eye_dist;
extern float g_cam_mode_eye_ground_dist;
extern unsigned short g_cam_mode_eye_pitch;
extern unsigned short g_cam_mode_eye_yaw;
extern unsigned short g_cam_mode_point_yaw;
extern float g_cam_mode_point_dist;
extern unsigned short g_cam_mode_key_yaw;
extern unsigned short g_cam_mode_key_point_yaw;
extern float g_cam_mode_player_move;
extern unsigned short g_cam_mode_no_wall_probe;

#endif  // CAM_MODE_H
