#ifndef ATK_SHOT_H
#define ATK_SHOT_H

#include "common.h"
#include "structs.h"

typedef struct KiraSolidWork {
    /* 0x00 */ unsigned char unk_00[20];
    /* 0x14 */ unsigned char alpha;
} KiraSolidWork;  // size = 0x18

#define KIRA_SOLID_WORK(obj) ((KiraSolidWork *)(obj)->work)

typedef struct MarkerSolidWork {
    /* 0x00 */ unsigned char unk_00[12];
    /* 0x0C */ Task *target;
    /* 0x10 */ unsigned char shots;
    /* 0x11 */ unsigned char released;
} MarkerSolidWork;  // size = 0x14

#define MARKER_SOLID_WORK(obj) ((MarkerSolidWork *)(obj)->work)

void atk_shot_bazooka_fire_stand(Task *task, unsigned char kind);
void atk_shot_bazooka_fire_air(Task *task, unsigned char kind);
void atk_shot_bazooka_fire_prone(Task *task, unsigned char kind);
void atk_shot_bazooka_task(Task *task, Obj *obj);
void atk_shot_bazooka_air_task(Task *task, Obj *obj);
void atk_shot_bazooka_prone_task(Task *task, Obj *obj);
void atk_shot_gokkan_no_kunai_start(Task *task, unsigned char kind);
void atk_shot_gokkan_no_kunai_task(Task *task, Obj *obj);
void atk_shot_gokkan_no_kunai_spread_start(Task *task, unsigned char kind);
void atk_shot_gokkan_no_kunai_spread_task(Task *task, Obj *obj);
void atk_shot_lockon_start(Task *task, unsigned char kind);
void atk_shot_lockon_step(Task *task, Obj *obj);
void atk_shot_bazooka_spread_fire_stand(Task *task, unsigned char kind);
void atk_shot_bazooka_spread_fire_air(Task *task, unsigned char kind);
void atk_shot_bazooka_spread_fire_prone(Task *task, unsigned char kind);
void atk_shot_bazooka_spread_task(Task *task, Obj *obj);
void atk_shot_bazooka_spread_air_task(Task *task, Obj *obj);
void atk_shot_bazooka_spread_prone_task(Task *task, Obj *obj);
void atk_shot_jyutu_kira_start(Task *task, unsigned char kind);
void atk_shot_jyutu_kira_step(Task *task, ObjSolid *obj);
void atk_shot_saiya_aura_start(Task *task, unsigned char kind);
void atk_shot_saiya_aura_crown_step(Task *task, ObjSolid *obj);

extern Gfx g_atk_shot_weapon_dl[];

#endif  // ATK_SHOT_H
