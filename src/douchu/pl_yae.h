#ifndef PL_YAE_H
#define PL_YAE_H

#include "common.h"
#include "structs.h"

void pl_yae_koryuuta_no_fue(Task *task, ObjSolid *obj);
void pl_yae_koryuuta_no_fue_end(Task *task, ObjSolid *obj);
void pl_yae_level_2_ken_shield_start(Task *task, Obj *obj);
void pl_yae_level_2_ken_shield_hold(Task *task, Obj *obj);
void pl_yae_level_2_ken_shield_end(Task *task, Obj *obj);
void pl_yae_level_3_ken_shield_start(Task *task, Obj *obj);
void pl_yae_level_3_ken_shield_hold(Task *task, Obj *obj);
void pl_yae_level_3_ken_shield_end(Task *task, Obj *obj);
void pl_yae_bazooka(Task *task, Obj *obj);
void pl_yae_bazooka_air(Task *task, Obj *obj);
void pl_yae_bazooka_prone(Task *task, Obj *obj);
void pl_yae_bazooka_spread(Task *task, Obj *obj);
void pl_yae_bazooka_spread_air(Task *task, Obj *obj);
void pl_yae_bazooka_spread_prone(Task *task, Obj *obj);
void pl_yae_ningyo_henge_start(Task *task, ObjSolid *obj);
void pl_yae_ningyo_henge_end(Task *task, ObjSolid *obj);
void pl_yae_ningyo_henge_revert_start(Task *task, ObjSolid *obj);
void pl_yae_ningyo_henge_revert_end(Task *task, ObjSolid *obj);
void pl_yae_mermaid_idle(Task *task, ObjSolid *obj);
void pl_yae_mermaid_swim_start(Task *task, ObjSolid *obj);
void pl_yae_mermaid_swim_end(Task *task, ObjSolid *obj);
void pl_yae_mermaid_swim(Task *task, ObjSolid *obj);
void pl_yae_mermaid_attack_start(Task *task, ObjSolid *obj);
void pl_yae_mermaid_attack(Task *task, ObjSolid *obj);
void pl_yae_mermaid_attack_glide(Task *task, ObjSolid *obj);
void pl_yae_mermaid_attack_end(Task *task, ObjSolid *obj);
void pl_yae_mermaid_attack_repeat_1(Task *task, ObjSolid *obj);
void pl_yae_mermaid_attack_repeat_2(Task *task, ObjSolid *obj);
void pl_yae_mermaid_hurt(Task *task, ObjSolid *obj);
void pl_yae_mermaid_faint(Task *task, Obj *obj);
void pl_yae_mermaid_enter(Task *task);

#endif  // PL_YAE_H
