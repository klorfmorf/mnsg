#ifndef PL_ACTION_H
#define PL_ACTION_H

#include "common.h"
#include "structs.h"

typedef struct DlistSolidWork {
    /* 0x00 */ Gfx list[3];
} DlistSolidWork;  // size = 0x18

#define DLIST_SOLID_WORK(obj) ((DlistSolidWork *)(obj)->work)

typedef struct ShadeSolidWork {
    /* 0x0 */ Gfx *list;
    /* 0x4 */ unsigned char alpha;
} ShadeSolidWork;  // size = 0x8

#define SHADE_SOLID_WORK(obj) ((ShadeSolidWork *)(obj)->work)

unsigned short pl_action_edge_side(Task *);
void pl_action_alpha_object_init(ObjSolid *solid);
void pl_action_sync_third_object(Task *task);
int pl_action_invincible_blink(Task *task);
int pl_action_damage_react(Task *task);
void pl_action_face_anim_run(Task *task);
unsigned char pl_action_set_keep_frame(Task *task, unsigned char state);
unsigned char pl_action_set_hold(Task *task, unsigned char state, float blend, int flags);
unsigned char pl_action_set(Task *task, unsigned char state);
unsigned char pl_action_set_last_frame(Task *task, unsigned char state);
int pl_action_turn_to_point(Task *task, float x, float y, float z, unsigned short step);
int pl_action_turn_toward(Task *task, unsigned short target, unsigned short step);
Task *pl_action_find_aim_target(Task *task, Task *list, unsigned short kind, unsigned short arc,
                                float range);
Task *pl_action_find_near_kind(Task *, Task *, unsigned short, unsigned short, float, float, float);
int pl_action_find_side_ground(ObjSolid *model, float side, float range, float height,
                               unsigned short flags, Vec3f *out, Vec3f *normal);
int pl_action_dir_to_model(ObjSolid *obj, Vec3f *point);
int pl_action_start_swimming(Task *task);
int pl_action_charge_weapon(Task *task);
Gfx *pl_action_build_tint_dl(int prim, Gfx *gfx, Gfx *dl, int prim_r, int prim_g, int prim_b,
                             int env_r, int env_g, int env_b, int env_a);

extern PlayerAction *g_pl_action_character_actions[];

#endif  // PL_ACTION_H
