#ifndef PL_GOEMON_H
#define PL_GOEMON_H

#include "common.h"
#include "structs.h"

void pl_goemon_chain_kiseru_start(Task *task, ObjSolid *obj);
void pl_goemon_chain_kiseru_reel_out(Task *task, ObjSolid *obj);
void pl_goemon_chain_kiseru_end(Task *task, ObjSolid *obj);
void pl_goemon_chain_kiseru_pull_in(Task *task, ObjSolid *obj);
void pl_goemon_chain_kiseru_stand_up(Task *task, ObjSolid *obj);
void pl_goemon_chain_kiseru_start_prone(Task *task, ObjSolid *obj);
void pl_goemon_chain_kiseru_reel_out_prone(Task *task, ObjSolid *obj);
void pl_goemon_chain_kiseru_end_prone(Task *task, ObjSolid *obj);
void pl_goemon_chain_kiseru_pull_in_prone(Task *task, ObjSolid *obj);
void pl_goemon_chain_kiseru_stand_up_prone(Task *task, ObjSolid *obj);
void pl_goemon_chain_kiseru_start_air(Task *task, ObjSolid *obj);
void pl_goemon_chain_kiseru_reel_out_air(Task *task, ObjSolid *obj);
void pl_goemon_throw_koban(Task *task, ObjSolid *obj);
void pl_goemon_throw_koban_prone(Task *task, ObjSolid *obj);
void pl_goemon_throw_koban_air(Task *task, ObjSolid *obj);
void pl_goemon_throw_honoo_no_koban(Task *task, ObjSolid *obj);
void pl_goemon_throw_honoo_no_koban_prone(Task *task, ObjSolid *obj);
void pl_goemon_throw_honoo_no_koban_air(Task *task, ObjSolid *obj);
void pl_goemon_attack_at_frame(Task *task, unsigned char kind, unsigned char state, float time);
void pl_goemon_attack_then_fall(Task *task, unsigned char kind, float time);
void pl_goemon_isshoku_sokuhatsu_start(Task *task, ObjSolid *obj);
void pl_goemon_isshoku_sokuhatsu_end(Task *task, ObjSolid *obj);

#endif  // PL_GOEMON_H
