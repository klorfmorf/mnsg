#include "douchu/effect_crown.h"
#include "common.h"
#include "macros.h"
#include "structs.h"
#include "douchu/pl_init.h"
#include "douchu/pl_move.h"
#include "douchu/pl_action.h"
#include "douchu/pl_interact.h"
#include "douchu/atk_main.h"
#include "douchu/atk_sub.h"
#include "sys/gfx_data.h"
#include "sys/gfx_util.h"
#include "sys/sd_location.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/task.h"
#include "sys/wave_uty.h"
#include "data/common_effect.h"
#include "data/item_effect.h"
#include "unk.h"

// clang-format off

// <<<<< data >>>>>
PlayerAnimFrame s_effect_crown_anim[] = {
    { (unsigned int) g_item_effect_tex_ripple_1, 3 },
    { (unsigned int) g_item_effect_tex_ripple_2, 3 },
    { (unsigned int) g_item_effect_tex_ripple_3, 3 },
    { (unsigned int) g_item_effect_tex_ripple_4, 3 },
    { (unsigned int) g_item_effect_tex_ripple_3, 3 },
    { (unsigned int) g_item_effect_tex_ripple_2, 3 },
    { 0xFF, 0 },
    { (unsigned int) g_item_effect_tex_ripple_1, 3 },
    { (unsigned int) g_item_effect_tex_ripple_2, 3 },
    { (unsigned int) g_item_effect_tex_ripple_3, 3 },
    { (unsigned int) g_item_effect_tex_ripple_4, 3 },
    { (unsigned int) g_item_effect_tex_ripple_5, 3 },
    { 0, 0 },
    { (unsigned int) g_item_effect_tex_ripple_5, 3 },
    { 0xFF, 0 },
};

PlayerEffectTemplate s_effect_crown_setup_follow = { effect_crown_follow, 0, 0, 0, 0xFF, 0xFF, 0xFF, 0x80 };

PlayerEffectTemplate s_effect_crown_setup_rise = { effect_crown_rise_step, 0, 0, 0, 0xFF, 0xFF, 0xFF, 0x80 };

PlayerEffectTemplate s_effect_crown_setup_null = { effect_crown_null_task, 0, 0, 0, 0xFF, 0xFF, 0xFF, 0x80 };
// clang-format on

void effect_crown_init(Task *task, unsigned char kind)
{
    PlayerEffectTemplate *tmpl;
    Task *effect;
    ObjSolid *solid;

    switch (kind) {
        case ATK_KIND_CROWN:
            tmpl = &s_effect_crown_setup_follow;
            break;
        case ATK_KIND_CROWN_RISE:
            tmpl = &s_effect_crown_setup_rise;
            break;
        case ATK_KIND_CROWN_NULL:
            tmpl = &s_effect_crown_setup_null;
            break;
        default:
            return;
    }
    if (atk_main_count(task, kind) != 0) {
        return;
    }
    effect = func_800358E8(
        task, tmpl->exec, ANIME_MODEL(g_item_effect_ripple_dl), 0, g_pl_init_player_head->tx,
        (g_pl_init_player->Pcontrol->body_height - 0x28) * g_pl_init_player_head->sy
            + (g_pl_init_player_head->ty + g_pl_init_player->Pcontrol->water_height),
        g_pl_init_player_head->tz, 0, 0, 0, g_pl_init_player_head->sx, g_pl_init_player_head->sy,
        g_pl_init_player_head->sz, 0, FILE_COMMON_EFFECT);
    if (effect == NULL || (solid = (ObjSolid *)effect->obj_head) == NULL) {
        PRINTF(("Error: not enough task work or solid work in effect_crown_init \n"));
        return;
    }
    atk_sub_init_work(effect, task, kind);
    pl_action_build_tint_dl(0, (Gfx *)&effect->PAcrown_list, D_8006DDE8, tmpl->prim_r, tmpl->prim_g,
                            tmpl->prim_b, tmpl->env_r, tmpl->env_g, tmpl->env_b, tmpl->env_a);
    solid->init_glist = (unsigned int)&effect->PAcrown_list | ANIME_GLIST_COPY;
    solid->SegWave[2].wave_no = FILE_ITEM_EFFECT;
    func_80014218(solid);
    atk_main_frames_start(solid, 0xA, s_effect_crown_anim);
    solid->header.pri = 7;
    solid->disabled = 0;
}

void effect_crown_follow(Task *task, ObjSolid *obj)
{
    PlayerControl *control = g_pl_init_player->Pcontrol;
    int pad;
    unsigned short rot[3];
    float vec[3];
    float scale;
    float abs_y;
    float zero = 0.0f;

    obj->tx = g_pl_init_player_head->tx;
    obj->tz = g_pl_init_player_head->tz;
    if (control->water_height < zero) {
        abs_y = -control->water_height;
    } else {
        abs_y = control->water_height;
    }
    scale = (12.0f - abs_y) * (g_pl_init_player_head->sx * 0.1);
    if (scale < zero) {
        scale = zero;
    }
    if (g_pl_init_player_head->sx < scale) {
        scale = g_pl_init_player_head->sx;
    }
    obj->ty = (control->body_height - 0x28) * g_pl_init_player_head->sy
            + (g_pl_init_player_head->ty + control->water_height);
    if (pl_interact_in_mermaid_state(g_pl_init_player) != 0) {
        if (zero == obj->sx * scale && scale != obj->sx) {
            func_80038B98(0x287);
        }
    }
    obj->sz = scale;
    obj->sx = scale;
    rot[0] = 0;
    rot[1] = 0;
    rot[2] = 0;
    vec[0] = control->water_normal[0];
    vec[1] = control->water_normal[1];
    vec[2] = control->water_normal[2];
    func_8001DB04(rot, vec, 0, 0, 0);
    obj->rx = rot[0];
    obj->ry = rot[1];
    obj->rz = rot[2];
    if (control->water_result == 0) {
        task->PAquit = 1;
        obj->hidden = 1;
    } else {
        atk_main_frames_step_model(obj, 0xA);
    }
}

void effect_crown_rise_init(Task *task, unsigned char kind)
{
    PlayerControl *control = g_pl_init_player->Pcontrol;
    Task *effect;
    ObjSolid *solid;
    float vec[3];
    unsigned short rot[3];
    float y;
    PlayerEffectAnim *anim;
    unsigned int model;

    if (atk_main_count(task, kind) != 0) {
        return;
    }
    y = (control->body_height - 0x28) * g_pl_init_player_head->sy
      + (g_pl_init_player_head->ty + g_pl_move_head_move.y + control->water_height);
    if (y > g_pl_init_player_head->sy * 300.0f + g_pl_init_player_head->ty
        || y < g_pl_init_player_head->ty - g_pl_init_player_head->sy * 100.0f) {
        return;
    }
    rot[0] = rot[1] = rot[2] = 0;
    vec[0] = control->water_normal[0];
    vec[1] = control->water_normal[1];
    vec[2] = control->water_normal[2];
    func_8001DB04(rot, vec, 0, 0, 0);
    effect =
        func_800358E8(task, effect_crown_rise_step, ANIME_MODEL(g_common_effect_water_crown_dl), 0,
                      (float)g_pl_move_head_move.x + g_pl_init_player_head->tx, y,
                      (float)g_pl_move_head_move.z + g_pl_init_player_head->tz, rot[0], rot[1],
                      rot[2], g_pl_init_player_head->sx, g_pl_init_player_head->sy,
                      g_pl_init_player_head->sz, 0, FILE_COMMON_EFFECT);
    if (effect == NULL) {
        return;
    }
    solid = (ObjSolid *)effect->obj_head;
    if (solid == NULL) {
        return;
    }
    atk_sub_init_work(effect, task, kind);
    pl_action_build_tint_dl(0, (Gfx *)&effect->PAcrown_list, g_atk_main_xlu_env_dl, 0, 0, 0, 0xFF,
                            0xFF, 0xFF, 0x80);
    solid->init_glist = (unsigned int)&effect->PAcrown_list | ANIME_GLIST_COPY;
    solid->SegWave[2].wave_no = FILE_ITEM_EFFECT;
    func_80014218(solid);
    solid->header.pri = 7;
    solid->disabled = 0;
    model = g_pl_init_camera_object->AModel & ANIME_REF_MASK;
    if (g_sys_real.wait_frames == 0) {
        if (ABS(g_pl_init_player->Pvertical_speed) < 7.0f) {
            func_8000FE1C(0x287, model, solid->tx, solid->ty, solid->tz, 600.0f);
        } else {
            func_8000FE1C(0x284, model, solid->tx, solid->ty, solid->tz, 600.0f);
        }
    } else {
        PRINTF(
            ("フェードがかかっているので、効果音をならしません a=%02X\n", g_sys_real.wait_frames));
    }
    solid->sx = solid->sz =
        (ABS(g_pl_init_player->Pvertical_speed) * 0.5 / 6.0 + 0.5) * g_pl_init_player_head->sx;
    anim = (PlayerEffectAnim *)&effect->PAcrown_anim;
    anim->speed = ABS(g_pl_init_player->Pvertical_speed) * 0.03 / 5.0;
    anim->state = 0;
    anim->counter = 0;
}

void effect_crown_rise_step(Task *task, ObjSolid *obj)
{
    PlayerEffectAnim *anim = (PlayerEffectAnim *)&task->PAcrown_anim;

    switch (anim->state) {
        case 0:
            anim->state = 1;
            break;
        case 1:
            obj->sx += 0.005f;
            obj->sz += 0.005f;
            if (anim->counter < 4.5) {
                obj->sy += anim->speed;
            }
            if (anim->counter > 4.5) {
                obj->sy -= 0.02;
            }
            if (obj->sy <= 0.0) {
                obj->sy = 0.0f;
                anim->state = 2;
            }
            break;
        case 2:
            if (g_pl_move_ground_hit == 0) {
                task->PAquit = 1;
                return;
            }
            break;
    }
    anim->counter++;
}

void effect_crown_null_init(Task *task, unsigned char kind) {}

void effect_crown_null_task(Task *task, ObjSolid *obj) {}
