#ifndef STAGE_MAIN_H
#define STAGE_MAIN_H

#include "common.h"
#include "structs.h"

void stage_main_init_step_1(Task *, Obj *);
void stage_main_backdrop_init(Task *, Obj *);
void stage_main_files_in_use(void);
void stage_main_backdrop_scroll(ObjGbg *, unsigned short, unsigned short);
int stage_main_load_files(unsigned char);
void stage_main_set_mesh(void);
void stage_main_set_stage(void);
void stage_main_pause_tasks(void);
void stage_main_model(Task *, ObjSolid *);

extern StageBackdrops g_stage_main_backdrops[6];
extern AnimeCamera g_stage_main_camera;
extern AnimeLight g_stage_main_light;

#endif  // STAGE_MAIN_H
