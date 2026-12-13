#ifndef PL_SASUKE_H
#define PL_SASUKE_H

#include "common.h"
#include "structs.h"

void pl_sasuke_combo_attack_step(Task *task, unsigned short kind, unsigned char first,
                                 unsigned char second, int action, unsigned char weapon);
void pl_sasuke_finisher_attack_step(Task *task, unsigned char state, int action);
void pl_sasuke_air_attack_step(Task *task, int action);
void pl_sasuke_pose_attack_objects(Task *, int);
void pl_sasuke_throw_hanabi_bakudan(Task *task, ObjSolid *obj);
void pl_sasuke_throw_hanabi_bakudan_air(Task *task, ObjSolid *obj);
void pl_sasuke_throw_hanabi_bakudan_prone(Task *task, Obj *obj);
void pl_sasuke_chonmage_kougeki(Task *task, ObjSolid *obj);
void pl_sasuke_hikou(Task *task, ObjSolid *obj);
void pl_sasuke_throw_gokkan_no_kunai(Task *task, ObjSolid *obj);
void pl_sasuke_throw_gokkan_no_kunai_spread(Task *task, ObjSolid *obj);
void pl_sasuke_throw_gokkan_no_kunai_end(Task *task, ObjSolid *obj);
void pl_sasuke_throw_gokkan_no_kunai_air(Task *task, ObjSolid *obj);
void pl_sasuke_throw_gokkan_no_kunai_spread_air(Task *task, ObjSolid *obj);
void pl_sasuke_throw_gokkan_no_kunai_prone(Task *task, ObjSolid *obj);
void pl_sasuke_throw_gokkan_no_kunai_spread_prone(Task *task, ObjSolid *obj);

#endif  // PL_SASUKE_H
