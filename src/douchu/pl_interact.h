#ifndef PL_INTERACT_H
#define PL_INTERACT_H

#include "common.h"
#include "structs.h"

int pl_interact_lift_try(Task *task, Task *list, unsigned short kind);
void pl_interact_lift_hold(Task *, Task *);
void pl_interact_lift_pose_held(Task *task, unsigned int joint, unsigned int pose);
void pl_interact_pose_object_copy(ObjSolid *model, ObjSolid *target, unsigned int joint,
                                  unsigned int pose);
void pl_interact_lift_release(Task *task);
void pl_interact_lift_throw(Task *task, float x, float y, float z);
Task *pl_interact_lift_get_held(Task *task);
int pl_interact_push_touch_powered(Task *task, unsigned short id);
int pl_interact_push_touch_test(Task *, unsigned short);
void pl_interact_push_grab(Task *task, Task *target);
int pl_interact_push_block(Task *task, Task *target, int pull);
void pl_interact_push_release(Task *task);
int pl_interact_ladder_check(Task *task, unsigned short id);
void pl_interact_ladder_restore_pos(Task *task);
void pl_interact_ladder_release(Task *task);
void pl_interact_ladder_step(Task *task, int mode);
int pl_interact_ladder_turn(Task *task);
void pl_interact_raise_camera_blend(Task *task, unsigned char frames);
int pl_interact_slide_check(Task *task);
void pl_interact_slide_enter(Task *task);
void pl_interact_slide_stop(Task *task);
void pl_interact_slide_leave(Task *task);
void pl_interact_magic_start(Task *);
void pl_interact_magic_cancel(Task *);
void pl_interact_magic_countdown(Task *task);
int pl_interact_chonmage_kougeki_check(Task *task);
void pl_interact_idle_anim_list(Task *task, int kind, unsigned char type);
void pl_interact_stand_edge_check(Task *task);
float pl_interact_parabola(float, float, float, float);
int pl_interact_in_idle_state(Task *);
int pl_interact_ebisumaru_magic_on(Task *task);
int pl_interact_in_hurt_state(Task *task);
int pl_interact_in_mermaid_state(Task *task);
int pl_interact_in_mermaid_or_faint_state(Task *task);
int pl_interact_in_long_idle_state(void);
int pl_interact_in_ladder_state(Task *task);
void pl_interact_water_damage(Task *task);
void pl_interact_clear_pad(Task *task);
void pl_interact_attach_parts(Task *task, PlayerPart *part);
void pl_interact_script_hold(void);
void pl_interact_script_release(void);
void pl_interact_air_step(Task *task, float first, float second, int no_double_jump);
int pl_interact_launcher_check(Task *task);
void pl_interact_height_lower(Task *task);
void pl_interact_height_raise(Task *task);
int pl_interact_ground_free_model(Task *);
int pl_interact_ground_free_ahead(Vec3f *pos, Vec3f *dir);
void pl_interact_model_drop_back(Task *task);

#endif  // PL_INTERACT_H
