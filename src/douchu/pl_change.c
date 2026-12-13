#include "douchu/pl_change.h"
#include "common.h"
#include "douchu/pl_init.h"
#include "douchu/pl_action.h"
#include "douchu/pl_state.h"
#include "douchu/pl_input.h"
#include "douchu/pl_interact.h"
#include "douchu/atk_main.h"
#include "douchu/pl_main.h"
#include "sys/amem.h"
#include "sys/anime.h"
#include "sys/main.h"
#include "sys/rom_trans.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/task.h"
#include "sys/wave_uty.h"
#include "data/goemon_model.h"
#include "unk.h"

int pl_change_can_use_magic(Task *task);
int pl_change_can_cancel_magic(Task *task);
int pl_change_weapon_switch_locked(Task *task);
int pl_change_next_weapon(Task *task);
int pl_change_can_switch_character(Task *task);
int pl_change_switch_next_character(Task *task);
void pl_change_change_character(Task *task, unsigned char character);

// clang-format off

// <<<<< data >>>>>
unsigned short g_pl_change_model_file_ids[4] = { FILE_GOEMON_MODEL, FILE_EBISUMARU_MODEL, FILE_SASUKE_MODEL, FILE_YAE_MODEL };

// <<<<< bss >>>>>
int            g_pl_change_model_file_addrs[1];
unsigned char *s_pl_change_act_file_bufs[1];
unsigned int   s_pl_change_act_bufs[1][2][2];
unsigned char  s_pl_change_act_buf_index[1][2];
unsigned int   s_pl_change_act_buf_files[1][2][2];

// clang-format on

void pl_change_init_memory(void)
{
    int i;
    int j;
    int k;
    unsigned int addr;

    func_80013940();
    for (i = 0; i < 1; i++) {
        s_pl_change_act_file_bufs[i] = D_80304000;
    }
    addr = (unsigned int)D_80305500;
    for (i = 0; i < 1; i++) {
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 2; k++) {
                s_pl_change_act_bufs[i][j][k] = addr;
                addr += 4096;
            }
        }
    }
    for (i = 0; i < 1; i++) {
        g_pl_change_model_file_addrs[i] = addr;
        addr += 98304;
    }
    D_80167FC0[0].data = addr;
    D_80167FC0[0].wave_no = 0;
}

int pl_change_load_act_data(Task *task, unsigned char act)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    unsigned char port = task->Pjoypad;
    unsigned char character = task->Pcharacter;
    unsigned char busy;
    unsigned short files[4] = { FILE_GOEMON_ANIM, FILE_EBISUMARU_ANIM, FILE_SASUKE_ANIM,
                                FILE_YAE_ANIM };
    PlayerAction *action;
    unsigned int offset;
    int length;
    int size;
    unsigned int end;
    unsigned int start;

    action = &g_pl_action_character_actions[task->Pcharacter][act];
    offset = action->data_start - 0x07000000;
    length = action->data_end - action->data_start;
    busy = D_8015C5D4;
    D_8015C5D4 = 1;
    start = func_80001D68(files[character]);

    // clang-format off
#ifdef JAPAN_0
    if (action->data_end == 0) { end = func_80001D94(files[character]); size = end - func_80001D68(files[character]) + 0x07000000; } else { size = length; }
#else
    if (action->data_end == 0) { end = func_80001D94(files[character]); size = end - func_80001D68(files[character]) - action->data_start + 0x07000000; } else { size = length; }
#endif
    // clang-format on
    func_80001640(start + offset, s_pl_change_act_file_bufs[port], size);
    D_8015C5D4 = busy;
    head->SegWave[0].data = (unsigned int)s_pl_change_act_file_bufs[port] - offset;
    return 1;
}

// clang-format off
unsigned int s_pl_change_object_rename_on[3] = { (unsigned int) g_goemon_model_head_dl, (unsigned int) g_goemon_model_isshoku_head_dl, 0 };

unsigned int s_pl_change_object_rename_off[3] = { (unsigned int) g_goemon_model_isshoku_head_dl, (unsigned int) g_goemon_model_head_dl, 0 };

unsigned int *s_pl_change_object_renames[6] = { NULL, s_pl_change_object_rename_on, s_pl_change_object_rename_off, NULL, NULL, NULL };
// clang-format on

int pl_change_load_act_file(Task *task, unsigned int file, unsigned char slot)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    unsigned char port = task->Pjoypad;

    unsigned char buffer;

    if (file == 0) {
        return 0;
    }
    buffer = s_pl_change_act_buf_index[port][slot - 3];
    if (file == s_pl_change_act_buf_files[port][buffer][slot - 3]) {
        return 0;
    }
    buffer = s_pl_change_act_buf_index[port][slot - 3] ^= 1;
    func_800145B4(file, (unsigned char *)s_pl_change_act_bufs[port][buffer][slot - 3]);
    head->SegWave[slot].data = s_pl_change_act_bufs[port][buffer][slot - 3];
    s_pl_change_act_buf_files[port][buffer][slot - 3] = file;
    return 1;
}

void pl_change_clear_file_bufs(void)
{
    int i, j;

    for (i = 0; i < 1; i++) {
        for (j = 0; j < 2; j++) {
            s_pl_change_act_buf_index[i][j] = 0;
        }
    }
}

int pl_change_load_character_model(Task *task, unsigned char character)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    unsigned char port = task->Pjoypad;
    unsigned int end;
    unsigned short delay = 16;

    head->SegWave[1].wave_no = g_pl_change_model_file_ids[character];
    end = func_80001C00(g_pl_change_model_file_ids[character],
                        (void *)g_pl_change_model_file_addrs[port]);
    while (--delay) {
    }
    if (g_pl_change_model_file_addrs[port] + 98304 < end) {
        PRINTF(("************* pl_uni_exp_buf over error!!:[%x]H bytes OVER \n",
                end - (g_pl_change_model_file_addrs[port] + 98304)));
        return 0;
    }
    return 1;
}

int pl_change_load_model_resources(Task *task, unsigned char count, unsigned char *entry)
{
    int i = 0;
    unsigned char *buf = NULL;
    int loaded = 0;
    WaveResource *res =
        (WaveResource *)((unsigned int *)
                             D_80069920[((ObjSolid *)task->obj_head)->SegWave[1].wave_no - 1]
                         + *entry);
    unsigned int addr = ((ObjSolid *)task->obj_head)->SegWave[1].data;
    unsigned int base;

    while (((ObjSolid *)task->obj_head)->SegWave[1].wave_no >= D_80054910[i]) {
        i += 2;
        if (D_80054910[i] == 0) {
            PRINTF(("************[%x] Wave No over setting error!!\n",
                    ((ObjSolid *)task->obj_head)->SegWave[1].wave_no));
            return 0;
        }
    }
    base = addr - (D_80054910[i + 1] << 24);
    while (res->file_id != 0 && (count == 0 || loaded < count)) {
        if (func_80014698(res->file_id, NULL) <= 8192) {
            if (buf == NULL
                || buf == (unsigned char *)g_frame_buffers[g_sys->current_frame_buffer]) {
                buf = amemAlloc(g_sys->memory_blocks, 8192);
            }
        } else {
            if (buf != NULL
                && buf != (unsigned char *)g_frame_buffers[g_sys->current_frame_buffer]) {
                amemFree(g_sys->memory_blocks, buf);
            }
            buf = (unsigned char *)g_frame_buffers[g_sys->current_frame_buffer];
        }
        func_800144E8(res->file_id, buf, (unsigned char *)(res->dest_addr + base));
        res++;
        loaded++;
        *entry += 2;
    }
    if (buf != NULL && buf != (unsigned char *)g_frame_buffers[g_sys->current_frame_buffer]) {
        amemFree(g_sys->memory_blocks, buf);
    }
    return res->file_id == 0;
}

int pl_change_add_ryo(short amount)
{
    D_8015C5D8.money += amount;
    if ((short)D_8015C5D8.money < 0) {
        D_8015C5D8.money = 0;
        return 1;
    }
    if ((short)D_8015C5D8.money >= 10000) {
        D_8015C5D8.money = 9999;
        return 1;
    }
    return 0;
}

int pl_change_add_health(signed char count)
{
    if (count > 0) {
        if ((signed char)D_8015C5D8.health >= D_8015C5D8.max_health) {
            D_8015C5D8.health = D_8015C5D8.max_health;
            return 1;
        }
        func_80038BC8(0x26A);
        D_8015C5D8.health += count;
        if ((signed char)D_8015C5D8.health > D_8015C5D8.max_health) {
            D_8015C5D8.health = D_8015C5D8.max_health;
            return 1;
        }
    } else {
        D_8015C5D8.health += count;
        if ((signed char)D_8015C5D8.health < 0) {
            D_8015C5D8.health = 0;
            return 1;
        }
    }
    return 0;
}

int pl_change_read_c_buttons(Task *task)
{
    int kind = 0;

    if ((g_sys_real.player_controller[task->Pjoypad].button_held_down & R_TRIG)
        || (g_sys_real.player_event_mode & 4)) {
        return 0;
    }
    if (g_sys_real.player_controller[task->Pjoypad].button_pressed & U_CBUTTONS) {
        kind = 2;
    } else if (g_sys_real.player_controller[task->Pjoypad].button_pressed & L_CBUTTONS) {
        kind = 3;
    } else if (g_sys_real.player_controller[task->Pjoypad].button_held_down & D_CBUTTONS) {
        kind = 4;
    }
    switch (kind) {
        case 2:
            if (pl_change_can_use_magic(task)) {
                pl_interact_magic_start(task);
                return 2;
            }
            if (pl_change_can_cancel_magic(task)) {
                pl_interact_magic_cancel(task);
                return 2;
            }
#ifndef JAPAN_0
            func_80038BC8(0x3AC);
#endif
            break;
        case 3:
            if (pl_change_weapon_switch_locked(task)) {
                return 0;
            }
            if (pl_change_next_weapon(task) == 3) {
                func_80038BC8(0x2B1);
                return 3;
            }
            return 0;
        case 4:
            if (pl_change_can_switch_character(task) && !pl_change_switch_next_character(task)) {
                PRINTF(("CHR CHANGE[%d]\n", task->Pcharacter));
                atk_main_start(task, ATK_KIND_FLASH);
                func_80038BC8(0x21A);
                return 4;
            }
            break;
    }
    return 0;
}

int pl_change_can_use_magic(Task *task)
{
#ifndef JAPAN_0
    if (g_pl_init_camera_task->Cfocus_override != 0) {
        return 0;
    }
#endif
    switch (task->Pcharacter) {
        case CHARACTER_YAE:
            return D_8015C608.has_ability[task->Pcharacter] != 0 &&
#ifdef JAPAN_0
                   (task->Pcontrol->water_kind & 0x80) != 0 &&
#else
                   task->Pcontrol->water_kind != 0 &&
#endif
                   task->Pstate == PLAYER_STATE_SWIM_IDLE && task->hit_by == NULL;
        case CHARACTER_EBISUMARU:
            PRINTF(("jyutu_time[%x]\n", task->Pcontrol->jyutu_time));
            if (D_8015C608.has_ability[task->Pcharacter] != 0 && task->Pcontrol->jyutu_time == 0
                && task->Pstate == PLAYER_STATE_SWIM_IDLE && task->hit_by == NULL) {
                return 1;
            }
            PRINTF((">>>> tibi swim rtn \n"));

        case CHARACTER_GOEMON:
        case CHARACTER_SASUKE:
            if (D_8015C608.has_ability[task->Pcharacter] != 0 && task->Pstate >= PLAYER_STATE_IDLE
                && task->Pstate < PLAYER_STATE_IMPATIENT_IDLE_START
                && task->Pcontrol->jyutu_time == 0 && task->Pjimen != 0 && task->hit_by == NULL) {
                if (task->Pcharacter == CHARACTER_GOEMON) {
                    return D_8015C5D8.money >= 10;
                }
                return 1;
            }
            return 0;
    }
}

int pl_change_can_cancel_magic(Task *task)
{
    switch (task->Pcharacter) {
        case CHARACTER_EBISUMARU:
            if (!pl_interact_ground_free_model(task)) {
                PRINTF(("tibi no space!!\n"));
                func_80038BC8(0x3AC);
                return 0;
            }
            if (task->Pcontrol->jyutu_time == JYUTU_UNTIMED
                && task->Pstate == PLAYER_STATE_SWIM_IDLE && task->hit_by == NULL) {
                return 1;
            }
            PRINTF((">>>> tibi swim rtn \n"));

        case CHARACTER_GOEMON:
        case CHARACTER_SASUKE:
            if (task->Pcontrol->jyutu_time == JYUTU_UNTIMED && task->Pstate >= PLAYER_STATE_IDLE
                && task->Pstate < PLAYER_STATE_IMPATIENT_IDLE_START && task->hit_by == NULL) {
                return 1;
            }
            return 0;
        case CHARACTER_YAE:
            PRINTF(("DPwater_kind[%x]\n", task->Pcontrol->water_kind));
            if (task->Pcontrol->jyutu_time != JYUTU_UNTIMED) {
                return 0;
            }
            if (task->Pstate == PLAYER_STATE_MERMAID_IDLE
                && ((task->Pcontrol->water_kind & 0x80) || task->Pcontrol->water_kind == 0)
                && task->hit_by == NULL) {
                return 1;
            }
            return 0;
    }
}

int pl_change_weapon_switch_locked(Task *task)
{
    if (task->Pweapon_switch_locked != 0
        || (task->Pstate >= PLAYER_STATE_CHAIN_KISERU_START
            && task->Pstate < PLAYER_STATE_THROW_KOBAN)
#ifndef JAPAN_0
        || (task->Pstate >= PLAYER_STATE_KORYUUTA_NO_FUE && task->Pstate < PLAYER_STATE_BAZOOKA)
        || atk_main_count(task->Pattack, ATK_KIND_AFTERLINE) != 0
#endif
    ) {
        return 1;
    }
    return 0;
}

int pl_change_next_weapon(Task *task)
{
    switch (D_8015C5D8.weapon) {
        case 0:
            PRINTF(("** NO WEAPON!! **\n"));
            return 0;
        case 1:
#ifndef JAPAN_0
            task->Pcontrol->charge_frames = 0;
            task->Pcontrol->charge_level = 0;
#endif
            if (D_8015C608.has_weapon_2[task->Pcharacter]) {
                D_8015C5D8.weapon = 2;
                return 3;
            }
            if (D_8015C608.has_weapon_3[task->Pcharacter]) {
                D_8015C5D8.weapon = 3;
                return 3;
            }
            break;
        case 2:
#ifndef JAPAN_0
            task->Pcontrol->charge_frames = 0;
            task->Pcontrol->charge_level = 0;
#endif
            if (D_8015C608.has_weapon_3[task->Pcharacter]) {
                D_8015C5D8.weapon = 3;
            } else {
                D_8015C5D8.weapon = 1;
            }
            return 3;
        case 3:
#ifndef JAPAN_0
            task->Pcontrol->charge_frames = 0;
            task->Pcontrol->charge_level = 0;
#endif
            D_8015C5D8.weapon = 1;
            return 3;
    }
}

int pl_change_can_switch_character(Task *task)
{
#ifdef JAPAN_0
    if ((task->Pstate >= PLAYER_STATE_IDLE && task->Pstate < PLAYER_STATE_IMPATIENT_IDLE_START)
        || task->Pstate == PLAYER_STATE_SWIM_IDLE) {
#else
    if ((task->Pstate >= PLAYER_STATE_IDLE && task->Pstate < PLAYER_STATE_HOT_IDLE)
        || task->Pstate == PLAYER_STATE_SWIM_IDLE) {
#endif
        if (task->hit_by == NULL || (task->hit_by != NULL && task->hit_by->hit_kind == 2)) {
            if (g_pl_init_camera_task->Cfocus_override == 0) {
                if (task->Pcharacter == CHARACTER_EBISUMARU
                    && task->Pcontrol->jyutu_time == JYUTU_UNTIMED) {
                    return 0;
                }
                return 1;
            }
        }
    }
    return 0;
}

void pl_change_reset_work_flags(Task *task)
{
    pl_input_stop_velocity(task);
    task->Pcontrol->forced_move = 1;
    task->hit_flags &= ~1;
    task->Pinvincible_frames = 0;
}

void pl_change_rename_objects(Task *task)
{
    unsigned char swap = task->Pcontrol->model_swap;
    ObjSolid *solid;

    if (swap != 0) {
        solid = task->obj_head;
        anime_swap_models(solid, 0, s_pl_change_object_renames[swap]);
    }
}

void pl_change_set_character(Task *task, unsigned char character)
{
    pl_change_change_character(task, character);
}

unsigned char pl_change_is_changing_character(Task *task)
{
    return task->Pcontrol->changing_character;
}

int pl_change_switch_next_character(Task *task)
{
    int next = -1;
    int i;
    int character;

    for (i = 1; i < 4; i++) {
        character = task->Pcharacter + i >= 4 ? 0 : task->Pcharacter + i;
        if (D_8015C608.character_joined[character]) {
            next = character;
            break;
        }
    }
    if (next < 0) {
        return 1;
    }
    task->Pcharacter = next;
    D_8015C5D8.character = task->Pcharacter;
    D_8015C5D8.weapon = 1;
    pl_change_change_character(task, task->Pcharacter);
    return 0;
}

void pl_change_change_character(Task *task, unsigned char character)
{
    task->Pcharacter = character;
    D_8015C5D8.character = task->Pcharacter;
    task->Pcontrol->changing_character = 1;
    task->Pcontrol->jyutu_time = 0;
    task->Paction_timer = 0;
    task->Pcontrol->state_timer = 0;
    task->Pmove_accel = 0.0f;
    task->Pvel_x = 0.0f;
    task->Pvel_y = 0.0f;
    task->Pvel_z = 0.0f;
    task->Pcontrol->forced_move = 1;
    task->hit_flags &= ~1;
    task->hit_ref = 0;
    task->Panime_mode = 1;
    task->Pstate = PLAYER_STATE_CHANGE_CHARACTER;
    func_8003522C(task, pl_state_change_character);
}

void pl_change_start_as_character(Task *task, unsigned char character)
{
    task->Pcharacter = character;
    D_8015C5D8.character = task->Pcharacter;
    task->Pcontrol->changing_character = 1;
    task->Paction_timer = 0;
    task->Pcontrol->state_timer = 0;
    task->Pmove_accel = 0.0f;
    task->Pvel_x = 0.0f;
    task->Pvel_y = 0.0f;
    task->Pvel_z = 0.0f;
    task->Pcontrol->forced_move = 1;
    task->hit_flags &= ~1;
    task->Pstate = PLAYER_STATE_CHANGE_CHARACTER_2;
    func_8003522C(task, pl_state_change_character_2);
}
