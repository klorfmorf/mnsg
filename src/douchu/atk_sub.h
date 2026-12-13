#ifndef ATK_SUB_H
#define ATK_SUB_H

#include "common.h"
#include "structs.h"

typedef struct ShieldSolidWork {
    /* 0x00 */ PlayerAnimFrame *frames;
    /* 0x04 */ short timer;
    /* 0x06 */ unsigned char index;
    /* 0x07 */ unsigned char unk_07[5];
    /* 0x0C */ unsigned char color[7];
} ShieldSolidWork;  // size = 0x14

#define SHIELD_SOLID_WORK(obj) ((ShieldSolidWork *)(obj)->work)

void atk_sub_level_2_kunai_1_start(Task *task, unsigned char kind);
void atk_sub_level_2_kunai_2_start(Task *task, unsigned char kind);
void atk_sub_level_2_kunai_3_start(Task *task, unsigned char kind);
void atk_sub_level_2_kunai_air_start(Task *task, unsigned char kind);
void atk_sub_level_3_kunai_1_start(Task *task, unsigned char kind);
void atk_sub_level_3_kunai_2_start(Task *task, unsigned char kind);
void atk_sub_level_3_kunai_3_start(Task *task, unsigned char kind);
void atk_sub_level_3_kunai_air_start(Task *task, unsigned char kind);
void atk_sub_slot_next_state(Task *, int);
void atk_sub_level_2_kunai_1_task(Task *task, ObjSolid *obj);
void atk_sub_level_2_kunai_2_task(Task *task, ObjSolid *obj);
void atk_sub_level_2_kunai_3_task(Task *task, ObjSolid *obj);
void atk_sub_level_2_kunai_air_task(Task *task, ObjSolid *obj);
void atk_sub_level_3_kunai_1_task(Task *task, ObjSolid *obj);
void atk_sub_level_3_kunai_2_task(Task *task, ObjSolid *obj);
void atk_sub_level_3_kunai_3_task(Task *task, ObjSolid *obj);
void atk_sub_level_3_kunai_air_task(Task *task, ObjSolid *obj);
void atk_sub_karakuri_camera_start(Task *task, unsigned char kind);
void atk_sub_karakuri_camera_prone_start(Task *task, unsigned char kind);
void atk_sub_karakuri_camera_task(Task *task, Obj *obj);
void atk_sub_karakuri_camera_prone_task(Task *task, ObjSolid *obj);
void atk_sub_hanabi_bakudan_start(Task *task, unsigned char kind);
void atk_sub_hanabi_bakudan_air_start(Task *task, unsigned char kind);
void atk_sub_hanabi_bakudan_prone_start(Task *task, unsigned char kind);
void atk_sub_hanabi_bakudan_task(Task *task, ObjSolid *obj);
void atk_sub_hanabi_bakudan_air_task(Task *task, ObjSolid *obj);
void atk_sub_hanabi_bakudan_prone_task(Task *task, ObjSolid *obj);
void atk_sub_tamekira_start(Task *task, unsigned char kind);
void atk_sub_tamekira_step(Task *task, ObjSolid *obj);
void atk_sub_honoo_no_koban_start(Task *task, unsigned char kind);
void atk_sub_honoo_no_koban_fly(Task *task, ObjSolid *obj);
void atk_sub_nop_start(Task *task, unsigned char kind);
void atk_sub_nop_task(Task *task, Obj *obj);
void atk_sub_level_2_ken_shield_start(Task *task, unsigned char kind);
void atk_sub_level_3_ken_shield_start(Task *task, unsigned char kind);
void atk_sub_level_2_ken_shield_task(Task *task, ObjSolid *obj);
void atk_sub_level_3_ken_shield_task(Task *task, ObjSolid *obj);
void atk_sub_backpack_start(Task *task, unsigned char kind);
void atk_sub_backpack_step(Task *task, Obj *obj);
void atk_sub_set_effect_model(ObjSolid *, int);
void atk_sub_put_on_ground(ObjSolid *, ObjSolid *);
void atk_sub_set_collision(Task *task, int hit_flags, int hit_ref, int hit_kind, int attack_radius,
                           int attack_offset_y, int attack_offset_z);
void atk_sub_copy_pos(ObjSolid *, ObjSolid *);
void atk_sub_copy_scale(ObjSolid *, ObjSolid *);
void atk_sub_copy_rot(ObjSolid *, ObjSolid *);
int atk_sub_raise_byte(unsigned char *, unsigned char, unsigned char);
int atk_sub_lower_byte(unsigned char *, unsigned char, unsigned char);
void atk_sub_copy_bytes_7(unsigned char *, unsigned char *);
void atk_sub_init_work(Task *effect, Task *parent, unsigned char kind);
void atk_sub_place_offset(ObjSolid *src, ObjSolid *dst, float x, float y, float z);
int atk_sub_anim_advance(ObjSolid *, float);
void atk_sub_object_setup(ObjSolid *, ObjSetup *, int);
void atk_sub_object_setup_list(ObjSolid *, ObjSetup *, int, Gfx *);

extern PlayerAnimFrame g_atk_sub_effect_anim[];
extern PlayerAnimFrame g_atk_sub_smoke_anim[];
extern Gfx g_atk_sub_xlu_prim_dl[];

#endif  // ATK_SUB_H
