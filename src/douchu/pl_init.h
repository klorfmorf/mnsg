#ifndef PL_INIT_H
#define PL_INIT_H

#include "common.h"
#include "structs.h"

void pl_init_rebind_files(void);
void pl_init_load_wave_list(void);
void pl_init_clear_globals(void);
void pl_init_reset_to_entry(void);
void pl_init_set_body_height(Task *task);
void pl_init_setup_task(Task *task);
void pl_init_clear_controls(Task *task);
void pl_init_set_collision(Task *task);

extern Task *g_pl_init_task_view[];
extern Task *g_pl_init_player;
extern Task *g_pl_init_player_2;
extern ObjSolid *g_pl_init_player_head;
extern ObjSolid *g_pl_init_player_follow_object;
extern ObjSolid *g_pl_init_player_alpha_object;
extern Task *g_pl_init_camera_task;
extern ObjSolid *g_pl_init_camera_object;
extern ObjSolid *g_pl_init_light_objects[];
extern ObjSolid *g_pl_init_joy_cam_model;
extern Task *g_pl_init_attack_holder;
extern float g_pl_init_hit_vector[];
extern unsigned short g_pl_init_collision_heights[4];
extern short g_pl_init_slide_heights[4];
extern unsigned short g_pl_init_height_steps[4];

#endif  // PL_INIT_H
