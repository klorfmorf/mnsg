#include "douchu/pl_goemon.h"
#include "common.h"
#include "douchu/pl_action.h"
#include "douchu/pl_se.h"
#include "douchu/pl_input.h"
#include "douchu/pl_interact.h"
#include "douchu/atk_main.h"
#include "sys/anime.h"
#include "sys/sd_main.h"
#include "sys/solid_atari.h"
#include "sys/sys.h"
#include "sys/vram.h"
#include "unk.h"

int pl_goemon_chain_kiseru_aim(Task *task, unsigned char state);
void pl_goemon_chain_kiseru_hold(Task *task, unsigned char state_a, unsigned char state_b);
void pl_goemon_wait_anim_or_button(Task *task, unsigned short pose, unsigned char state);
void pl_goemon_chain_kiseru_pull(Task *task, unsigned char state);
int pl_goemon_no_ground_ahead(ObjSolid *solid);
void pl_goemon_land_step(Task *task, unsigned char state);
void pl_goemon_end_anim_to_idle(Task *task);

void pl_goemon_chain_kiseru_start(Task *task, ObjSolid *obj)
{
    if (pl_goemon_chain_kiseru_aim(task, PLAYER_STATE_CHAIN_KISERU_REEL_OUT) != 0) {
        pl_input_slow_down(task, -0.6f);
        pl_input_turn_to_target(task, 0x10);
    }
}

void pl_goemon_chain_kiseru_reel_out(Task *task, ObjSolid *obj)
{
    pl_goemon_chain_kiseru_hold(task, PLAYER_STATE_CHAIN_KISERU_END,
                                PLAYER_STATE_CHAIN_KISERU_PULL_IN);
}

void pl_goemon_chain_kiseru_end(Task *task, ObjSolid *obj)
{
    pl_goemon_wait_anim_or_button(task, ATTACK_POSE_STAND, PLAYER_STATE_IDLE);
}

void pl_goemon_chain_kiseru_pull_in(Task *task, ObjSolid *obj)
{
    pl_goemon_chain_kiseru_pull(task, PLAYER_STATE_CHAIN_KISERU_STAND_UP);
}

void pl_goemon_chain_kiseru_stand_up(Task *task, ObjSolid *obj)
{
    pl_goemon_land_step(task, PLAYER_STATE_IDLE);
}

void pl_goemon_chain_kiseru_start_prone(Task *task, ObjSolid *obj)
{
    pl_goemon_chain_kiseru_aim(task, PLAYER_STATE_CHAIN_KISERU_REEL_OUT_PRONE);
}

void pl_goemon_chain_kiseru_reel_out_prone(Task *task, ObjSolid *obj)
{
    pl_goemon_chain_kiseru_hold(task, PLAYER_STATE_CHAIN_KISERU_END_PRONE,
                                PLAYER_STATE_CHAIN_KISERU_PULL_IN_PRONE);
}

void pl_goemon_chain_kiseru_end_prone(Task *task, ObjSolid *obj)
{
    pl_goemon_wait_anim_or_button(task, ATTACK_POSE_PRONE, PLAYER_STATE_PRONE_IDLE);
}

void pl_goemon_chain_kiseru_pull_in_prone(Task *task, ObjSolid *obj)
{
    pl_goemon_chain_kiseru_pull(task, PLAYER_STATE_CHAIN_KISERU_STAND_UP_PRONE);
}

void pl_goemon_chain_kiseru_stand_up_prone(Task *task, ObjSolid *obj)
{
    pl_interact_height_raise(task);
    pl_goemon_land_step(task, PLAYER_STATE_IDLE);
}

void pl_goemon_chain_kiseru_start_air(Task *task, ObjSolid *obj)
{
    pl_input_walk_state_for_stick(task);
    if ((*anime_frame_count)(obj)-1.0f <= obj->time) {
        if (task->Pjimen != 0) {
            task->Pmax_speed = 0.0f;
            task->Pmove_accel = 0.0f;
            task->Pvel_z = 0.0f;
            task->Pvel_y = 0.0f;
            task->Pvel_x = 0.0f;
            pl_action_set(task, PLAYER_STATE_CHAIN_KISERU_REEL_OUT);
        } else {
            task->Pcontrol->aim_angle = task->Pcontrol->angle;
            pl_action_set(task, PLAYER_STATE_CHAIN_KISERU_REEL_OUT_AIR);
        }
        atk_main_start(task, ATK_KIND_CHAIN_KISERU);
        func_80038BC8(0x205);
        func_80038BC8(0x20B);
    }
}

void pl_goemon_chain_kiseru_reel_out_air(Task *task, ObjSolid *obj)
{
    int result = atk_main_get_state(task, ATK_KIND_CHAIN_KISERU);
    Task *target;
    ObjSolid *target_solid;

    if (result < 0) {
        PRINTF(("NO CHAIN. QUIT 00\n"));
        pl_action_set(task, PLAYER_STATE_IDLE);
        return;
    }
    if (result == 3) {
        task->Pcontrol->aim_angle = 0;
        task->Pfacing_override = 0;
        func_80038BC8(0x206);
        if (task->Pjimen != 0) {
            pl_action_set(task, PLAYER_STATE_CHAIN_KISERU_END);
            return;
        }
        if (task->Pvertical_speed <= 0.0f) {
            pl_input_fall_setup(task);
            pl_action_set_hold(task, PLAYER_STATE_FALL, 0.0f, task->Panime_mode);
            return;
        }
        pl_action_set(task, PLAYER_STATE_JUMP_START);
        return;
    }
    task->Pcontrol->ene_D =
        pl_action_find_aim_target(task, D_8015CC30.parents[1], 0x196, 0x80, 115.0f);
    target = task->Pcontrol->ene_D;
    target_solid = target != NULL ? (ObjSolid *)target->obj_head : NULL;
    PRINTF(("00:pl_ty[%f]\n", obj->ty));
    if (target_solid != NULL && obj->ty - target_solid->ty <= 8.0f) {
        task->Pmax_speed = 0.0f;
        task->Pmove_accel = 0.0f;
        task->Pvel_z = 0.0f;
        task->Pvel_y = 0.0f;
        task->Pvel_x = 0.0f;
        pl_action_turn_to_point(task, target_solid->tx, target_solid->ty, target_solid->tz, 0x80);
        atk_main_chain_kiseru_latch(atk_main_find(task, ATK_KIND_CHAIN_KISERU), task,
                                    task->Pcontrol->ene_D);
        PRINTF(("**** JOINT-00 :ene_D[%x]****\n", task->Pcontrol->ene_D));
        func_80038BC8(0x21C);
        task->Pcontrol->gravity = 0;
        task->Pvertical_speed = 0.0f;
        task->hit_flags &= ~1;
        task->Pcontrol->aim_angle = 0;
        task->Pfacing_override = 0;
        pl_action_set(task, PLAYER_STATE_CHAIN_KISERU_PULL_IN);
        return;
    }
    if (task->Pjimen != 0) {
        task->Pfacing_override = 0;
        task->Pmax_speed = 0.0f;
        task->Pmove_accel = 0.0f;
        task->Pvel_z = 0.0f;
        task->Pvel_y = 0.0f;
        task->Pvel_x = 0.0f;
    } else {
        pl_input_walk_state_for_stick(task);
        task->Pfacing_override = task->Pcontrol->aim_angle | 0x8000;
    }
}

int pl_goemon_chain_kiseru_aim(Task *task, unsigned char state)
{
    ObjSolid *solid = (ObjSolid *)task->obj_head;
    Task *target = task->Pcontrol->ene_D;
    ObjSolid *target_solid;

    if (target != NULL) {
        target_solid = (ObjSolid *)target->obj_head;
        pl_action_turn_to_point(task, target_solid->tx, target_solid->ty, target_solid->tz, 0x20);
        if ((*anime_frame_count)(solid)-1.0f <= solid->time) {
            atk_main_start(task, ATK_KIND_CHAIN_KISERU);
            func_80038BC8(0x205);
            func_80038BC8(0x20B);
            task->Pcontrol->state_timer = 0;
            pl_action_set(task, state);
        }
        return 0;
    }
    if ((*anime_frame_count)(solid)-1.0f <= solid->time) {
        atk_main_start(task, ATK_KIND_CHAIN_KISERU);
        func_80038BC8(0x205);
        func_80038BC8(0x20B);
        pl_action_set(task, state);
    }
    return 1;
}

void pl_goemon_chain_kiseru_hold(Task *task, unsigned char state_a, unsigned char state_b)
{
    int result = atk_main_get_state(task, ATK_KIND_CHAIN_KISERU);

    if (result < 0) {
        PRINTF(("NO CHAIN. QUIT 01\n"));
        task->Pcontrol->forced_speed = 0.0f;
        task->Pvel_x = 0.0f;
        task->Pvel_y = 0.0f;
        task->Pvel_z = 0.0f;
        task->Pground_normal.x = 0.0f;
        task->Pground_normal.z = 0.0f;
        task->Pground_normal.y = 1.0f;
        pl_action_set(task, state_a);
    } else if (result == 3) {
        pl_action_set(task, state_a);
        func_80038BC8(0x206);
    } else if (task->Pcontrol->ene_D != NULL) {
        task->Pcontrol->state_timer = 0;
        task->hit_flags &= ~1;
        task->Pcontrol->gravity = 0;
        pl_action_set(task, state_b);
    }
}

void pl_goemon_wait_anim_or_button(Task *task, unsigned short pose, unsigned char state)
{
    ObjSolid *solid = (ObjSolid *)task->obj_head;

    if (g_sys_real.player_controller[task->Pjoypad].button_pressed & B_BUTTON) {
        pl_input_attack_start(task, pose);
    }
    if ((*anime_frame_count)(solid)-1.0f <= solid->time) {
        task->Pcontrol->forced_move = 0;
        pl_action_set(task, state);
    }
}

void pl_goemon_chain_kiseru_pull(Task *task, unsigned char state)
{
    ObjSolid *solid = (ObjSolid *)task->obj_head;
    int result = atk_main_get_state(task, ATK_KIND_CHAIN_KISERU);
    Task *effect;

    PRINTF(("===jimen[%d],hit=[%d]\n", task->Pjimen, pl_goemon_no_ground_ahead(solid)));
    task->hit_flags &= ~1;
    if (result < 0) {
        PRINTF(("NO CHAIN. QUIT 02\n"));
        task->Pcontrol->forced_speed = 0.0f;
        task->Pvel_x = 0.0f;
        task->Pvel_y = 0.0f;
        task->Pvel_z = 0.0f;
        task->Pground_normal.x = 0.0f;
        task->Pground_normal.z = 0.0f;
        task->Pground_normal.y = 1.0f;
        pl_action_set(task, state);
        return;
    }
    if (result == 3 || task->Pwall_group != 0 || pl_goemon_no_ground_ahead(solid) != 0) {
        effect = atk_main_find(task, ATK_KIND_CHAIN_KISERU);
        if (effect != NULL) {
            effect->PAquit = 1;
        }
        PRINTF(("chain killed!!\n"));
        func_80038BC8(0x206);
        task->Pcontrol->state_timer = 0;
        task->Pcontrol->forced_speed = 0.0f;
        task->Pvel_x = 0.0f;
        task->Pvel_y = 0.0f;
        task->Pvel_z = 0.0f;
        task->Pground_normal.x = 0.0f;
        task->Pground_normal.z = 0.0f;
        task->Pground_normal.y = 1.0f;
        pl_action_set(task, state);
        return;
    }
    if (task->Pcontrol->state_timer++ == 0) {
        task->Pvertical_speed = 0.0f;
        task->Pcontrol->gravity = 0.0f;
        atk_main_chain_kiseru_latch(atk_main_find(task, ATK_KIND_CHAIN_KISERU), task,
                                    task->Pcontrol->ene_D);
        PRINTF(("**** JOINT-11 :ene_D[%x]****\n", task->Pcontrol->ene_D));
        func_80038BC8(0x21C);
    }
}

int pl_goemon_no_ground_ahead(ObjSolid *solid)
{
    float z;
    float y;
    float x;

    x = 0.0f;
    y = 4.0f;
    z = 14.0f;
    func_80033898(solid->rx, solid->ry, solid->rz, &x, &y, &z);
    x += solid->tx;
    y += solid->ty;
    z += solid->tz;
    return func_80029E08(x, y, z) == COL_HIT;
}

void pl_goemon_land_step(Task *task, unsigned char state)
{
    ObjSolid *solid = (ObjSolid *)task->obj_head;

    task->hit_flags &= ~1;
    if (task->Pcontrol->state_timer++ == 0) {
        task->Pvertical_speed = 0.0f;
        task->Pcontrol->gravity = -PLAYER_GRAVITY;
    }
    if (task->Pjimen == 0) {
        if ((int)(solid->time / task->Ptm_inc)
            >= (int)((*anime_frame_count)(solid) / task->Ptm_inc / 2)) {
            task->hit_flags |= 1;
            task->Pcontrol->forced_move = 0;
            pl_input_fall_setup(task);
            pl_action_set_hold(task, PLAYER_STATE_FALL, 0, task->Panime_mode);
            return;
        }
    }
    if ((*anime_frame_count)(solid)-1.0f <= solid->time) {
        task->hit_flags |= 1;
        task->Pcontrol->forced_move = 0;
        task->Pmove_accel = 0.0f;
        task->Pmax_speed = 0.0f;
        task->Pcontrol->up_mode = 0;
        pl_action_set(task, state);
    }
}

void pl_goemon_throw_koban(Task *task, ObjSolid *obj)
{
    pl_goemon_attack_at_frame(task, ATK_KIND_KOBAN, PLAYER_STATE_IDLE, 4.5f);
}

void pl_goemon_throw_koban_prone(Task *task, ObjSolid *obj)
{
    pl_goemon_attack_at_frame(task, ATK_KIND_KOBAN, PLAYER_STATE_PRONE_IDLE, 4.5f);
}

void pl_goemon_throw_koban_air(Task *task, ObjSolid *obj)
{
    pl_goemon_attack_then_fall(task, ATK_KIND_KOBAN, 4.5f);
}

void pl_goemon_throw_honoo_no_koban(Task *task, ObjSolid *obj)
{
    pl_goemon_attack_at_frame(task, ATK_KIND_HONOO_NO_KOBAN, PLAYER_STATE_IDLE, 4.5f);
}

void pl_goemon_throw_honoo_no_koban_prone(Task *task, ObjSolid *obj)
{
    pl_goemon_attack_at_frame(task, ATK_KIND_HONOO_NO_KOBAN, PLAYER_STATE_PRONE_IDLE, 4.5f);
}

void pl_goemon_throw_honoo_no_koban_air(Task *task, ObjSolid *obj)
{
    pl_goemon_attack_then_fall(task, ATK_KIND_HONOO_NO_KOBAN, 4.5f);
}

void pl_goemon_attack_at_frame(Task *task, unsigned char kind, unsigned char state, float time)
{
    ObjSolid *solid = (ObjSolid *)task->obj_head;

    if (time <= solid->time) {
        if (task->Pcontrol->state_step == 0) {
            task->Pcontrol->state_step++;
            atk_main_start(task, kind);
            pl_se_play_random_sound(task, 6);
            if (kind == ATK_KIND_HONOO_NO_KOBAN) {
                func_80038BC8(0x15A);
            } else if (kind == ATK_KIND_GOKKAN_NO_KUNAI
                       || kind == ATK_KIND_GOKKAN_NO_KUNAI_SPREAD) {
                func_80038BC8(0x103);
            }
        }
    }
    if ((*anime_frame_count)(solid)-1.0f <= solid->time) {
        task->Pcontrol->forced_move = 0;
        pl_action_set(task, state);
    }
}

void pl_goemon_attack_then_fall(Task *task, unsigned char kind, float time)
{
    ObjSolid *solid = (ObjSolid *)task->obj_head;

    pl_input_walk_state_for_stick(task);
    if (time <= solid->time) {
        if (task->Pcontrol->state_step == 0) {
            task->Pcontrol->state_step++;
            atk_main_start(task, kind);
            pl_se_play_random_sound(task, 6);
            if (kind == ATK_KIND_HONOO_NO_KOBAN) {
                func_80038BC8(0x15A);
            } else if (kind == ATK_KIND_GOKKAN_NO_KUNAI
                       || kind == ATK_KIND_GOKKAN_NO_KUNAI_SPREAD) {
                func_80038BC8(0x103);
            }
        }
    }
    if (task->Pjimen != 0) {
        if (task->Pvel_y > -7.0f) {
            pl_input_fall_start(task);
            pl_action_set(task, PLAYER_STATE_SOFT_LANDING);
            return;
        }
        pl_input_fall_start_cont(task);
        pl_action_set(task, PLAYER_STATE_HARD_LANDING);
        return;
    }
    if ((*anime_frame_count)(solid)-1.0f <= solid->time) {
        task->Pvel_y = 0.0f;
        task->Pvertical_speed = 0.0f;
        pl_input_fall_setup(task);
        pl_action_set_hold(task, PLAYER_STATE_FALL, 0, task->Panime_mode);
    }
}

void pl_goemon_isshoku_sokuhatsu_start(Task *task, ObjSolid *obj)
{
    task->hit_flags &= ~1;
    if (obj->time >= 4.0f) {
        atk_main_start(task, ATK_KIND_SAIYA_AURA);
    }
    if (obj->time >= 10.0f) {
        if (task->Pcontrol->state_timer == 0) {
            task->Pcontrol->model_swap = 1;
            task->Pcontrol->state_timer++;
        }
    }
    if ((*anime_frame_count)(obj)-1.0f <= obj->time) {
        pl_action_set(task, PLAYER_STATE_ISSHOKU_SOKUHATSU_END);
    }
}

void pl_goemon_isshoku_sokuhatsu_end(Task *task, ObjSolid *obj)
{
    pl_goemon_end_anim_to_idle(task);
}

void pl_goemon_end_anim_to_idle(Task *task)
{
    ObjSolid *solid = (ObjSolid *)task->obj_head;

    task->hit_flags &= ~1;
    if ((*anime_frame_count)(solid)-1.0f <= solid->time) {
        task->hit_flags |= 1;
        pl_action_set(task, PLAYER_STATE_IDLE);
        pl_interact_script_release();
        task->Pcontrol->gravity = -PLAYER_GRAVITY;
    }
}
