#ifndef TASK_H
#define TASK_H

#include "common.h"
#include "structs.h"

void func_80034680(ObjSolid *solid, unsigned int model, Gfx *glist, float sx, float sy, float sz,
                   float tx, float ty, float tz, unsigned short rx, unsigned short ry,
                   unsigned short rz, unsigned short wave0, unsigned short wave1,
                   unsigned short wave2);
void func_80034734(void);
void func_8003488C(TaskFunc exec);
Task *func_80034AB8(Task *prev, TaskFunc exec, unsigned char count);
Task *func_80034B24(TaskFunc exec, unsigned short priority);
Task *func_80034C84(TaskFunc exec, unsigned short priority);
Task *func_80034DD8(TaskFunc exec, unsigned short priority);
Task *func_80034E08(Task *prev, TaskFunc exec, unsigned short priority);
Task *func_80034E68(TaskFunc exec, unsigned short priority);
void func_80034ED4(void);
void func_80034EF8(Task *task);
void func_80034F20(void);
void func_80034F44(Task *task);
void func_80035020(void);
void func_80035044(Task *task);
void func_800351B4(Task *task);
void func_80035204(TaskFunc exec);
void func_80035214(Task *task, TaskFunc exec);
#ifndef NO_PROTO_func_8003521C
void func_8003521C(TaskFunc exec);
#endif
void func_8003522C(Task *task, TaskFunc exec);
void func_80035234(TaskFunc exec);
void func_80035244(Task *task, TaskFunc exec);
void func_8003524C(TaskFunc exec);
void func_800352EC(TaskFunc exec);
void func_800354B4(Task *task, Obj *obj);
Task *func_8003555C(Task *prev, TaskFunc exec, unsigned int model, Gfx *glist, float tx, float ty,
                    float tz, unsigned short rx, unsigned short ry, unsigned short rz, float sx,
                    float sy, float sz, unsigned short wave0, unsigned short wave1,
                    unsigned short priority);
Task *func_80035690(Task *prev, TaskFunc exec, unsigned int model, Gfx *glist, float tx, float ty,
                    float tz, unsigned short rx, unsigned short ry, unsigned short rz, float sx,
                    float sy, float sz, unsigned short wave0, unsigned short wave1,
                    unsigned short priority);
Task *func_80035728(TaskFunc exec, unsigned int model, Gfx *glist, float tx, float ty, float tz,
                    unsigned short rx, unsigned short ry, unsigned short rz, float sx, float sy,
                    float sz, unsigned short wave0, unsigned short wave1);
Task *func_800357BC(Task *prev, TaskFunc exec, unsigned int model, Gfx *glist, float tx, float ty,
                    float tz, unsigned short rx, unsigned short ry, unsigned short rz, float sx,
                    float sy, float sz, unsigned short wave0, unsigned short wave1);
Task *func_80035854(TaskFunc exec, unsigned int model, Gfx *glist, float tx, float ty, float tz,
                    unsigned short rx, unsigned short ry, unsigned short rz, float sx, float sy,
                    float sz, unsigned short wave0, unsigned short wave1);
Task *func_800358E8(Task *prev, TaskFunc exec, unsigned int model, Gfx *glist, float tx, float ty,
                    float tz, unsigned short rx, unsigned short ry, unsigned short rz, float sx,
                    float sy, float sz, unsigned short wave0, unsigned short wave1);
Task *func_80035A5C(Task *task, unsigned int model, Gfx *glist, float tx, float ty, float tz,
                    unsigned short rx, unsigned short ry, unsigned short rz, float sx, float sy,
                    float sz, unsigned short wave0, unsigned short wave2, unsigned short wave1);

extern void *D_8006D320;
extern unsigned short D_8006D324[2];
extern TaskList g_task_list;
extern unsigned short D_8016DAB0;
extern unsigned short D_8016DAB2;
extern Task *D_8016DAB4;

#endif  // TASK_H
