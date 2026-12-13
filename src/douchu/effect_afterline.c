#include "douchu/effect_afterline.h"
#include "common.h"
#include "macros.h"
#include "structs.h"
#include "douchu/pl_init.h"
#include "douchu/atk_main.h"
#include "douchu/atk_sub.h"
#include "sys/anime.h"
#include "sys/gfx_data.h"
#include "sys/gfx_util.h"
#include "sys/obj_alloc.h"
#include "sys/sys.h"
#include "sys/task.h"
#include "unk.h"

int effect_afterline_build(Task *task, ObjSolid *solid, Vtx *vtx, unsigned char pairs,
                           ObjSolid *pose, unsigned char first_joint, unsigned char second_joint);

// clang-format off

// <<<<< data >>>>>
extern Gfx s_effect_afterline_vtx_dl[];

Gfx s_effect_afterline_dl[] = { gsSPBranchList(s_effect_afterline_vtx_dl) };

Vtx s_effect_afterline_vtx_1[12] = {
    { { {  -5, 120,  50 }, 0, { 0, 0 }, { 255, 255, 255, 200 } } },
    { { {   5, 120,  50 }, 0, { 0, 0 }, { 100, 100, 255, 200 } } },
    { { { -10, 120, 100 }, 0, { 0, 0 }, { 255, 255, 255, 166 } } },
    { { {  10, 120, 100 }, 0, { 0, 0 }, { 100, 100, 255, 166 } } },
    { { { -10, 120, 150 }, 0, { 0, 0 }, { 255, 255, 255, 133 } } },
    { { {  10, 120, 150 }, 0, { 0, 0 }, { 100, 100, 255, 133 } } },
    { { { -10, 120, 200 }, 0, { 0, 0 }, { 255, 255, 255, 100 } } },
    { { {  10, 120, 200 }, 0, { 0, 0 }, { 100, 100, 255, 100 } } },
    { { { -10, 120, 250 }, 0, { 0, 0 }, { 255, 255, 255,  54 } } },
    { { {  10, 120, 250 }, 0, { 0, 0 }, { 100, 100, 255,  54 } } },
    { { { -10, 120, 300 }, 0, { 0, 0 }, { 255, 255, 255,  27 } } },
    { { {  10, 120, 300 }, 0, { 0, 0 }, { 100, 100, 255,  27 } } },
};

Vtx s_effect_afterline_vtx_2[12] = {
    { { { -10, 120, 350 }, 0, { 0, 0 }, { 255, 255, 255,   0 } } },
    { { {  10, 120, 350 }, 0, { 0, 0 }, { 100, 100, 255,   0 } } },
    { { { -10, 120, 400 }, 0, { 0, 0 }, { 255, 255, 255,   0 } } },
    { { {  10, 120, 400 }, 0, { 0, 0 }, { 100, 100, 255,   0 } } },
    { { { -10, 120, 450 }, 0, { 0, 0 }, { 255, 255, 255,   0 } } },
    { { {  10, 120, 450 }, 0, { 0, 0 }, { 100, 100, 255,   0 } } },
    { { { -10, 120, 500 }, 0, { 0, 0 }, { 255, 255, 255,   0 } } },
    { { {  10, 120, 500 }, 0, { 0, 0 }, { 100, 100, 255,   0 } } },
    { { { -10, 120, 550 }, 0, { 0, 0 }, { 255, 255, 255,   0 } } },
    { { {  10, 120, 550 }, 0, { 0, 0 }, { 100, 100, 255,   0 } } },
    { { { -10, 120, 550 }, 0, { 0, 0 }, { 255, 255, 255,   0 } } },
    { { {  10, 120, 550 }, 0, { 0, 0 }, { 100, 100, 255,   0 } } },
};

Gfx s_effect_afterline_vtx_dl[] = {
    gsSPDisplayList(D_8006E110),
    gsSPVertex(s_effect_afterline_vtx_1, 24, 0),
    gsSPEndDisplayList(),
};

unsigned char s_effect_afterline_colors[][6] = {
    { 0xFF, 0xFF, 0xFF, 0xFF, 0x64, 0x64 },
    { 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0xFF },
    { 0xFF, 0xFF, 0xFF, 0x64, 0xFF, 0x64 },
    { 0xFF, 0xFF, 0xFF, 0x64, 0x64, 0xFF },
    { 0xFF, 0xFF, 0xFF, 0x75, 0xEB, 0xFF },
    { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x3B },
    { 0xFF, 0xD6, 0x1F, 0xFF, 0x57, 0x00 },
    { 0xFF, 0xDE, 0xFF, 0xFF, 0x00, 0x82 },
};
// clang-format on

void effect_afterline_init(Task *player, unsigned char kind)
{
    Task *task;
    ObjSolid *solid;
    unsigned char i;

    if (g_pl_init_player->Pcontrol->afterline == NULL) {
        task = func_80034E08(player, g_atk_main_task_funcs[kind], 0);
        if (task != NULL) {
            atk_sub_init_work(task, player, kind);
            solid = func_80035EEC(task, 2, 2);
            if (solid == NULL) {
                task->PAquit = 1;
            } else {
                for (i = 0; i < 6; i++) {
                    solid->SegWave[i] = g_pl_init_player_head->SegWave[i];
                }
                solid->AModel = 0;
                g_pl_init_player->Pcontrol->afterline = task;
            }
        } else {
            PRINTF(("** afterline TSK FAIL00 **\n"));
        }
    }
}

void effect_afterline_main(Task *task, ObjSolid *obj)
{
    ObjSolid a;
    unsigned char i;
    int pad[9];

    Task *effect = g_pl_init_player->Pcontrol->afterline;

    if (effect != NULL) {
        if (task != effect) {
            task->PAquit = 1;
            obj->hidden = 1;
            return;
        }
    }
    if (task->PAcount) {
        if (task->PAcount++ >= 4) {
            task->PAquit = 1;
            obj->hidden = 1;
            return;
        }
    } else {
        task->PAafterline_angle = g_pl_init_player->Pangle;
        obj->time = g_pl_init_player_head->time;
    }
    task->PAafterline_model = g_pl_init_player_head->AModel;
    for (i = 0; i < 6; i++) {
        obj->SegWave[i] = g_pl_init_player_head->SegWave[i];
    }
    a.tx = a.ty = a.tz = 0.0f;
    a.rx = a.ry = a.rz = 0;
    a.sx = a.sy = a.sz = 1.0f;
    for (i = 0; i < 6; i++) {
        a.SegWave[i] = g_pl_init_player_head->SegWave[i];
    }
    a.AModel = (task->PAafterline_model & ANIME_REF_MASK) + ANIME_KIND_ANIME;
    a.time = obj->time;
    if (task->PAcount == 0) {
        if (!anime_locate_joint(NULL, &a, 0x0FFFFF40)) {
            if (effect_afterline_build(task, obj, s_effect_afterline_vtx_1, 6, &a, 0, 2)) {
                g_pl_init_player->Pcontrol->afterline = NULL;
                task->PAcount++;
            } else {
                task->PAafterline_count++;
                if (task->PAafterline_count >= 7) {
                    task->PAafterline_count = 6;
                }
            }
            obj->AModel = ANIME_MODEL(D_8006E170);
        } else {
            if (effect_afterline_build(task, obj, s_effect_afterline_vtx_1, 6, &a, 0, 2)
                || effect_afterline_build(task, obj, s_effect_afterline_vtx_2, 6, &a, 3, 5)) {
                g_pl_init_player->Pcontrol->afterline = NULL;
                task->PAcount++;
            } else {
                task->PAafterline_count++;
                if (task->PAafterline_count >= 7) {
                    task->PAafterline_count = 6;
                }
            }
            obj->AModel = ANIME_MODEL(D_8006E1C8);
        }
    }
    if (task->PAafterline_count == 0) {
        task->PAquit = 1;
        obj->hidden = 1;
    } else {
        obj->header.pri = 9;
        func_8001C970(obj, g_pl_init_player_head);
        obj->sx *= 0.2;
        obj->sy *= 0.2;
        obj->sz *= 0.2;
        func_8001DB04(&obj->rx, &g_pl_init_player->Pcontrol->up.x, 0, task->PAafterline_angle, 0);
        obj->init_glist = (unsigned int)s_effect_afterline_dl | ANIME_GLIST_COPY;
    }
}

int effect_afterline_build(Task *task, ObjSolid *solid, Vtx *vtx, unsigned char pairs,
                           ObjSolid *pose, unsigned char first_joint, unsigned char second_joint)
{
    unsigned int joints[6] = { 0x0FFFFF10, 0x0FFFFF20, 0x0FFFFF30,
                               0x0FFFFF40, 0x0FFFFF50, 0x0FFFFF60 };
    ObjSolid found[2];
    float alpha;
    unsigned char *colors;
    unsigned char index;
    signed char i;
    unsigned char color;
    unsigned char from;

    if (D_8015C5D8.weapon == 1) {
        if (D_8015C608.weapon_level[g_pl_init_player->Pcharacter] == 0) {
            color = g_pl_init_player->Pcharacter;
        } else if (D_8015C608.weapon_level[g_pl_init_player->Pcharacter] == 1) {
            color = 4;
        } else if (D_8015C608.weapon_level[g_pl_init_player->Pcharacter] == 2) {
            color = 5;
        }
    } else if (D_8015C5D8.weapon == 2) {
        if (g_pl_init_player->Pcharacter == CHARACTER_GOEMON) {
            color = 6;
        }
        if (g_pl_init_player->Pcharacter == CHARACTER_EBISUMARU) {
            color = 7;
        }
    }
    alpha = 0.0f;
    index = pairs * 2 - 1;
    for (i = pairs - 1; i >= 0; i--) {
        if (i == 0) {
            if (!anime_locate_joint(&found[0], pose, joints[first_joint])) {
                PRINTF(("DEBUG tmp_sld[0] noting !!\n"));
                return 1;
            }
            if (found[0].sx < 0.2) {
                PRINTF(("DEBUG tmp_sld[0] scl small !!\n"));
                return 1;
            }
            if (!anime_locate_joint(&found[1], pose, joints[second_joint])) {
                PRINTF(("DEBUG tmp_sld[1] noting !!\n"));
                return 1;
            }
            if (found[1].sx < 0.2) {
                PRINTF(("DEBUG tmp_sld[1] scl small !!\n"));
                return 1;
            }
            VTX_AT(vtx, index)
            [0].v.ob[0] = found[1].tx * 5.0f;
            VTX_AT(vtx, index)
            [0].v.ob[1] = found[1].ty * 5.0f;
            VTX_AT(vtx, index)
            [0].v.ob[2] = found[1].tz * 5.0f;
            VTX_AT(vtx, index)
            [-1].v.ob[0] = found[0].tx * 5.0f;
            VTX_AT(vtx, index)
            [-1].v.ob[1] = found[0].ty * 5.0f;
            VTX_AT(vtx, index)
            [-1].v.ob[2] = found[0].tz * 5.0f;
        } else {
            if (task->PAafterline_count < i) {
                from = task->PAafterline_count;
            } else {
                from = index - 2;
            }
            if (i != pairs - 1) {
                VTX_AT(vtx, index)
                [0].v.ob[0] = VTX_AT(vtx, from)[0].v.ob[0];
                VTX_AT(vtx, index)
                [0].v.ob[1] = VTX_AT(vtx, from)[0].v.ob[1];
                VTX_AT(vtx, index)
                [0].v.ob[2] = VTX_AT(vtx, from)[0].v.ob[2];
                VTX_AT(vtx, index)
                [-1].v.ob[0] = VTX_AT(vtx, from)[-1].v.ob[0];
                VTX_AT(vtx, index)
                [-1].v.ob[1] = VTX_AT(vtx, from)[-1].v.ob[1];
                VTX_AT(vtx, index)
                [-1].v.ob[2] = VTX_AT(vtx, from)[-1].v.ob[2];
            } else {
                VTX_AT(vtx, index)
                [0].v.ob[0] = VTX_AT(vtx, index)[-1].v.ob[0] =
                    ((float)VTX_AT(vtx, index)[0].v.ob[0] + VTX_AT(vtx, index)[-1].v.ob[0]) * 0.5;
                VTX_AT(vtx, index)
                [0].v.ob[1] = VTX_AT(vtx, index)[-1].v.ob[1] =
                    ((float)VTX_AT(vtx, index)[0].v.ob[0] + VTX_AT(vtx, index)[-1].v.ob[0]) * 0.5;
                VTX_AT(vtx, index)
                [0].v.ob[2] = VTX_AT(vtx, index)[-1].v.ob[2] =
                    ((float)VTX_AT(vtx, index)[0].v.ob[0] + VTX_AT(vtx, index)[-1].v.ob[0]) * 0.5;
            }
        }
        colors = s_effect_afterline_colors[color];
        VTX_AT(vtx, index)
        [-1].v.cn[0] = colors[0];
        VTX_AT(vtx, index)
        [-1].v.cn[1] = colors[1];
        VTX_AT(vtx, index)
        [-1].v.cn[2] = colors[2];
        VTX_AT(vtx, index)
        [0].v.cn[0] = colors[3];
        VTX_AT(vtx, index)
        [0].v.cn[1] = colors[4];
        VTX_AT(vtx, index)
        [0].v.cn[2] = colors[5];
        VTX_AT(vtx, index)
        [0].v.cn[3] = VTX_AT(vtx, index)[-1].v.cn[3] = alpha;
        alpha += 200.0f / (pairs - 1);
        index -= 2;
        if (alpha > 200.0f) {
            alpha = 200.0f;
        }
    }
    if (task->PAafterline_count == 0) {
        solid->hidden = 1;
    } else {
        solid->hidden = 0;
    }
    return 0;
}
