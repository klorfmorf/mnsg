#ifndef PL_MAIN_H
#define PL_MAIN_H

#include "common.h"
#include "structs.h"

void pl_main_starter_init(Task *parent, ObjSolid *obj);
void pl_main_update_first(Task *task, ObjSolid *obj);
void pl_main_task_to_last(Task *task, ObjSolid *obj);

#endif  // PL_MAIN_H
