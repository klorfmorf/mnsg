#ifndef PL_MOVE_H
#define PL_MOVE_H

#include "common.h"
#include "structs.h"

int pl_move_update(Task *task, float max_speed, float speed);
int pl_move_apply(Task *task);
int pl_move_dir_to_point(Task *, float, float, float);
unsigned short pl_move_angle_to_point(Task *task, float x, float y, float z, float *sin_out,
                                      float *cos_out);
float pl_move_push_toward(Task *task, float x, float y, float z, float speed);
void pl_move_steer_to_point(Task *task, float x, float y, float z, float magnitude);

extern unsigned short g_pl_move_ground_kind;
extern unsigned short g_pl_move_on_ground;
extern unsigned char g_pl_move_ground_hit;
extern float g_pl_move_plane_normal_x;
extern float g_pl_move_plane_normal_y;
extern float g_pl_move_plane_normal_z;
extern float g_pl_move_plane_point_x;
extern float g_pl_move_plane_point_y;
extern float g_pl_move_plane_point_z;
extern unsigned short g_pl_move_shove_kind;
extern float g_pl_move_ground_normal_x;
extern float g_pl_move_ground_normal_y;
extern float g_pl_move_ground_normal_z;
extern float g_pl_move_ground_height;
extern Vec3f g_pl_move_ground_hit_normal;
extern Task *g_pl_move_probe_ground_task;
extern unsigned short g_pl_move_wall_obj_kind;
extern unsigned short g_pl_move_wall_kind;
extern ObjSolid *g_pl_move_wall_model;
extern Task *g_pl_move_wall_task;
extern float g_pl_move_wall_normal_x;
extern float g_pl_move_wall_normal_y;
extern float g_pl_move_wall_normal_z;
extern ObjSolid *g_pl_move_ground_model;
extern Task *g_pl_move_ground_task;
extern Vec3f g_pl_move_ground_hit_point;
extern ObjSolid *g_pl_move_shove_model;
extern unsigned char g_pl_move_steer_mode;
extern Vec3f g_pl_move_head_move;

#endif  // PL_MOVE_H
