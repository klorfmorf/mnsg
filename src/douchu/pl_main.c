#include "douchu/pl_main.h"
#include "common.h"
#include "douchu/pl_init.h"
#include "douchu/pl_move.h"
#include "douchu/cam_main.h"
#include "douchu/cam_look.h"
#include "douchu/pl_action.h"
#include "douchu/pl_change.h"
#include "douchu/pl_input.h"
#include "douchu/pl_interact.h"
#include "douchu/atk_main.h"
#include "douchu/stage_sub.h"
#include "sys/anime.h"
#include "sys/gfx_util.h"
#include "sys/obj.h"
#include "sys/obj_alloc.h"
#include "sys/step.h"
#include "sys/string.h"
#include "sys/sys.h"
#include "sys/task.h"
#include "unk.h"

void pl_main_field_init(void);
void pl_main_field_run(void);
void pl_main_field_end(void);
void pl_main_root_task_nop(Task *task, ObjSolid *obj);
void pl_main_task_setup(Task *task, ObjSolid *obj);
void pl_main_starter_step(Task *task, ObjSolid *obj);
void pl_main_update_last(Task *task, ObjSolid *obj);
void pl_main_check_hang(Task *task);

// clang-format off

// <<<<< bss >>>>>
PlayerControl s_pl_main_controls[2];
unsigned char s_pl_main_unused[56];

// clang-format on

void pl_main_field_main(void)
{
    void (*modes[])(void) = {
        pl_main_field_init,
        pl_main_field_run,
        pl_main_field_end,
    };

    modes[g_sys->mode]();
}

void pl_main_field_init(void)
{
    func_80004240();
    g_sys->mode_frame_count = 0;
    func_80003478();
    func_8000A0F0();
    func_8003488C(pl_main_root_task_nop);
    func_80035B50();
}

void pl_main_field_run(void)
{
    func_80034734();
    if (g_sys->player_controller[0].button_pressed & START_BUTTON) {
        func_80003478();
    }
    g_sys->mode_frame_count++;
}

void pl_main_field_end(void)
{
    func_80004240();
    g_sys->mode_end = 1;
}

void pl_main_root_task_nop(Task *task, ObjSolid *obj) {}

void pl_main_starter_init(Task *parent, ObjSolid *obj)
{
    unsigned int *clear;
    int i;

    g_pl_init_player =
        func_800358E8(parent, pl_main_task_setup, 0, 0, g_sys->next_entry.x, g_sys->next_entry.y,
                      g_sys->next_entry.z, 0, g_sys->next_entry.facing, 0, 0.1f, 0.1f, 0.1f, 0, 0);
    g_pl_init_player->Pcontrol = &s_pl_main_controls[0];
    for (i = 0; i < sizeof(PlayerControl) / sizeof(unsigned int); i++) {
        clear = (unsigned int *)&s_pl_main_controls[0];
        *clear++ = 0;
    }
    g_pl_init_player_head = (ObjSolid *)g_pl_init_player->obj_head;
    g_pl_init_player_follow_object = func_80035EEC(g_pl_init_player, 2, 1);
    g_pl_init_player_alpha_object = func_80035EEC(g_pl_init_player, 2, 1);
    func_8001C9BC(g_pl_init_player_follow_object, g_pl_init_player_head);
    func_8001C9BC(g_pl_init_player_alpha_object, g_pl_init_player_head);
    g_pl_init_player->Pcharacter = D_8015C5D8.character;
    pl_action_alpha_object_init(g_pl_init_player_alpha_object);
    g_pl_init_player->contact = g_pl_init_hit_vector;
    pl_init_rebind_files();
    cam_main_task_start();
    g_pl_init_player->Pcamera = g_pl_init_camera_task;
    g_pl_init_player->Pjoypad = 0;
    g_pl_init_attack_holder = func_80034E08(parent, atk_main_holder_step, 0);
    g_pl_init_player->Pattack = g_pl_init_attack_holder;
    g_pl_init_attack_holder->PAplayer = g_pl_init_player;
    func_8003521C(pl_main_starter_step);
}

void pl_main_task_to_setup(Task *task, ObjSolid *obj)
{
    func_8003521C(pl_main_task_setup);
}

void pl_main_task_setup(Task *task, ObjSolid *obj)
{
    pl_init_setup_task(task);
}

void pl_main_task_nop(Task *task, ObjSolid *obj) {}

void pl_main_starter_step(Task *task, ObjSolid *obj)
{
    cam_look_joy_cam_hide_model();
}

void pl_main_update_first(Task *task, ObjSolid *obj)
{
    PlayerControl *control = task->Pcontrol;

    if (control->changing_character != 0) {
        return;
    }
    if (obj->blend == 0.0f && (task->Panime_mode & 0x80) != 0x80) {
        obj->time += task->Ptm_inc + control->tm_axc;
        if (task->Panime_mode != 0) {
            if ((*anime_frame_count)(obj)-1.0f <= obj->time) {
                obj->time = (*anime_frame_count)(obj)-1.0f;
            }
        } else {
            if ((*anime_frame_count)(obj)-1.0f <= obj->time) {
                obj->time -= (*anime_frame_count)(obj)-1.0f;
            }
        }
    }
    task->Pcontrol->charge_level = pl_action_charge_weapon(task);
    if (g_sys_real.player_event_mode & 1) {
        return;
    }
    if (g_sys_real.player_event_mode & 2) {
        return;
    }
    if (pl_change_read_c_buttons(task) == 4) {
#ifdef JAPAN_0
        PRINTF(("*** HANG SPECIAL\n ****"));
#else
        PRINTF(("*** HANG SPECIAL[%x]\n ****", task->Pstate));
#endif
        atk_main_end_all(task, 1);
        return;
    }
    if (task->Pcontrol->changing_character != 0) {
        return;
    }
    pl_action_invincible_blink(task);
    pl_interact_magic_countdown(task);
    if (g_sys_real.player_input_locked == 0 && g_sys_real.event_input_locked == 0) {
        if (g_sys_real.player_event_mode == 0 || g_sys_real.player_event_mode == 4) {
            if (pl_action_damage_react(task)) {
                atk_main_end_marked(task, 1);
            }
        }
    }
    if (pl_action_start_swimming(task)) {
        atk_main_end_marked(task, 1);
    }
    if (pl_interact_ladder_check(task, ACTOR_LADDER)) {
        atk_main_end_marked(task, 1);
    }
    if (pl_interact_ladder_check(task, ACTOR_LADDER_MID)) {
        atk_main_end_marked(task, 1);
    }
    if (pl_interact_ladder_check(task, ACTOR_LADDER_LONG)) {
        atk_main_end_marked(task, 1);
    }
    if (pl_interact_slide_check(task)) {
        atk_main_end_marked(task, 1);
    }
    g_pl_init_player_alpha_object->hidden = 0;
}

void pl_main_task_to_last(Task *task, ObjSolid *obj)
{
    func_80035234(pl_main_update_last);
}

void pl_main_update_last(Task *task, ObjSolid *obj)
{
    if (task->Pcontrol->changing_character == 0) {
        pl_action_face_anim_run(task);
    }
    if ((g_sys_real.player_event_mode & 3) == 0) {
        pl_move_update(task, task->Pmax_speed, task->Pmove_accel);
        if (task->Pfacing_override & 0x8000) {
            task->Pangle = task->Pfacing_override & ANGLE_MASK;
        }
        pl_move_apply(task);
        pl_main_check_hang(task);
    }
    pl_action_sync_third_object(task);
    stage_sub_obj_kirikae_hit(task->Pwall_group, task->Pcontrol->wall_task);
    task->hit_by = 0;
    task->hit = 0;
    task->Pcontrol->angle = task->Pangle;
    task->Pcontrol->speed_prev2 = task->Pcontrol->speed_prev;
    task->Pcontrol->speed_prev = task->Pcontrol->speed;
    task->Pcontrol->speed = g_sys_real.player_controller[task->Pjoypad].stick_magnitude;
}

void pl_main_check_hang(Task *task)
{
    if (task->Pceiling_hit != 0 && task->Pstate >= PLAYER_STATE_JUMP_START
        && task->Pstate < PLAYER_STATE_HARD_LANDING) {
        pl_input_hang_start(task);
        pl_action_set(task, PLAYER_STATE_HANG_IDLE);
    }
}
