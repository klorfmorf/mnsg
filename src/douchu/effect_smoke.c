#include "douchu/effect_smoke.h"
#include "common.h"
#include "macros.h"
#include "structs.h"
#include "douchu/pl_move.h"
#include "douchu/pl_action.h"
#include "douchu/atk_main.h"
#include "douchu/atk_sub.h"
#include "sys/obj_alloc.h"
#include "sys/task.h"
#include "data/common_effect.h"
#include "data/item_effect.h"
#include "unk.h"

void effect_smoke_kemurikun_main(Task *task, ObjSolid *obj);
void effect_smoke_kemurikun_move(Task *task, ObjSolid *obj);
void effect_smoke_kemurikun_set_velocity(Task *task, float x, float y, float z);
int effect_smoke_count_subtasks(Task *task);

// clang-format off

// <<<<< data >>>>>
float s_effect_smoke_ring_dirs[][2] = {
    { 0.8660254f, 0.5f }, { 0.0f, 1.0f }, { -0.8660254f, 0.5f }, { -0.8660254f, -0.5f }, { 0.0f, -1.0f },
    { 0.8660254f, -0.5f }, { 1.5588458f, 0.9f }, { 0.0f, 1.8f }, { -1.5588458f, 0.9f }, { -1.5588458f, -0.9f },
    { 0.0f, -1.8f }, { 1.5588458f, -0.9f },
};
// clang-format on

Task *effect_smoke_kemurikun_make(Task *parent, unsigned char common_model, float x, float y,
                                  float z, float scale, float growth, int life, float life_div)
{
    Task *task;
    ObjSolid *solid;
    unsigned int model;
    Gfx *dl;

    task = func_80034E08(parent, effect_smoke_kemurikun_main, 0);
    if (task == NULL) {
        PRINTF((" KEMURIKUN MAKE FAIL 0\n"));
        return NULL;
    }
    solid = func_80035EEC(task, 2, 1);
    if (solid == NULL) {
        PRINTF((" KEMURIKUN MAKE FAIL 1 \n"));
        task->PAquit = 1;
        return NULL;
    }
    atk_sub_init_work(task, parent, 0);
    task->PAspawn_timer = 1;
    atk_sub_init_work(task, parent, 0);
    task->PAvel.x = 0.0f;
    task->PAvel.y = 0.0f;
    task->PAvel.z = 0.0f;
    task->PAkemuri_step = life / life_div;
    task->PAkemuri_life = life;
    task->PAkemuri_growth = growth;
    dl = DLIST_SOLID_WORK(solid)->list;
    if (common_model == 0) {
        model = ANIME_MODEL(g_item_effect_smoke_dl);
    } else {
        model = ANIME_MODEL(g_common_effect_smoke_dl);
    }
    func_80034680(solid, model, (Gfx *)((unsigned int)dl | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY),
                  scale, scale, scale, x, y, z, ANGLE_BILLBOARD, ANGLE_BILLBOARD, ANGLE_BILLBOARD,
                  0, FILE_COMMON_EFFECT, FILE_ITEM_EFFECT);
    solid->header.pri = 10;
    pl_action_build_tint_dl(0, dl, g_atk_main_xlu_env_dl, 0, 0, 0, 0xE0, 0xD0, 0xB0,
                            task->PAkemuri_life);
    task->PAkemuri_frames = g_atk_sub_smoke_anim;
    task->PAkemuri_index = 0;
    task->PAkemuri_timer = -1;
    atk_main_frames_step(solid, 10, g_atk_sub_smoke_anim, &task->PAkemuri_index,
                         &task->PAkemuri_timer);
    return task;
}

void effect_smoke_kemurikun_main(Task *task, ObjSolid *obj)
{
    PlayerAnim *seq = (PlayerAnim *)&task->PAkemuri_frames;

    task->PAkemuri_life -= task->PAkemuri_step;
    if (task->PAkemuri_life <= 0.0f) {
        func_80034ED4();
        return;
    }
    effect_smoke_kemurikun_move(task, obj);
    atk_main_frames_step(obj, 10, seq->frames, &seq->index, &seq->timer);
    pl_action_build_tint_dl(0, DLIST_SOLID_WORK(obj)->list, g_atk_main_xlu_env_dl, 0, 0, 0, 0xE0,
                            0xD0, 0xB0, (unsigned char)task->PAkemuri_life);
    obj->sx += task->PAkemuri_growth;
    if (obj->sx < 0.0f) {
        obj->sx = 0.0f;
    }
    obj->sy += task->PAkemuri_growth;
    if (obj->sy < 0.0f) {
        obj->sy = 0.0f;
    }
    obj->sz += task->PAkemuri_growth;
    if (obj->sz < 0.0f) {
        obj->sz = 0.0f;
    }
}

void effect_smoke_trail_init(Task *parent, unsigned char kind)
{
    Task *effect;

    if (atk_main_count(parent, kind) == 0 && g_pl_move_ground_hit == 0) {
        effect = func_80034E08(parent, g_atk_main_task_funcs[kind], 0);
        if (effect != NULL) {
            atk_sub_init_work(effect, parent, kind);
            effect->PArun_side = 0;
            effect->PArun_frames = 0;
        } else {
            PRINTF((" PUPUPU SMOKE MAKE FAIL00\n"));
        }
    }
}

void effect_smoke_trail_main(Task *task, ObjSolid *obj)
{
    Task *player = task->PAplayer;
    ObjSolid *model = (ObjSolid *)player->obj_head;
    Task *effect;

    switch (task->PAstate) {
        case 0:
            if (task->PArun_frames < 20) {
                task->PArun_frames++;
                if (task->PArun_side >= 0) {
                    task->PArun_side = -25;
                } else {
                    task->PArun_side = 25;
                }
                effect =
                    effect_smoke_kemurikun_make(task, 0, 0.0f, 0.0f, 0.0f, model->sx * 0.05 / 0.1f,
                                                model->sx * 0.002 / 0.1f, 130, 4.0f);
                if (effect != NULL) {
                    atk_sub_place_offset(model, (ObjSolid *)effect->obj_head, task->PArun_side,
                                         0.0f, -45.0f);
                }
            }
            if (player->Pstate != PLAYER_STATE_RUN || g_pl_move_ground_hit != 0) {
                task->PAstate++;
            }
            break;
        case 1:
            if (effect_smoke_count_subtasks(task) == 0) {
                PRINTF(("RUN SMOKE TSK DEAD\n"));
                task->PAquit = 1;
            }
            break;
    }
}

void effect_smoke_trail_2_init(Task *parent, unsigned char kind)
{
    Task *effect;

    if (atk_main_count(parent, kind) == 0 && g_pl_move_ground_hit == 0) {
        effect = func_80034E08(parent, g_atk_main_task_funcs[kind], 0);
        if (effect != NULL) {
            atk_sub_init_work(effect, parent, kind);
            effect->PArun_side = 0;
            effect->PArun_frames = 0;
        } else {
            PRINTF((" QYUQYU SMOKE MAKE FAIL00\n"));
        }
    }
}

void effect_smoke_trail_2_main(Task *task, ObjSolid *obj)
{
    Task *player = task->PAplayer;
    ObjSolid *model = (ObjSolid *)player->obj_head;
    Task *effect;

    switch (task->PAstate) {
        case 0:
            if (task->PArun_frames < 5) {
                task->PArun_frames++;
                if (task->PArun_side >= 0) {
                    task->PArun_side = -30;
                } else {
                    task->PArun_side = 30;
                }
                effect =
                    effect_smoke_kemurikun_make(task, 0, 0.0f, 0.0f, 0.0f, model->sx * 0.03 / 0.1f,
                                                model->sx * 0.004 / 0.1f, 200, 7.0f);
                if (effect != NULL) {
                    atk_sub_place_offset(model, (ObjSolid *)effect->obj_head, task->PArun_side,
                                         0.0f, 20.0f);
                }
            }
            if (player->Pstate != PLAYER_STATE_STOP_START || g_pl_move_ground_hit != 0) {
                task->PAstate++;
            }
            break;
        case 1:
            if (effect_smoke_count_subtasks(task) == 0) {
                PRINTF(("RUN SMOKE TSK DEAD\n"));
                task->PAquit = 1;
            }
            break;
    }
}

void effect_smoke_puffs_init(Task *parent, unsigned char kind)
{
    Task *effect;

    if (atk_main_count(parent, kind) == 0 && g_pl_move_ground_hit == 0) {
        effect = func_80034E08(parent, g_atk_main_task_funcs[kind], 0);
        if (effect != NULL) {
            atk_sub_init_work(effect, parent, kind);
            effect->PAspawn_timer = 1;
        } else {
            PRINTF((" QYUQYU SMOKE MAKE FAIL00\n"));
        }
    }
}

void effect_smoke_puffs_main(Task *task, ObjSolid *obj)
{
    Task *player = task->PAplayer;
    ObjSolid *model = (ObjSolid *)player->obj_head;
    Task *effect;

    switch (task->PAstate) {
        case 0:
            if (--task->PAspawn_timer == 0) {
                task->PAspawn_timer = 2;
                effect =
                    effect_smoke_kemurikun_make(task, 0, 0.0f, 0.0f, 0.0f, model->sx * 0.08 / 0.1f,
                                                model->sx * 0.0 / 0.1f, 150, 6.0f);
                if (effect != NULL) {
                    atk_sub_place_offset(model, (ObjSolid *)effect->obj_head, 0.0f, 0.0f, 0.0f);
                }
            }
            if (player->Pstate != PLAYER_STATE_SLIDE || g_pl_move_ground_hit != 0) {
                task->PAstate++;
            }
            break;
        case 1:
            if (effect_smoke_count_subtasks(task) == 0) {
                PRINTF(("RUN SMOKE TSK DEAD\n"));
                task->PAquit = 1;
            }
            break;
    }
}

void effect_smoke_ring_init(Task *parent, unsigned char kind)
{
    Task *effect;

    if (atk_main_count(parent, kind) == 0 && g_pl_move_ground_hit == 0) {
        effect = func_80034E08(parent, g_atk_main_task_funcs[kind], 0);
        if (effect != NULL) {
            atk_sub_init_work(effect, parent, kind);
        } else {
            PRINTF((" SUTA SUTA SSS! SMOKE MAKE FAIL00\n"));
        }
    }
}

void effect_smoke_ring_main(Task *task, ObjSolid *obj)
{
    Task *player = task->PAplayer;
    ObjSolid *model = (ObjSolid *)player->obj_head;
    Task *effect;
    ObjSolid *solid;
    int i;

    switch (task->PAstate) {
        case 0:
            for (i = 0; i < 6; i++) {
                effect =
                    effect_smoke_kemurikun_make(task, 0, 0.0f, 0.0f, 0.0f, model->sx * 0.02 / 0.1f,
                                                model->sx * 0.002 / 0.1f, 150, 8.0f);
                if (effect != NULL) {
                    solid = (ObjSolid *)effect->obj_head;
                    atk_sub_place_offset(model, solid, 0.0f, 0.0f, 0.0f);
                    effect_smoke_kemurikun_set_velocity(
                        effect, s_effect_smoke_ring_dirs[i][0] * model->sx / 0.1f, 0.0f,
                        s_effect_smoke_ring_dirs[i][1] * model->sx / 0.1f);
                }
            }
            task->PAstate++;
            break;
        case 1:
            if (effect_smoke_count_subtasks(task) == 0) {
                PRINTF(("RUN SUTA S SMOKE TSK DEAD\n"));
                task->PAquit = 1;
            }
            break;
    }
}

void effect_smoke_ring_2_init(Task *parent, unsigned char kind)
{
    Task *effect;

    if (atk_main_count(parent, kind) == 0 && g_pl_move_ground_hit == 0) {
        effect = func_80034E08(parent, g_atk_main_task_funcs[kind], 0);
        if (effect != NULL) {
            atk_sub_init_work(effect, parent, kind);
        } else {
            PRINTF((" SUTA SUTA LLL! SMOKE MAKE FAIL00\n"));
        }
    }
}

void effect_smoke_ring_2_main(Task *task, ObjSolid *obj)
{
    Task *player = task->PAplayer;
    ObjSolid *model = (ObjSolid *)player->obj_head;
    Task *effect;
    ObjSolid *solid;
    int i;

    switch (task->PAstate) {
        case 0:
            for (i = 6; i < 12; i++) {
                effect =
                    effect_smoke_kemurikun_make(task, 0, 0.0f, 0.0f, 0.0f, model->sx * 0.04 / 0.1f,
                                                model->sx * 0.004 / 0.1f, 150, 16.0f);
                if (effect != NULL) {
                    solid = (ObjSolid *)effect->obj_head;
                    atk_sub_place_offset(model, solid, 0.0f, 0.0f, 0.0f);
                    effect_smoke_kemurikun_set_velocity(
                        effect, s_effect_smoke_ring_dirs[i][0] * model->sx / 0.1f, 0.0f,
                        s_effect_smoke_ring_dirs[i][1] * model->sx / 0.1f);
                }
            }
            task->PAstate++;
            break;
        case 1:
            if (effect_smoke_count_subtasks(task) == 0) {
                PRINTF(("RUN SUTA L SMOKE TSK DEAD\n"));
                task->PAquit = 1;
            }
            break;
    }
}

void effect_smoke_kemurikun_move(Task *task, ObjSolid *obj)
{
    obj->tx += task->PAvel.x;
    obj->ty += task->PAvel.y;
    obj->tz += task->PAvel.z;
}

void effect_smoke_kemurikun_set_velocity(Task *task, float x, float y, float z)
{
    task->PAvel.x = x;
    task->PAvel.y = y;
    task->PAvel.z = z;
}

int effect_smoke_count_subtasks(Task *task)
{
    int count = 0;
    Task *next = task->next;

    while (next != NULL) {
        if (task->priority >= next->priority) {
            break;
        }
        next = next->next;
        count++;
    }
    return count;
}
