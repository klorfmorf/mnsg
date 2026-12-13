#include "douchu/atk_main.h"
#include "common.h"
#include "douchu/pl_init.h"
#include "douchu/pl_move.h"
#include "douchu/pl_action.h"
#include "douchu/pl_change.h"
#include "douchu/pl_input.h"
#include "douchu/atk_sub.h"
#include "douchu/atk_shot.h"
#include "douchu/effect_crown.h"
#include "douchu/effect_smoke.h"
#include "douchu/effect_afterline.h"
#include "sys/anime.h"
#include "sys/gfx_data.h"
#include "sys/gfx_util.h"
#include "sys/math.h"
#include "sys/obj_alloc.h"
#include "sys/solid_atari.h"
#include "sys/sys.h"
#include "sys/task.h"
#include "sys/vram.h"
#include "sys/wave_uty.h"
#include "data/common_effect.h"
#include "data/goemon_model.h"
#include "data/item_effect.h"
#include "unk.h"

#pragma intrinsic(sqrtf)

void atk_main_hide_models(Task *task);
void atk_main_koban_model_setup(Task *task, Task *player);
void atk_main_koban_fly(Task *task, Obj *obj);
void atk_main_koban_hit_bounce(Task *task);
void atk_main_koban_hit_step(Task *task, ObjSolid *obj);
void atk_main_koban_shadow_step(Task *task, Obj *obj);
void atk_main_koban_trail_add(Task *task, ObjSolid *obj);
void atk_main_koban_trail_step(Task *task, ObjSolid *obj, int keep);
void atk_main_chain_kiseru_throw(Task *task, unsigned char kind);
void atk_main_chain_kiseru_model_setup(Task *attack, Task *player);
void atk_main_chain_kiseru_head_step(Task *task, Obj *obj);
void atk_main_chain_kiseru_head_move(Task *attack, ObjSolid *model, ObjSolid *base, float lift);
void atk_main_chain_kiseru_part_step(Task *task, ObjSolid *obj);
void atk_main_flash_start(Task *task, unsigned char kind);
void atk_main_flash_grow(Task *task, ObjSolid *obj);
void atk_main_flash_swell(Task *task, ObjSolid *obj);
void atk_main_flash_fade(Task *, ObjSolid *);
void atk_main_flash_end(Task *task, Obj *obj);
void atk_main_flash_place(Task *task);

// clang-format off

// <<<<< data >>>>>
PlayerAnimFrame s_atk_main_flash_anim_short[] = {
    { (unsigned int) g_item_effect_tex_smoke_1, 2 },
    { (unsigned int) g_item_effect_tex_smoke_2, 2 },
    { (unsigned int) g_item_effect_tex_smoke_3, 2 },
    { (unsigned int) g_item_effect_tex_smoke_4, 2 },
    { (unsigned int) g_item_effect_tex_smoke_5, 5 },
    { (unsigned int) g_item_effect_tex_smoke_6, 5 },
    { (unsigned int) g_item_effect_tex_smoke_7, 2 },
    { 0, 0 },
};

PlayerAnimFrame s_atk_main_flash_anim_long[] = {
    { (unsigned int) g_item_effect_tex_smoke_1, 3 },
    { (unsigned int) g_item_effect_tex_smoke_2, 3 },
    { (unsigned int) g_item_effect_tex_smoke_3, 3 },
    { (unsigned int) g_item_effect_tex_smoke_4, 3 },
    { (unsigned int) g_item_effect_tex_smoke_5, 3 },
    { (unsigned int) g_item_effect_tex_smoke_6, 3 },
    { (unsigned int) g_item_effect_tex_smoke_7, 2 },
    { (unsigned int) g_item_effect_tex_smoke_8, 2 },
    { (unsigned int) g_item_effect_tex_smoke_9, 1 },
    { 0, 0 },
};

PlayerAnimFrame s_atk_main_koban_trail_anim[] = {
    { (unsigned int) g_item_effect_tex_smoke_1, 3 },
    { (unsigned int) g_item_effect_tex_smoke_2, 3 },
    { (unsigned int) g_item_effect_tex_smoke_3, 3 },
    { (unsigned int) g_item_effect_tex_smoke_4, 3 },
    { 0, 0 },
};

PlayerAnimFrame s_atk_main_koban_anim[] = {
    { (unsigned int) g_item_effect_tex_koban_1, 1 },
    { 0, 0 },
};

TaskFunc g_atk_main_task_funcs[] = {
    NULL,
    atk_main_koban_fly,
    atk_main_chain_kiseru_head_step,
    atk_main_flash_grow,
    atk_sub_level_2_kunai_1_task,
    atk_sub_level_2_kunai_2_task,
    atk_sub_level_2_kunai_3_task,
    atk_sub_level_2_kunai_air_task,
    atk_sub_level_3_kunai_1_task,
    atk_sub_level_3_kunai_2_task,
    atk_sub_level_3_kunai_3_task,
    atk_sub_level_3_kunai_air_task,
    atk_sub_karakuri_camera_task,
    atk_sub_karakuri_camera_prone_task,
    atk_sub_hanabi_bakudan_task,
    atk_sub_hanabi_bakudan_air_task,
    atk_sub_hanabi_bakudan_prone_task,
    atk_sub_tamekira_step,
    atk_sub_honoo_no_koban_fly,
    atk_sub_nop_task,
    atk_sub_level_2_ken_shield_task,
    atk_sub_level_3_ken_shield_task,
    atk_sub_backpack_step,
    atk_shot_bazooka_task,
    atk_shot_bazooka_air_task,
    atk_shot_bazooka_prone_task,
    atk_shot_gokkan_no_kunai_task,
    atk_shot_gokkan_no_kunai_spread_task,
    atk_shot_lockon_step,
    atk_shot_bazooka_spread_task,
    atk_shot_bazooka_spread_air_task,
    atk_shot_bazooka_spread_prone_task,
    effect_crown_follow,
    effect_afterline_main,
    atk_shot_jyutu_kira_step,
    atk_shot_saiya_aura_crown_step,
    effect_smoke_trail_main,
    effect_smoke_trail_2_main,
    effect_smoke_puffs_main,
    effect_smoke_ring_main,
    effect_smoke_ring_2_main,
    effect_crown_rise_step,
    effect_crown_null_task,
};

int s_atk_main_end_marks[] = {
    0, 0, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0,
    0, 1, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    1, 1, 0, 1, 1, 1, 1, 1, 1, 0, 0,
};

Gfx g_atk_main_xlu_env_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2),
    gsDPSetEnvColor(0, 0, 0, 0xFF),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsSPEndDisplayList(),
};
// clang-format on

void atk_main_frames_start(ObjSolid *obj, unsigned short segment, PlayerAnimFrame *frames)
{
    FRAME_ANIM_SOLID_WORK(obj)->frames = frames;
    FRAME_ANIM_SOLID_WORK(obj)->index = 0;
    FRAME_ANIM_SOLID_WORK(obj)->timer = -1;
    atk_main_frames_step_model(obj, segment);
}

void atk_main_frames_step_model(ObjSolid *obj, unsigned short segment)
{
    atk_main_frames_step(obj, segment, FRAME_ANIM_SOLID_WORK(obj)->frames,
                         &FRAME_ANIM_SOLID_WORK(obj)->index, &FRAME_ANIM_SOLID_WORK(obj)->timer);
}

void atk_main_frames_step(ObjSolid *obj, unsigned short segment, PlayerAnimFrame *frames,
                          unsigned char *index, short *timer)
{
    unsigned char count;
    unsigned int image;

    if (frames == NULL || (count = (frames + *index)->frames) == 0) {
        return;
    }
    (*timer)++;
    if (*timer >= count) {
        (*index)++;
        *timer = 0;
    }
    image = (frames + *index)->image;
    if (image == 0) {
        return;
    }
    if (image == 0xFF) {
        *index = 0;
        *timer = 0;
        image = (frames + *index)->image;
    }
    if (segment == 10) {
        obj->SegWave[3].data = obj->SegWave[2].data + image - (segment << 24);
    } else {
        obj->SegWave[3].data = obj->SegWave[1].data + image - (segment << 24);
    }
}

void atk_main_start(Task *task, unsigned char kind)
{
    switch (kind) {
        case ATK_KIND_NONE:
            break;
        case ATK_KIND_KOBAN:
            atk_main_koban_throw(task->Pattack, kind);
            break;
        case ATK_KIND_CHAIN_KISERU:
            atk_main_chain_kiseru_throw(task->Pattack, kind);
            break;
        case ATK_KIND_FLASH:
            atk_main_flash_start(task->Pattack, kind);
            break;
        case ATK_KIND_LEVEL_2_KUNAI_1:
            atk_sub_level_2_kunai_1_start(task->Pattack, kind);
            break;
        case ATK_KIND_LEVEL_2_KUNAI_2:
            atk_sub_level_2_kunai_2_start(task->Pattack, kind);
            break;
        case ATK_KIND_LEVEL_2_KUNAI_3:
            atk_sub_level_2_kunai_3_start(task->Pattack, kind);
            break;
        case ATK_KIND_LEVEL_2_KUNAI_AIR:
            atk_sub_level_2_kunai_air_start(task->Pattack, kind);
            break;
        case ATK_KIND_LEVEL_3_KUNAI_1:
            atk_sub_level_3_kunai_1_start(task->Pattack, kind);
            break;
        case ATK_KIND_LEVEL_3_KUNAI_2:
            atk_sub_level_3_kunai_2_start(task->Pattack, kind);
            break;
        case ATK_KIND_LEVEL_3_KUNAI_3:
            atk_sub_level_3_kunai_3_start(task->Pattack, kind);
            break;
        case ATK_KIND_LEVEL_3_KUNAI_AIR:
            atk_sub_level_3_kunai_air_start(task->Pattack, kind);
            break;
        case ATK_KIND_KARAKURI_CAMERA:
            atk_sub_karakuri_camera_start(task->Pattack, kind);
            break;
        case ATK_KIND_KARAKURI_CAMERA_PRONE:
            atk_sub_karakuri_camera_prone_start(task->Pattack, kind);
            break;
        case ATK_KIND_HANABI_BAKUDAN:
            atk_sub_hanabi_bakudan_start(task->Pattack, kind);
            break;
        case ATK_KIND_HANABI_BAKUDAN_AIR:
            atk_sub_hanabi_bakudan_air_start(task->Pattack, kind);
            break;
        case ATK_KIND_HANABI_BAKUDAN_PRONE:
            atk_sub_hanabi_bakudan_prone_start(task->Pattack, kind);
            break;
        case ATK_KIND_TAMEKIRA:
            atk_sub_tamekira_start(task->Pattack, kind);
            break;
        case ATK_KIND_HONOO_NO_KOBAN:
            atk_sub_honoo_no_koban_start(task->Pattack, kind);
            break;
        case ATK_KIND_NOP:
            atk_sub_nop_start(task->Pattack, kind);
            break;
        case ATK_KIND_LEVEL_2_KEN_SHIELD:
            atk_sub_level_2_ken_shield_start(task->Pattack, kind);
            break;
        case ATK_KIND_LEVEL_3_KEN_SHIELD:
            atk_sub_level_3_ken_shield_start(task->Pattack, kind);
            break;
        case ATK_KIND_BACKPACK:
            atk_sub_backpack_start(task->Pattack, kind);
            break;
        case ATK_KIND_BAZOOKA:
            atk_shot_bazooka_fire_stand(task->Pattack, kind);
            break;
        case ATK_KIND_BAZOOKA_AIR:
            atk_shot_bazooka_fire_air(task->Pattack, kind);
            break;
        case ATK_KIND_BAZOOKA_PRONE:
            atk_shot_bazooka_fire_prone(task->Pattack, kind);
            break;
        case ATK_KIND_GOKKAN_NO_KUNAI:
            atk_shot_gokkan_no_kunai_start(task->Pattack, kind);
            break;
        case ATK_KIND_GOKKAN_NO_KUNAI_SPREAD:
            atk_shot_gokkan_no_kunai_spread_start(task->Pattack, kind);
            break;
        case ATK_KIND_LOCKON:
            atk_shot_lockon_start(task->Pattack, kind);
            break;
        case ATK_KIND_BAZOOKA_SPREAD:
            atk_shot_bazooka_spread_fire_stand(task->Pattack, kind);
            break;
        case ATK_KIND_BAZOOKA_SPREAD_AIR:
            atk_shot_bazooka_spread_fire_air(task->Pattack, kind);
            break;
        case ATK_KIND_BAZOOKA_SPREAD_PRONE:
            atk_shot_bazooka_spread_fire_prone(task->Pattack, kind);
            break;
        case ATK_KIND_CROWN:
            effect_crown_init(task->Pattack, kind);
            break;
        case ATK_KIND_AFTERLINE:
            effect_afterline_init(task->Pattack, kind);
            break;
        case ATK_KIND_JYUTU_KIRA:
            atk_shot_jyutu_kira_start(task->Pattack, kind);
            break;
        case ATK_KIND_SAIYA_AURA:
            atk_shot_saiya_aura_start(task->Pattack, kind);
            break;
        case ATK_KIND_SMOKE_TRAIL:
            effect_smoke_trail_init(task->Pattack, kind);
            break;
        case ATK_KIND_SMOKE_TRAIL_2:
            effect_smoke_trail_2_init(task->Pattack, kind);
            break;
        case ATK_KIND_SMOKE_PUFFS:
            effect_smoke_puffs_init(task->Pattack, kind);
            break;
        case ATK_KIND_SMOKE_RING:
            effect_smoke_ring_init(task->Pattack, kind);
            break;
        case ATK_KIND_SMOKE_RING_2:
            effect_smoke_ring_2_init(task->Pattack, kind);
            break;
        case ATK_KIND_CROWN_RISE:
            effect_crown_rise_init(task->Pattack, kind);
            break;
        case ATK_KIND_CROWN_NULL:
            effect_crown_null_init(task->Pattack, kind);
            break;
    }
}

int atk_main_count(Task *task, unsigned char kind)
{
    int count;
    unsigned short depth = task->priority;
    Task *attack;

    count = 0;
    for (attack = task->next; attack != NULL; attack = attack->next) {
        if (depth >= attack->priority) {
            break;
        }
        if (attack->PAkind == kind) {
            count++;
        }
    }
    return count;
}

int atk_main_get_state(Task *task, unsigned char kind)
{
    Task *root = task->Pattack;
    Task *attack;
    unsigned short depth = task->priority;

    if (!atk_main_count(root, kind)) {
        return -1;
    }
    for (attack = root->next; attack != NULL; attack = attack->next) {
        if (depth >= attack->priority) {
            break;
        }
        if (attack->PAkind == kind) {
            return attack->PAstate;
        }
    }
    return -1;
}

Task *atk_main_find(Task *task, unsigned char kind)
{
    Task *root = task->Pattack;
    Task *attack;
    unsigned short depth = task->priority;

    for (attack = root->next; attack != NULL; attack = attack->next) {
        if (depth >= attack->priority) {
            break;
        }
        if (attack->PAkind == kind) {
            return attack;
        }
    }
    return NULL;
}

void atk_main_end_all(Task *task, int delay)
{
    Task *root = task->Pattack;
    Task *attack;
    unsigned short depth = task->priority;

    for (attack = root->next; attack != NULL; attack = attack->next) {
        if (depth >= attack->priority) {
            break;
        }
        if (attack->PAkind != ATK_KIND_FLASH) {
            attack->PAquit = 1;
            attack->PAquit_delay = delay;
            atk_main_hide_models(attack);
        }
    }
}

void atk_main_end_marked(Task *task, int delay)
{
    Task *root = task->Pattack;
    Task *attack;
    unsigned short depth = task->priority;

    for (attack = root->next; attack != NULL; attack = attack->next) {
        if (depth >= attack->priority) {
            break;
        }
        if (s_atk_main_end_marks[attack->PAkind] == 1) {
            attack->PAquit = 1;
            attack->PAquit_delay = delay;
        }
    }
}

void atk_main_hide_models(Task *task)
{
    ObjSolid *model;

    if (task != NULL) {
        for (model = (ObjSolid *)task->obj_head; model != NULL;
             model = (ObjSolid *)model->header.next) {
            model->hidden = 1;
            model->AModel = 0;
            model->init_glist = NULL;
        }
    }
}

void atk_main_holder_step(Task *task, Obj *obj)
{
    Task *attack;
    unsigned short depth = task->priority;
    Task *prev;

    for (attack = task->next; attack != NULL; attack = attack->next) {
        if (depth >= attack->priority) {
            break;
        }
        if (attack->PAquit) {
            if (attack->PAquit_delay-- <= 0) {
                attack->PAquit_delay = 0;
                prev = attack->prev;
                func_80034EF8(attack);
                attack = prev;
            }
        }
    }
}

Task *atk_main_koban_throw(Task *task, unsigned char kind)
{
    Task *player = task->PAplayer;
    Task *thrown;
    ObjSolid *player_model = (ObjSolid *)player->obj_head;
    ObjSolid *model;
    Task *shadow;
    ObjSolid *shadow_model;
    float radius = 45.0f;
    float x;
    float y;
    float z;
    float dir_x;
    float dir_y;
    float dir_z;
    int low = player->Pstate == PLAYER_STATE_THROW_KOBAN_PRONE
           || player->Pstate == PLAYER_STATE_THROW_HONOO_NO_KOBAN_PRONE;
    int count;
    unsigned char collision_kind;
    int max = 2;
    short cost;

    if (kind == ATK_KIND_KOBAN) {
        max = 4;
    } else {
        max = 2;
    }
    if (kind == ATK_KIND_KOBAN) {
        collision_kind = 0x1F;
    } else {
        collision_kind = 0x1B;
    }
    if (kind == ATK_KIND_KOBAN) {
        cost = -1;
    } else {
        cost = -3;
    }
    count = atk_main_count(task, kind);
    if (count >= max) {
        return NULL;
    }
    thrown = func_80034E08(task, g_atk_main_task_funcs[kind], 0);
    if (thrown == NULL) {
        return NULL;
    }
    if (func_80035EEC(thrown, 2, 1) == NULL) {
        PRINTF(("**** KOBAN QUIT 00 ****\n"));
        thrown->PAquit = 1;
        return NULL;
    }
    model = (ObjSolid *)thrown->obj_head;
    atk_main_koban_model_setup(thrown, player);
    pl_change_add_ryo(cost);
    thrown->PAplayer = player;
    thrown->PAkind = kind;
    thrown->PAcount = 0;
    thrown->PAindex = 0;
    thrown->PAkoban_puff_timer = 0;
    thrown->PAstate = 0;
    atk_sub_set_collision(thrown, 2, -1, collision_kind, radius, 0, 0);
    if (low) {
        x = 0;
    } else {
        x = 0;
    }
    if (low) {
        y = 5.2f;
    } else {
        y = 10.4f;
    }
    if (low) {
        z = 8.8f;
    } else {
        z = 8.8f;
    }
    func_80033898(player_model->rx, player_model->ry, player_model->rz, &x, &y, &z);
    model->tx = player_model->tx + x;
    model->ty = player_model->ty + y;
    model->tz = player_model->tz + z;
    dir_y = dir_x = 0.0f;
    dir_z = 6.0f;
    func_80033898(player_model->rx, player_model->ry, player_model->rz, &dir_x, &dir_y, &dir_z);
    thrown->PAvel.x = dir_x;
    thrown->PAvel.y = dir_y;
    thrown->PAvel.z = dir_z;
    thrown->PAkoban_dir_x = dir_x;
    thrown->PAkoban_dir_y = dir_y;
    thrown->PAkoban_dir_z = dir_z;
    func_8001D394((Vec3f *)&thrown->PAkoban_dir_x);
    thrown->PAkoban_roll = func_8001DA08(0x3FF);
    shadow = func_80034E08(thrown, atk_main_koban_shadow_step, 0);
    if (shadow != NULL) {
        if (func_80035EEC(shadow, 2, 1) != NULL) {
            shadow_model = (ObjSolid *)shadow->obj_head;
            atk_sub_set_effect_model(shadow_model, 5);
            atk_sub_copy_pos(model, shadow_model);
            shadow_model->sx = 0.12f;
            shadow_model->sy = shadow_model->sz = 0.18f;
            shadow->PAplayer = player;
            shadow->PAshadow_thrown = thrown;
            shadow->PAshadow_rot_x = player_model->rx;
            shadow->PAshadow_rot_y = player_model->ry;
            shadow->PAshadow_rot_z = player_model->rz;
        }
    }
    return thrown;
}

void atk_main_koban_model_setup(Task *task, Task *player)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    func_80034680(model, ANIME_MODEL(g_goemon_model_koban_dl),
                  (Gfx *)((unsigned int)D_8006D920 | ANIME_GLIST_RELOAD), 0.165f, 0.165f, 0.165f,
                  0.0f, 0.0f, 0.0f, 0, 0, 0, 0, FILE_GOEMON_MODEL, FILE_ITEM_EFFECT);
    model->SegWave[1].data = g_pl_change_model_file_addrs[player->Pjoypad];
    atk_main_frames_start(model, 10, s_atk_main_koban_anim);
    model->header.pri = 2;
}

void atk_main_koban_fly(Task *task, Obj *obj)
{
    ObjSolid *model = (ObjSolid *)obj;
    ColHit ray;

    if (task->PAcount != 0) {
        ray = func_8002A458(model->tx, model->ty, model->tz, task->PAkoban_dir_x,
                            task->PAkoban_dir_y, task->PAkoban_dir_z);
    } else {
        ray.result = 0;
    }
    if (++task->PAcount >= 120 || task->PAplayer->Pcharacter != CHARACTER_GOEMON) {
        PRINTF(("**** KOBAN QUIT 01 ****\n"));
        task->PAquit = 1;
    } else if (task->hit != NULL || ray.result == COL_HIT) {
        if (ray.result == COL_HIT) {
            model->tx += ray.hit_x;
            model->ty += ray.hit_y;
            model->tz += ray.hit_z;
        }
        atk_main_koban_hit_bounce(task);
        func_8003521C(atk_main_koban_hit_step);
        task->PAstate++;
        task->hit_flags &= ~2;
    } else {
        model->tx += task->PAvel.x;
        model->ty += task->PAvel.y;
        model->tz += task->PAvel.z;
        task->PAkoban_roll = (task->PAkoban_roll + 0x80) & ANGLE_MASK;
        func_8001DB04(&model->rx, &task->PAkoban_dir_x, 0, task->PAkoban_roll, 0);
        atk_main_koban_trail_step(task, model, 0);
        atk_main_koban_trail_add(task, model);
    }
}

void atk_main_koban_hit_bounce(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    PRINTF(("**** KOBAN QUIT 03 ****\n"));
    model->AModel = (unsigned int)g_goemon_model_koban_bounce + ANIME_KIND_ANIME;
    model->sx = model->sy = model->sz = 0.3f;
    model->time = 0.0f;
    task->PAkoban_dir_x *= -1.0;
    task->PAkoban_dir_y *= -1.0;
    task->PAkoban_dir_z *= -1.0;
    func_8001DB04(&model->rx, &task->PAkoban_dir_x, 0, task->PAkoban_roll, 0);
}

void atk_main_koban_hit_step(Task *task, ObjSolid *obj)
{
    float frame;

    atk_main_koban_trail_step(task, obj, 1);
    frame = obj->time + 1.5f;
    obj->time = frame;
    if ((*anime_frame_count)(obj)-1.0f <= frame) {
        obj->AModel = 0;
        if (task->PAindex == 0) {
            PRINTF(("**** KOBAN QUIT 02 ****\n"));
            task->PAquit = 1;
        }
    }
}

void atk_main_koban_shadow_step(Task *task, Obj *obj)
{
    Task *shadow = task;
    ObjSolid *model = (ObjSolid *)obj;
    Task *thrown = shadow->PAshadow_thrown;
    unsigned char state = ((Task *)shadow->PAshadow_thrown)->PAstate;
    ObjSolid *throw_model = (ObjSolid *)thrown->obj_head;
    ColHit ray;
    float scale;

    if (state == 0) {
        ray = func_8002A718(throw_model->tx, throw_model->ty, throw_model->tz);
        if (ray.result != 0) {
            model->hidden = 0;
            scale = (10.4f + ray.hit_y) / (10.4f * 100.0);
            model->sx = ABS(func_80003EA0(thrown->PAkoban_roll)) * 0.12f + scale;
            model->sz = model->sy = scale + 0.18f;
            model->tx = throw_model->tx;
            model->ty = throw_model->ty + ray.hit_y + 0.1;
            model->tz = throw_model->tz;
            func_8001DB04(&model->rx, &ray.normal_x, shadow->PAshadow_rot_x, shadow->PAshadow_rot_y,
                          shadow->PAshadow_rot_z);
        } else {
            model->hidden = 1;
        }
    } else {
        model->hidden = 1;
    }
}

void atk_main_koban_trail_add(Task *task, ObjSolid *obj)
{
    ObjSolid *puff;
    Gfx *list;
    float x;
    float y;
    float z;

    if (task->PAindex >= 10) {
        return;
    }
    task->PAkoban_puff_timer++;
    if (task->PAkoban_puff_timer < 2) {
        return;
    }
    task->PAkoban_puff_timer = 0;
    task->PAindex++;
    puff = (ObjSolid *)func_80035EEC(task, 2, 1);
    if (puff == NULL) {
        return;
    }
    list = (Gfx *)&task->PAkoban_list;
    func_80034680(puff, ANIME_MODEL(g_common_effect_koban_puff_dl),
                  (Gfx *)((unsigned int)list | ANIME_GLIST_COPY), 0.075f, 0.075f, 0.075f, 0.0f,
                  1.0f, 0.0f, ANGLE_BILLBOARD, ANGLE_BILLBOARD, ANGLE_BILLBOARD, 0,
                  FILE_COMMON_EFFECT, FILE_ITEM_EFFECT);
    if (task->PAindex == 1) {
        pl_action_build_tint_dl(0, list, g_atk_main_xlu_env_dl, 0, 0, 0, 0xFF, 0xFA, 0x57, 0xD0);
    }
    atk_main_frames_start(puff, 10, s_atk_main_koban_trail_anim);
    puff->header.pri = 7;
    x = 0.0f;
    y = -2.0f;
    z = 5.0f;
    func_80033898(obj->rx, obj->ry, obj->rz, &x, &y, &z);
    puff->tx = obj->tx + x;
    puff->ty = obj->ty + y;
    puff->tz = obj->tz + z;
    FRAME_ANIM_SOLID_WORK(puff)->vel_x = -x / 20.0f;
    FRAME_ANIM_SOLID_WORK(puff)->vel_y = -y / 20.0f;
    FRAME_ANIM_SOLID_WORK(puff)->vel_z = -z / 20.0f;
}

void atk_main_koban_trail_step(Task *task, ObjSolid *obj, int keep)
{
    ObjSolid *puff = (ObjSolid *)obj->header.next;

    while (puff != NULL) {
        atk_main_frames_step_model(puff, 10);
        puff->sx -= 0.3f / 80;
        puff->sy -= 0.3f / 80;
        puff->sz -= 0.3f / 80;
        puff->tx += FRAME_ANIM_SOLID_WORK(puff)->vel_x;
        puff->ty += FRAME_ANIM_SOLID_WORK(puff)->vel_y;
        puff->tz += FRAME_ANIM_SOLID_WORK(puff)->vel_z;
        if (puff->sx <= 0.0f) {
            puff = (ObjSolid *)func_80036158(task, obj->header.next, 1);
            task->PAindex--;
            if (!keep) {
                task->PAkoban_puff_timer = 2;
            }
        } else {
            puff = (ObjSolid *)puff->header.next;
        }
    }
}

void atk_main_chain_kiseru_throw(Task *task, unsigned char kind)
{
    Task *player = task->PAplayer;
    ObjSolid *player_model = (ObjSolid *)player->obj_head;
    Task *pipe;
    ObjSolid *model;
    ObjSolid *second;
    Task *part;
    int i;
    float x;
    float y;
    float z;
    float vel_x;
    float vel_y;
    float vel_z;
    float accel_x;
    float accel_y;
    float accel_z;
    ObjSolid *part_model;
    float sag_x;
    float sag_y;
    float sag_z;
    int low = player->Pstate == PLAYER_STATE_CHAIN_KISERU_START_PRONE;

    if (atk_main_count(task, kind) != 0) {
        return;
    }
    pipe = (Task *)func_80034E08(task, g_atk_main_task_funcs[kind], 0);
    if (pipe == NULL) {
        PRINTF(("**** C-KISERU QUIT 0 ****\n"));
        return;
    }
    atk_sub_init_work(pipe, task, kind);
    if (func_80035EEC(pipe, 2, 1) == NULL) {
        PRINTF(("**** C-KISERU QUIT 1 ****\n"));
        pipe->PAquit = 1;
        return;
    }
    model = (ObjSolid *)pipe->obj_head;
    atk_main_chain_kiseru_model_setup(pipe, player);
    pipe->PAchain_unk_5c = 0;
    pipe->PAchain_unk_76 = 0;

    x = low ? 0.f : 0.f;
    y = low ? 3.0f : 4.0f;
    z = low ? 11.5f : 14.0f;
    func_80033898(player_model->rx, player_model->ry, player_model->rz, &x, &y, &z);
    model->tx = player_model->tx + x;
    model->ty = player_model->ty + y;
    model->tz = player_model->tz + z;
    pipe->PAchain_start_x = x;
    pipe->PAchain_offset_x = pipe->PAchain_start_x;
    pipe->PAchain_start_y = y;
    pipe->PAchain_offset_y = pipe->PAchain_start_y;
    pipe->PAchain_start_z = z;
    pipe->PAchain_offset_z = pipe->PAchain_start_z;
    vel_y = vel_x = 0.0f;
    vel_z = low ? 42.2f : 41.2f;
    func_80033898(player_model->rx, player_model->ry, player_model->rz, &vel_x, &vel_y, &vel_z);
    pipe->PAchain_launch_x = vel_x;
    pipe->PAvel.x = pipe->PAchain_launch_x;
    pipe->PAchain_launch_y = vel_y;
    pipe->PAvel.y = pipe->PAchain_launch_y;
    pipe->PAchain_launch_z = vel_z;
    pipe->PAvel.z = pipe->PAchain_launch_z;
    pipe->PAchain_launch_sq = vel_x * vel_x + vel_y * vel_y + vel_z * vel_z;
    accel_y = accel_x = 0.0f;
    accel_z = low ? -42.2f / 6 : -41.2f / 6;
    func_80033898(player_model->rx, player_model->ry, player_model->rz, &accel_x, &accel_y,
                  &accel_z);
    pipe->PAaccel.x = accel_x;
    pipe->PAaccel.y = accel_y;
    pipe->PAaccel.z = accel_z;
    atk_sub_set_collision(pipe, 2, -1, 21, 30, 0, 0);
    pipe->PAchain_unk_74 = 12;
    second = (ObjSolid *)func_80035EEC(pipe, 2, 1);
    if (second != NULL) {
        func_80034680(second, ANIME_MODEL(g_goemon_model_chain_kiseru_2_dl),
                      (Gfx *)((unsigned int)D_8006D920 | ANIME_GLIST_RELOAD), 0.09f, 0.09f, 0.09f,
                      model->tx, model->ty, model->tz, ANGLE_BILLBOARD, ANGLE_BILLBOARD,
                      ANGLE_BILLBOARD, 0, FILE_GOEMON_MODEL, g_sys->common_wave_no);
        second->SegWave[1].data = g_pl_change_model_file_addrs[player->Pjoypad];
        pipe->PAchain_model2 = second;
    }
    sag_y = sag_x = 0;
    sag_z = 2.5f;
    func_80033898(player_model->rx, player_model->ry, player_model->rz, &sag_x, &sag_y, &sag_z);
    for (i = 0; i < 8; i++) {
        part = (Task *)func_800358E8(
            pipe, atk_main_chain_kiseru_part_step, ANIME_MODEL(g_goemon_model_chain_kiseru_link_dl),
            (Gfx *)((unsigned int)D_8006D920 | ANIME_GLIST_RELOAD), model->tx, model->ty, model->tz,
            ANGLE_BILLBOARD, ANGLE_BILLBOARD, ANGLE_BILLBOARD, 0.045f, 0.045f, 0.045f, 0,
            FILE_GOEMON_MODEL);
        if (part == NULL) {
            PRINTF(("**** C-KISERU PARTS DELETE 00 ****\n"));
            return;
        }
        part_model = (ObjSolid *)part->obj_head;
        if (part_model == NULL) {
            PRINTF(("**** C-KISERU PARTS DELETE 01 ****\n"));
            return;
        }
        part->PAplayer = player;
        part->PAlink_pipe = pipe;
        part->PAlink_index = i;
        part_model->SegWave[1].data = g_pl_change_model_file_addrs[player->Pjoypad];
        atk_sub_set_collision(part, 2, -1, 21, 30, 0, 0);
        part->PAlink_sag_x = sag_x;
        part->PAlink_sag_y = sag_y;
        part->PAlink_sag_z = sag_z;
    }
}

void atk_main_chain_kiseru_model_setup(Task *attack, Task *player)
{
    ObjSolid *model = (ObjSolid *)attack->obj_head;
    ObjSolid *player_model = (ObjSolid *)player->obj_head;

    func_80034680(model, ANIME_MODEL(g_goemon_model_chain_kiseru_dl),
                  (Gfx *)((unsigned int)D_8006D920 | ANIME_GLIST_RELOAD), 0.09f, 0.09f, 0.09f, 0.0f,
                  0.0f, 0.0f, player_model->rx, player_model->ry, player_model->rz, 0,
                  FILE_GOEMON_MODEL, 0);
    model->SegWave[1].data = g_pl_change_model_file_addrs[player->Pjoypad];
    model->header.pri = 10;
}

void atk_main_chain_kiseru_nop_1(Task *task, Obj *obj) {}

void atk_main_chain_kiseru_head_step(Task *task, Obj *obj)
{
    Task *pipe = (Task *)task;
    ObjSolid *model = (ObjSolid *)obj;
    Task *player = pipe->PAplayer;
    int low;
    ObjSolid *player_model = (ObjSolid *)player->obj_head;
    float speed;

    float dist;
    Vec3f start;
    Task *target;
    ColHit ray;

    low = pipe->PAplayer->Pstate == PLAYER_STATE_CHAIN_KISERU_START_PRONE
       || player->Pstate == PLAYER_STATE_CHAIN_KISERU_REEL_OUT_PRONE;
    pipe->hit_by = NULL;
    pipe->hit = NULL;
    switch (pipe->PAstate) {
        case 0:
            atk_main_chain_kiseru_head_move(pipe, model, player_model, 0);
            speed = SQ(pipe->PAvel.z) + (SQ(pipe->PAvel.x) + SQ(pipe->PAvel.y));
            if (ABS(speed) < 1e-05) {
                pipe->PAstate = 1;
            }
            ray = func_8002A458(model->tx - pipe->PAvel.x, model->ty - pipe->PAvel.y,
                                model->tz - pipe->PAvel.z, pipe->PAvel.x, pipe->PAvel.y,
                                pipe->PAvel.z);
            if (ray.result == COL_HIT) {
                target = (Task *)ray.obj;
                if (target != NULL && target->Etype == 0x196) {
                    pipe->PAcount++;
                } else {
                    pipe->PAvel.x *= -1.0f;
                    pipe->PAvel.y *= -1.0f;
                    PRINTF_DEAD(("**** CHEAD rtn ****\n"));
                    pipe->PAvel.z *= -1.0f;
                    pipe->PAstate = 1;
                }
            } else {
                pipe->PAcount++;
            }
            break;
        case 1:
            atk_main_chain_kiseru_head_move(pipe, model, player_model, 0);
            if (pipe->PAcount == 0 || --pipe->PAcount == 0) {
                model->tx = pipe->PAchain_start_x + player_model->tx;
                model->ty = pipe->PAchain_start_y + player_model->ty;
                model->tz = pipe->PAchain_start_z + player_model->tz;
                pipe->PAstate = 3;
            }
            break;
        case 2:
            if (low) {
                start.x = 0;
            } else {
                start.x = 0;
            }
            if (low) {
                start.y = 3.0f;
            } else {
                start.y = 4.0f;
            }
            if (low) {
                start.z = 11.5f;
            } else {
                start.z = 14.0f;
            }
            func_80033898(player_model->rx, player_model->ry, player_model->rz, &start.x, &start.y,
                          &start.z);
            pipe->PAchain_start_x = start.x;
            pipe->PAchain_start_y = start.y;
            pipe->PAchain_start_z = start.z;
            dist = SQ(model->tx - player_model->tx) + SQ(model->ty - player_model->ty)
                 + SQ(model->tz - player_model->tz);
            dist = sqrtf(dist);
            if (dist <= 8.6602540378443997) {
                pipe->PAstate = 3;
            }
            break;
        case 3:
            pipe->PAquit = 1;
            break;
    }
    atk_sub_copy_pos(model, pipe->PAchain_model2);
    ((ObjSolid *)pipe->PAchain_model2)->hidden = 0;
}

void atk_main_chain_kiseru_head_move(Task *attack, ObjSolid *model, ObjSolid *base, float lift)
{
    attack->PAvel.x += attack->PAaccel.x;
    attack->PAvel.y += attack->PAaccel.y;
    attack->PAvel.z += attack->PAaccel.z;
    attack->PAchain_offset_x += attack->PAvel.x;

    // clang-format off
    attack->PAchain_offset_y += attack->PAvel.y; attack->PAchain_offset_z += attack->PAvel.z;
    // clang-format on
    model->tx = attack->PAchain_offset_x + base->tx;
    model->ty = attack->PAchain_offset_y + base->ty + lift;
    model->tz = attack->PAchain_offset_z + base->tz;
}

void atk_main_chain_kiseru_nop_2(Task *task, Obj *obj) {}

void atk_main_chain_kiseru_nop_3(Task *task, Obj *obj) {}

void atk_main_chain_kiseru_part_step(Task *task, ObjSolid *obj)
{
    Task *pipe = task->PAlink_pipe;
    ObjSolid *pipe_model = (ObjSolid *)pipe->obj_head;
    ObjSolid *player_model = (ObjSolid *)task->PAplayer->obj_head;
    float start_x = pipe->PAchain_start_x;
    float start_y = pipe->PAchain_start_y;
    float start_z = pipe->PAchain_start_z;
    float x;
    float y;
    float z;

    if (pipe->PAstate == 3) {
        obj->hidden = 1;
        return;
    }
    obj->hidden = 0;
    x = player_model->tx + start_x;
    obj->tx = ((pipe_model->tx - x - task->PAlink_sag_x) / 9.0f) * (8 - task->PAlink_index) + x;
    y = player_model->ty + start_y;
    obj->ty = ((pipe_model->ty - y - task->PAlink_sag_y) / 9.0f) * (8 - task->PAlink_index) + y;
    z = player_model->tz + start_z;
    obj->tz = ((pipe_model->tz - z - task->PAlink_sag_z) / 9.0f) * (8 - task->PAlink_index) + z;
}

void atk_main_chain_kiseru_latch(Task *pipe, Task *player, Task *target)
{
    ObjSolid *model = (ObjSolid *)pipe->obj_head;
    ObjSolid *player_model = (ObjSolid *)player->obj_head;
    ObjSolid *target_model = (ObjSolid *)target->obj_head;
    float dist;
    Vec3f start;
    int low = player->Pstate == PLAYER_STATE_CHAIN_KISERU_START_PRONE
           || player->Pstate == PLAYER_STATE_CHAIN_KISERU_REEL_OUT_PRONE;

    PRINTF(("**** manji hit!! ****\n"));
    model->tx = target_model->tx;
    model->ty = target_model->ty;
    model->tz = target_model->tz;
    model->hidden = 1;
    player->Pcontrol->forced_move = 3;
    player->Pcontrol->forced_angle =
        pl_move_dir_to_point(player, target_model->tx, target_model->ty, target_model->tz);
    player->Pangle = player->Pcontrol->forced_angle;
    player->Pcontrol->forced_speed = 1.560606f;
    player->Pmax_speed = 18.727272f;
    player->Pmove_accel = 18.727272f;
    player->Pvel_x = 0.0f;
    player->Pvel_y = 0.0f;
    player->Pvel_z = 0.0f;
#ifndef JAPAN_0
    player->Pground_normal.x = 0;
    player->Pground_normal.z = 0;
    player->Pground_normal.y = 1;
#endif
    player_model->ty = target_model->ty - 5.0f + 2.0f;
    player->Pjimen = 0;
    if (low) {
        start.x = 0;
    } else {
        start.x = 0;
    }
    if (low) {
        start.y = 3.0f;
    } else {
        start.y = 4.0f;
    }
    if (low) {
        start.z = 11.5f;
    } else {
        start.z = 14.0f;
    }
    func_80033898(player_model->rx, player_model->ry, player_model->rz, &start.x, &start.y,
                  &start.z);
    pipe->PAchain_start_x = start.x;
    pipe->PAchain_start_y = start.y;
    pipe->PAchain_start_z = start.z;
    dist = sqrtf(SQ(target_model->tx - player_model->tx) + SQ(target_model->ty - player_model->ty)
                 + SQ(target_model->tz - player_model->tz));
    if ((float)(dist
                - (player->Pstate == PLAYER_STATE_CHAIN_KISERU_REEL_OUT_PRONE ? 20.1602540378444
                                                                            : 22.6602540378444))
        <= 0.0f) {
        PRINTF(("****  CHAIN HEAD RTN ****\n"));
        pipe->PAstate = 3;
    } else {
        pipe->PAstate = 2;
    }
    atk_sub_copy_pos(model, pipe->PAchain_model2);
    ((ObjSolid *)pipe->PAchain_model2)->hidden = 1;
    PRINTF(("****  CHAIN HEAD END ****\n"));
}

void atk_main_flash_start(Task *task, unsigned char kind)
{
    Task *player = task->PAplayer;
    ObjSolid *player_model = (ObjSolid *)player->obj_head;
    Task *flash;
    ObjSolid *model;
    Gfx *list;
    Vec3f *offset;
    Vec3f *drift;
    int i;
    PlayerAnimFrame *frames[6] = { s_atk_main_flash_anim_short, s_atk_main_flash_anim_long,
                                   s_atk_main_flash_anim_long,  s_atk_main_flash_anim_short,
                                   s_atk_main_flash_anim_long,  s_atk_main_flash_anim_short };
    unsigned char shades[6] = { 0xFF, 0x80, 0x90, 0xFF, 0xC0, 0xFF };
    float offset_x[6] = { 0.0f, 0.0f, 12.5f, -12.5f, -32.5f, 0.0f };
    float offset_y[6] = { 45.0f, 75.0f, 45.0f, 15.0f, 45.0f, 130.0f };
    float drift_y[6] = { 4.0f, 6.0f, 2.5f, 2.0f, 5.0f, 2.5f };
    float drift_z[6] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };

    for (i = 0; i < 6; i++) {
        flash = (Task *)func_800358E8(task, g_atk_main_task_funcs[kind],
                                      ANIME_MODEL(g_common_effect_flash_dl),
                                      (Gfx *)((unsigned int)D_8006D920 | ANIME_GLIST_RELOAD), 0.0f,
                                      1.0f, 0.0f, ANGLE_BILLBOARD, ANGLE_BILLBOARD, ANGLE_BILLBOARD,
                                      0.03f, 0.03f, 0.03f, 0, FILE_COMMON_EFFECT);
        if (flash == NULL) {
            return;
        }
        flash->PAplayer = player;
        flash->PAkind = kind;
        flash->PAstate = 0;
        flash->PAindex = i;
        flash->PAflash_alpha = 0xFF;
        flash->PAflash_shade = shades[i];
        list = (Gfx *)&flash->PAflash_list;
        pl_action_build_tint_dl(0, list, g_atk_main_xlu_env_dl, 0, 0, 0, flash->PAflash_shade,
                                flash->PAflash_shade, flash->PAflash_shade, flash->PAflash_alpha);
        model = (ObjSolid *)flash->obj_head;
        if (model == NULL) {
            return;
        }
        model->SegWave[2].wave_no = FILE_ITEM_EFFECT;
        func_80014218(model);
        model->init_glist = (unsigned int)list | ANIME_GLIST_COPY;
        atk_main_frames_start(model, 10, frames[i]);
        model->header.pri = 7;
        model->disabled = 0;
        offset = (Vec3f *)&flash->PAflash_offset_x;
        offset->x = offset_x[i] * player_model->sx;
        offset->y = offset_y[i] * player_model->sy;
        offset->z = 0;
        atk_main_flash_place(flash);
        drift = (Vec3f *)&flash->PAflash_drift_x;
        drift->x = 0;
        drift->y = drift_y[i] * player_model->sy;
        drift->z = drift_z[i] * player_model->sz;
    }
}

void atk_main_flash_grow(Task *task, ObjSolid *obj)
{
    float drift_x[6] = { 0.0f, 2.5f, 2.0f, -2.5f, -1.0f, 0.0f };
    ObjSolid *player_model = (ObjSolid *)task->PAplayer->obj_head;

    atk_main_flash_place(task);
    atk_main_frames_step_model(obj, 10);
    obj->sx += 0.01f;
    obj->sy = obj->sz = obj->sx;
    if (obj->sx >= 0.13f) {
        task->PAflash_drift_x = drift_x[task->PAindex] * player_model->sx;
        task->PAflash_drift_y *= 0.5;
        task->PAstate = 1;
        task->PAflash_drift_z = 0.0f;
        func_8003521C(atk_main_flash_swell);
    }
}

void atk_main_flash_swell(Task *task, ObjSolid *obj)
{
    atk_main_flash_place(task);
    atk_main_frames_step_model(obj, 10);
    obj->sx += 0.002f;
    obj->sy = obj->sz = obj->sx;
    if (obj->sx >= 0.15f) {
        task->PAstate = 2;
        func_8003521C(atk_main_flash_fade);
    }
}

void atk_main_flash_fade(Task *task, ObjSolid *obj)
{
    atk_main_flash_place(task);
    atk_main_frames_step_model(obj, 10);
    task->PAflash_alpha -= 32;
    if (task->PAflash_alpha < 32) {
        task->PAstate = 3;
        func_8003521C(atk_main_flash_end);
    }
    pl_action_build_tint_dl(0, (Gfx *)&task->PAflash_list, g_atk_main_xlu_env_dl, 0, 0, 0,
                            task->PAflash_shade, task->PAflash_shade, task->PAflash_shade,
                            task->PAflash_alpha);
}

void atk_main_flash_end(Task *task, Obj *obj)
{
    atk_main_flash_place(task);
    task->PAquit = 1;
}

void atk_main_flash_place(Task *task)
{
    ObjSolid *player_model = (ObjSolid *)task->PAplayer->obj_head;
    ObjSolid *model = (ObjSolid *)task->obj_head;
    float x;
    float y;
    float z;

    task->PAflash_offset_x += task->PAflash_drift_x;
    task->PAflash_offset_y += task->PAflash_drift_y;
    task->PAflash_offset_z += task->PAflash_drift_z;
    x = task->PAflash_offset_x;
    y = task->PAflash_offset_y;
    z = task->PAflash_offset_z;
    atk_main_camera_view_angle(task->PAplayer, &x, &y, &z);
    model->tx = player_model->tx + x;
    model->ty = player_model->ty + y;
    model->tz = player_model->tz + z;
}

unsigned short atk_main_camera_view_angle(Task *task, float *x, float *y, float *z)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    AnimeCamera *key = (AnimeCamera *)(g_pl_init_camera_object->AModel & ANIME_REF_MASK);
    unsigned short angle;
    float dx;
    float dy;
    float dz;

    if (key == NULL) {
        return 0;
    }
    dx = key->at.x - key->eye.x;
    dy = key->at.y - key->eye.y;
    dz = key->at.z - key->eye.z;
    angle = pl_move_dir_to_point(task, model->tx - dx, model->ty - dy, model->tz - dz);
    func_80033898(0, angle, 0, x, y, z);
    return angle;
}
