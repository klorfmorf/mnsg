#include "douchu/pl_input.h"
#include "common.h"
#include "douchu/pl_init.h"
#include "douchu/pl_move.h"
#include "douchu/pl_action.h"
#include "douchu/pl_change.h"
#include "douchu/pl_se.h"
#include "douchu/pl_state.h"
#include "douchu/pl_interact.h"
#include "douchu/atk_main.h"
#include "douchu/atk_shot.h"
#include "douchu/pl_sasuke.h"
#include "sys/anime.h"
#include "sys/scenario.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "data/common_effect.h"
#include "data/ebisumaru_model.h"
#include "data/goemon_model.h"
#include "data/sasuke_model.h"
#include "data/yae_model.h"
#include "sys/gfx_util.h"
#include "unk.h"

void pl_input_talk_start(Task *player, Task *task, int mode);
void pl_input_start_long_idle(Task *task);

#pragma intrinsic(sqrtf)

int pl_input_stick_walk(Task *, float, float, float);
void pl_input_koban_air_setup(Task *);
void pl_input_karakuri_camera_start(Task *, unsigned char);
void pl_input_kunai_start(Task *, unsigned char, unsigned char);
void pl_input_hanabi_bakudan_start(Task *, int);
void pl_input_set_speeds(Task *, float, float, float);
void pl_input_attack_set_shape(Task *, unsigned char);
void pl_input_whack_start(Task *task, unsigned char pose);
void func_80221EBC_5DD38C(void);

// clang-format off

// <<<<< data >>>>>
unsigned char g_pl_input_teeter_states[] = {
    PLAYER_STATE_TEETER_FRONT, PLAYER_STATE_TEETER_RIGHT, PLAYER_STATE_TEETER_BACK,
    PLAYER_STATE_TEETER_LEFT,
};

PlayerPart s_pl_input_weapon_parts_kiseru_2[] = {
    { (int) g_goemon_model_kiseru_dl, g_atk_shot_weapon_dl, (unsigned int) g_common_effect_tex_weapon_silver },
    { 0, NULL, 0 },
};

PlayerPart s_pl_input_weapon_parts_kiseru_3[] = {
    { (int) g_goemon_model_kiseru_dl, g_atk_shot_weapon_dl, (unsigned int) g_common_effect_tex_weapon_gold },
    { 0, NULL, 0 },
};

PlayerPart s_pl_input_weapon_parts_kozuchi_2[] = {
    { (int) g_ebisumaru_model_kozuchi_dl, g_atk_shot_weapon_dl, (unsigned int) g_common_effect_tex_weapon_silver },
    { 0, NULL, 0 },
};

PlayerPart s_pl_input_weapon_parts_kozuchi_3[] = {
    { (int) g_ebisumaru_model_kozuchi_dl, g_atk_shot_weapon_dl, (unsigned int) g_common_effect_tex_weapon_gold },
    { 0, NULL, 0 },
};

PlayerPart s_pl_input_weapon_parts_kunai_1[] = {
    { (int) g_sasuke_model_kunai_1_dl, g_atk_shot_weapon_dl, (unsigned int) g_common_effect_tex_weapon_silver },
    { (int) g_sasuke_model_kunai_2_dl, g_atk_shot_weapon_dl, (unsigned int) g_common_effect_tex_weapon_silver },
    { 0, NULL, 0 },
};

PlayerPart s_pl_input_weapon_parts_kunai_3[] = {
    { (int) g_sasuke_model_kunai_1_dl, g_atk_shot_weapon_dl, (unsigned int) g_common_effect_tex_weapon_gold },
    { (int) g_sasuke_model_kunai_2_dl, g_atk_shot_weapon_dl, (unsigned int) g_common_effect_tex_weapon_gold },
    { 0, NULL, 0 },
};

PlayerPart s_pl_input_weapon_parts_katana_1[] = {
    { (int) g_yae_model_katana_dl, g_atk_shot_weapon_dl, (unsigned int) g_common_effect_tex_weapon_silver },
    { 0, NULL, 0 },
};

PlayerPart s_pl_input_weapon_parts_katana_3[] = {
    { (int) g_yae_model_katana_dl, g_atk_shot_weapon_dl, (unsigned int) g_common_effect_tex_weapon_gold },
    { 0, NULL, 0 },
};

PlayerPart *g_pl_input_weapon_parts[4][3] = {
    { NULL, s_pl_input_weapon_parts_kiseru_2, s_pl_input_weapon_parts_kiseru_3 },
    { NULL, s_pl_input_weapon_parts_kozuchi_2, s_pl_input_weapon_parts_kozuchi_3 },
    { s_pl_input_weapon_parts_kunai_1, s_pl_input_weapon_parts_kunai_1, s_pl_input_weapon_parts_kunai_3 },
    { s_pl_input_weapon_parts_katana_1, s_pl_input_weapon_parts_katana_1, s_pl_input_weapon_parts_katana_3 },
};

Vec3f s_pl_input_teeter_points[2] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };

Vec3f s_pl_input_teeter_normals[2] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };

// clang-format on

void pl_input_teeter(Task *task)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    unsigned short edge = pl_action_edge_side(task);
    unsigned char state;
    unsigned short kind =
        task->Pcontrol->floor_task != NULL ? task->Pcontrol->floor_task->Etype : 0;

    if (task->Pcontrol->forced_move != 0) {
        task->Pcontrol->forced_move = 0;
        task->Pmove_accel = task->Pmax_speed = 0.0f;
#ifdef JAPAN_0
        task->Pfacing_override =
            pl_action_dir_to_model(head, &s_pl_input_teeter_normals[task->Pjoypad]);
#else
        task->Pfacing_override =
            pl_action_dir_to_model(head, &s_pl_input_teeter_normals[task->Pjoypad]) | 0x8000;
#endif
        task->hit_flags &= ~1;
        pl_action_set(task, PLAYER_STATE_HANG_CLIMB_DOWN);
        return;
    }
    if ((g_sys_real.player_controller[task->Pjoypad].button_pressed & Z_TRIG)
        && (task->Pground_normal.y < 0.0f ? -task->Pground_normal.y : task->Pground_normal.y)
               >= 0.9659258127f
        && kind != ACTOR_LADDER && kind != ACTOR_LADDER_MID && kind != ACTOR_LADDER_LONG
        && task->Pjimen != 0x95 && g_sys_real.intended_stage_group != STAGE_GROUP_MACHI
        && !pl_interact_ebisumaru_magic_on(task)
#ifndef JAPAN_0
        && g_sys_real.intended_stage_id != 0x1E1
#endif
        && pl_action_find_side_ground(head, 54.0f, 5.0f, 6.0f, task->Pcontrol->contact_flags,
                                      &s_pl_input_teeter_points[task->Pjoypad],
                                      &s_pl_input_teeter_normals[task->Pjoypad])) {
        if (pl_interact_ground_free_ahead(&s_pl_input_teeter_points[task->Pjoypad],
                                          &s_pl_input_teeter_normals[task->Pjoypad])) {
            task->Pcontrol->forced_move = 1;
            task->Pvel_x = task->Pvel_y = task->Pvel_z = 0.0f;
            task->Pcontrol->forced_speed =
                sqrtf(SQ(s_pl_input_teeter_points[task->Pjoypad].x - head->tx)
                      + SQ(s_pl_input_teeter_points[task->Pjoypad].y - head->ty)
                      + SQ(s_pl_input_teeter_points[task->Pjoypad].z - head->tz));
            task->Pmax_speed = task->Pmove_accel = task->Pcontrol->forced_speed;
            task->Pcontrol->forced_angle = func_8001D14C(head, &task->Pground_normal,
                                                         s_pl_input_teeter_points[task->Pjoypad].x,
                                                         s_pl_input_teeter_points[task->Pjoypad].y,
                                                         s_pl_input_teeter_points[task->Pjoypad].z)
                                         | ANGLE_NONE;
            return;
        }
        PRINTF(("** hang no space!! **\n"));
    }
    if (edge == 0) {
        pl_action_set(task, PLAYER_STATE_IDLE);
        return;
    }
    state = g_pl_input_teeter_states[(unsigned char)edge - 1];
    if (task->Pstate != state) {
        pl_action_set(task, state);
#ifndef JAPAN_0
        pl_input_idle(task);
#endif
    } else {
        task->Pcontrol->state_timer++;
        if (task->Pcontrol->state_timer == 9) {
            PRINTF(("** BLNC VC [%d] **\n", task->Pcontrol->state_timer));
            pl_se_play_voice(task, 0x17);
        }
        pl_input_idle(task);
    }
}

void pl_input_idle(Task *task)
{
    unsigned char state;
    int saved;

    if (task->Pstate == PLAYER_STATE_LOW_HEALTH_IDLE) {
        saved = task->anim_events;
        pl_se_play_anim_sounds(task, 4);
    }
    if (!task->Pinvincible_frames) {
        pl_init_set_collision(task);
    }
    task->anim_events = saved;
#ifndef JAPAN_0
    if (task->Pjimen == 0) {
        pl_input_fall_setup(task);
        pl_action_set_hold(task, PLAYER_STATE_FALL, 0.0f, task->Panime_mode);
    } else
#endif
        if (g_sys_real.player_attach_task != NULL) {
        pl_input_talk_start(task, g_sys_real.player_attach_task, 0);
    } else if ((state = pl_input_walk_state_for_stick(task))) {
        task->Pcontrol->walk_frames = 0;
        pl_action_set(task, state);
    } else if ((g_sys_real.player_controller[task->Pjoypad].button_pressed & B_BUTTON)
               || task->Pcontrol->charge_level == 3) {
        pl_input_attack_start(task, ATTACK_POSE_STAND);
    } else if (!pl_interact_chonmage_kougeki_check(task)) {
#ifdef JAPAN_0
        if (((task->Pvertical_speed < 0.0f) ? -task->Pvertical_speed : task->Pvertical_speed)
                < 1e-05
            && (g_sys_real.player_controller[task->Pjoypad].button_pressed & A_BUTTON)
            && !(task->Pcontrol->slide_flags & 1)) {
#else
        if (pl_input_can_jump(task)) {
#endif
            pl_input_jump_start(task);
            pl_action_set(task, PLAYER_STATE_JUMP_START);
        } else if (g_sys_real.player_controller[task->Pjoypad].button_pressed & Z_TRIG) {
            task->Pmove_accel = 0.0f;
            pl_action_set(task, PLAYER_STATE_LIE_DOWN);
        }
    }
    if (!g_sys_real.player_input_locked && !g_sys_real.event_input_locked
        && !g_sys_real.player_event_mode
#ifndef JAPAN_0
        && !task->Pcontrol->charge_frames
#endif
    ) {
        if (++task->Pidle_frames == 600) {
            g_pl_init_camera_task->Clook_scale_target = 0;
            pl_input_start_long_idle(task);
            if (task->Pcharacter == CHARACTER_YAE) {
                task->Pidle_frames += func_8001DA08(2);
            }
        }
    }
}

void pl_input_talk_wait_end(Task *task)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;

    if (task->Ptalk_fg == 4 && head->blend == 0.0f) {
        if (func_8003F1D8() == 0) {
            func_80221ED4_5DD3A4();
            if (g_sys->event_input_locked == 0) {
                task->Pcontrol->forced_move = 0;
                task->Ptalk_fg = 0;
                g_sys_real.player_input_locked = 0;
                task->Pinteract_task = 0;
                task->Pcontrol->interact_solid = NULL;
                pl_action_set(task, PLAYER_STATE_IDLE);
            }
        }
    }
}

void pl_input_start_long_idle(Task *task)
{
    task->Pcontrol->state_timer = 0;
    if (task->Pcharacter == CHARACTER_SASUKE) {
        pl_action_set(task, PLAYER_STATE_IMPATIENT_IDLE_START);
        return;
    }
    switch (g_sys_real.stage_player_idle_type) {
        default:
        case 0:
            pl_action_set(task, PLAYER_STATE_IMPATIENT_IDLE_START);
            break;
        case 1:
            pl_action_set(task, PLAYER_STATE_HOT_IDLE);
            break;
        case 2:
            pl_action_set(task, PLAYER_STATE_COLD_IDLE);
            break;
    }
}

unsigned char pl_input_walk_state_for_stick(Task *task)
{
    unsigned char act;
    float rate;

    if (!(ABS(g_sys_real.player_controller[task->Pjoypad].stick_magnitude) < 1e-05)) {
        if (pl_interact_ebisumaru_magic_on(task)) {
            rate = pl_input_stick_speed(task, 1.12f, 0.0f, 0.3f);
        } else {
            rate = pl_input_stick_speed(task, 2.8f, 0.0f, 0.3f);
        }
        switch ((unsigned int)rate) {
            case 0:
                act = PLAYER_STATE_RUN;
                break;
            case 1:
                act = PLAYER_STATE_WALK;
                break;
            case 2:
                act = PLAYER_STATE_STROLL;
                break;
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            default:
                act = PLAYER_STATE_TIPTOE;
                break;
        }
        return act;
    }
    return 0;
}

int pl_input_stick_walk_1_2(Task *task)
{
    if (pl_interact_ebisumaru_magic_on(task)) {
        return pl_input_stick_walk(task, 1.2f * 0.4f, 0.2f, 32.0f);
    } else {
        return pl_input_stick_walk(task, 1.2f, 0.2f, 32.0f);
    }
}

int pl_input_stick_walk_1_8(Task *task)
{
    if (pl_interact_ebisumaru_magic_on(task)) {
        return pl_input_stick_walk(task, 1.8f * 0.4f, 0.1f, 24.0f);
    } else {
        return pl_input_stick_walk(task, 1.8f, 0.1f, 24.0f);
    }
}

int pl_input_stick_walk_1_2_t20(Task *task)
{
    return pl_input_stick_walk(task, 1.2f, 0.4f, 20.0f);
}

void pl_input_stick_walk_fixed(Task *task)
{
    float root = sqrtf(150.00002f);

    pl_input_stick_walk(task, (120.0f - 2.8f * root) / 40.0f, 1.0f, 6.0f);
}

int pl_input_stick_walk(Task *task, float a, float b, float c)
{
    float rate = pl_input_stick_speed(task, a, 0.0f, b);

    if (rate != 0) {
        task->Pcontrol->tm_axc = task->Ptm_inc * (1.0f - rate / 8.0f) * 2.0f;
        task->Pcontrol->forced_speed = task->Pmax_speed;
        pl_input_turn_to_target(task, c);
        task->Pcontrol->forced_angle = task->Pangle;
        return 1;
    }
    task->Pcontrol->forced_speed = 0.0f;
    return 0;
}

void pl_input_jump_start(Task *task)
{
    if (pl_interact_ebisumaru_magic_on(task)) {
        task->Pvertical_speed = 1.9999999f;
    } else {
        task->Pvertical_speed = 6.0f;
    }
    task->Pvel_y = 0.0f;
    task->Pcontrol->state_timer = 0;
    task->Pcontrol->jump_cut = 0;
    pl_se_play_random_sound(task, 1);
    if (task->Pcontrol->water_kind) {
        func_80038BC8(0x28A);
        func_80038BC8(0x289);
    } else if (g_pl_move_ground_hit) {
        func_80038BC8(0x289);
    } else if (pl_interact_ebisumaru_magic_on(task)) {
        func_80038BC8(0x2B5);
    } else {
        pl_se_play_voice(task, 0x21);
    }
}

void pl_input_high_jump_start(Task *task)
{
    float speed = sqrtf(pl_interact_ebisumaru_magic_on(task) ? 2.0f * PLAYER_GRAVITY * 14.4f
                                                             : 2.0f * PLAYER_GRAVITY * 90.0f);

    task->Pvertical_speed = speed + -PLAYER_GRAVITY;
    task->Pvel_y = 0.0f;
    task->Pcontrol->state_timer = 0;
    task->Pcontrol->jump_cut = 0;
    pl_se_play_random_sound(task, 1);
    if (pl_interact_ebisumaru_magic_on(task)) {
        func_80038BC8(0x2B5);
    } else {
        pl_se_play_voice(task, 0x21);
    }
}

void pl_input_hop_start(Task *task)
{
    task->Pvertical_speed = 1.9999999f;
    task->Pvel_y = 0.0f;
    task->Pcontrol->state_timer = 0;
    task->Pcontrol->jump_cut = 0;
    pl_se_play_random_sound(task, 1);
}

void pl_input_fall_start(Task *task)
{
    float magnitude;

    task->Pcontrol->gravity = -PLAYER_GRAVITY;
    task->Pcontrol->state_timer = 0;
    task->hit_ref = 0;
    magnitude = g_sys_real.player_controller[task->Pjoypad].stick_magnitude;
    if (!((magnitude < 0.0f ? -magnitude : magnitude) < 1e-05)) {
        if (pl_interact_ebisumaru_magic_on(task)) {
            func_80038BC8(0x25B);
        } else {
            pl_se_play_voice(task, 0x1E);
        }
    } else {
        pl_se_play_voice(task, 0x22);
    }
    atk_main_start(task, ATK_KIND_SMOKE_RING);
}

void pl_input_fall_start_cont(Task *task)
{
    float magnitude;

    task->Pcontrol->gravity = -PLAYER_GRAVITY;
    task->hit_ref = 0;
    magnitude = g_sys_real.player_controller[task->Pjoypad].stick_magnitude;
    if (!((magnitude < 0.0f ? -magnitude : magnitude) < 1e-05)) {
        if (pl_interact_ebisumaru_magic_on(task)) {
            func_80038BC8(0x25B);
        } else {
            pl_se_play_voice(task, 0x1E);
        }
    } else {
        pl_se_play_voice(task, 0x22);
    }
    atk_main_start(task, ATK_KIND_SMOKE_RING_2);
}

void pl_input_stop_speed_1(Task *task)
{
    pl_input_set_speeds(task, 0.0f, 1.0f, 1.0f);
}

void pl_input_clear_forced_move(Task *task)
{
    task->Pcontrol->forced_move = 0;
}

int pl_input_double_jump(Task *task)
{
    float first = pl_interact_ebisumaru_magic_on(task) ? 4.0f : 10.0f;
    float second = pl_interact_ebisumaru_magic_on(task) ? 1.0f : 3.0f;

    if (first - second < task->Pcontrol->state_timer || task->Pcontrol->jump_cut != 0) {
        return 0;
    }
    if (!(g_sys_real.player_controller[task->Pjoypad].button_held_down & A_BUTTON)) {
        task->Pcontrol->jump_cut++;
        task->Pvel_y = task->Pvertical_speed = -(-PLAYER_GRAVITY * second);
        return 1;
    }
}

void pl_input_walk_anim_speed(Task *task, int level)
{
    float offsets[4] = { 3.0f, 2.0f, 1.0f, 0.0f };
    float spans[4] = { 5.0f, 1.0f, 1.0f, 1.0f };
    float scales[4] = { 2.0f, 1.0f, 2.0f, 5.0f };
    float speed;
    float limit;
    float excess;

    speed = pl_interact_ebisumaru_magic_on(task) ? 1.12f : 2.8f;
    limit = speed / task->Pmax_speed < 8.0f ? speed / task->Pmax_speed : 8;
    excess = limit - offsets[level];
    task->Pcontrol->tm_axc = task->Ptm_inc * (1.0f - excess / spans[level]) * scales[level];
}

unsigned char pl_input_skid_check(Task *task)
{
    PlayerControl *work = task->Pcontrol;
    float c = work->speed_prev2 - g_sys_real.player_controller[task->Pjoypad].stick_magnitude;
    float b = work->speed_prev - g_sys_real.player_controller[task->Pjoypad].stick_magnitude;
    float a = work->speed - g_sys_real.player_controller[task->Pjoypad].stick_magnitude;

    if (work->walk_frames < 9) {
        return 0;
    }
    if (c >= 0.28f || b >= 0.28f || a >= 0.28f) {
        return PLAYER_STATE_STOP_START;
    }
    return 0;
}

int pl_input_is_turning_back(Task *task)
{
    PlayerControl *work = task->Pcontrol;

    return pl_input_angle_dist_test(work->input_angle, work->forced_angle, 0x180);
}

void pl_input_skid_start(Task *task)
{
    task->Pcontrol->forced_move = 1;
    task->Pvel_z = task->Pvel_y = task->Pvel_x = 0.0f;
    if (pl_interact_ebisumaru_magic_on(task)) {
        task->Pcontrol->forced_speed = task->Pmax_speed = task->Pmove_accel = 0.8f;
    } else {
        task->Pcontrol->forced_speed = task->Pmax_speed = task->Pmove_accel = 2.0f;
    }
    task->Pcontrol->forced_angle = task->Pcontrol->angle;
    task->Pcontrol->input_frames = 0;
    func_80038BC8(0x22F);
}

void pl_input_whack_setup(Task *task, unsigned char type)
{
    pl_input_attack_set_shape(task, type);
    task->Pcontrol->state_step = 0;
    task->Pcontrol->forced_move = 1;
    task->Pcontrol->forced_speed =
        sqrtf(task->Pvel_z * task->Pvel_z
              + (task->Pvel_x * task->Pvel_x + task->Pvel_y * task->Pvel_y))
        / 2;

    task->Pmax_speed = task->Pcontrol->forced_speed;
    task->Pmove_accel = 1.0f;
    task->Pvel_z = task->Pvel_y = task->Pvel_x = 0.0f;
    task->Pcontrol->forced_angle = task->Pcontrol->input_angle | ANGLE_NONE;
}

void pl_input_whack_air_setup(Task *task, unsigned char type)
{
    pl_input_attack_set_shape(task, type);
}

void pl_input_whack_prone_setup(Task *task, unsigned char type)
{
    pl_input_attack_set_shape(task, type);

    // clang-format off
    PLAYER_STOP(task);
    // clang-format on
}

void pl_input_koban_setup(Task *task)
{
    task->Pmove_accel = task->Pmax_speed = 0.0f;
    task->Pvel_x = 0.0f;
    task->Pvel_y = 0.0f;
    task->Pvel_z = 0.0f;
    pl_input_koban_air_setup(task);
}

void pl_input_koban_air_setup(Task *task)
{
    task->Pcontrol->state_step = 0;
    func_80038BC8(0x20E);
    func_80038BC8(0x24B);
}

void pl_input_koban_prone_setup(Task *task)
{
    pl_input_koban_setup(task);
}

void pl_input_chain_kiseru_setup(Task *task)
{
    pl_se_play_random_sound(task, 4);
    task->Pcontrol->ene_D =
        pl_action_find_aim_target(task, D_8015CC30.parents[1], 0x196, 0x80, 115.0f);
    task->Pcontrol->aim_angle = 0;
    if (task->Pcontrol->ene_D != NULL) {
        task->Pmax_speed = 0.0f;
        task->Pmove_accel = 0.0f;
        task->Pvel_x = 0.0f;
        task->Pvel_y = 0.0f;
        task->Pvel_z = 0.0f;
    } else {
        task->Pcontrol->forced_move = 1;
        task->Pcontrol->forced_speed =
            sqrtf(task->Pvel_z * task->Pvel_z
                  + (task->Pvel_x * task->Pvel_x + task->Pvel_y * task->Pvel_y))
            / 2;

        task->Pmax_speed = task->Pcontrol->forced_speed;
        task->Pmove_accel = 1.0f;
        task->Pvel_z = task->Pvel_y = task->Pvel_x = 0.0f;
        task->Pcontrol->forced_angle = task->Pcontrol->angle | ANGLE_NONE;
    }
}

void pl_input_chain_kiseru_prone_setup(Task *task)
{
    pl_se_play_random_sound(task, 4);
    task->Pcontrol->ene_D =
        pl_action_find_aim_target(task, D_8015CC30.parents[1], 0x196, 0x80, 115.0f);
    task->Pcontrol->aim_angle = 0;
    if (task->Pcontrol->ene_D != NULL) {
        task->Pmax_speed = 0.0f;
        task->Pmove_accel = 0.0f;
        task->Pvel_z = task->Pvel_y = task->Pvel_x = 0.0f;
    } else {
        task->Pmax_speed = 0.0f;
        task->Pmove_accel = 0.0f;
        task->Pvel_x = task->Pvel_y = task->Pvel_z = 0.0f;
        task->Pcontrol->state_step = 0;
        task->Pcontrol->state_timer = 0;
    }
}

void pl_input_chain_kiseru_air_setup(Task *task)
{
    pl_se_play_random_sound(task, 4);
    task->Pcontrol->ene_D =
        pl_action_find_aim_target(task, D_8015CC30.parents[1], 0x196, 0x80, 115.0f);
}

void pl_input_miito_no_kozuchi_setup(Task *task)
{
    pl_input_attack_set_shape(task, 15);
    task->Pcontrol->state_step = 0;
    task->Pcontrol->forced_move = 1;
    task->Pcontrol->forced_speed =
        sqrtf(task->Pvel_z * task->Pvel_z
              + (task->Pvel_x * task->Pvel_x + task->Pvel_y * task->Pvel_y))
        / 2;

    task->Pmax_speed = task->Pcontrol->forced_speed;
    task->Pmove_accel = 1.0f;
    task->Pvel_z = task->Pvel_y = task->Pvel_x = 0.0f;
    task->Pcontrol->forced_angle = task->Pcontrol->angle | ANGLE_NONE;
}

void pl_input_miito_no_kozuchi_air_setup(Task *task)
{
    pl_input_attack_set_shape(task, 18);
}

void pl_input_miito_no_kozuchi_prone_setup(Task *task)
{
    pl_input_attack_set_shape(task, 19);

    // clang-format off
    PLAYER_STOP(task);
    // clang-format on
}

void pl_input_karakuri_camera_setup(Task *task)
{
    pl_input_karakuri_camera_start(task, ATK_KIND_KARAKURI_CAMERA);
}

void pl_input_karakuri_camera_prone_setup(Task *task)
{
    pl_input_karakuri_camera_start(task, ATK_KIND_KARAKURI_CAMERA_PRONE);
}

void pl_input_karakuri_camera_start(Task *task, unsigned char kind)
{
    task->hit_flags &= ~1;
    task->Pmax_speed = 0.0f;
    task->Pmove_accel = 0.0f;
    atk_main_start(task, kind);
}

void pl_input_level_2_kunai_setup(Task *task)
{
    pl_input_kunai_start(task, 5, ATK_KIND_LEVEL_2_KUNAI_1);
}

void pl_input_level_3_kunai_setup(Task *task)
{
    pl_input_kunai_start(task, 10, ATK_KIND_LEVEL_3_KUNAI_1);
}

void pl_input_kunai_start(Task *task, unsigned char type, unsigned char kind)
{
    pl_input_attack_set_shape(task, type);
    task->Pcontrol->state_step = 0;
    task->Pcontrol->forced_move = 1;
    task->Pcontrol->forced_speed =
        sqrtf(task->Pvel_z * task->Pvel_z
              + (task->Pvel_x * task->Pvel_x + task->Pvel_y * task->Pvel_y))
        / 2;

    task->Pmax_speed = task->Pcontrol->forced_speed;
    task->Pmove_accel = 1.0f;
    task->Pvel_z = task->Pvel_y = task->Pvel_x = 0.0f;
    task->Pcontrol->forced_angle = task->Pcontrol->input_angle | ANGLE_NONE;
    atk_main_start(task, kind);
}

void pl_input_level_2_kunai_air_setup(Task *task)
{
    pl_input_attack_set_shape(task, 8);
    atk_main_start(task, ATK_KIND_LEVEL_2_KUNAI_AIR);
}

void pl_input_level_3_kunai_air_setup(Task *task)
{
    pl_input_attack_set_shape(task, 13);
    atk_main_start(task, ATK_KIND_LEVEL_3_KUNAI_AIR);
}

void pl_input_hanabi_bakudan_setup(Task *task)
{
    pl_input_hanabi_bakudan_start(task, ATK_KIND_HANABI_BAKUDAN);
}

void pl_input_hanabi_bakudan_air_setup(Task *task)
{
    pl_input_hanabi_bakudan_start(task, ATK_KIND_HANABI_BAKUDAN_AIR);
}

void pl_input_hanabi_bakudan_prone_setup(Task *task)
{
    pl_input_hanabi_bakudan_start(task, ATK_KIND_HANABI_BAKUDAN_PRONE);
}

void pl_input_hanabi_bakudan_start(Task *task, int type)
{
    task->hit_kind = 20;
    task->Pmove_accel = task->Pmax_speed = 0.0f;
    task->Pcontrol->state_step = 0;
}

void pl_input_gokkan_no_kunai_setup(Task *task)
{
    task->Pmax_speed = 0.0f;
    task->Pmove_accel = 0.0f;
    task->Pvel_x = task->Pvel_y = task->Pvel_z = 0.0f;
    task->Pcontrol->state_step = 0;
}

void pl_input_gokkan_no_kunai_air_setup(Task *task)
{
    task->Pcontrol->state_step = 0;
}

void pl_input_gokkan_no_kunai_prone_setup(Task *task)
{
    pl_input_gokkan_no_kunai_setup(task);
}

void pl_input_chonmage_kougeki_setup(Task *task)
{
    task->hit_kind = 0x15;
    task->hit_ref = (unsigned int)g_sasuke_model_hit_chonmage_kougeki;
    task->Pmove_accel = task->Pmax_speed = 0.0f;
    func_80038BC8(0x213);
}

void pl_input_koryuuta_no_fue_setup(Task *task)
{
    task->Pcontrol->state_timer = 0;
    task->Pmove_accel = task->Pmax_speed = 0.0f;
    task->hit_flags &= ~1;
    pl_interact_script_hold();
}

void pl_input_halt_speed_1(Task *task)
{
    task->Pmax_speed = 0.0f;
    task->Pmove_accel = 0.0f;
}

void pl_input_halt_speed_2(Task *task)
{
    task->Pmax_speed = 0.0f;
    task->Pmove_accel = 0.0f;
}

void pl_input_bazooka_setup(Task *task)
{
    task->Pmax_speed = 0.0f;
    task->Pmove_accel = 0.0f;
    task->Pvel_x = task->Pvel_y = task->Pvel_z = 0.0f;
    task->Pcontrol->state_step = 0;
    task->hit_kind = 20;
    task->Pcontrol->forced_move = 0;
}

void pl_input_bazooka_air_setup(Task *task)
{
    pl_input_bazooka_setup(task);
}

void pl_input_bazooka_prone_setup(Task *task)
{
    pl_input_bazooka_setup(task);
}

void pl_input_stop_velocity(Task *task)
{
    task->Pmove_accel = 0.0f;
    task->Pvel_x = task->Pvel_y = task->Pvel_z = 0.0f;
}

void pl_input_die_start(Task *task)
{
    pl_input_die_halt(task);
    if (task->Pcontrol->water_kind) {
        pl_se_play_voice(task, 7);
    } else {
        pl_se_play_voice(task, 0x26);
    }
}

void pl_input_die_halt(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    task->hit_flags &= ~1;
    task->Pcontrol->state_timer = 0;
    task->Pinvincible_frames = 0;
    model->hidden = 0;
    task->Pvertical_speed = 0.0f;
    task->Pcontrol->forced_speed = 0.0f;
    task->Pvel_x = 0.0f;
    task->Pvel_y = 0.0f;
    task->Pvel_z = 0.0f;
    task->Pcontrol->gravity = -PLAYER_GRAVITY;
    PRINTF((">>>>break_init: fade_objp->a[%x]\n", g_sys_real.fade->a));
}

void pl_input_recover_invincible(Task *task)
{
    task->Pcontrol->forced_move = 0;
    pl_input_invincible_60(task);
}

void pl_input_invincible_60(Task *task)
{
    task->Pinvincible_frames = 60;
    task->hit_flags &= ~1;
    task->hit_flags |= 4;
}

void pl_input_stop_speed_2(Task *task)
{
    pl_input_set_speeds(task, 0.0f, 1.0f, 1.0f);
}

void pl_input_speed_1_2_a(Task *task)
{
    pl_input_set_speeds(task, 1.2f, 1.2f, 1.2f);
}

void pl_input_speed_1_8(Task *task)
{
#ifndef JAPAN_0
    if (pl_interact_ebisumaru_magic_on(task)) {
        pl_input_set_speeds(task, 1.8f * 0.4f, 1.8f * 0.4f, 1.8f * 0.4f);
        return;
    }
#endif
    pl_input_set_speeds(task, 1.8f, 1.8f, 1.8f);
}

void pl_input_speed_1_2_b(Task *task)
{
    pl_input_set_speeds(task, 1.2f, 1.2f, 1.2f);
}

void pl_input_speed_jump(Task *task)
{
    float root = sqrtf(150.00002f);
    float speed = (120.0f - 2.8f * root) / 40.0f;

    pl_input_set_speeds(task, speed, speed, speed);
}

void pl_input_set_speeds(Task *task, float a, float b, float c)
{
    task->Pcontrol->forced_speed = a;
    task->Pmax_speed = b;
    task->Pmove_accel = c;
    task->Pcontrol->forced_move = 1;
    task->Pcontrol->forced_angle = task->Pangle | ANGLE_NONE;
    task->Pvel_x = 0.0f;
    task->Pvel_y = 0.0f;
    task->Pvel_z = 0.0f;
}

void pl_input_fall_setup(Task *task)
{
    task->Pcontrol->forced_move = 0;
    if (task->Pcharacter == CHARACTER_EBISUMARU) {
        task->Panime_mode = 0;
    } else {
        task->Panime_mode = 1;
    }
#ifndef JAPAN_0
    task->Pcontrol->state_timer = 0;
#endif
}

void pl_input_hang_start(Task *task)
{
    short offsets40[4] = { -120, -100, -100, -140 };
    short offsets42[4] = { -50, -50, -50, -50 };

    task->Pfacing_override = 0;
    task->Pcontrol->forced_move = 1;
    task->Pcontrol->forced_speed = 0.0f;
    PLAYER_STOP(task);
    task->Pcontrol->forced_angle = task->Pangle;
    task->hit_flags |= 1;
    task->offset_y = offsets40[task->Pcharacter];
    task->offset_z = offsets42[task->Pcharacter];
}

void pl_input_walk(Task *task)
{
    unsigned char state;
    unsigned char next;

    if (g_pl_move_ground_hit) {
        pl_se_play_anim_sounds(task, 14);
    } else if (pl_interact_ebisumaru_magic_on(task)) {
        pl_se_play_anim_sounds(task, 17);
    } else if (task->Pcontrol->floor_task != NULL
               && (task->Pcontrol->floor_task->Eflags_08 & 0x400000)) {
        pl_se_play_anim_sounds(task, 18);
    } else {
        pl_se_play_anim_sounds(task, 1);
    }
#ifndef JAPAN_0
    if (pl_input_can_jump(task)) {
        PRINTF(("**** jump_check -> jump \n"));
        pl_input_jump_start(task);
        pl_action_set(task, PLAYER_STATE_JUMP_START);
        return;
    }
    if (pl_interact_launcher_check(task)) {
        return;
    }
#endif
    if (task->Pjimen == 0 && !g_sys_real.player_event_mode) {
#ifndef JAPAN_0
        PRINTF(("**** jump_check -> fall \n"));
#endif
        pl_input_fall_setup(task);
        pl_action_set_hold(task, PLAYER_STATE_FALL, 0.0f, task->Panime_mode);
        return;
    }
#ifdef JAPAN_0
    if (pl_interact_launcher_check(task)) {
        return;
    }
#endif
    if ((g_sys_real.player_controller[task->Pjoypad].button_pressed & B_BUTTON)
        || task->Pcontrol->charge_level == 3) {
        pl_input_attack_start(task, ATTACK_POSE_STAND);
        return;
    }
    if (pl_interact_chonmage_kougeki_check(task)) {
        return;
    }
#ifdef JAPAN_0
    if (ABS(task->Pvertical_speed) < 1e-5
        && (g_sys_real.player_controller[task->Pjoypad].button_pressed & A_BUTTON)
        && !(task->Pcontrol->slide_flags & 1)) {
        pl_input_jump_start(task);
        pl_action_set(task, PLAYER_STATE_JUMP_START);
        return;
    }
#endif
    if (pl_interact_push_touch_test(task, 0x244)) {
        pl_interact_push_grab(task, task->Pcontrol->wall_task);
        pl_action_set(task, PLAYER_STATE_PUSH_START);
        return;
    }
    if (pl_interact_push_touch_powered(task, 0x245)) {
        pl_interact_push_grab(task, task->Pcontrol->wall_task);
        pl_action_set(task, PLAYER_STATE_PUSH_START);
        return;
    }
    if (pl_interact_push_touch_test(task, 0x329)) {
        PRINTF(("**** TMNT PUSH OK ****\n"));
        pl_interact_push_grab(task, task->Pcontrol->wall_task);
        pl_action_set(task, PLAYER_STATE_PUSH_START);
        return;
    }
    if (task->Pwall_group == 0x30 && task->Pwall_solid != NULL) {
        pl_input_talk_start(task, task->Pcontrol->wall_task, 1);
        return;
    }
    state = pl_input_walk_state_for_stick(task);
    if (state) {
        if (task->Pstate != PLAYER_STATE_TIPTOE) {
            next = pl_input_skid_check(task);
            if (next) {
                pl_input_skid_start(task);
                pl_action_set(task, next);
                return;
            }
        }
        if (task->Pstate != state) {
            task->Pcontrol->walk_frames = 0;
            pl_action_set_keep_frame(task, state);
            return;
        }
        task->Pcontrol->walk_frames++;
        if (task->Pstate != PLAYER_STATE_RUN) {
            pl_input_walk_anim_speed(task, task->Pstate - PLAYER_STATE_TIPTOE);
        }
        return;
    }
    if (task->Pstate != PLAYER_STATE_TIPTOE) {
        next = pl_input_skid_check(task);
        if (next) {
            pl_input_skid_start(task);
            pl_action_set(task, next);
            return;
        }
    }
    pl_action_set(task, PLAYER_STATE_IDLE);
}

void pl_input_talk_start(Task *player, Task *task, int mode)
{
    switch (mode) {
        case 0:
            player->Pcontrol->interact_solid = (ObjSolid *)g_sys_real.player_attach_task->obj_head;
            g_sys_real.player_attach_task->Eflags_0c |= 0x100;
            break;
        case 1:
            player->Pwall_solid->param |= 8 | ((player->Pjoypad == 0) ? 0 : 0x10);
            player->Pcontrol->interact_solid = player->Pwall_solid;
            break;
    }
    player->Pinteract_task = task;
    player->Ptalk_fg = 1;
    g_sys_real.player_input_locked = 1;
    pl_action_set(player, PLAYER_STATE_INTERACT);
    player->Pvel_x = player->Pvel_y = player->Pvel_z = player->Pmove_accel = player->Pmax_speed =
        0.0f;
    func_80221EBC_5DD38C();
}

void pl_input_attack_set_shape(Task *task, unsigned char type)
{
    // clang-format off
    unsigned int *shapes[4][20] = {
        {
            g_goemon_model_hit_whack_1,
            g_goemon_model_hit_whack_2,
            g_goemon_model_hit_whack_3,
            g_goemon_model_hit_whack_air,
            g_goemon_model_hit_whack_prone,
            g_goemon_model_hit_level_2_whack_1,
            g_goemon_model_hit_level_2_whack_2,
            g_goemon_model_hit_level_2_whack_3,
            g_goemon_model_hit_level_2_whack_air,
            g_goemon_model_hit_level_2_whack_prone,
            g_goemon_model_hit_level_3_whack_1,
            g_goemon_model_hit_level_3_whack_2,
            g_goemon_model_hit_level_3_whack_3,
            g_goemon_model_hit_level_3_whack_air,
            g_goemon_model_hit_level_3_whack_prone,
            NULL, NULL, NULL, NULL, NULL,
        },
        {
            g_ebisumaru_model_hit_whack_1,
            g_ebisumaru_model_hit_whack_2,
            g_ebisumaru_model_hit_whack_3,
            g_ebisumaru_model_hit_whack_air,
            g_ebisumaru_model_hit_whack_prone,
            g_ebisumaru_model_hit_level_2_whack_1,
            g_ebisumaru_model_hit_level_2_whack_2,
            g_ebisumaru_model_hit_level_2_whack_3,
            g_ebisumaru_model_hit_level_2_whack_air,
            g_ebisumaru_model_hit_level_2_whack_prone,
            g_ebisumaru_model_hit_level_3_whack_1,
            g_ebisumaru_model_hit_level_3_whack_2,
            g_ebisumaru_model_hit_level_3_whack_3,
            g_ebisumaru_model_hit_level_3_whack_air,
            g_ebisumaru_model_hit_level_3_whack_prone,
            g_ebisumaru_model_hit_miito_no_kozuchi_1,
            g_ebisumaru_model_hit_miito_no_kozuchi_2,
            g_ebisumaru_model_hit_miito_no_kozuchi_3,
            g_ebisumaru_model_hit_miito_no_kozuchi_air,
            g_ebisumaru_model_hit_miito_no_kozuchi_prone,
        },
        {
            g_sasuke_model_hit_whack_1,
            g_sasuke_model_hit_whack_2,
            g_sasuke_model_hit_whack_3,
            g_sasuke_model_hit_whack_air,
            g_sasuke_model_hit_chonmage_kougeki_prone,
            g_sasuke_model_hit_level_2_whack_1,
            g_sasuke_model_hit_level_2_whack_2,
            g_sasuke_model_hit_level_2_whack_3,
            g_sasuke_model_hit_level_2_whack_air,
            g_sasuke_model_hit_chonmage_kougeki_prone,
            g_sasuke_model_hit_level_3_whack_1,
            g_sasuke_model_hit_level_3_whack_2,
            g_sasuke_model_hit_level_3_whack_3,
            g_sasuke_model_hit_level_3_whack_air,
            g_sasuke_model_hit_chonmage_kougeki_prone,
            NULL, NULL, NULL, NULL, NULL,
        },
        {
            g_yae_model_hit_whack_1,
            g_yae_model_hit_whack_2,
            g_yae_model_hit_whack_3,
            g_yae_model_hit_whack_air,
            g_yae_model_hit_whack_prone,
            g_yae_model_hit_level_2_whack_1,
            g_yae_model_hit_level_2_whack_2,
            g_yae_model_hit_level_2_whack_3,
            g_yae_model_hit_level_2_whack_air,
            g_yae_model_hit_level_2_whack_prone,
            g_yae_model_hit_level_3_whack_1,
            g_yae_model_hit_level_3_whack_2,
            g_yae_model_hit_level_3_whack_3,
            g_yae_model_hit_level_3_whack_air,
            g_yae_model_hit_level_3_whack_prone,
            NULL, NULL, NULL, NULL, NULL,
        },
    };
    unsigned char effects[4][20] = {
        { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
        { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
        { 1, 1, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0 },
        { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0 },
    };
    unsigned char level_kinds[4][3] = { { 0x15, 0x16, 0x17 }, { 0x15, 0x16, 0x17 }, { 0x19, 0x23, 0x24 }, { 0x19, 0x23, 0x24 } };
    unsigned char mode2_kinds[4]    = { 0x15, 0x1D, 0x1C, 0x15 };
    unsigned char mode3_kinds[4]    = { 0x15, 0x14, 0x1A, 0x15 };
    unsigned char powered_kinds[3]  = { 0x16, 0x17, 0x22 };
    unsigned char sound_kinds[20]   = { 4, 0, 6, 4, 5, 4, 0, 6, 4, 5, 4, 0, 6, 4, 5, 4, 0, 6, 4, 5 };
    // clang-format on
    int powered;

    powered = task->Pcharacter == CHARACTER_GOEMON && task->Pcontrol->jyutu_time != 0
           && task->Pcontrol->jyutu_time != JYUTU_UNTIMED;
    task->hit_ref = (unsigned int)shapes[task->Pcharacter][type];
    PRINTF((">>>no[%d]adrs[%x]\n", type, task->hit_ref));
    if (powered) {
        switch (D_8015C5D8.weapon) {
            default:
            case 1:
                task->hit_kind = powered_kinds[D_8015C608.weapon_level[task->Pcharacter]];
                break;
            case 2:
            case 3:
                task->hit_kind = 0x16;
                break;
        }
    } else {
        switch (D_8015C5D8.weapon) {
            default:
            case 1:
                task->hit_kind =
                    level_kinds[task->Pcharacter][D_8015C608.weapon_level[task->Pcharacter]];
                break;
            case 2:
                task->hit_kind = mode2_kinds[task->Pcharacter];
                break;
            case 3:
                task->hit_kind = mode3_kinds[task->Pcharacter];
                break;
        }
    }
    pl_se_play_random_sound(task, sound_kinds[type]);
    if (effects[task->Pcharacter][type]) {
        atk_main_start(task, ATK_KIND_AFTERLINE);
    }
}

void pl_input_attack_wait_end(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if ((*anime_frame_count)(model)-1.0f <= model->time) {
        task->hit_ref = 0;
        task->hit_kind = 20;
        task->Pcontrol->forced_move = 0;
        task->Pcontrol->forced_speed = 0.0f;
        pl_action_set(task, PLAYER_STATE_IDLE);
    } else if (D_8015C5D8.weapon == 1) {
        pl_interact_attach_parts(
            task,
            g_pl_input_weapon_parts[task->Pcharacter][D_8015C608.weapon_level[task->Pcharacter]]);
    }
}

void pl_input_slow_down(Task *task, float step)
{
    float speed =
        task->Pvel_z * task->Pvel_z + (task->Pvel_x * task->Pvel_x + task->Pvel_y * task->Pvel_y);

    if (((speed < 0.0f) ? -speed : speed) < 1e-05 || task->Pcontrol->forced_speed <= 0.0f) {
        task->Pcontrol->forced_speed = 0.0f;
    } else {
        task->Pcontrol->forced_speed += step;
    }
}

int pl_input_angle_dist_test(unsigned short angle, unsigned short other, unsigned short range)
{
    short diff;
    short dist;
    unsigned short limit = range & 0x7FFF;

    if (angle == ANGLE_NONE || angle == ANGLE_NONE || limit == ANGLE_NONE) {
        return 0;
    }
    diff = (angle & ANGLE_MASK) - (other & ANGLE_MASK);
    dist = ABS(diff);
    if (dist >= ANGLE_HALF) {
        dist = ANGLE_FULL - dist;
    }
    if (range & ANGLE_WITHIN) {
        if (dist < limit) {
            return 1;
        }
    } else {
        if (dist >= limit) {
            return 1;
        }
    }
    return 0;
}

void pl_input_turn_to_target(Task *task, unsigned short max_step)
{
    unsigned short target = task->Pcontrol->input_angle;
    short diff;
    short step;

    if (target == ANGLE_NONE) {
        return;
    }
    diff = (task->Pangle & ANGLE_MASK) - (target & ANGLE_MASK);
    if (diff >= 0) {
        if (diff > ANGLE_HALF) {
            step = max_step;
        } else {
            step = -max_step;
        }
    } else {
        if (-diff > ANGLE_HALF) {
            step = -max_step;
        } else {
            step = max_step;
        }
    }
    if (ABS(diff) < ABS(max_step)) {
        task->Pangle = target;
    } else {
        task->Pangle += step;
    }
}

float pl_input_stick_speed(Task *task, float max, float min, float scale)
{
    float magnitude = g_sys_real.player_controller[task->Pjoypad].stick_magnitude;
    float rate;

    if (!(((magnitude < 0.0f) ? -magnitude : magnitude) < 1e-05)) {
        rate = 0.55f / magnitude;
        if (rate > 8.0) {
            rate = 8.0f;
        }
        task->Pmax_speed = (max - min) / rate + min;
        if (task->Pmax_speed >= max) {
            task->Pmax_speed = max;
        }
        task->Pmove_accel = task->Pmax_speed * scale;
        return rate;
    }
    return 0.0f;
}

void pl_input_bounce_step(Task *task, unsigned char act, float jump_speed)
{
    if (D_8015C5D8.health <= 0) {
        PRINTF(("debug 00\n"));
        if (!pl_input_use_heal_item(task)) {
            pl_input_die_start(task);
            pl_action_set(task, PLAYER_STATE_FAINT);
        }
        return;
    }
    if (task->Pcontrol->state_timer++ == 0) {
        return;
    }
    task->Pcontrol->forced_move = 3;
    if (task->Pjimen == 0) {
        PRINTF(("debug 01\n"));
        if ((short)(&g_pl_init_player_head)[task->Pjoypad]->ty < task->Pcontrol->jump_start_y) {
            pl_input_fall_setup(task);
            pl_action_set_hold(task, PLAYER_STATE_FALL, 0.0f, task->Panime_mode);
            pl_init_set_collision(task);
            pl_input_recover_invincible(task);
        }
    } else if (pl_input_is_turning_back(task) || act == PLAYER_STATE_IDLE) {
        PRINTF(("debug 02\n"));
        pl_init_set_collision(task);
        pl_input_recover_invincible(task);
        pl_action_set(task, PLAYER_STATE_IDLE);
    } else {
        PRINTF(("debug 03\n"));
        task->Pcontrol->jump_start_y = (&g_pl_init_player_head)[task->Pjoypad]->ty;
        task->Pvel_y = 0.0f;
        task->Pvertical_speed = jump_speed;
        if (task->Pcharacter == CHARACTER_EBISUMARU || task->Pcharacter == CHARACTER_SASUKE) {
            pl_action_set_last_frame(task, act);
        } else {
            pl_action_set(task, act);
        }
    }
}

int pl_input_combo_attack_step(Task *task, unsigned char kind, unsigned char first,
                               unsigned char second)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    switch (task->Pstate) {
        case PLAYER_STATE_WHACK_1:
        case PLAYER_STATE_LEVEL_2_WHACK_1:
        case PLAYER_STATE_LEVEL_3_WHACK_1:
        case PLAYER_STATE_MIITO_NO_KOZUCHI_1:
            pl_se_play_anim_sounds(task, 1);
            break;
        case PLAYER_STATE_WHACK_2:
        case PLAYER_STATE_LEVEL_2_WHACK_2:
        case PLAYER_STATE_LEVEL_3_WHACK_2:
        case PLAYER_STATE_MIITO_NO_KOZUCHI_2:
            pl_se_play_anim_sounds(task, 2);
            break;
    }
    if (g_sys_real.player_controller[task->Pjoypad].button_pressed & B_BUTTON) {
        task->Pcontrol->state_step++;
    }
    if ((*anime_frame_count)(model)-1.0f <= model->time) {
        if (task->Pcontrol->state_step != 0) {
            pl_input_attack_set_shape(task, kind);
            pl_action_set(task, first);
            task->Pcontrol->state_step = 0;
            return 2;
        }
        task->hit_ref = 0;
        pl_action_set(task, second);
        task->Pcontrol->state_step = 0;
        return 1;
    }
    if (D_8015C5D8.weapon == 1) {
        pl_interact_attach_parts(
            task,
            g_pl_input_weapon_parts[task->Pcharacter][D_8015C608.weapon_level[task->Pcharacter]]);
    }
    pl_input_slow_down(task, -0.5f);
    pl_input_turn_to_target(task, 0x60);
    return 0;
}

int pl_input_finisher_attack_step(Task *task, unsigned char act)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    float frame_count;

    pl_se_play_anim_sounds(task, 3);
    if ((*anime_frame_count)(model)-1.0f <= model->time) {
        task->Pcontrol->state_step = 0;
        task->hit_ref = 0;
        pl_action_set(task, act);
        return 1;
    }
    if (D_8015C5D8.weapon == 1) {
        pl_interact_attach_parts(
            task,
            g_pl_input_weapon_parts[task->Pcharacter][D_8015C608.weapon_level[task->Pcharacter]]);
    }
    pl_input_slow_down(task, -0.5f);
    frame_count = (*anime_frame_count)(model);
    if ((int)(frame_count / task->Ptm_inc * 2 / 3) >= (int)(model->time / task->Ptm_inc)) {
        pl_input_turn_to_target(task, 0x60);
    }
    return 0;
}

int pl_input_air_attack_step(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    pl_se_play_anim_sounds(task, 1);
    if (task->Pjimen != 0) {
        task->hit_ref = 0;
        task->hit_kind = 20;
        if (task->Pvel_y > -7.0f) {
            pl_input_fall_start(task);
            pl_action_set(task, PLAYER_STATE_SOFT_LANDING);
            return 1;
        }
        pl_input_fall_start(task);
        pl_action_set(task, PLAYER_STATE_HARD_LANDING);
        return 1;
    }
    if ((*anime_frame_count)(model)-1.0f <= model->time) {
        task->hit_ref = 0;
        task->hit_kind = 20;
        if (task->Pvertical_speed <= 0.0f) {
            pl_input_fall_setup(task);
            pl_action_set_hold(task, PLAYER_STATE_FALL, 0.0f, task->Panime_mode);
            return 1;
        }
        pl_action_set(task, PLAYER_STATE_JUMP_START);
        return 1;
    }
    pl_input_walk_state_for_stick(task);
    if (D_8015C5D8.weapon == 1) {
        pl_interact_attach_parts(
            task,
            g_pl_input_weapon_parts[task->Pcharacter][D_8015C608.weapon_level[task->Pcharacter]]);
    }
    return 0;
}

int pl_input_prone_attack_step(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    pl_se_play_anim_sounds(task, 11);
    if ((*anime_frame_count)(model)-1.0f <= model->time) {
        task->hit_ref = 0;
        task->hit_kind = 20;
        pl_action_set(task, PLAYER_STATE_PRONE_IDLE);
        return 1;
    }
    if (D_8015C5D8.weapon == 1 && task->Pcharacter != CHARACTER_SASUKE
        && task->Pstate >= PLAYER_STATE_WHACK_PRONE
        && task->Pstate < PLAYER_STATE_CHAIN_KISERU_START) {
        pl_interact_attach_parts(
            task,
            g_pl_input_weapon_parts[task->Pcharacter][D_8015C608.weapon_level[task->Pcharacter]]);
    }
    return 0;
}

void pl_input_attack_start(Task *task, unsigned char pose)
{
    if (pl_interact_ebisumaru_magic_on(task)) {
        return;
    }
    if (pose == ATTACK_POSE_STAND) {
        if (pl_interact_lift_try(task, D_8015CC30.parents[1], 0x243)) {
            return;
        }
        if (pl_interact_lift_try(task, D_8015CC30.parents[1], 0x3D0)) {
            return;
        }
    }
    switch (task->Pcharacter) {
        case CHARACTER_GOEMON:
            if (D_8015C5D8.weapon == 1) {
                pl_input_whack_start(task, pose);
            } else if (D_8015C5D8.weapon == 2) {
                switch (pose) {
                    case ATTACK_POSE_STAND:
                        pl_input_chain_kiseru_setup(task);
                        pl_action_set(task, PLAYER_STATE_CHAIN_KISERU_START);
                        break;
                    case ATTACK_POSE_AIR:
                        pl_input_chain_kiseru_air_setup(task);
                        pl_action_set(task, PLAYER_STATE_CHAIN_KISERU_START_AIR);
                        break;
                    case ATTACK_POSE_PRONE:
                        pl_input_chain_kiseru_prone_setup(task);
                        pl_action_set(task, PLAYER_STATE_CHAIN_KISERU_START_PRONE);
                        break;
                }
            } else if (D_8015C5D8.weapon == 3 && D_8015C5D8.money > 0) {
                switch (pose) {
                    case ATTACK_POSE_STAND:
                        pl_input_koban_setup(task);
                        if (task->Pcontrol->charge_level == 3 && D_8015C5D8.money >= 3) {
                            pl_action_set(task, PLAYER_STATE_THROW_HONOO_NO_KOBAN);
                        } else {
                            pl_action_set(task, PLAYER_STATE_THROW_KOBAN);
                        }
                        break;
                    case ATTACK_POSE_AIR:
                        pl_input_koban_air_setup(task);
                        if (task->Pcontrol->charge_level == 3 && D_8015C5D8.money >= 3) {
                            pl_action_set(task, PLAYER_STATE_THROW_HONOO_NO_KOBAN_AIR);
                        } else {
                            pl_action_set(task, PLAYER_STATE_THROW_KOBAN_AIR);
                        }
                        break;
                    case ATTACK_POSE_PRONE:
                        pl_input_koban_prone_setup(task);
                        if (task->Pcontrol->charge_level == 3 && D_8015C5D8.money >= 3) {
                            pl_action_set(task, PLAYER_STATE_THROW_HONOO_NO_KOBAN_PRONE);
                        } else {
                            pl_action_set(task, PLAYER_STATE_THROW_KOBAN_PRONE);
                        }
                        break;
                }
            }
            break;
        case CHARACTER_EBISUMARU:
            if (D_8015C5D8.weapon == 1) {
                pl_input_whack_start(task, pose);
            } else if (D_8015C5D8.weapon == 2) {
                switch (pose) {
                    case ATTACK_POSE_STAND:
                        pl_input_miito_no_kozuchi_setup(task);
                        pl_action_set(task, PLAYER_STATE_MIITO_NO_KOZUCHI_1);
                        break;
                    case ATTACK_POSE_AIR:
                        pl_input_miito_no_kozuchi_air_setup(task);
                        pl_action_set(task, PLAYER_STATE_MIITO_NO_KOZUCHI_AIR);
                        break;
                    case ATTACK_POSE_PRONE:
                        pl_input_miito_no_kozuchi_prone_setup(task);
                        pl_action_set(task, PLAYER_STATE_MIITO_NO_KOZUCHI_PRONE);
                        break;
                }
            } else if (D_8015C5D8.weapon == 3) {
                switch (pose) {
                    case ATTACK_POSE_STAND:
                        if (task->Pcontrol->charge_level == 3) {
                            pl_input_karakuri_camera_setup(task);
                            pl_action_set(task, PLAYER_STATE_KARAKURI_CAMERA);
                        }
                        break;
                    case ATTACK_POSE_AIR:
                        break;
                    case ATTACK_POSE_PRONE:
                        if (task->Pcontrol->charge_level == 3) {
                            pl_input_karakuri_camera_prone_setup(task);
                            pl_action_set(task, PLAYER_STATE_KARAKURI_CAMERA_PRONE);
                        }
                        break;
                }
            }
            break;
        case CHARACTER_SASUKE:
            if (D_8015C5D8.weapon == 1) {
                switch (pose) {
                    case ATTACK_POSE_STAND:
                        if (D_8015C608.weapon_level[task->Pcharacter] == 1) {
                            pl_input_level_2_kunai_setup(task);
                            pl_action_set(task, PLAYER_STATE_LEVEL_2_WHACK_1);
                            pl_sasuke_pose_attack_objects(task, 0);
                        } else if (D_8015C608.weapon_level[task->Pcharacter] == 2) {
                            pl_input_level_3_kunai_setup(task);
                            pl_action_set(task, PLAYER_STATE_LEVEL_3_WHACK_1);
                            pl_sasuke_pose_attack_objects(task, 4);
                        } else {
                            pl_input_whack_setup(task, 0);
                            pl_action_set(task, PLAYER_STATE_WHACK_1);
                        }
                        break;
                    case ATTACK_POSE_AIR:
                        if (D_8015C608.weapon_level[task->Pcharacter] == 1) {
                            pl_input_level_2_kunai_air_setup(task);
                            pl_action_set(task, PLAYER_STATE_LEVEL_2_WHACK_AIR);
                            pl_sasuke_pose_attack_objects(task, 3);
                        } else if (D_8015C608.weapon_level[task->Pcharacter] == 2) {
                            pl_input_level_3_kunai_air_setup(task);
                            pl_action_set(task, PLAYER_STATE_LEVEL_3_WHACK_AIR);
                            pl_sasuke_pose_attack_objects(task, 7);
                        } else {
                            pl_input_whack_air_setup(task, 3);
                            pl_action_set(task, PLAYER_STATE_WHACK_AIR);
                        }
                        break;
                    case ATTACK_POSE_PRONE:
                        pl_input_whack_prone_setup(task, 4);
                        task->hit_kind = 0x15;
                        pl_action_set(task, PLAYER_STATE_WHACK_PRONE);
                        break;
                }
            } else if (D_8015C5D8.weapon == 2) {
                if (D_8015C5D8.money > 0) {
                    switch (pose) {
                        case ATTACK_POSE_STAND:
                            pl_input_hanabi_bakudan_setup(task);
                            pl_action_set(task, PLAYER_STATE_THROW_HANABI_BAKUDAN);
                            break;
                        case ATTACK_POSE_AIR:
                            pl_input_hanabi_bakudan_air_setup(task);
                            pl_action_set(task, PLAYER_STATE_THROW_HANABI_BAKUDAN_AIR);
                            break;
                        case ATTACK_POSE_PRONE:
                            pl_input_hanabi_bakudan_prone_setup(task);
                            pl_action_set(task, PLAYER_STATE_THROW_HANABI_BAKUDAN_PRONE);
                            break;
                    }
                }
            } else if (D_8015C5D8.weapon == 3 && D_8015C5D8.money > 0) {
                switch (pose) {
                    case ATTACK_POSE_STAND:
                        pl_input_gokkan_no_kunai_setup(task);
                        if (task->Pcontrol->charge_level == 3 && D_8015C5D8.money >= 3) {
                            pl_action_set(task, PLAYER_STATE_THROW_GOKKAN_NO_KUNAI_SPREAD);
                        } else {
                            pl_action_set(task, PLAYER_STATE_THROW_GOKKAN_NO_KUNAI);
                        }
                        break;
                    case ATTACK_POSE_AIR:
                        pl_input_gokkan_no_kunai_air_setup(task);
                        if (task->Pcontrol->charge_level == 3 && D_8015C5D8.money >= 3) {
                            pl_action_set(task, PLAYER_STATE_THROW_GOKKAN_NO_KUNAI_SPREAD_AIR);
                        } else {
                            pl_action_set(task, PLAYER_STATE_THROW_GOKKAN_NO_KUNAI_AIR);
                        }
                        break;
                    case ATTACK_POSE_PRONE:
                        pl_input_gokkan_no_kunai_prone_setup(task);
                        if (task->Pcontrol->charge_level == 3 && D_8015C5D8.money >= 3) {
                            pl_action_set(task, PLAYER_STATE_THROW_GOKKAN_NO_KUNAI_SPREAD_PRONE);
                        } else {
                            pl_action_set(task, PLAYER_STATE_THROW_GOKKAN_NO_KUNAI_PRONE);
                        }
                        break;
                }
            }
            break;
        case CHARACTER_YAE:
            if (D_8015C5D8.weapon == 1) {
                pl_input_whack_start(task, pose);
            }
            if (D_8015C5D8.weapon == 2 && pose == ATTACK_POSE_STAND) {
                pl_input_koryuuta_no_fue_setup(task);
                pl_action_set(task, PLAYER_STATE_KORYUUTA_NO_FUE);
            }
            if (D_8015C5D8.weapon == 3 && D_8015C5D8.money > 0) {
                switch (pose) {
                    case ATTACK_POSE_STAND:
                        pl_input_bazooka_setup(task);
                        if (task->Pcontrol->charge_level == 3 && D_8015C5D8.money >= 3) {
                            pl_action_set(task, PLAYER_STATE_BAZOOKA_SPREAD);
                        } else {
                            pl_action_set(task, PLAYER_STATE_BAZOOKA);
                        }
                        break;
                    case ATTACK_POSE_AIR:
                        pl_input_bazooka_air_setup(task);
                        if (task->Pcontrol->charge_level == 3 && D_8015C5D8.money >= 3) {
                            pl_action_set(task, PLAYER_STATE_BAZOOKA_SPREAD_AIR);
                        } else {
                            pl_action_set(task, PLAYER_STATE_BAZOOKA_AIR);
                        }
                        break;
                    case ATTACK_POSE_PRONE:
                        pl_input_bazooka_prone_setup(task);
                        if (task->Pcontrol->charge_level == 3 && D_8015C5D8.money >= 3) {
                            pl_action_set(task, PLAYER_STATE_BAZOOKA_SPREAD_PRONE);
                        } else {
                            pl_action_set(task, PLAYER_STATE_BAZOOKA_PRONE);
                        }
                        break;
                }
            }
            break;
    }
}

void pl_input_whack_start(Task *task, unsigned char pose)
{
    unsigned char acts0[3] = { PLAYER_STATE_WHACK_1, PLAYER_STATE_LEVEL_2_WHACK_1,
                               PLAYER_STATE_LEVEL_3_WHACK_1 };
    unsigned char acts1[3] = { PLAYER_STATE_WHACK_AIR, PLAYER_STATE_LEVEL_2_WHACK_AIR,
                               PLAYER_STATE_LEVEL_3_WHACK_AIR };
    unsigned char acts2[3] = { PLAYER_STATE_WHACK_PRONE, PLAYER_STATE_LEVEL_2_WHACK_PRONE,
                               PLAYER_STATE_LEVEL_3_WHACK_PRONE };
    unsigned char types0[3] = { 0, 5, 10 };
    unsigned char types1[3] = { 3, 8, 13 };
    unsigned char types2[3] = { 4, 9, 14 };

    switch (pose) {
        case ATTACK_POSE_STAND:
            pl_input_whack_setup(task, types0[D_8015C608.weapon_level[task->Pcharacter]]);
            pl_action_set(task, acts0[D_8015C608.weapon_level[task->Pcharacter]]);
            break;
        case ATTACK_POSE_AIR:
            pl_input_whack_air_setup(task, types1[D_8015C608.weapon_level[task->Pcharacter]]);
            pl_action_set(task, acts1[D_8015C608.weapon_level[task->Pcharacter]]);
            break;
        case ATTACK_POSE_PRONE:
            pl_input_whack_prone_setup(task, types2[D_8015C608.weapon_level[task->Pcharacter]]);
            pl_action_set(task, acts2[D_8015C608.weapon_level[task->Pcharacter]]);
            break;
    }
}

void pl_input_nop(Task *task, Obj *obj) {}

void pl_input_freeze(Task *task)
{
    task->Pvel_x = task->Pvel_y = task->Pvel_z = 0.0f;
    task->Pmove_accel = 0.0f;
    task->Pcontrol->forced_move = 1;
    task->hit_flags &= ~1;
}

void pl_input_freeze_then_die(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    pl_input_freeze(task);
    if ((*anime_frame_count)(model)-1.0f <= model->time) {
        task->Pcontrol->state_timer++;
        if (task->Pcontrol->state_timer == 60) {
            g_sys_real.player_dead = 1;
            task->Pcontrol->jyutu_time = 0;
        }
    }
}

void pl_input_shrink_away(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    pl_input_freeze(task);
    g_pl_init_player_alpha_object->hidden = 1;
    model->sy += -0.017f;
    if (model->sy <= 0.015f) {
#ifdef JAPAN_0
        model->sx = model->sz = 0.1f;
#else
        model->sx = model->sz = pl_interact_ebisumaru_magic_on(task) ? 0.04f : 0.1f;
#endif
        task->Pcontrol->state_timer = 0;
        pl_action_set_last_frame(task, PLAYER_STATE_FAINT_END);
    }
}

void pl_input_wait_then_die(Task *task)
{
    g_pl_init_player_alpha_object->hidden = 1;
    task->Pcontrol->state_timer++;
    if (task->Pcontrol->state_timer >= 60) {
        pl_input_freeze(task);
        g_sys_real.player_dead = 1;
        task->Pcontrol->jyutu_time = 0;
    }
}

int pl_input_use_heal_item(Task *task)
{
#ifndef JAPAN_0
    if (task->Pstate == PLAYER_STATE_FAINT_VANISH || task->Pstate == PLAYER_STATE_FAINT_END) {
        return 0;
    }
#endif
    switch (D_8015C5D8.healing_item) {
        case 0:
            return 0;
        case 1:
            pl_change_add_health(8);
            break;
        case 2:
            pl_change_add_health(20);
            break;
        case 3:
            pl_change_add_health(D_8015C5D8.max_health);
            break;
    }
    pl_input_recover_invincible(task);
    D_8015C5D8.healing_item = 0;
    return 1;
}

int pl_input_can_jump(Task *task)
{
    return (task->Pvertical_speed < 0.0f ? -task->Pvertical_speed : task->Pvertical_speed) < 1e-05
        && ((g_sys_real.controller[4].button_pressed & A_BUTTON)
            || (g_sys_real.player_controller[task->Pjoypad].button_pressed & A_BUTTON))
        && !(task->Pcontrol->slide_flags & 1);
}
