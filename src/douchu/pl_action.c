#include "douchu/pl_action.h"
#include "common.h"
#include "douchu/pl_init.h"
#include "douchu/pl_move.h"
#include "douchu/pl_collision.h"
#include "douchu/pl_change.h"
#include "douchu/pl_se.h"
#include "douchu/pl_state.h"
#include "douchu/pl_input.h"
#include "douchu/pl_interact.h"
#include "douchu/atk_main.h"
#include "douchu/pl_goemon.h"
#include "douchu/pl_ebisumaru.h"
#include "douchu/pl_sasuke.h"
#include "douchu/pl_yae.h"
#include "douchu/pl_goemon_data.h"
#include "douchu/pl_ebisumaru_data.h"
#include "douchu/pl_sasuke_data.h"
#include "douchu/pl_yae_data.h"
#include "douchu/pl_main.h"
#include "sys/anime.h"
#include "sys/gfx_data.h"
#include "sys/gfx_util.h"
#include "sys/scenario.h"
#include "sys/sd_main.h"
#include "sys/solid_atari.h"
#include "sys/sys.h"
#include "sys/task.h"
#include "sys/vram.h"
#include "sys/wave_uty.h"
#include "unk.h"

#pragma intrinsic(sqrtf)

int pl_action_damage_armor_block(Task *task, unsigned char kind);
void pl_action_damage_take_hit(Task *task, Task *hit);
void pl_action_damage_apply(Task *player, Task *hit);
void pl_action_knock_turn(Task *, short);
void pl_action_knock_along(Task *task, short angle);
void pl_action_knock_back(Task *task, short angle);
void pl_action_knock_by_speed(Task *task, short angle, float speed_sq);
void pl_action_reset(Task *task);
unsigned char pl_action_begin(Task *, unsigned char, float);
void pl_action_face_anim_start(Task *);
void pl_action_face_anim_step(Task *);
unsigned char pl_action_get_face_row(Task *task, int part);
void pl_action_face_anim_advance(Task *task, unsigned char frames, unsigned char *step,
                                 unsigned char *start, unsigned char row, PlayerFaceFrame *faces,
                                 unsigned char slot);
int pl_action_faces_point(Task *task, float x, float y, float z, unsigned short range);
int pl_action_turn_to_yaw(Task *, unsigned short, unsigned short);
int pl_action_gap_on_path(Vec3f *, Vec3f *, float);
int pl_action_walk_find_ground(Vec3f *from, Vec3f *to, int unused1, int unused2, float range,
                               float height, Vec3f *out, ColHit *ray);
int pl_action_probe_gap(Vec3f *, Vec3f *, float, float, Vec3f *);

// clang-format off

// <<<<< data >>>>>
TaskFunc s_pl_action_state_funcs[233] = {
    pl_state_idle,
    pl_state_low_health_idle,
    pl_state_hot_idle,
    pl_state_cold_idle,
    pl_state_impatient_idle_start,
    pl_state_impatient_idle_loop,
    pl_state_impatient_idle_end,
    pl_state_impatient_idle_end_2,
    pl_state_impatient_idle_start_cancel,
    pl_state_impatient_idle_loop_cancel,
    pl_state_impatient_idle_end_cancel,
    pl_state_impatient_idle_end_2_cancel,
    pl_state_tiptoe,
    pl_state_stroll,
    pl_state_walk,
    pl_state_run,
    pl_state_stop_start,
    pl_state_stop_end,
    pl_state_stop_turn_around,
    pl_state_lie_down,
    pl_state_prone_idle,
    pl_state_crawl,
    pl_state_prone_stand_up,
    pl_state_jump_start,
    pl_state_jump,
    pl_state_jump_apex,
    pl_state_fall,
    pl_state_hard_landing,
    pl_state_soft_landing,
    pl_state_hurt_start,
    pl_state_hurt_loop,
    pl_state_hurt_end,
    pl_state_burnt,
    pl_state_burnt_bounce,
    pl_state_burnt_bounce_2,
    pl_state_hurt_swimming,
    pl_state_knockback_start,
    pl_state_die,
    pl_state_knocked_forward,
    pl_state_knocked_back,
    pl_state_knocked_forward_stand_up,
    pl_state_knocked_forward_jump_up,
    pl_state_knockback_stand_up,
    pl_state_knockback_jump_up,
    pl_state_faint,
    pl_state_faint_vanish,
    pl_state_faint_end,
    pl_state_faint_swimming_start,
    pl_state_faint_swimming,
    pl_state_slide_kung_fu,
    pl_state_slide_kung_fu_stand_up,
    pl_state_slide,
    pl_state_slide_stand_up,
    pl_state_ladder_climb_up,
    pl_state_ladder_climb_off_top,
    pl_state_ladder_climb_down,
    pl_state_ladder_idle,
    pl_state_ladder_climb_onto_top_start,
    pl_state_ladder_climb_onto_top,
    pl_state_hang_idle,
    pl_state_hang_climb_up,
    pl_state_hang_climb_down,
    pl_state_teeter_front,
    pl_state_teeter_right,
    pl_state_teeter_back,
    pl_state_teeter_left,
    pl_state_swim_idle,
    pl_state_swim,
    pl_state_swim_start,
    pl_state_swim_end,
    pl_state_push_start,
    pl_state_push,
    pl_state_push_end,
    pl_state_pull_start,
    pl_state_pull,
    pl_state_pull_end,
    pl_state_push_to_pull,
    pl_state_pull_to_push,
    pl_state_pick_up,
    pl_state_pick_up_idle,
    pl_state_throw_start,
    pl_state_throw_end,
    pl_state_carry,
    pl_state_talk_approach,
    pl_state_interact,
    pl_state_look_up,
    pl_state_look_ahead,
    pl_state_look_down,
    pl_state_whack_1,
    pl_state_whack_2,
    pl_state_whack_3,
    pl_state_whack_1_stop,
    pl_state_whack_2_stop,
    pl_state_whack_3_stop,
    pl_state_whack_air,
    pl_state_whack_prone,
    pl_state_level_2_whack_1,
    pl_state_level_2_whack_2,
    pl_state_level_2_whack_3,
    pl_state_level_2_whack_1_stop,
    pl_state_level_2_whack_2_stop,
    pl_state_level_2_whack_3_stop,
    pl_state_level_2_whack_air,
    pl_state_level_2_whack_prone,
    pl_state_level_3_whack_1,
    pl_state_level_3_whack_2,
    pl_state_level_3_whack_3,
    pl_state_level_3_whack_1_stop,
    pl_state_level_3_whack_2_stop,
    pl_state_level_3_whack_3_stop,
    pl_state_level_3_whack_air,
    pl_state_level_3_whack_prone,
    pl_goemon_chain_kiseru_start,
    pl_goemon_chain_kiseru_reel_out,
    pl_goemon_chain_kiseru_end,
    pl_goemon_chain_kiseru_pull_in,
    pl_goemon_chain_kiseru_stand_up,
    pl_goemon_chain_kiseru_start_air,
    pl_goemon_chain_kiseru_reel_out_air,
    pl_goemon_chain_kiseru_start_prone,
    pl_goemon_chain_kiseru_reel_out_prone,
    pl_goemon_chain_kiseru_end_prone,
    pl_goemon_chain_kiseru_pull_in_prone,
    pl_goemon_chain_kiseru_stand_up_prone,
    pl_goemon_throw_koban,
    pl_goemon_throw_koban_air,
    pl_goemon_throw_koban_prone,
    pl_goemon_throw_honoo_no_koban,
    pl_goemon_throw_honoo_no_koban_air,
    pl_goemon_throw_honoo_no_koban_prone,
    pl_goemon_isshoku_sokuhatsu_start,
    pl_goemon_isshoku_sokuhatsu_end,
    pl_ebisumaru_miito_no_kozuchi_1,
    pl_ebisumaru_miito_no_kozuchi_2,
    pl_ebisumaru_miito_no_kozuchi_3,
    pl_ebisumaru_miito_no_kozuchi_1_stop,
    pl_ebisumaru_miito_no_kozuchi_2_stop,
    pl_ebisumaru_miito_no_kozuchi_3_stop,
    pl_ebisumaru_miito_no_kozuchi_air,
    pl_ebisumaru_miito_no_kozuchi_prone,
    pl_ebisumaru_karakuri_camera,
    pl_ebisumaru_karakuri_camera_prone,
    pl_ebisumaru_chibi_ebisun_start,
    pl_ebisumaru_chibi_ebisun_end,
    pl_sasuke_throw_hanabi_bakudan,
    pl_sasuke_throw_hanabi_bakudan_air,
    pl_sasuke_throw_hanabi_bakudan_prone,
    pl_sasuke_throw_gokkan_no_kunai,
    pl_sasuke_throw_gokkan_no_kunai_end,
    pl_sasuke_throw_gokkan_no_kunai_air,
    pl_sasuke_throw_gokkan_no_kunai_prone,
    pl_sasuke_throw_gokkan_no_kunai_spread,
    pl_sasuke_throw_gokkan_no_kunai_spread_air,
    pl_sasuke_throw_gokkan_no_kunai_spread_prone,
    pl_sasuke_chonmage_kougeki,
    pl_sasuke_hikou,
    pl_yae_level_2_ken_shield_start,
    pl_yae_level_2_ken_shield_hold,
    pl_yae_level_2_ken_shield_end,
    pl_yae_level_3_ken_shield_start,
    pl_yae_level_3_ken_shield_hold,
    pl_yae_level_3_ken_shield_end,
    pl_yae_koryuuta_no_fue,
    pl_yae_koryuuta_no_fue_end,
    pl_yae_bazooka,
    pl_yae_bazooka_air,
    pl_yae_bazooka_prone,
    pl_yae_bazooka_spread,
    pl_yae_bazooka_spread_air,
    pl_yae_bazooka_spread_prone,
    pl_yae_ningyo_henge_start,
    pl_yae_ningyo_henge_end,
    pl_yae_ningyo_henge_revert_start,
    pl_yae_ningyo_henge_revert_end,
    pl_yae_mermaid_idle,
    pl_yae_mermaid_swim_start,
    pl_yae_mermaid_swim,
    pl_yae_mermaid_swim_end,
    pl_yae_mermaid_attack_start,
    pl_yae_mermaid_attack,
    pl_yae_mermaid_attack_glide,
    pl_yae_mermaid_attack_end,
    pl_yae_mermaid_attack_repeat_1,
    pl_yae_mermaid_attack_repeat_2,
    pl_yae_mermaid_hurt,
    pl_yae_mermaid_faint,
    pl_state_change_character,
    pl_state_change_character_2,
    pl_state_demo_idle,
    pl_state_demo_run,
    pl_state_demo_stop,
    pl_state_demo_low_health_idle,
    pl_state_look_left_slowly,
    pl_state_193,
    pl_state_talk_angrily,
    pl_state_195,
    pl_state_196,
    pl_state_demo_pick_up,
    pl_state_demo_pick_up_idle,
    pl_state_demo_throw_start,
    pl_state_demo_throw_end,
    pl_state_demo_mermaid_idle,
    pl_state_demo_mermaid_swim_start,
    pl_state_demo_mermaid_swim,
    pl_state_demo_mermaid_hurt,
    pl_state_demo_mermaid_faint,
    pl_state_item_get,
    pl_state_item_get_2,
    pl_state_item_get_2_loop,
    pl_state_item_get_2_end,
    pl_state_call_impact,
    pl_state_weird_idle,
    pl_state_pump_muscles,
    pl_state_gasp,
    pl_state_sad,
    pl_state_215,
    pl_state_demo_jump_start,
    pl_state_217,
    pl_state_demo_fall,
    pl_state_sit,
    pl_state_demo_faint,
    pl_state_221,
    pl_state_222,
    pl_state_talk_slowly,
    pl_state_yes,
    pl_state_look_behind,
    pl_state_226,
    pl_state_227,
    pl_state_talk_proudly,
    pl_state_panic_run_start,
    pl_state_panic_run,
    pl_state_231,
    NULL,
};

PlayerAction *g_pl_action_character_actions[] = {
    g_pl_goemon_data_actions,
    g_pl_ebisumaru_data_actions,
    g_pl_sasuke_data_actions,
    g_pl_yae_data_actions,
    NULL,
};

Gfx s_pl_action_alpha_dl_0[8] = { 0 };

Gfx s_pl_action_alpha_dl_1[8] = { 0 };

PlayerFaceFrame s_pl_action_unused_face_frames[] = {
    { 0x8249, 1 },
    { 0, 0 },
    { 0x824C, 1 },
    { 0, 0 },
    { 0, 0 },
};

// <<<<< bss >>>>>
unsigned char s_pl_action_face_anim_started[4][2];

// clang-format on

int pl_action_start_ken_shield(Task *);

unsigned short pl_action_edge_side(Task *task)
{
    PlayerControl *work = task->Pcontrol;
    unsigned short kind = work->floor_task != NULL ? work->floor_task->Etype : 0;

    if (kind == 0x1B2 || task->Pjimen == 0x95) {
        return 0;
    }
    if (task->Pground_normal.y < 0.9 && !(work->contact_flags & 0x10)) {
        return 0;
    }
    if (!(work->contact_flags & 1)) {
        return 1;
    }
    if (!(work->contact_flags & 2)) {
        return 2;
    }
    if (!(work->contact_flags & 8)) {
        return 4;
    }
    if (!(work->contact_flags & 4)) {
        return 3;
    }
    PRINTF(("No Ottoto\n"));
    return 0;
}

void pl_action_alpha_object_init(ObjSolid *obj)
{
    Gfx *gfx;

    obj->SegWave[1].wave_no = FILE_COMMON_EFFECT;
    obj->SegWave[2].wave_no = g_sys->common_wave_no;
    obj->SegWave[3].wave_no = obj->SegWave[4].wave_no = obj->SegWave[5].wave_no = 0;
    func_80014218(obj);
    PROXY_SOLID_WORK(obj)->dlist_index = 0;
    obj->header.pri = 3;
    SHADE_SOLID_WORK(obj)->alpha = 0x68;
    if (obj == g_pl_init_player_alpha_object) {
        gfx = s_pl_action_alpha_dl_0;
    }
    if (obj == (&g_pl_init_player_alpha_object)[1]) {
        gfx = s_pl_action_alpha_dl_1;
    }
    SHADE_SOLID_WORK(obj)->list = gfx;
    gDPSetPrimColor(gfx++, 0, 0, 0, 0, 0, SHADE_SOLID_WORK(obj)->alpha);
    gSPDisplayList(gfx++, D_8006DDE8);
    gSPEndDisplayList(gfx++);
    obj->init_glist = (unsigned int)SHADE_SOLID_WORK(obj)->list;
}

void pl_action_sync_third_object(Task *task)
{
    ObjSolid *head;
    ObjSolid *second;
    ObjSolid *third;

    if (task != NULL && (head = (ObjSolid *)task->obj_head) != NULL
        && (second = (ObjSolid *)head->header.next) != NULL
        && (third = (ObjSolid *)second->header.next) != NULL
        && task->Pcontrol->changing_character == 0) {
        third->SegWave[0] = head->SegWave[0];
        func_80014218(third);
        third->AModel = head->AModel + 1;
        third->time = head->time;
        third->blend = head->blend;
    }
}

int pl_action_invincible_blink(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (task->Pinvincible_frames != 0) {
        task->hit_flags &= ~1;
        task->hit_flags |= 4;
        if (!(g_sys_real.frames_elapsed & 1)) {
            model->hidden = 0;
        } else {
            model->hidden = 1;
        }
        if (--task->Pinvincible_frames <= 0) {
            task->Pinvincible_frames = 0;
            task->hit_flags &= ~4;
            task->hit_flags |= 1;
            model->hidden = 0;
        }
        return 1;
    }
    return 0;
}

int pl_action_damage_hazard(Task *task)
{
    if ((task->Pwall_group == 0x93 || task->Pjimen == 0x93 || task->Pwall_group == 0x92
         || task->Pjimen == 0x92)
        && !pl_interact_in_hurt_state(task) &&
#ifdef JAPAN_0
        !pl_interact_ebisumaru_magic_on(task) &&
#else
        task->Pstate != PLAYER_STATE_CHIBI_EBISUN_START
        && task->Pstate != PLAYER_STATE_CHIBI_EBISUN_END &&
#endif
        (!task->Pinvincible_frames || (task->hit_flags & 1))) {
        pl_action_damage_take_hit(task, NULL);
        pl_action_knock_along(task, task->Pangle);
        func_80038BC8(0x2B3);
        return 1;
    }
    return 0;
}

int pl_action_damage_kill_request(Task *task)
{
    if (task->Pkill_request) {
        PRINTF(("**** DAMAGE RIDE !!! ****\n"));
        task->Pkill_request = 0;
        D_8015C5D8.health = 0;
        func_80038BC8(0x168);
        pl_input_die_halt(task);
        task->Pstate = PLAYER_STATE_FAINT_VANISH;
        task->Panime_mode |= 0x80;
        func_8003522C((Task *)&task->next, pl_state_faint_vanish);
        return 1;
    }
    return 0;
}

int pl_action_damage_react(Task *task)
{
    Task *hit;
    float speed_sq;
    short angle;
    ObjSolid *model;

    if (D_8015C5D8.health <= 0) {
        if (pl_input_use_heal_item(task)) {
            return 0;
        }
        if (task->Pstate != PLAYER_STATE_FAINT && task->Pstate != PLAYER_STATE_FAINT_SWIMMING_START
            && task->Pstate != PLAYER_STATE_FAINT_SWIMMING
            && task->Pstate != PLAYER_STATE_FAINT_VANISH && task->Pstate != PLAYER_STATE_FAINT_END
            && task->Pstate != PLAYER_STATE_MERMAID_FAINT) {
            PRINTF(("**** DAMAGE FATAL ****\n"));
            pl_input_die_start(task);
            if (pl_interact_in_mermaid_state(task)) {
                pl_action_set(task, PLAYER_STATE_MERMAID_FAINT);
                return 1;
            }
            if (task->Pcontrol->water_kind) {
                pl_action_set(task, PLAYER_STATE_FAINT_SWIMMING_START);
                return 1;
            }
            pl_action_set(task, PLAYER_STATE_FAINT);
            return 1;
        }
        return 0;
    }
    if (pl_action_damage_hazard(task)) {
        return 1;
    }
    if (pl_action_damage_kill_request(task)) {
        return 1;
    }
    hit = (Task *)task->hit_by;
    if (hit != NULL) {
        model = (ObjSolid *)hit->obj_head;
        if (pl_interact_in_mermaid_state(task)) {
            if (hit->hit_kind == 2 || hit->hit_kind == 7 || hit->hit_kind == 8) {
                return 0;
            }
            if (pl_action_damage_armor_block(task, hit->hit_kind)) {
                PLAYER_TAKE_HIT(task, hit);
            }
            pl_input_recover_invincible(task);
            pl_input_stop_velocity(task);
            pl_action_set(task, PLAYER_STATE_MERMAID_HURT);
            return 1;
        }
        if (task->Pstate >= PLAYER_STATE_SWIM_IDLE && task->Pstate < PLAYER_STATE_PUSH_START
            && hit->hit_kind != 2 && hit->hit_kind != 7 && hit->hit_kind != 8) {
            if (pl_action_damage_armor_block(task, hit->hit_kind)) {
                PLAYER_TAKE_HIT(task, hit);
            }
            pl_input_recover_invincible(task);
            pl_input_stop_velocity(task);
            pl_action_set(task, PLAYER_STATE_HURT_SWIMMING);
            return 1;
        }
        if (task->Pstate >= PLAYER_STATE_LADDER_CLIMB_UP && task->Pstate < PLAYER_STATE_HANG_IDLE
            && hit->hit_kind != 2 && hit->hit_kind != 7 && hit->hit_kind != 8) {
            if (pl_action_damage_armor_block(task, hit->hit_kind)) {
                pl_action_damage_apply(task, hit);
            }
            pl_input_invincible_60(task);
            return 1;
        }
        if (task->Pstate == PLAYER_STATE_HANG_IDLE && hit->hit_kind != 2 && hit->hit_kind != 7
            && hit->hit_kind != 8) {
            if (pl_action_damage_armor_block(task, hit->hit_kind)) {
                PLAYER_TAKE_HIT(task, hit);
            }
            pl_input_recover_invincible(task);
            g_pl_collision_fall_check_on = 0;
            pl_interact_model_drop_back(task);
            pl_input_fall_setup(task);
            pl_action_set_hold(task, PLAYER_STATE_FALL, 0.0f, task->Panime_mode);
            pl_init_set_collision(task);
            return 1;
        }
        if (task->Pstate >= PLAYER_STATE_PICK_UP && task->Pstate < PLAYER_STATE_TALK_APPROACH
            && hit->hit_kind != 2 && hit->hit_kind != 7 && hit->hit_kind != 8) {
            if (pl_action_damage_armor_block(task, hit->hit_kind)) {
                PLAYER_TAKE_HIT(task, hit);
            }
            pl_input_recover_invincible(task);
            if (task->Pstate != PLAYER_STATE_THROW_START
                && task->Pstate != PLAYER_STATE_THROW_END) {
                pl_input_stop_velocity(task);
                task->Pmove_accel = 0;
                pl_action_set(task, PLAYER_STATE_THROW_START);
            }
            return 1;
        }
        PRINTF(("DMG_KIND[%d]\n", hit->hit_kind));
        switch (hit->hit_kind) {
            case 0:
                break;
            case 1:
                if (pl_action_damage_armor_block(task, 1)) {
                    PLAYER_TAKE_HIT(task, hit);
                    pl_action_knock_turn(task,
                                         pl_move_dir_to_point(task, ((ObjSolid *)hit->obj_head)->tx,
                                                              ((ObjSolid *)hit->obj_head)->ty,
                                                              ((ObjSolid *)hit->obj_head)->tz));
                    return 1;
                }
                pl_input_recover_invincible(task);
                return 0;
            case 2:
                if (task->Ptalk_fg == 0
                    && pl_action_faces_point(task, model->tx, model->ty, model->tz, 0x100)) {
                    if (D_801C7930[0] == 0 && (hit->Eflags_0c & 0x400) && task->Pjimen != 0
                        && (g_sys_real.player_controller[task->Pjoypad].button_pressed
                            & A_BUTTON)) {
                        task->Pinteract_task = hit;
                        task->Ptalk_fg = 1;
                        g_sys_real.player_input_locked = 1;
                        pl_action_set(task, PLAYER_STATE_TALK_APPROACH);
                        task->Pmove_accel = task->Pmax_speed = 0.0f;
                        task->Pvel_x = task->Pvel_y = task->Pvel_z = 0.0f;
                        hit->Eflags_0c |= 0x100;
                        func_80221EBC_5DD38C();
#ifndef JAPAN_0
                        pl_interact_clear_pad(task);
#endif
                        return 1;
                    }
                } else if (task->Ptalk_fg == 1) {
                    task->Ptalk_fg = 2;
                } else if (task->Ptalk_fg == 2) {
                } else if (task->Ptalk_fg == 3) {
                } else if (task->Ptalk_fg == 4) {
                }
                break;
            case 4:
                PRINTF(("**** DAMAGE S_ITEM ****\n"));
                pl_action_damage_armor_block(task, 4);
                PLAYER_TAKE_HIT(task, hit);
                pl_action_knock_back(task,
                                     pl_move_dir_to_point(task, ((ObjSolid *)hit->obj_head)->tx,
                                                          ((ObjSolid *)hit->obj_head)->ty,
                                                          ((ObjSolid *)hit->obj_head)->tz));
                return 1;
            case 5:
                PRINTF(("**** DAMAGE M_ITEM ****\n"));
                pl_action_damage_armor_block(task, 4);
                PLAYER_TAKE_HIT(task, hit);
                angle = pl_move_dir_to_point(task, ((ObjSolid *)hit->obj_head)->tx,
                                             ((ObjSolid *)hit->obj_head)->ty,
                                             ((ObjSolid *)hit->obj_head)->tz);
                speed_sq =
                    SQ(hit->Evelocity_v.z) + (SQ(hit->Evelocity_v.x) + SQ(hit->Evelocity_v.y));
                pl_action_knock_by_speed(task, angle, speed_sq);
                return 1;
            case 6:
                if (pl_action_damage_armor_block(task, 6)) {
                    PLAYER_TAKE_HIT(task, hit);
                    pl_action_knock_turn(task,
                                         pl_move_dir_to_point(task, ((ObjSolid *)hit->obj_head)->tx,
                                                              ((ObjSolid *)hit->obj_head)->ty,
                                                              ((ObjSolid *)hit->obj_head)->tz));
                    return 1;
                }
                pl_input_recover_invincible(task);
                return 0;
            case 7:
                task->hit_ref = 0;
                break;
            case 8:
                pl_action_reset(task);
                if (task->Pcharacter == CHARACTER_EBISUMARU) {
                    pl_action_set(task, func_8001DA08(2) ? PLAYER_STATE_ITEM_GET
                                                         : PLAYER_STATE_ITEM_GET_2);
                    return 0;
                }
                pl_action_set(task, PLAYER_STATE_ITEM_GET);
                return 0;
            case 9:
                if (task->Pjimen != 0) {
                    if (pl_input_use_heal_item(task)) {
                        PRINTF(("**** REVIVE FROM FATAL ****\n"));
                        pl_input_recover_invincible(task);
                        pl_action_knock_turn(
                            task, pl_move_dir_to_point(task, ((ObjSolid *)hit->obj_head)->tx,
                                                       ((ObjSolid *)hit->obj_head)->ty,
                                                       ((ObjSolid *)hit->obj_head)->tz));
                        return 0;
                    }
                    D_8015C5D8.health = 0;
                    PRINTF(("**** DAMAGE FATAL ****\n"));
                    func_80038BC8(0x168);
                    pl_input_die_halt(task);
                    task->Pstate = PLAYER_STATE_FAINT_VANISH;
                    task->Panime_mode |= 0x80;
                    func_8003522C(task, pl_state_faint_vanish);
                    return 1;
                }
                if (task->Pinvincible_frames != 0) {
                    PRINTF(("**** FATAL 01 ,but muteki ****\n"));
                    return 0;
                }
                if (pl_action_damage_armor_block(task, 1)) {
                    PRINTF(("**** DAMAGE FATAL 01 ****\n"));
                    PLAYER_TAKE_HIT(task, hit);
                    pl_action_knock_turn(task,
                                         pl_move_dir_to_point(task, ((ObjSolid *)hit->obj_head)->tx,
                                                              ((ObjSolid *)hit->obj_head)->ty,
                                                              ((ObjSolid *)hit->obj_head)->tz));
                    return 1;
                }
                pl_input_recover_invincible(task);
                break;
        }
    }
    return 0;
}

int pl_action_damage_armor_block(Task *task, unsigned char kind)
{
    if (kind == 6) {
        if (D_8015C5D8.armor == 0) {
            return 1;
        }
        if (--D_8015C5D8.armor_hits <= 0) {
            D_8015C5D8.armor = 0;
            D_8015C5D8.armor_hits = 0;
        }
    } else {
        if (D_8015C5D8.armor_2 == 0) {
            return 1;
        }
        if (--D_8015C5D8.armor_2_hits <= 0) {
            D_8015C5D8.armor_2 = 0;
            D_8015C5D8.armor_2_hits = 0;
        }
    }
    return 0;
}

#ifndef JAPAN_0
void pl_action_damage_take_hit(Task *task, Task *hit)
{
    pl_action_damage_apply(task, hit);
    task->Pcontrol->gravity = -PLAYER_GRAVITY;
    task->Pcontrol->forced_move = 0;
    task->Pfacing_override = 0;
    task->Pcontrol->aim_angle = 0;
    task->Pcontrol->forced_angle = 0;
}
#endif

void pl_action_damage_apply(Task *player, Task *hit)
{
    int scale;
    int damage;
    signed char loss;

    if (player->Pcharacter == CHARACTER_GOEMON && player->Pcontrol->jyutu_time != 0
        && player->Pcontrol->jyutu_time != JYUTU_UNTIMED) {
        scale = 2;
    } else {
        scale = 1;
    }
    if (hit == NULL) {
        damage = -1;
    } else {
        damage = hit->Eatk_power * -1.0f;
    }
    if (damage == 0) {
        PRINTF(("**** Eatk_power = 0 !! ****\n"));
        damage = -1;
    }
    loss = damage * scale;
    pl_change_add_health(loss);
    player->hit_flags &= ~1;
    player->hit_ref = 0;
    player->Pcontrol->charge_frames = 0;
    player->Pcontrol->charge_level = 0;
    player->Pcontrol->slide_flags = 0;
    pl_se_play_random_sound(player, 2);
#ifdef JAPAN_0
    player->Pcontrol->gravity = -PLAYER_GRAVITY;
    player->Pcontrol->forced_move = 0;
    player->Pfacing_override = 0;
    player->Pcontrol->aim_angle = 0;
    player->Pcontrol->forced_angle = 0;
#endif
}

void pl_action_knock_turn(Task *task, short angle)
{
    task->Pcontrol->forced_move = 0;
    task->Pvel_z = task->Pvel_y = task->Pvel_x = 0.0f;
    task->Pcontrol->forced_speed = 1.0f;
    task->Pmove_accel = task->Pmax_speed = 1.0f;
    if (pl_interact_ebisumaru_magic_on(task)) {
        task->Pvertical_speed = 1.2f;
    } else {
        task->Pvertical_speed = 3.0f;
    }
    task->Pcontrol->forced_angle = ((angle + ANGLE_HALF) & ANGLE_MASK) | ANGLE_NONE;
    pl_action_set(task, PLAYER_STATE_HURT_START);
    task->Pcontrol->jump_start_y = (&g_pl_init_player_head)[task->Pjoypad]->ty;
    task->Pcontrol->state_timer = 0;
}

void pl_action_knock_along(Task *task, short angle)
{
    task->Pcontrol->forced_move = 0;
    task->Pvel_z = task->Pvel_y = task->Pvel_x = 0.0f;
    task->Pcontrol->forced_speed = task->Pmax_speed = task->Pmove_accel =
        pl_interact_ebisumaru_magic_on(task) ? 2.4f * 0.4f : 2.4f;
    if (pl_interact_ebisumaru_magic_on(task)) {
        task->Pvertical_speed = 7.0f * 0.4f;
    } else {
        task->Pvertical_speed = 7.0f;
    }
    task->Pcontrol->forced_angle = (angle | ANGLE_NONE) & ANGLE_MASK;
    pl_action_set(task, PLAYER_STATE_BURNT);
    task->Pcontrol->jump_start_y = (&g_pl_init_player_head)[task->Pjoypad]->ty;
    task->Pcontrol->state_timer = 0;
}

void pl_action_knock_back(Task *task, short angle)
{
    short diff;

    task->Pcontrol->forced_move = 1;
    task->Pvel_z = task->Pvel_y = task->Pvel_x = 0.0f;
    task->Pcontrol->forced_speed = 4.0f;
    task->Pmove_accel = task->Pmax_speed = 4.0f;
    diff = task->Pangle - angle;
    if (ABS(diff) >= 0x100) {
        task->Pcontrol->forced_angle = (angle + ANGLE_HALF) & ANGLE_MASK;
        pl_action_set(task, PLAYER_STATE_KNOCKED_FORWARD);
    } else {
        task->Pcontrol->forced_angle = ((angle + ANGLE_HALF) & ANGLE_MASK) | ANGLE_NONE;
        task->Pangle = angle;
        pl_action_set(task, PLAYER_STATE_KNOCKBACK_START);
    }
}

void pl_action_knock_by_speed(Task *task, short angle, float speed_sq)
{
    PRINTF(("other_speed[%f]\n", speed_sq));
    if (speed_sq > 8.0f) {
        pl_action_knock_back(task, angle);
    } else {
        pl_action_knock_turn(task, angle);
    }
}

void pl_action_reset(Task *task)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    float x = head->tx;
    float y = head->ty;
    float z = head->tz;
    unsigned short heading;

    task->Pcontrol->forced_move = 0;
    task->Pcontrol->forced_angle = task->Pcontrol->aim_angle = task->Pfacing_override = 0;
    task->Pcontrol->effect_tasks[0] = task->Pcontrol->effect_tasks[0] =
        task->Pcontrol->effect_tasks[0] = NULL;
    atk_main_end_marked(task, 1);
    task->hit_ref = 0;
    task->hit_flags &= ~1;
    task->Pmax_speed = 0.0f;
    task->Pmove_accel = 0.0f;
    heading = atk_main_camera_view_angle(task, &x, &y, &z);
    task->Pangle = heading;
}

void pl_action_face_anim_run(Task *task)
{
    pl_action_face_anim_step(task);
}

unsigned char pl_action_set_keep_frame(Task *task, unsigned char state)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    float frame = model->time;
    float length = (*anime_frame_count)(model);
    float new_length;
    unsigned char result = pl_action_set(task, state);

    new_length = (*anime_frame_count)(model);
    model->time = frame / length * new_length;
    return result;
}

unsigned char pl_action_set_hold(Task *task, unsigned char state, float blend, int flags)
{
    unsigned char result = pl_action_begin(task, state, blend);

    if (flags & 0x81) {
        task->Panime_mode = 1;
    } else {
        task->Panime_mode = 0;
    }
    return result;
}

unsigned char pl_action_set(Task *task, unsigned char state)
{
    return pl_action_begin(task, state, 0.0f);
}

unsigned char pl_action_set_last_frame(Task *task, unsigned char act)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    act = pl_action_begin(task, act, 0.0f);
    model->time = (*anime_frame_count)(model)-1.0f;
    return act;
}

unsigned char pl_action_begin(Task *task, unsigned char state, float blend)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    PlayerAction *action;
    unsigned char hold;

    if (state < 0 || state >= PLAYER_STATE_COUNT) {
        PRINTF(("act_kind fault!![%x] no change.\n", state));
        return 0;
    }
    if (state == PLAYER_STATE_IDLE && !g_sys_real.player_input_locked
        && !g_sys_real.event_input_locked) {
        task->Pidle_frames = 0;
        if (D_8015C5D8.max_health >= D_8015C5D8.health * 4 && !g_sys_real.player_input_locked
            && !g_sys_real.event_input_locked && !g_sys_real.player_event_mode) {
            state = PLAYER_STATE_LOW_HEALTH_IDLE;
        }
    }
    g_pl_collision_fall_check_on = 1;
    action = &g_pl_action_character_actions[task->Pcharacter][state];
    if (!task->Pcontrol->changing_character) {
        task->Ptm_inc = (float)action->speed / 100.0;
        task->Pcontrol->tm_axc = 0.0f;
        task->Panime_mode = action->mode & 0x81;
        head->blend = blend;
        head->time = 0.0f;
    }
    task->anim_events = action->events;
    head->AModel = action->anim + ANIME_KIND_JCHAR;
    if (task->Pstate != state) {
        task->Pstate = state;
        hold = task->Pcontrol->changing_character;
        if (!hold) {
            PRINTF(("DPmdl_exchg=[%d]\n", state));
            pl_change_load_act_data(task, state);
            pl_change_rename_objects(task);
            hold = task->Pcontrol->changing_character;
        }
    } else {
        PRINTF(("SAME-ANIME DATA. NO TRANS\n"));
        hold = task->Pcontrol->changing_character;
    }
    if (!hold) {
        pl_action_face_anim_start(task);
    }
    func_8003522C(task, s_pl_action_state_funcs[state]);
    pl_action_sync_third_object(task);
    return state;
}

void pl_action_face_anim_start(Task *task)
{
    PlayerAction *action = &g_pl_action_character_actions[task->Pcharacter][(*task).Pstate];
    PlayerFaceFrame *faces = action->face_frames;
    unsigned short slots[3] = { 3, 4, 5 };
    int i;
    int row;
    unsigned int file;

    for (i = 0; i < 2; i++) {
        row = pl_action_get_face_row(task, i);
        file = (faces + row)->texture;
        pl_change_load_act_file(task, file, slots[i]);
        s_pl_action_face_anim_started[task->Pjoypad][i] = 1;
        task->Pface_anim[i] = 0;
        task->Pface_anim[3 + i] = 0;
    }
}

void pl_action_face_anim_step(Task *task)
{
    PlayerAction *action = &g_pl_action_character_actions[task->Pcharacter][(*task).Pstate];
    PlayerFaceFrame *faces = action->face_frames;
    unsigned short slots[3] = { 3, 4, 5 };
    int i;
    int row;
    unsigned char *step;
    unsigned char *start;

    for (i = 0; i < 2; i++) {
        row = pl_action_get_face_row(task, i);
        step = &task->Pface_anim[i];
        if (s_pl_action_face_anim_started[task->Pjoypad][i]) {
            s_pl_action_face_anim_started[task->Pjoypad][i] = 0;
        } else {
            start = &task->Pface_anim[3 + i];
            pl_action_face_anim_advance(task, (faces + *step + row)->end_frame, step, start, row,
                                        faces, slots[i]);
        }
    }
}

unsigned char pl_action_get_face_row(Task *task, int part)
{
    PlayerAction *action = &g_pl_action_character_actions[task->Pcharacter][(*task).Pstate];

    if (part == 0) {
        return 0;
    }
    if (part == 1) {
        return action->face_row_1;
    }
    return action->face_row_2;
}

void pl_action_face_anim_advance(Task *task, unsigned char frames, unsigned char *step,
                                 unsigned char *start, unsigned char row, PlayerFaceFrame *faces,
                                 unsigned char slot)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    int end;
    unsigned int file;

    if (model->time == 0.0) {
        *step = 0;
        *start = 0;
        frames = (faces + *step + row)->end_frame;
    }
    end = *start + frames;
    if (end <= model->time || model->time < task->Pcontrol->tm_axc + task->Ptm_inc
        || model->time == 0.0f) {
        if (model->time != 0.0f && end != 0) {
            (*step)++;
        }
        file = (faces + *step + row)->texture;
        if (file == 0) {
            return;
        }
        if (file == 0xFF) {
            *step = 0;
            *start = 0;
            file = (faces + *step + row)->texture;
        }
        pl_change_load_act_file(task, file, slot);
    }
}

int pl_action_faces_point(Task *task, float x, float y, float z, unsigned short range)
{
    short diff;

    diff = (pl_move_dir_to_point(task, x, y, z) & ANGLE_MASK) - (task->Pangle & ANGLE_MASK);
    diff &= ANGLE_MASK;
    if (diff > ANGLE_HALF) {
        diff = ANGLE_FULL - diff;
    }
    return diff <= range;
}

int pl_action_turn_to_point(Task *task, float x, float y, float z, unsigned short step)
{
    return pl_action_turn_to_yaw(task, pl_move_dir_to_point(task, x, y, z), step);
}

int pl_action_turn_toward(Task *task, unsigned short target, unsigned short step)
{
    return pl_action_turn_to_yaw(task, target, step);
}

int pl_action_turn_to_yaw(Task *task, unsigned short target, unsigned short step)
{
    short diff;
    short turn;

    diff = (target & ANGLE_MASK) - (task->Pangle & ANGLE_MASK);
    diff &= ANGLE_MASK;
    turn = diff > ANGLE_HALF ? -step : step;
    if (diff < step) {
        task->Pangle = target;
        return 1;
    }
    task->Pangle += turn;
    return 0;
}

Task *pl_action_find_aim_target(Task *task, Task *list, unsigned short kind, unsigned short arc,
                                float range)
{
    Task *found;
    ObjSolid *model;
    ObjSolid *other;
    float best;
    Task *hit;
    float dx;
    float dy;
    float dz;
    float dist;
    unsigned short depth;
    short turn;
    int angle;

    hit = (Task *)list->next;
    best = 0.0f;
    depth = list->priority;
    model = (ObjSolid *)task->obj_head;
    found = NULL;
    for (; hit != NULL; hit = (Task *)hit->next) {
        if (depth >= hit->priority) {
            break;
        }
        if (hit->Etype != kind) {
            continue;
        }
        other = (ObjSolid *)hit->obj_head;
        dx = ABS(other->tx - model->tx);
        dy = ABS(other->ty - model->ty);
        dz = ABS(other->tz - model->tz);
        if (range < dx || range < dy || range < dz) {
            continue;
        }
        if (kind == 0x196 && dx * dx + dz * dz <= 406.435842870421425) {
            continue;
        }
        dist = dx * dx + dy * dy + dz * dz;
        if (!(range * range < dist) && (best == 0 || dist < best)) {
            angle = pl_move_dir_to_point(task, other->tx, other->ty, other->tz);
            if (task->Pcontrol->aim_angle == 0) {
                turn = ABS((short)((short)(task->Pangle & ANGLE_MASK) - angle));
            } else {
                turn = ABS((short)((short)(task->Pcontrol->aim_angle & ANGLE_MASK) - angle));
            }
            if (turn > ANGLE_HALF) {
                turn = ANGLE_FULL - turn;
            }
            if (!(arc < turn)
                && !pl_action_gap_on_path((Vec3f *)&model->tx, (Vec3f *)&other->tx, 10.0f)) {
                best = dist;
                found = hit;
            }
        }
    }
    return found;
}

Task *pl_action_find_near_kind(Task *player, Task *root, unsigned short kind, unsigned short arc,
                               float range, float height, float tolerance)
{
    unsigned short depth = root->priority;
    Task *found = NULL;
    ObjSolid *model = (ObjSolid *)player->obj_head;
    float best = 0.0f;
    Task *task = (Task *)root->next;
    float dist;

    while (task != NULL) {
        if (depth >= task->priority) {
            break;
        }
        if (task->Etype == kind
            && !(tolerance < ABS(((ObjSolid *)task->obj_head)->ty + height - model->ty))) {
            dist = ((((ObjSolid *)task->obj_head)->tx - model->tx)
                    * (((ObjSolid *)task->obj_head)->tx - model->tx))
                 + ((((ObjSolid *)task->obj_head)->tz - model->tz)
                    * (((ObjSolid *)task->obj_head)->tz - model->tz));
            if (!(range * range < dist) && (best == 0 || dist < best)) {
                best = dist;
                found = task;
            }
        }
        task = (Task *)task->next;
    }
    return found;
}

int pl_action_gap_on_path(Vec3f *from, Vec3f *to, float step)
{
    float dx = to->x - from->x;
    float dy = to->y - from->y;
    float dz = to->z - from->z;
    float dist = sqrtf(dx * dx + dy * dy + dz * dz);
    float rest;
    float scale;
    int count = 0;
    int i;

    if (dist <= step) {
        return 0;
    }
    rest = dist - 8.66025403784439973;
    while (step < rest) {
        rest -= step;
        count++;
    }
    scale = step / dist;
    dx *= scale;
    dy *= scale;
    dz *= scale;
    for (i = 1; i <= count; i++) {
        if (func_80029E08(from->x + dx * i, from->y + dy * i, from->z + dz * i) == COL_HIT) {
            return 1;
        }
    }
    return 0;
}

void pl_action_vec_tilt_up(Vec3f *v, Vec3f *out)
{
    float scale = -(v->y / (v->z * v->z + (v->x * v->x + v->y * v->y)));

    out->x = v->x * scale;
    out->y = v->y * scale + 1.0;
    out->z = v->z * scale;
    func_8001D394(out);
}

int pl_action_find_side_ground(ObjSolid *model, float side, float range, float height,
                               unsigned short flags, Vec3f *out, Vec3f *normal)
{
    int pad[3];
    Vec3f from;
    Vec3f to;
    int pad2[22];
    ColHit ray;
    int pad3;

    side *= model->sz;
    range *= model->sz;
    height *= model->sz;
    if (flags & 0x10) {
        from.x = model->tx;
        from.y = model->ty;
        from.z = model->tz;
        if ((flags & 1) && (flags & 4)) {
            if (flags & 8) {
                to.x = -side;
            } else {
                to.x = side;
            }
            to.z = 0.0f;
        } else {
            to.x = 0.0f;
            if (flags & 1) {
                to.z = -side;
            } else {
                to.z = side;
            }
        }
        to.y = 0;
        func_80033898(model->rx, model->ry, model->rz, &to.x, &to.y, &to.z);
        to.x += model->tx;
        to.y += model->ty;
        to.z += model->tz;
    } else {
        if ((flags & 1) || (flags & 4)) {
            from.x = 0.0f;
            if (flags & 1) {
                from.z = side;
            } else {
                from.z = -side;
            }
        } else {
            if (flags & 8) {
                from.x = side;
            } else {
                from.x = -side;
            }
            from.z = 0.0f;
        }
        from.y = 0;
        func_80033898(model->rx, model->ry, model->rz, &from.x, &from.y, &from.z);
        from.x += model->tx;
        from.y += model->ty;
        from.z += model->tz;
        to.x = model->tx;
        to.y = model->ty;
        to.z = model->tz;
    }
    if (!pl_action_walk_find_ground(&from, &to, 0, 0, range, height, out, &ray)) {
        return 0;
    }
    if (ray.result == 0 || ABS(ray.normal_y) >= 0.2588190436f) {
        return 0;
    }
    normal->x = ray.normal_x;
    normal->y = ray.normal_y;
    normal->z = ray.normal_z;
    return 1;
}

int pl_action_walk_find_ground(Vec3f *from, Vec3f *to, int unused1, int unused2, float range,
                               float height, Vec3f *out, ColHit *ray)
{
    float dx = to->x - from->x;
    float dy = to->y - from->y;
    float dz = to->z - from->z;
    float dist_sq;
    float dist;
    float x;
    float y;
    float z;
    int hit;
    float drop;
    float ground_x;
    float ground_y;
    float ground_z;
    Vec3f *point;
    Vec3f pos = { 0.0f, 0.0f, 0.0f };
    ColHit down;
    int found;

    dist_sq = dx * dx + dy * dy + dz * dz;
    dist = sqrtf(dist_sq);
    if (dist <= range) {
        return 0;
    }
    out->x = out->y = out->z = 0.0f;
    point = &pos;
    found = pl_action_probe_gap(from, to, range, height, point);
    if (found) {
        x = pos.x;
        y = pos.y;
        z = pos.z;
        down = func_8002A458(x, y, z, 0.0f, -1.0f, 0.0f);
        hit = down.result;
        if (hit == COL_HIT) {
            ground_x = pos.x;
            out->x = ground_x;
            drop = down.hit_y;
            ground_y = pos.y + drop;
            out->y = ground_y;
            ground_z = pos.z;
            out->z = ground_z;
            *ray = func_8002A458(from->x, from->y - height, from->z, -(to->x - from->x), 0.0f,
                                 -(to->z - from->z));
        } else {
            found = 0;
        }
    }
    return found;
}

int pl_action_probe_gap(Vec3f *from, Vec3f *to, float range, float height, Vec3f *out)
{
    float dx;
    float dy;
    float dz;
    float dist;
    float rest;
    float step;
    float last_x;
    float last_y;
    float last_z;
    int steps;
    int i;
    float x;
    float y;
    float z;
    ColHit down;
    int found;
    float from_x;
    float from_y;
    float from_z;
    float frac;

    steps = 0;
    from_x = from->x;
    dx = to->x - from_x;
    from_y = from->y;
    dy = to->y - from_y;
    from_z = from->z;
    dz = to->z - from_z;
    found = 0;
    dist = sqrtf(dx * dx + dy * dy + dz * dz);
    rest = dist;
    while (range < rest) {
        rest -= range;
        steps++;
    }
    frac = rest / dist;
    step = range / dist;
    last_x = frac * dx;
    last_y = frac * dy;
    last_z = frac * dz;
    x = from_x;
    y = from_y - height;
    z = from_z;
    dx *= step;
    dy *= step;
    dz *= step;
    for (i = 0; i <= steps + 1; i++) {
        if (func_80029E08(x, y, z) == COL_HIT) {
            out->x = x;
            out->y = y;
            out->z = z;
            if (i == steps) {
                x += last_x;
                y += last_y;
                z += last_z;
            } else {
                x += dx;
                y += dy;
                z += dz;
            }
        } else {
            found = 1;
            break;
        }
    }
    if (i == 0 || i == steps + 2) {
        found = 0;
    }
    return found;
}

int pl_action_dir_to_model(ObjSolid *obj, Vec3f *point)
{
    Vec3f dir = { 0.0f, 1.0f, 0.0f };

    return func_8001D14C(obj, &dir, obj->tx - point->x, obj->ty - point->y, obj->tz - point->z);
}

int pl_action_start_swimming(Task *task)
{
    if (D_8015C5D8.health <= 0) {
        return 1;
    }
    if (task->Pcontrol->water_kind && task->Pstate != PLAYER_STATE_SWIM_IDLE
        && task->Pstate != PLAYER_STATE_SWIM && task->Pstate != PLAYER_STATE_SWIM_START
        && task->Pstate != PLAYER_STATE_SWIM_END && task->Pstate != PLAYER_STATE_HURT_SWIMMING
        && task->Pstate != PLAYER_STATE_FAINT_SWIMMING_START
        && task->Pstate != PLAYER_STATE_FAINT_SWIMMING
        && task->Pstate != PLAYER_STATE_CHANGE_CHARACTER
        && task->Pstate != PLAYER_STATE_CHIBI_EBISUN_START
        && task->Pstate != PLAYER_STATE_CHIBI_EBISUN_END &&
#ifndef JAPAN_0
        task->Pstate != PLAYER_STATE_ISSHOKU_SOKUHATSU_START
        && task->Pstate != PLAYER_STATE_ISSHOKU_SOKUHATSU_END &&
#endif
        (task->Pcharacter != CHARACTER_YAE || task->Pcontrol->jyutu_time != JYUTU_UNTIMED)) {
        if (task->Pstate != PLAYER_STATE_HURT_SWIMMING && task->Pstate != PLAYER_STATE_MERMAID_HURT
            && pl_interact_in_hurt_state(task)) {
            PRINTF((">>>> MUTEKI_init in WATER_CK\n"));
            pl_input_recover_invincible(task);
        }
#ifndef JAPAN_0
        if (task->Pstate >= PLAYER_STATE_SLIDE_KUNG_FU
            && task->Pstate < PLAYER_STATE_LADDER_CLIMB_UP) {
            PRINTF((">>>> SLIDE_end in WATER_CK\n"));
            pl_interact_slide_leave(task);
        }
#endif
        task->hit_ref = 0;
        task->Pcontrol->buoyancy = task->Pcontrol->gravity * -1.3f;
        pl_init_clear_controls(task);
#ifndef JAPAN_0
        task->Pcontrol->charge_frames = 0;
#endif
        pl_action_set(task, PLAYER_STATE_SWIM_IDLE);
        return 1;
    }
    return 0;
}

int pl_action_charge_weapon(Task *task)
{
#ifndef JAPAN_0
    if (D_8015C5D8.health <= 0) {
        task->Pcontrol->charge_frames = 0;
        return 0;
    }
#endif
    if (task->Pcharacter == CHARACTER_YAE) {
        if (D_8015C5D8.weapon == 2 || pl_interact_in_mermaid_state(task)) {
            task->Pcontrol->charge_frames = 0;
            return 0;
        }
    } else if (D_8015C5D8.weapon != 3 || D_8015C608.has_charge[task->Pjoypad] == 0) {
        task->Pcontrol->charge_frames = 0;
        return 0;
    }
#ifdef JAPAN_0
    if (pl_interact_ebisumaru_magic_on(task)) {
#else
    if (pl_interact_ebisumaru_magic_on(task) || pl_interact_in_ladder_state(task)) {
#endif
        return 0;
    }
    if (g_sys_real.player_controller[task->Pjoypad].button_held_down & B_BUTTON) {
        task->Pcontrol->charge_frames++;
        pl_action_start_ken_shield(task);
        if ((task->Pcharacter != CHARACTER_YAE || D_8015C5D8.weapon != 1)
            && task->Pcontrol->charge_frames == 15) {
            PRINTF(("TAMEKIRA REQ\n"));
            func_80038BC8(0x24C);
            atk_main_start(task, ATK_KIND_TAMEKIRA);
        }
        if (task->Pcontrol->charge_frames == 60 && task->Pcharacter == CHARACTER_YAE
            && D_8015C5D8.weapon == 3) {
            atk_main_start(task, ATK_KIND_LOCKON);
        }
        if (task->Pcontrol->charge_frames >= 60) {
            return 2;
        }
        if (task->Pcontrol->charge_frames < 15) {
            return 0;
        }
        return 1;
    }
    if (task->Pcontrol->charge_frames >= 60) {
        task->Pcontrol->charge_frames = 0;
        return 3;
    }
    task->Pcontrol->charge_frames = 0;
    return 0;
}

int pl_action_start_ken_shield(Task *task)
{
    if (task->Pcharacter == CHARACTER_YAE && task->Pcontrol->charge_frames == 20
        && D_8015C5D8.weapon == 1 && D_8015C608.weapon_level[task->Pcharacter] > 0
        && (task->Pstate == PLAYER_STATE_IDLE || task->Pstate == PLAYER_STATE_LOW_HEALTH_IDLE)) {
        if (D_8015C608.weapon_level[task->Pcharacter] == 1) {
            PRINTF(("SHIELD 1\n"));
            pl_action_set(task, PLAYER_STATE_LEVEL_2_KEN_SHIELD_START);
        } else if (D_8015C608.weapon_level[task->Pcharacter] == 2) {
            PRINTF(("SHIELD 2\n"));
            pl_action_set(task, PLAYER_STATE_LEVEL_3_KEN_SHIELD_START);
        }
        pl_input_stop_speed_1(task);
        return 1;
    }
    return 0;
}

Gfx *pl_action_build_tint_dl(int prim, Gfx *gfx, Gfx *dl, int prim_r, int prim_g, int prim_b,
                             int env_r, int env_g, int env_b, int env_a)
{
    Gfx *g = gfx;

    gSPDisplayList(g++, dl);
    if (prim) {
        gDPSetPrimColor(g++, 0, 0, prim_r, prim_g, prim_b, 0);
    }
    gDPSetEnvColor(g++, env_r, env_g, env_b, env_a);
    gSPEndDisplayList(g++);
    osWritebackDCache(gfx, (unsigned int)g - (unsigned int)gfx);
    return gfx;
}
