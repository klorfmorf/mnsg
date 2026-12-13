#include "douchu/pl_sasuke.h"
#include "common.h"
#include "douchu/pl_action.h"
#include "douchu/pl_se.h"
#include "douchu/pl_input.h"
#include "douchu/pl_interact.h"
#include "douchu/atk_main.h"
#include "douchu/atk_sub.h"
#include "douchu/pl_goemon.h"
#include "sys/anime.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "data/sasuke_anim.h"
#include "data/sasuke_model.h"
#include "unk.h"

void pl_sasuke_strike_at_frame(Task *task, unsigned char act, float frame, unsigned char kind);
void pl_sasuke_hikou_step(Task *task);

// clang-format off

// <<<<< data >>>>>
unsigned int s_pl_sasuke_attack_object_ids[6] = {
    (unsigned int) g_sasuke_model_attack_object_1_dl,
    (unsigned int) g_sasuke_model_attack_object_2_dl,
    (unsigned int) g_sasuke_model_attack_object_3_dl,
    (unsigned int) g_sasuke_model_attack_object_4_dl,
    (unsigned int) g_sasuke_model_attack_object_5_dl,
    (unsigned int) g_sasuke_model_attack_object_6_dl,
};

unsigned int s_pl_sasuke_attack_object_poses[8][6] = {
    {
        (unsigned int) g_sasuke_anim_level_2_whack_1_object_1,
        (unsigned int) g_sasuke_anim_level_2_whack_1_object_2,
        (unsigned int) g_sasuke_anim_level_2_whack_1_object_3,
        (unsigned int) g_sasuke_anim_level_2_whack_1_object_4,
        (unsigned int) g_sasuke_anim_level_2_whack_1_object_5,
        (unsigned int) g_sasuke_anim_level_2_whack_1_object_6,
    },
    {
        (unsigned int) g_sasuke_anim_level_2_whack_2_object_1,
        (unsigned int) g_sasuke_anim_level_2_whack_2_object_2,
        (unsigned int) g_sasuke_anim_level_2_whack_2_object_3,
        (unsigned int) g_sasuke_anim_level_2_whack_2_object_4,
        (unsigned int) g_sasuke_anim_level_2_whack_2_object_5,
        (unsigned int) g_sasuke_anim_level_2_whack_2_object_6,
    },
    {
        (unsigned int) g_sasuke_anim_level_2_whack_3_object_1,
        (unsigned int) g_sasuke_anim_level_2_whack_3_object_2,
        (unsigned int) g_sasuke_anim_level_2_whack_3_object_3,
        (unsigned int) g_sasuke_anim_level_2_whack_3_object_4,
        (unsigned int) g_sasuke_anim_level_2_whack_3_object_5,
        (unsigned int) g_sasuke_anim_level_2_whack_3_object_6,
    },
    {
        (unsigned int) g_sasuke_anim_level_2_whack_air_object_1,
        (unsigned int) g_sasuke_anim_level_2_whack_air_object_2,
        (unsigned int) g_sasuke_anim_level_2_whack_air_object_3,
        (unsigned int) g_sasuke_anim_level_2_whack_air_object_4,
        (unsigned int) g_sasuke_anim_level_2_whack_air_object_5,
        (unsigned int) g_sasuke_anim_level_2_whack_air_object_6,
    },
    {
        (unsigned int) g_sasuke_anim_level_3_whack_1_object_1,
        (unsigned int) g_sasuke_anim_level_3_whack_1_object_2,
        (unsigned int) g_sasuke_anim_level_3_whack_1_object_3,
        (unsigned int) g_sasuke_anim_level_3_whack_1_object_4,
        (unsigned int) g_sasuke_anim_level_3_whack_1_object_5,
        (unsigned int) g_sasuke_anim_level_3_whack_1_object_6,
    },
    {
        (unsigned int) g_sasuke_anim_level_3_whack_2_object_1,
        (unsigned int) g_sasuke_anim_level_3_whack_2_object_2,
        (unsigned int) g_sasuke_anim_level_3_whack_2_object_3,
        (unsigned int) g_sasuke_anim_level_3_whack_2_object_4,
        (unsigned int) g_sasuke_anim_level_3_whack_2_object_5,
        (unsigned int) g_sasuke_anim_level_3_whack_2_object_6,
    },
    {
        (unsigned int) g_sasuke_anim_level_3_whack_3_object_1,
        (unsigned int) g_sasuke_anim_level_3_whack_3_object_2,
        (unsigned int) g_sasuke_anim_level_3_whack_3_object_3,
        (unsigned int) g_sasuke_anim_level_3_whack_3_object_4,
        (unsigned int) g_sasuke_anim_level_3_whack_3_object_5,
        (unsigned int) g_sasuke_anim_level_3_whack_3_object_6,
    },
    {
        (unsigned int) g_sasuke_anim_level_3_whack_air_object_1,
        (unsigned int) g_sasuke_anim_level_3_whack_air_object_2,
        (unsigned int) g_sasuke_anim_level_3_whack_air_object_3,
        (unsigned int) g_sasuke_anim_level_3_whack_air_object_4,
        (unsigned int) g_sasuke_anim_level_3_whack_air_object_5,
        (unsigned int) g_sasuke_anim_level_3_whack_air_object_6,
    },
};
// clang-format on

void pl_sasuke_level_2_whack_1(Task *task, Obj *obj)
{
    pl_sasuke_combo_attack_step(task, 6, PLAYER_STATE_LEVEL_2_WHACK_2,
                                PLAYER_STATE_LEVEL_2_WHACK_1_STOP, 0, ATK_KIND_LEVEL_2_KUNAI_2);
}

void pl_sasuke_level_2_whack_2(Task *task, Obj *obj)
{
    pl_sasuke_combo_attack_step(task, 7, PLAYER_STATE_LEVEL_2_WHACK_3,
                                PLAYER_STATE_LEVEL_2_WHACK_2_STOP, 1, ATK_KIND_LEVEL_2_KUNAI_3);
}

void pl_sasuke_level_2_whack_3(Task *task, ObjSolid *obj)
{
    pl_sasuke_finisher_attack_step(task, PLAYER_STATE_LEVEL_2_WHACK_3_STOP, 2);
}

void pl_sasuke_level_3_whack_1(Task *task, Obj *obj)
{
    pl_sasuke_combo_attack_step(task, 0xB, PLAYER_STATE_LEVEL_3_WHACK_2,
                                PLAYER_STATE_LEVEL_3_WHACK_1_STOP, 4, ATK_KIND_LEVEL_3_KUNAI_2);
}

void pl_sasuke_level_3_whack_2(Task *task, Obj *obj)
{
    pl_sasuke_combo_attack_step(task, 0xC, PLAYER_STATE_LEVEL_3_WHACK_3,
                                PLAYER_STATE_LEVEL_3_WHACK_2_STOP, 5, ATK_KIND_LEVEL_3_KUNAI_3);
}

void pl_sasuke_level_3_whack_3(Task *task, ObjSolid *obj)
{
    pl_sasuke_finisher_attack_step(task, PLAYER_STATE_LEVEL_3_WHACK_3_STOP, 6);
}

void pl_sasuke_level_2_whack_1_stop(Task *task, ObjSolid *obj)
{
    pl_input_attack_wait_end(task);
}

void pl_sasuke_level_2_whack_2_stop(Task *task, ObjSolid *obj)
{
    pl_input_attack_wait_end(task);
}

void pl_sasuke_level_2_whack_3_stop(Task *task, ObjSolid *obj)
{
    pl_input_attack_wait_end(task);
}

void pl_sasuke_level_3_whack_1_stop(Task *task, ObjSolid *obj)
{
    pl_input_attack_wait_end(task);
}

void pl_sasuke_level_3_whack_2_stop(Task *task, ObjSolid *obj)
{
    pl_input_attack_wait_end(task);
}

void pl_sasuke_level_3_whack_3_stop(Task *task, ObjSolid *obj)
{
    pl_input_attack_wait_end(task);
}

void pl_sasuke_level_2_whack_air(Task *task, ObjSolid *obj)
{
    pl_sasuke_air_attack_step(task, 3);
}

void pl_sasuke_level_3_whack_air(Task *task, ObjSolid *obj)
{
    pl_sasuke_air_attack_step(task, 7);
}

void pl_sasuke_combo_attack_step(Task *task, unsigned short kind, unsigned char first,
                                 unsigned char second, int action, unsigned char weapon)
{
    switch (pl_input_combo_attack_step(task, kind, first, second)) {
        case 0:
            pl_sasuke_pose_attack_objects(task, action);
            break;
        case 1:
            atk_sub_slot_next_state(task, action);
            break;
        case 2:
            atk_sub_slot_next_state(task, action);
            atk_main_start(task, weapon);
            break;
    }
}

void pl_sasuke_finisher_attack_step(Task *task, unsigned char state, int action)
{
    if (pl_input_finisher_attack_step(task, state)) {
        atk_sub_slot_next_state(task, action);
    } else {
        pl_sasuke_pose_attack_objects(task, action);
    }
}

void pl_sasuke_air_attack_step(Task *task, int action)
{
    switch (pl_input_air_attack_step(task)) {
        case 0:
            pl_sasuke_pose_attack_objects(task, action);
            break;
        case 1:
            atk_sub_slot_next_state(task, action);
            break;
    }
}

void pl_sasuke_pose_attack_objects(Task *task, int action)
{
    Task *attack;
    ObjSolid *head = (ObjSolid *)task->obj_head;
    ObjSolid pose = *head;
    ObjSolid *obj;
    int slot = action & 3;
    int i;

    if (slot == 0 || slot == 3) {
        attack = task->Pcontrol->effect_tasks[0];
    }
    if (slot == 1) {
        attack = task->Pcontrol->effect_tasks[1];
    }
    if (slot == 2) {
        attack = task->Pcontrol->effect_tasks[2];
    }
    if (attack != NULL) {
        obj = (ObjSolid *)attack->obj_head;
        obj = (ObjSolid *)obj->header.next;
        for (i = 0; i < 6; i++) {
            pl_interact_pose_object_copy(&pose, obj, s_pl_sasuke_attack_object_ids[i],
                                         s_pl_sasuke_attack_object_poses[action][i]);
            obj = (ObjSolid *)obj->header.next;
            if (obj == NULL) {
                break;
            }
        }
    }
}

void pl_sasuke_throw_hanabi_bakudan(Task *task, ObjSolid *obj)
{
    pl_sasuke_strike_at_frame(task, PLAYER_STATE_IDLE, 4.0f, ATK_KIND_HANABI_BAKUDAN);
}

void pl_sasuke_throw_hanabi_bakudan_air(Task *task, ObjSolid *obj)
{
    pl_sasuke_strike_at_frame(task, PLAYER_STATE_IDLE, 4.0f, ATK_KIND_HANABI_BAKUDAN_AIR);
}

void pl_sasuke_throw_hanabi_bakudan_prone(Task *task, Obj *obj)
{
    pl_sasuke_strike_at_frame(task, PLAYER_STATE_PRONE_IDLE, 11.0f, ATK_KIND_HANABI_BAKUDAN_PRONE);
}

void pl_sasuke_strike_at_frame(Task *task, unsigned char act, float frame, unsigned char kind)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (frame <= model->time && task->Pcontrol->state_step == 0) {
        task->Pcontrol->state_step++;
        pl_se_play_random_sound(task, 4);
        func_80038BC8(0x20B);
        atk_main_start(task, kind);
    }
    if ((*anime_frame_count)(model)-1.0f <= model->time) {
        task->Pcontrol->forced_move = 0;
        pl_action_set(task, act);
    }
}

void pl_sasuke_chonmage_kougeki(Task *task, ObjSolid *obj)
{
    if (obj->time >= (*anime_frame_count)(obj)-1.0f) {
        task->hit_ref = 0;
        task->Pcontrol->forced_move = 0;
        pl_action_set(task, PLAYER_STATE_IDLE);
    }
}

void pl_sasuke_hikou(Task *task, ObjSolid *obj)
{
    pl_sasuke_hikou_step(task);
}

void pl_sasuke_hikou_step(Task *task)
{
    pl_input_stick_walk_fixed(task);
    if (task->Pcontrol->state_timer++ == 0) {
        return;
    }
    if (!(g_sys_real.player_controller[task->Pjoypad].button_held_down & U_CBUTTONS)
        || task->Pvertical_speed < 0.0f) {
        task->Pcontrol->jyutu_time = 0;
        task->Pcontrol->gravity = -PLAYER_GRAVITY;
        pl_input_fall_setup(task);
        pl_action_set_hold(task, PLAYER_STATE_FALL, 0.0f, task->Panime_mode);
    } else if (task->Pjimen != 0) {
        task->Pcontrol->jyutu_time = 0;
#ifndef JAPAN_0
        task->Pcontrol->forced_move = 0;
#endif
        pl_input_fall_start(task);
        pl_action_set(task, PLAYER_STATE_SOFT_LANDING);
    }
}

void pl_sasuke_throw_gokkan_no_kunai(Task *task, ObjSolid *obj)
{
    pl_goemon_attack_at_frame(task, ATK_KIND_GOKKAN_NO_KUNAI,
                              PLAYER_STATE_THROW_GOKKAN_NO_KUNAI_END, 8.0f);
}

void pl_sasuke_throw_gokkan_no_kunai_spread(Task *task, ObjSolid *obj)
{
    pl_goemon_attack_at_frame(task, ATK_KIND_GOKKAN_NO_KUNAI_SPREAD,
                              PLAYER_STATE_THROW_GOKKAN_NO_KUNAI_END, 9.0f);
}

void pl_sasuke_throw_gokkan_no_kunai_end(Task *task, ObjSolid *obj)
{
    if ((*anime_frame_count)(obj)-1.0f <= obj->time) {
        pl_action_set(task, PLAYER_STATE_IDLE);
    }
}

void pl_sasuke_throw_gokkan_no_kunai_air(Task *task, ObjSolid *obj)
{
    pl_goemon_attack_then_fall(task, ATK_KIND_GOKKAN_NO_KUNAI, 8.0f);
}

void pl_sasuke_throw_gokkan_no_kunai_spread_air(Task *task, ObjSolid *obj)
{
    pl_goemon_attack_then_fall(task, ATK_KIND_GOKKAN_NO_KUNAI_SPREAD, 8.0f);
}

void pl_sasuke_throw_gokkan_no_kunai_prone(Task *task, ObjSolid *obj)
{
    pl_goemon_attack_at_frame(task, ATK_KIND_GOKKAN_NO_KUNAI, PLAYER_STATE_PRONE_IDLE, 7.0f);
}

void pl_sasuke_throw_gokkan_no_kunai_spread_prone(Task *task, ObjSolid *obj)
{
    pl_goemon_attack_at_frame(task, ATK_KIND_GOKKAN_NO_KUNAI_SPREAD, PLAYER_STATE_PRONE_IDLE, 7.0f);
}
