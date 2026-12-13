#include "douchu/pl_interact.h"
#include "common.h"
#include "douchu/pl_init.h"
#include "douchu/pl_move.h"
#include "douchu/pl_action.h"
#include "douchu/pl_change.h"
#include "douchu/pl_se.h"
#include "douchu/pl_state.h"
#include "douchu/pl_input.h"
#include "douchu/atk_main.h"
#include "douchu/pl_main.h"
#include "sys/anime.h"
#include "sys/gfx_util.h"
#include "sys/ride_wall.h"
#include "sys/sd_main.h"
#include "sys/solid_atari.h"
#include "sys/sys.h"
#include "sys/vram.h"
#include "sys/vram_wall.h"
#include "sys/wave_uty.h"
#include "unk.h"

void pl_interact_ladder_place(Task *player, Task *target, float z, float x);
int pl_interact_hang_space_free(float x, float y, float z);

#pragma intrinsic(sqrtf)

int pl_interact_box_side(float extent_z, float extent_x, float x, float y, float z);
float pl_interact_push_speed_limit(Task *, Task *, int);
int pl_interact_ladder_grab(Task *, unsigned short);
int pl_interact_ladder_grab_top(Task *, unsigned short);
int pl_interact_ladder_side_free(ObjSolid *model, ObjSolid *target, float z, float x, float height);
void pl_interact_ladder_side_pos(ObjSolid *model, ObjSolid *target, float z, float x, Vec3f *pos,
                                 float height);
void pl_interact_ladder_place_copy(Task *, Task *, float, float);
int pl_interact_ladder_read_input(Task *);
void pl_interact_magic_set_timer(Task *);
int pl_interact_in_faint_state(Task *task);

// clang-format off

// <<<<< data >>>>>
Vec3f s_pl_interact_ladder_pos = { 0.0f, 0.0f, 0.0f };

Vec3f s_pl_interact_ladder_top_pos = { 0.0f, 0.0f, 0.0f };

unsigned char s_pl_interact_idle_list_hot[] = { PLAYER_STATE_HOT_IDLE, 0xFF };

unsigned char s_pl_interact_idle_list_cold[] = { PLAYER_STATE_COLD_IDLE, 0xFF };

unsigned char s_pl_interact_idle_list_goemon[] = {
    PLAYER_STATE_IMPATIENT_IDLE_LOOP, PLAYER_STATE_IMPATIENT_IDLE_LOOP,
    PLAYER_STATE_IMPATIENT_IDLE_LOOP, PLAYER_STATE_IMPATIENT_IDLE_LOOP,
    PLAYER_STATE_IMPATIENT_IDLE_LOOP, PLAYER_STATE_IMPATIENT_IDLE_LOOP,
    PLAYER_STATE_IMPATIENT_IDLE_LOOP, PLAYER_STATE_IMPATIENT_IDLE_LOOP,
    PLAYER_STATE_IMPATIENT_IDLE_LOOP, PLAYER_STATE_IMPATIENT_IDLE_LOOP,
    PLAYER_STATE_IMPATIENT_IDLE_LOOP, PLAYER_STATE_IMPATIENT_IDLE_LOOP,
    PLAYER_STATE_IMPATIENT_IDLE_END, PLAYER_STATE_IDLE,
};

unsigned char s_pl_interact_idle_list_ebisumaru[] = {
    PLAYER_STATE_IMPATIENT_IDLE_LOOP, PLAYER_STATE_IMPATIENT_IDLE_LOOP,
    PLAYER_STATE_IMPATIENT_IDLE_LOOP, PLAYER_STATE_IMPATIENT_IDLE_LOOP,
    PLAYER_STATE_IMPATIENT_IDLE_LOOP, PLAYER_STATE_IMPATIENT_IDLE_LOOP,
    PLAYER_STATE_IMPATIENT_IDLE_LOOP, PLAYER_STATE_IMPATIENT_IDLE_LOOP,
    PLAYER_STATE_IMPATIENT_IDLE_LOOP, PLAYER_STATE_IMPATIENT_IDLE_LOOP,
    PLAYER_STATE_IMPATIENT_IDLE_LOOP, PLAYER_STATE_IMPATIENT_IDLE_LOOP,
    PLAYER_STATE_IMPATIENT_IDLE_END, PLAYER_STATE_IMPATIENT_IDLE_END_2, 0xFF,
};

unsigned char s_pl_interact_idle_list_sasuke[] = {
    PLAYER_STATE_IMPATIENT_IDLE_LOOP, PLAYER_STATE_IMPATIENT_IDLE_LOOP,
    PLAYER_STATE_IMPATIENT_IDLE_LOOP, PLAYER_STATE_IMPATIENT_IDLE_END,
    PLAYER_STATE_IMPATIENT_IDLE_END_2, 0xFF,
};

unsigned char s_pl_interact_idle_list_yae[] = {
    PLAYER_STATE_IMPATIENT_IDLE_LOOP, PLAYER_STATE_IMPATIENT_IDLE_START, PLAYER_STATE_IDLE,
};

unsigned char s_pl_interact_idle_list_yae_alt[] = { PLAYER_STATE_IDLE };

// <<<<< bss >>>>>
unsigned short s_pl_interact_ladder_angle;

// clang-format on

int pl_interact_lift_try(Task *task, Task *list, unsigned short kind)
{
    Task *target = pl_action_find_aim_target(task, list, kind, 0x80, 20.0f);
    ObjSolid *target_model;
    ObjSolid *model;

    if (target == NULL) {
        return 0;
    }
    model = (ObjSolid *)task->obj_head;
    target_model = (ObjSolid *)target->obj_head;
    if ((target_model->ty < model->ty ? -(target_model->ty - model->ty)
                                      : target_model->ty - model->ty)
            > 5.0f
        || (target->Eflags_0c & 0x80000)) {
        return 0;
    }
    pl_interact_lift_hold(task, target);
    pl_action_set(task, PLAYER_STATE_PICK_UP);
    return 1;
}

void pl_interact_lift_hold(Task *task, Task *target)
{
    PRINTF(("**** grab 00 ****\n"));
    task->Pcontrol->held_task = target;
    if (task->Pcontrol->held_task != NULL) {
        task->Pcontrol->held_task->Eflags_0c |= 0x8000;
        task->Pmove_accel = task->Pmax_speed = 0.0f;
    }
}

void pl_interact_lift_pose_held(Task *task, unsigned int joint, unsigned int pose)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    ObjSolid model;
    Task *held;
    ObjSolid *target;

    model = *head;
    held = task->Pcontrol->held_task;
    if (held != NULL && joint != 0 && pose != 0) {
        target = (ObjSolid *)held->obj_head;
        pl_interact_pose_object_copy(&model, target, joint, pose);
    } else {
        PRINTF(("**** NO TRACE DATA ****\n"));
    }
}

void pl_interact_pose_object_copy(ObjSolid *model, ObjSolid *target, unsigned int joint,
                                  unsigned int pose)
{
    model->AModel = pose;
    anime_locate_joint(target, model, joint);
}

void pl_interact_lift_release(Task *task)
{
    if (task->Pcontrol->held_task != NULL) {
        task->Pcontrol->held_task->Eflags_0c &= ~0x8000;
        task->Pcontrol->held_task = NULL;
    }
}

void pl_interact_lift_throw(Task *task, float x, float y, float z)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    ObjSolid *held_model = (ObjSolid *)task->Pcontrol->held_task->obj_head;
    float vel_x;
    float vel_y;
    float vel_z;
    float off_x;
    float off_y;
    float off_z;

    // clang-format off
    vel_x = x; vel_y = y; vel_z = z;
    // clang-format on
    off_x = 0.0f;
    off_y = 10.0f;
    off_z = 12.0f;

    func_80033898(head->rx, head->ry, head->rz, &vel_x, &vel_y, &vel_z);
    task->Pcontrol->held_task->Evelocity_v.x = vel_x;
    task->Pcontrol->held_task->Evelocity_v.y = vel_y;
    task->Pcontrol->held_task->Evelocity_v.z = vel_z;
    func_80033898(head->rx, head->ry, head->rz, &off_x, &off_y, &off_z);
    held_model->tx = head->tx + off_x;
    held_model->ty = head->ty + off_y;
    held_model->tz = head->tz + off_z;
    func_8001DB04(&held_model->rx, &task->Pground_normal.x, 0, task->Pangle, 0);
    pl_interact_lift_release(task);
}

Task *pl_interact_lift_get_held(Task *task)
{
    return task->Pcontrol->held_task;
}

int pl_interact_push_touch_powered(Task *task, unsigned short id)
{
    if (task->Pcharacter != CHARACTER_GOEMON || task->Pcontrol->jyutu_time == 0
        || task->Pcontrol->jyutu_time == JYUTU_UNTIMED) {
        return 0;
    }
    return pl_interact_push_touch_test(task, id);
}

int pl_interact_push_touch_test(Task *task, unsigned short id)
{
    Task *touched = task->Pcontrol->wall_task;
    ObjSolid *head = (ObjSolid *)task->obj_head;
    float x;
    float y;
    float z;
    ObjSolid *model;
    unsigned short kind;

    kind = touched != NULL ? touched->Etype : 0;
    if (kind != id) {
        PRINTF(("debub 00\n"));
        return 0;
    }
    model = (ObjSolid *)touched->obj_head;
    if (!((model->ty < head->ty ? -(model->ty - head->ty) : model->ty - head->ty) < 1e-05)) {
        PRINTF(("debub 01\n"));
        return 0;
    }
    PRINTF(("debub 05\n"));
    x = head->tx - model->tx;
    y = head->ty - model->ty;
    z = head->tz - model->tz;
    func_80033A3C(model->rx, model->ry, model->rz, &x, &y, &z);
    PRINTF(("Txyz[%f][%f][%f]\n", x, y, z));
    if (ABS(z) < 15.0f && ABS(x) < 15.0f) {
        return 0;
    }
    if (ABS(z) >= 15.0f && ABS(x) >= 15.0f) {
        return 0;
    }
    switch (pl_interact_box_side(15.5f, 15.5f, x, y, z)) {
        case 0:
        case 2:
            if (ABS(x) <= 5.5f) {
                return 1;
            }
            return 0;
        case 1:
        case 3:
            if (ABS(z) <= 5.5f) {
                return 1;
            }
            return 0;
    }
    return 0;
}

int pl_interact_box_side(float extent_z, float extent_x, float x, float y, float z)
{
    if (extent_z < z && ABS(x) < extent_x) {
        return 0;
    }
    if (ABS(z) < extent_z && extent_x < x) {
        return 1;
    }
    if (z < -extent_z && ABS(x) < extent_x) {
        return 2;
    }
    if (ABS(z) < extent_z && x < -extent_x) {
        return 3;
    }
    return -1;
}

void pl_interact_push_grab(Task *task, Task *target)
{
    ObjSolid *head;
    ObjSolid *model;
    float x;
    float y;
    float z;
    float dist;

    task->Pcontrol->push_task = target;
    task->Pcontrol->push_task->Eflags_0c |= 0x10000;
    head = (ObjSolid *)task->obj_head;
    model = (ObjSolid *)target->obj_head;
    x = head->tx - model->tx;
    y = head->ty - model->ty;
    z = head->tz - model->tz;
    func_80033A3C(model->rx, model->ry, model->rz, &x, &y, &z);
    switch (pl_interact_box_side(15.5f, 15.5f, x, y, z)) {
        case 0:
            task->Pcontrol->forced_angle = (model->ry + ANGLE_HALF) & ANGLE_MASK;
            dist = z - 15.5f;
            break;
        case 1:
            task->Pcontrol->forced_angle = (model->ry + ANGLE_HALF + ANGLE_QUARTER) & ANGLE_MASK;
            dist = x - 15.5f;
            break;
        case 2:
            task->Pcontrol->forced_angle = model->ry & ANGLE_MASK;
            dist = -(z + 15.5f);
            break;
        case 3:
            task->Pcontrol->forced_angle = (model->ry + ANGLE_QUARTER) & ANGLE_MASK;
            dist = -(x + 15.5f);
            break;
    }
    if (dist < 0) {
        PRINTF_DEAD(("**** ZX DIR ERROR:!! ****\n"));
    }
    task->Pcontrol->forced_angle &= ANGLE_MASK;
    task->Pcontrol->forced_move = 1;

    // clang-format off
    PLAYER_STOP(task);
    // clang-format on
    task->Pcontrol->forced_speed = dist;
    task->Pcontrol->state_timer = 0;
}

int pl_interact_push_block(Task *task, Task *target, int pull)
{
    float rate = pl_input_stick_speed(task, 0.4f, 0.0f, 0.1f);
    ObjSolid *head = (ObjSolid *)task->obj_head;
    ObjSolid *model = (ObjSolid *)target->obj_head;
    float x;
    float y;
    float z;

    if (pl_input_angle_dist_test(task->Pcontrol->input_angle, task->Pangle,
                                 ANGLE_WITHIN | ANGLE_QUARTER)
        && rate != 0.0f && !(target->Eflags_0c & 0x20)) {
        task->Pcontrol->tm_axc = task->Ptm_inc * (1.0 - rate * 0.125) * 2.0;
        task->Pmax_speed = pl_interact_push_speed_limit(task, target, pull);
        task->Pcontrol->forced_speed = task->Pmax_speed;
        x = 0.0f;
        y = 0.0f;
        z = task->Pmax_speed;
        func_80033898(head->rx, head->ry, head->rz, &x, &y, &z);
        model->tx += x;
        model->ty += y;
        model->tz += z;
        return 1;
    }
    task->Pcontrol->forced_speed = 0.0f;
    return 0;
}

float pl_interact_push_speed_limit(Task *task, Task *target, int pull)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    ObjSolid *model = (ObjSolid *)target->obj_head;
    float left_x;
    float left_y;
    float left_z;
    float right_x;
    float right_y;
    float right_z;
    float center_x;
    float center_y;
    float center_z;
    ColHit left;
    ColHit right;
    ColHit center;
    float left_reach;
    float right_reach;
    float reach;
    float ahead;
    float speed;
    float dir_x;
    float dir_y;
    float dir_z;

    dir_y = dir_x = 0.0f;
    dir_z = task->Pmax_speed;
    func_80033898(head->rx, head->ry, head->rz, &dir_x, &dir_y, &dir_z);

    left_x = (pull == 0) ? 10.0f : 10.0f;
    left_y = (pull == 0) ? 0.0f : 0.0f;
    ahead = (pull == 0) ? 10.0f : 21.0f;
    left_z = task->Pmax_speed + ahead;
    func_80033898(head->rx, head->ry, head->rz, &left_x, &left_y, &left_z);
    left = func_8002A458(model->tx + left_x, model->ty + left_y, model->tz + left_z, dir_x, dir_y,
                         dir_z);
#ifdef JAPAN_0
    PRINTF_DEAD(("L[%f][%f][%f]\n", left.hit_x, left.hit_y, left.hit_z));
#endif

    right_x = (pull == 0) ? -10.0f : -10.0f;
    right_y = (pull == 0) ? 0.0f : 0.0f;
    ahead = (pull == 0) ? 10.0f : 21.0f;
    right_z = task->Pmax_speed + ahead;
    func_80033898(head->rx, head->ry, head->rz, &right_x, &right_y, &right_z);
    right = func_8002A458(model->tx + right_x, model->ty + right_y, model->tz + right_z, dir_x,
                          dir_y, dir_z);
#ifdef JAPAN_0
    PRINTF_DEAD(("R[%f][%f][%f]\n", right.hit_x, right.hit_y, right.hit_z));
#endif

    center_x = (pull == 0) ? 0.0f : 0.0f;
    center_y = (pull == 0) ? 10.0f : 10.0f;
    ahead = (pull == 0) ? 10.0f : 21.0f;
    center_z = task->Pmax_speed + ahead;
    func_80033898(head->rx, head->ry, head->rz, &center_x, &center_y, &center_z);
    center = func_8002A458(model->tx + center_x, model->ty + center_y, model->tz + center_z, dir_x,
                           dir_y, dir_z);
#ifdef JAPAN_0
    PRINTF_DEAD(("C[%f][%f][%f]\n", center.hit_x, center.hit_y, center.hit_z));
#endif

    if (!left.result && !right.result && !center.result) {
        return task->Pmax_speed;
    }
    if (center.result) {
        PRINTF_DEAD(("L[%f]R[%f]C[%f]\n", left.hit_x, right.hit_x, center.hit_x));
    }
    left_reach = (left.result == COL_HIT)
                   ? left.hit_x * left.hit_x + left.hit_y * left.hit_y + left.hit_z * left.hit_z
                   : 0.0f;
    right_reach = (right.result == COL_HIT) ? right.hit_x * right.hit_x + right.hit_y * right.hit_y
                                                  + right.hit_z * right.hit_z
                                            : 0.0f;
    reach = (right_reach <= left_reach) ? left_reach : right_reach;
    speed = task->Pmax_speed - sqrtf(reach);
    if (speed < 0.0) {
        speed = 0;
    }
    return speed;
}

void pl_interact_push_release(Task *task)
{
    task->Pcontrol->forced_move = 0;
    if (task->Pcontrol->push_task != NULL) {
        task->Pcontrol->push_task->Eflags_0c &= ~0x10000;
        task->Pcontrol->push_task = NULL;
    }
}

int pl_interact_ladder_check(Task *task, unsigned short id)
{
    if ((task->Pstate >= PLAYER_STATE_LADDER_CLIMB_UP && task->Pstate < PLAYER_STATE_HANG_IDLE)
        || (task->Pstate >= PLAYER_STATE_CHAIN_KISERU_START
            && task->Pstate < PLAYER_STATE_THROW_KOBAN)
        || pl_interact_ebisumaru_magic_on(task) || pl_interact_in_hurt_state(task)) {
        return 0;
    }
    if (pl_interact_ladder_grab(task, id)) {
        return 1;
    }
    if (pl_interact_ladder_grab_top(task, id)) {
        return 1;
    }
    return 0;
}

int pl_interact_ladder_grab(Task *task, unsigned short id)
{
    Task *target;
    ObjSolid *head;
    ObjSolid *model;
    float x;
    float y;
    float z;
    int side;
    float height;
    unsigned short kind;

    kind = task->Pcontrol->wall_task != NULL ? task->Pcontrol->wall_task->Etype : 0;
    if (kind != id) {
        return 0;
    }
    target = task->Pcontrol->wall_task;
    model = (ObjSolid *)target->obj_head;
    head = (ObjSolid *)task->obj_head;
    if (head->ty < model->ty) {
        return 0;
    }
    if (id == ACTOR_LADDER) {
        height = 60.0f;
    } else if (id == ACTOR_LADDER_MID) {
        height = 120.0f;
    } else if (id == ACTOR_LADDER_LONG) {
        height = 180.0f;
    }
    if (model->ty + height < head->ty + 20.0f) {
        return 0;
    }
    x = head->tx - model->tx;
    y = head->ty - model->ty;
    z = head->tz - model->tz;
    func_80033A3C(model->rx, model->ry, model->rz, &x, &y, &z);
    if (ABS(z) < 8.15685424949236 && ABS(x) < 10.65685424949236) {
        return 0;
    }
    if (ABS(z) >= 8.15685424949236 && ABS(x) >= 10.65685424949236) {
        return 0;
    }
    side = pl_interact_box_side(8.15685463f, 10.65685463f, x, y, z);
    switch (side) {
        case 1:
        default:
            return 0;
        case 0:
#ifndef JAPAN_0
            if (!pl_interact_hang_space_free(head->tx, head->ty, head->tz)) {
                PRINTF(("ladder no space(0)!!\n"));
                return 0;
            }
            if (!pl_input_angle_dist_test(model->ry, task->Pangle, ANGLE_QUARTER)) {
                PRINTF(("ladder dir error(0)!!\n"));
                return 0;
            }
#endif
            task->Pangle = (model->ry + ANGLE_HALF) & ANGLE_MASK;
            pl_interact_ladder_place(task, target, 4.0f, 0.0f);
            pl_action_set(task, PLAYER_STATE_LADDER_IDLE);
            return 1;
        case 2:
#ifndef JAPAN_0
            if (!pl_interact_hang_space_free(head->tx, head->ty, head->tz)) {
                PRINTF(("ladder no space(2)!!\n"));
                return 0;
            }
            if (!pl_input_angle_dist_test(model->ry, task->Pangle, ANGLE_WITHIN | ANGLE_QUARTER)) {
                PRINTF(("ladder dir error(2)!!\n"));
                return 0;
            }
#endif
            task->Pangle = model->ry & ANGLE_MASK;
            pl_interact_ladder_place(task, target, -4.0f, 0.0f);
            pl_action_set(task, PLAYER_STATE_LADDER_IDLE);
            return 1;
    }
}

int pl_interact_ladder_grab_top(Task *task, unsigned short kind)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    Task *target;
    ObjSolid *model;
    float x;
    float y;
    float z;
    int front_free;
    int back_free;
    int behind;
    unsigned short angle;
    float dist;
    Vec3f front;
    Vec3f back;
    float height;

    if (g_sys_real.player_controller[task->Pjoypad].button_pressed & Z_TRIG) {
        if (kind == ACTOR_LADDER) {
            height = 60.0f;
        } else if (kind == ACTOR_LADDER_MID) {
            height = 120.0f;
        } else if (kind == ACTOR_LADDER_LONG) {
            height = 180.0f;
        }
        target =
            pl_action_find_near_kind(task, D_8015CC30.parents[1], kind, 0, 15.0f, height, 4.0f);
        if (target == NULL) {
            return 0;
        }
        model = (ObjSolid *)target->obj_head;
        x = head->tx - model->tx;
        y = head->ty - model->ty;
        z = head->tz - model->tz;
        func_80033A3C(model->rx, model->ry, model->rz, &x, &y, &z);
        front_free = pl_interact_ladder_side_free(head, model, 12.0f, 0.0f, height);
        pl_interact_ladder_side_pos(head, model, 4.0f, 0.0f, &front, height);
        back_free = pl_interact_ladder_side_free(head, model, -12.0f, 0.0f, height);
        pl_interact_ladder_side_pos(head, model, -4.0f, 0.0f, &back, height);
        if (!front_free && !back_free) {
            return 0;
        }
        if (front_free && back_free) {
            angle = (0.0f <= z) ? 0 : ANGLE_HALF;
            dist = (0.0f <= z) ? 3.5f : -3.5f;
            behind = 0.0f <= z;
        } else {
            angle = front_free ? ANGLE_HALF : 0;
            dist = front_free ? -3.5f : 3.5f;
            behind = !front_free;
        }
        s_pl_interact_ladder_top_pos.x = behind ? back.x : front.x;
        s_pl_interact_ladder_top_pos.y = behind ? back.y : front.y;
        s_pl_interact_ladder_top_pos.z = behind ? back.z : front.z;
        s_pl_interact_ladder_angle = (model->ry + angle) & ANGLE_MASK;
        pl_interact_ladder_place_copy(task, target, dist, 0.0f);
        pl_action_set(task, PLAYER_STATE_LADDER_CLIMB_ONTO_TOP_START);
        return 1;
    }
}

int pl_interact_ladder_side_free(ObjSolid *model, ObjSolid *target, float z, float x, float height)
{
    float pos_x;
    float pos_y;
    float pos_z;

    pos_x = x;
    pos_z = z;
    pos_y = 0.0f;
    func_80033898(target->rx, target->ry, target->rz, &pos_x, &pos_y, &pos_z);
    pos_x += target->tx;
    pos_y = target->ty + height - 6.0f;
    pos_z += target->tz;
    return !func_80029E08(pos_x, pos_y, pos_z);
}

void pl_interact_ladder_side_pos(ObjSolid *model, ObjSolid *target, float z, float x, Vec3f *pos,
                                 float height)
{
    float pos_x;
    float pos_y;
    float pos_z;

    pos_x = x;
    pos_z = z;
    pos_y = 0.0f;
    func_80033898(target->rx, target->ry, target->rz, &pos_x, &pos_y, &pos_z);
    pos_x += target->tx;
    pos_y = target->ty + height - 6.0f;
    pos_z += target->tz;
    pos->x = pos_x;
    pos->y = pos_y;
    pos->z = pos_z;
}

void pl_interact_ladder_place(Task *player, Task *target, float z, float x)
{
    ObjSolid *model = (ObjSolid *)player->obj_head;
    ObjSolid *target_model;
    float pos_x;
    float pos_y;
    float pos_z;
    int angle;

    player->Pcontrol->ladder_task = target;
    if (player->Pcontrol->ladder_task != NULL) {
        target_model = (ObjSolid *)target->obj_head;
        player->Pcontrol->ladder_task->Eflags_0c |= 0x20000;
        pos_x = x;
        pos_z = z;
        pos_y = 0.0f;
        func_80033898(target_model->rx, target_model->ry, target_model->rz, &pos_x, &pos_y, &pos_z);
        pos_x += target_model->tx;
        pos_y = model->ty;
        pos_z += target_model->tz;
        angle = pl_move_dir_to_point(player, pos_x, pos_y, pos_z);
        player->Pcontrol->forced_move = 1;
        player->Pcontrol->forced_angle = (angle & ANGLE_MASK) | ANGLE_NONE;
        player->Pcontrol->forced_speed = 0.0f;
        s_pl_interact_ladder_pos.x = pos_x;
        s_pl_interact_ladder_pos.y = pos_y;
        s_pl_interact_ladder_pos.z = pos_z;
        player->Pcontrol->gravity = 0.0f;
        player->Pvertical_speed = 0.0f;
        player->Pmax_speed = 0.0f;
        player->Pvel_x = 0.0f;
        player->Pvel_y = 0.0f;
        player->Pvel_z = 0.0f;
        player->Pmove_accel = 1.0f;
#ifndef JAPAN_0
        player->Pcontrol->charge_frames = 0;
#endif
        pl_interact_raise_camera_blend(g_pl_init_camera_task, 16);
    }
}

void pl_interact_ladder_place_copy(Task *player, Task *target, float z, float x)
{
    ObjSolid *model = (ObjSolid *)player->obj_head;
    ObjSolid *target_model;
    float pos_x;
    float pos_y;
    float pos_z;
    int angle;

    player->Pcontrol->ladder_task = target;
    if (player->Pcontrol->ladder_task != NULL) {
        target_model = (ObjSolid *)target->obj_head;
        player->Pcontrol->ladder_task->Eflags_0c |= 0x20000;
        pos_x = x;
        pos_z = z;
        pos_y = 0.0f;
        func_80033898(target_model->rx, target_model->ry, target_model->rz, &pos_x, &pos_y, &pos_z);
        pos_x += target_model->tx;
        pos_y = model->ty;
        pos_z += target_model->tz;
        angle = pl_move_dir_to_point(player, pos_x, pos_y, pos_z);
        player->Pcontrol->forced_move = 1;
        player->Pcontrol->forced_angle = (angle & ANGLE_MASK) | ANGLE_NONE;
        player->Pcontrol->forced_speed = 0.0f;
        s_pl_interact_ladder_pos.x = pos_x;
        s_pl_interact_ladder_pos.y = pos_y;
        s_pl_interact_ladder_pos.z = pos_z;
        player->Pcontrol->gravity = 0.0f;
        player->Pvertical_speed = 0.0f;
        player->Pmax_speed = 0.0f;
        player->Pvel_x = 0.0f;
        player->Pvel_y = 0.0f;
        player->Pvel_z = 0.0f;
        player->Pmove_accel = 1.0f;
#ifndef JAPAN_0
        player->Pcontrol->charge_frames = 0;
#endif
        pl_interact_raise_camera_blend(g_pl_init_camera_task, 16);
    }
}

void pl_interact_ladder_restore_pos(Task *task)
{
    Vec3f *src = &s_pl_interact_ladder_top_pos;
    ObjSolid *model = (ObjSolid *)task->obj_head;
    Vec3f *dst = &s_pl_interact_ladder_pos;

    model->tx = dst->x = src->x;
    model->ty = dst->y = src->y;
    model->tz = dst->z = src->z;
#ifndef JAPAN_0
    task->Pcontrol->charge_frames = 0;
#endif
    pl_interact_raise_camera_blend(g_pl_init_camera_task, 16);
}

void pl_interact_ladder_release(Task *task)
{
#ifdef JAPAN_0
    task->Pcontrol->ladder_task->Eflags_0c &= ~0x20000;
    task->Pcontrol->ladder_task = NULL;
    task->Pcontrol->forced_move = 0;
    task->Pcontrol->gravity = -PLAYER_GRAVITY;
#else
    if (task->Pcontrol->ladder_task != NULL) {
        task->Pcontrol->ladder_task->Eflags_0c &= ~0x20000;
        task->Pcontrol->ladder_task = NULL;
        task->Pcontrol->forced_move = 0;
        task->Pcontrol->gravity = -PLAYER_GRAVITY;
    }
#endif
}

void pl_interact_ladder_drop_back(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    float x;
    float y;
    float z;

    x = 0.0f;
    y = 0.0f;
    z = -8.035534f;
    func_80033898(model->rx, model->ry, model->rz, &x, &y, &z);
    model->tx += x;
    model->ty += y;
    model->tz += z;
}

void pl_interact_ladder_climb_off(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    float x;
    float y;
    float z;

    x = 0.0f;
    y = 6.0f;
    z = 7.5f;
    func_80033898(model->rx, model->ry, model->rz, &x, &y, &z);
    model->tx += x;
    model->ty += y;
    model->tz += z;
    pl_interact_raise_camera_blend(g_pl_init_camera_task, 16);
}

void pl_interact_ladder_step(Task *task, int mode)
{
#ifndef JAPAN_0
    PlayerControl *control = task->Pcontrol;

    control->forced_move = 1;
    task->hit_ref = 0;
#endif
    switch (pl_interact_ladder_read_input(task)) {
        case LADDER_INPUT_NONE:
            if (mode != 0) {
                pl_action_set(task, PLAYER_STATE_LADDER_IDLE);
            }
            break;
        case LADDER_INPUT_DROP:
            pl_interact_ladder_drop_back(task);
            pl_interact_ladder_release(task);
            pl_action_set(task, PLAYER_STATE_IDLE);
            break;
        case LADDER_INPUT_JUMP:
            pl_interact_ladder_drop_back(task);
            pl_interact_ladder_release(task);
            pl_input_hop_start(task);
            pl_action_set(task, PLAYER_STATE_JUMP_START);
            break;
        case LADDER_INPUT_CLIMB_OFF:
            pl_interact_ladder_climb_off(task);
            pl_action_set(task, PLAYER_STATE_LADDER_CLIMB_OFF_TOP);
            break;
        case LADDER_INPUT_UP:
            if (mode != 1) {
                pl_action_set(task, PLAYER_STATE_LADDER_CLIMB_UP);
            }
            break;
        case LADDER_INPUT_DOWN:
            if (task->Pjimen != 0) {
                pl_interact_ladder_drop_back(task);
                pl_interact_ladder_release(task);
                pl_action_set(task, PLAYER_STATE_IDLE);
            } else if (mode != 2) {
                pl_action_set(task, PLAYER_STATE_LADDER_CLIMB_DOWN);
            }
            break;
    }
}

int pl_interact_ladder_read_input(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    Task *ladder = task->Pcontrol->ladder_task;
    ObjSolid *ladder_model = (ObjSolid *)ladder->obj_head;
    unsigned short kind = ladder->Etype;
    float height;

    model->tx = s_pl_interact_ladder_pos.x;
    model->tz = s_pl_interact_ladder_pos.z;
    if ((g_sys_real.player_controller[task->Pjoypad].button_pressed & Z_TRIG)
        || model->ty < ladder_model->ty) {
        return LADDER_INPUT_DROP;
    }
    if (g_sys_real.player_controller[task->Pjoypad].button_pressed & A_BUTTON) {
        return LADDER_INPUT_JUMP;
    }
    if (g_sys_real.player_controller[task->Pjoypad].stick_raw_y > 0) {
        if (kind == ACTOR_LADDER) {
            height = 60.0f;
        } else if (kind == ACTOR_LADDER_MID) {
            height = 120.0f;
        } else if (kind == ACTOR_LADDER_LONG) {
            height = 180.0f;
        }
        if (ladder_model->ty + height < model->ty + 6.0f) {
            task->Pvertical_speed = 0.0f;
            return LADDER_INPUT_CLIMB_OFF;
        }
        task->Pvertical_speed = 0.7f;
        return LADDER_INPUT_UP;
    }
    if (g_sys_real.player_controller[task->Pjoypad].stick_raw_y < 0) {
        task->Pvertical_speed = -0.7f;
        return LADDER_INPUT_DOWN;
    }
    task->Pvertical_speed = 0.0f;
    return LADDER_INPUT_NONE;
}

int pl_interact_ladder_turn(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    int turned = pl_action_turn_toward(task, s_pl_interact_ladder_angle, 0x20);

    task->Pcontrol->forced_angle = task->Pangle;
    model->tx = s_pl_interact_ladder_pos.x;
    model->tz = s_pl_interact_ladder_pos.z;
    return turned;
}

void pl_interact_raise_camera_blend(Task *task, unsigned char frames)
{
    if (task->Ctarget_blend_frames < frames) {
        task->Ctarget_blend_frames = frames;
    }
}

int pl_interact_slide_check(Task *task)
{
    if ((task->Pcontrol->slide_flags & 1)
        && (task->Pstate < PLAYER_STATE_SLIDE_KUNG_FU
            || task->Pstate >= PLAYER_STATE_LADDER_CLIMB_UP)
        && !task->Pcontrol->water_kind && !pl_interact_in_faint_state(task) &&
#ifndef JAPAN_0
        task->Pstate < PLAYER_STATE_ITEM_GET && task->Pstate < PLAYER_STATE_TALK_SLOWLY &&
#endif
        (task->Pstate < PLAYER_STATE_CHAIN_KISERU_START
         || task->Pstate >= PLAYER_STATE_THROW_KOBAN)) {
        if (pl_interact_in_hurt_state(task)) {
            PRINTF((">>>> MUTEKI_init in SLIDE_CK\n"));
            pl_input_recover_invincible(task);
        }
        pl_interact_slide_enter(task);
        pl_action_set(task, PLAYER_STATE_SLIDE);
        if (!g_pl_move_ground_hit) {
            func_80038BC8(0x26D);
        }
        func_8003454C(task, 1, -g_pl_init_height_steps[task->Pcharacter],
                      g_pl_init_slide_heights[task->Pcharacter]);
#ifndef JAPAN_0
        pl_interact_ladder_release(task);
#endif
        pl_interact_clear_pad(task);
        return 1;
    }
    return 0;
}

void pl_interact_slide_enter(Task *task)
{
    task->Pcontrol->up_mode = 3;
#ifndef JAPAN_0
    task->Pcontrol->charge_frames = 0;
    task->Pcontrol->charge_level = 0;
#endif
    if (task->Pjimen == 0 || g_pl_move_ground_hit == 0) {
        func_80038B98(0x826D);
    }
}

void pl_interact_slide_stop(Task *task)
{
    task->Pcontrol->up_mode = 2;
    task->Pcontrol->forced_move = 1;
    task->Pcontrol->forced_angle = task->Pangle;

    // clang-format off
    PLAYER_STOP(task);
    // clang-format on
    func_80038B98(0x826D);
}

void pl_interact_slide_leave(Task *task)
{
    task->Pcontrol->up_mode = 0;
    task->Pcontrol->forced_move = 0;
    task->Pcontrol->slide_flags = 0;
    func_80038B98(0x826D);
}

void pl_interact_magic_start(Task *task)
{
    pl_interact_magic_set_timer(task);
    switch (task->Pcharacter) {
        case CHARACTER_GOEMON:
            task->hit_flags &= ~1;
            task->Pcontrol->state_timer = 0;
            pl_action_set(task, PLAYER_STATE_ISSHOKU_SOKUHATSU_START);
            pl_change_add_ryo(-10);
            task->Pmax_speed = 0.0f;
            pl_input_stop_velocity(task);
            pl_interact_script_hold();
            func_80038BC8(0x173);
            task->Pcontrol->gravity = 0.0f;
            break;
        case CHARACTER_EBISUMARU:
            task->Pcontrol->state_timer = 0;
            task->Pmax_speed = 0.0f;
            pl_input_stop_velocity(task);
            task->hit_flags &= ~1;
            pl_action_set(task, PLAYER_STATE_CHIBI_EBISUN_START);
            pl_interact_script_hold();
            atk_main_start(task, ATK_KIND_JYUTU_KIRA);
            func_80038BC8(0x172);
            func_80038BC8(0x178);
            task->Pcontrol->gravity = 0.0f;
            break;
        case CHARACTER_SASUKE:
            pl_input_speed_jump(task);
            task->Pvertical_speed = 2.5f;
            task->Pcontrol->gravity = -0.0641025641f;
            task->Pvel_y = 0.0f;
            task->Pcontrol->state_timer = 0;
            task->Pcontrol->jump_cut = 0;
            pl_se_play_voice(task, 0x21);
            pl_action_set(task, PLAYER_STATE_HIKOU);
            atk_main_start(task, ATK_KIND_BACKPACK);
            func_80038BC8(0x14F);
            pl_se_play_voice(task, 0x19);
            break;
        case CHARACTER_YAE:
            task->hit_flags &= ~1;
            pl_action_set(task, PLAYER_STATE_NINGYO_HENGE_START);
            pl_interact_script_hold();
            atk_main_start(task, ATK_KIND_JYUTU_KIRA);
            func_80038BC8(0x178);
            task->Pvertical_speed = 0.0f;
            break;
    }
}

void pl_interact_magic_set_timer(Task *task)
{
    unsigned short counts[4] = { 900, 0xFFFF, 0xFFFF, 0xFFFF };

    task->Pcontrol->jyutu_time = counts[task->Pcharacter];
}

void pl_interact_magic_cancel(Task *task)
{
    switch (task->Pcharacter) {
        case CHARACTER_GOEMON:
            task->Pcontrol->model_swap = 2;
            break;
        case CHARACTER_EBISUMARU:
            task->Pcontrol->state_timer = 0;
            task->hit_flags &= ~1;
            pl_action_set(task, PLAYER_STATE_CHIBI_EBISUN_END);
            pl_interact_script_hold();
            atk_main_start(task, ATK_KIND_JYUTU_KIRA);
            pl_se_play_voice(task, 0x19);
            func_80038BC8(0x177);
            func_80038BC8(0x178);
            task->Pcontrol->gravity = 0.0f;
            break;
        case CHARACTER_SASUKE:
            break;
        case CHARACTER_YAE:
            task->Pmermaid = 0;
            task->hit_flags &= ~1;
            pl_action_set_last_frame(task, PLAYER_STATE_NINGYO_HENGE_REVERT_START);
            pl_interact_script_hold();
            atk_main_start(task, ATK_KIND_JYUTU_KIRA);
            func_80038BC8(0x178);
            break;
    }
}

void pl_interact_magic_countdown(Task *task)
{
    if (task->Pcontrol->jyutu_time != 0 && task->Pcontrol->jyutu_time != JYUTU_UNTIMED) {
        task->Pcontrol->jyutu_time--;
        if (task->Pcontrol->jyutu_time == 0 && task->Pcharacter == CHARACTER_GOEMON) {
            PRINTF(("** GOE NORMAL HEAD **\n"));
            task->Pcontrol->model_swap = 2;
            pl_change_rename_objects(task);
            task->Pcontrol->model_swap = 0;
        }
    }
}

void pl_interact_anim_speed_by_button(Task *task, unsigned short button, float max, float min,
                                      float step)
{
    float value;

    if (button != 0 && task != NULL) {
        if (g_sys_real.player_controller[task->Pjoypad].button_pressed & button) {
            value = task->Pcontrol->tm_axc + step;
            if (value <= max) {
                task->Pcontrol->tm_axc = value;
            } else {
                task->Pcontrol->tm_axc = max;
            }
        } else {
            value = task->Pcontrol->tm_axc - step;
            if (min <= value) {
                task->Pcontrol->tm_axc = value;
            } else {
                task->Pcontrol->tm_axc = min;
            }
        }
    }
}

int pl_interact_chonmage_kougeki_check(Task *task)
{
    if (task->Pcharacter == CHARACTER_SASUKE
        && (g_sys_real.player_controller[task->Pjoypad].button_held_down & B_BUTTON)
        && (g_sys_real.player_controller[task->Pjoypad].button_pressed & Z_TRIG)) {
        pl_input_chonmage_kougeki_setup(task);
        pl_action_set(task, PLAYER_STATE_CHONMAGE_KOUGEKI);
        return 1;
    }
    return 0;
}

int pl_interact_input_active(Task *task)
{
    return !(ABS(g_sys_real.player_controller[task->Pjoypad].stick_magnitude) < 1e-05)
        || (g_sys_real.player_controller[task->Pjoypad].button_held_down
            & (A_BUTTON | B_BUTTON | Z_TRIG))
        || (g_sys_real.player_controller[task->Pjoypad].button_pressed
            & (A_BUTTON | B_BUTTON | Z_TRIG));
}

void pl_interact_idle_anim_list(Task *task, int kind, unsigned char type)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    int row;
    unsigned char act;
    unsigned char *list;
    unsigned char *lists[5][3] = {
        { s_pl_interact_idle_list_hot, s_pl_interact_idle_list_cold,
          s_pl_interact_idle_list_goemon },
        { s_pl_interact_idle_list_hot, s_pl_interact_idle_list_cold,
          s_pl_interact_idle_list_ebisumaru },
        { s_pl_interact_idle_list_sasuke, s_pl_interact_idle_list_sasuke,
          s_pl_interact_idle_list_sasuke },
        { s_pl_interact_idle_list_hot, s_pl_interact_idle_list_cold, s_pl_interact_idle_list_yae },
        { s_pl_interact_idle_list_hot, s_pl_interact_idle_list_cold,
          s_pl_interact_idle_list_yae_alt },
    };

    pl_se_play_anim_sounds(task, 10);
    if (pl_interact_input_active(task) || g_pl_init_camera_task->Cfocus_override != 0) {
        g_pl_init_camera_task->Clook_scale_target = 0x100;
        pl_action_set(task, type);
        task->Pidle_frames = 0;
    } else if ((*anime_frame_count)(model)-1.0f <= model->time) {
        row = (task->Pcharacter == CHARACTER_YAE ? task->Pidle_frames & 1 : 0) + task->Pcharacter;
        list = lists[row][kind];
        act = list[task->Pcontrol->state_timer];
        PRINTF(("wdemo=[%d][%d]\n", row, kind));
        if (act == 0xFF) {
            pl_action_set(task, task->Pstate);
        } else if (act != 0xFE) {
            if (act == PLAYER_STATE_IDLE) {
                task->Pcontrol->state_timer = 0;
                g_pl_init_camera_task->Clook_scale_target = 0x100;
            } else {
                task->Pcontrol->state_timer++;
            }
            pl_action_set(task, act);
        }
    }
}

void pl_interact_stand_edge_check(Task *task)
{
    unsigned short verdict = pl_action_edge_side(task);

    task->Pmax_speed = 2.8f;
    task->Pmove_accel = 0.0f;
    if (task->Pjimen == 0) {
        pl_input_fall_setup(task);
        pl_action_set_hold(task, PLAYER_STATE_FALL, 0.0f, task->Panime_mode);
    } else if (!pl_interact_launcher_check(task)) {
        if (verdict != 0) {
            task->Pcontrol->state_timer = 0;
            pl_action_set(task, g_pl_input_teeter_states[(verdict & 0xFF) - 1]);
        } else {
            pl_input_idle(task);
        }
    }
}

float pl_interact_parabola(float x, float k, float x0, float y0)
{
    return (x - x0) * k * (x - x0) + y0;
}

int pl_interact_in_idle_state(Task *task)
{
    return task->Pstate >= PLAYER_STATE_IDLE && task->Pstate < PLAYER_STATE_IMPATIENT_IDLE_START;
}

int pl_interact_goemon_magic_on(Task *task)
{
    return task->Pcharacter == CHARACTER_GOEMON && task->Pcontrol->jyutu_time != 0;
}

int pl_interact_ebisumaru_magic_on(Task *task)
{
    return task->Pcharacter == CHARACTER_EBISUMARU && task->Pcontrol->jyutu_time == JYUTU_UNTIMED;
}

int pl_interact_in_hurt_state(Task *task)
{
    return (task->Pstate >= PLAYER_STATE_HURT_START
            && task->Pstate < PLAYER_STATE_KNOCKED_FORWARD_STAND_UP)
        || task->Pstate == PLAYER_STATE_MERMAID_HURT;
}

int pl_interact_in_mermaid_state(Task *task)
{
    return task->Pcharacter == CHARACTER_YAE && task->Pcontrol->jyutu_time == JYUTU_UNTIMED
        && task->Pstate >= PLAYER_STATE_NINGYO_HENGE_START
        && task->Pstate < PLAYER_STATE_MERMAID_FAINT;
}

int pl_interact_in_mermaid_or_faint_state(Task *task)
{
    return task->Pcharacter == CHARACTER_YAE && task->Pcontrol->jyutu_time == JYUTU_UNTIMED
        && task->Pstate >= PLAYER_STATE_NINGYO_HENGE_START
        && task->Pstate < PLAYER_STATE_CHANGE_CHARACTER;
}

int pl_interact_in_long_idle_state(void)
{
    Task *task = g_pl_init_player;

    return task->Pstate >= PLAYER_STATE_HOT_IDLE && task->Pstate < PLAYER_STATE_TIPTOE;
}

int pl_interact_in_faint_state(Task *task)
{
    return (task->Pstate >= PLAYER_STATE_FAINT && task->Pstate < PLAYER_STATE_SLIDE_KUNG_FU)
        || task->Pstate == PLAYER_STATE_MERMAID_FAINT;
}

int pl_interact_in_ladder_state(Task *task)
{
    return task->Pstate >= PLAYER_STATE_LADDER_CLIMB_UP && task->Pstate < PLAYER_STATE_HANG_IDLE;
}

void pl_interact_water_damage(Task *task)
{
    Task *water_task;

#ifndef JAPAN_0
    task->Pcontrol->charge_frames = 0;
#endif
    water_task = task->Pcontrol->water_task;

    if (water_task != NULL && (water_task->Eflags_08 & 0x100) && task->Pinvincible_frames == 0) {
        pl_change_add_health(-1);
        pl_input_recover_invincible(task);
    }
}

void pl_interact_clear_pad(Task *task)
{
    g_sys_real.player_controller[task->Pjoypad].button_held_down = 0;
    g_sys_real.player_controller[task->Pjoypad].button_pressed = 0;
    g_sys_real.player_controller[task->Pjoypad].stick_raw_x = 0;
    g_sys_real.player_controller[task->Pjoypad].stick_raw_y = 0;
    g_sys_real.player_controller[task->Pjoypad].stick_magnitude = 0.0f;
    g_sys_real.player_controller[task->Pjoypad].stick_x = 0.0f;
    g_sys_real.player_controller[task->Pjoypad].stick_y = 0.0f;
}

void pl_interact_attach_parts(Task *task, PlayerPart *parts)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    ObjSolid pose;
    ObjSolid *obj;

    if (parts == NULL) {
        return;
    }
    while (parts->id != 0) {
        obj = (ObjSolid *)anime_locate_joint(&pose, model, parts->id);
        if (obj == NULL) {
            PRINTF(("**** NO WEAPON SOLID ****\n"));
            return;
        }
        obj->init_glist = (unsigned int)parts->dl;
        obj->SegWave[1].wave_no = FILE_COMMON_EFFECT;
        func_80014218(obj);
        obj->SegWave[5].data = obj->SegWave[1].data + parts->image - 0x9000000;
        obj->SegWave[1].wave_no = model->SegWave[1].wave_no;
        obj->SegWave[1].data = g_pl_change_model_file_addrs[task->Pjoypad];
        parts++;
    }
}

void pl_interact_script_hold(void)
{
    D_8015CC30.flags |= 1;
}

void pl_interact_script_release(void)
{
    D_8015CC30.flags &= ~1;
}

void pl_interact_air_step(Task *task, float first, float second, int no_double_jump)
{
    pl_input_walk_state_for_stick(task);
    if (task->Pceiling_hit != 0) {
        pl_input_hang_start(task);
        pl_action_set(task, PLAYER_STATE_HANG_IDLE);
    } else if (task->Pjimen != 0) {
        pl_input_fall_start(task);
        pl_action_set(task, PLAYER_STATE_SOFT_LANDING);
    } else if ((g_sys_real.player_controller[task->Pjoypad].button_pressed & B_BUTTON)
               || task->Pcontrol->charge_level == 3) {
        pl_input_attack_start(task, ATTACK_POSE_AIR);
        return;
    } else if (task->Pvertical_speed < 0.0f) {
        pl_input_fall_setup(task);
        pl_action_set_hold(task, PLAYER_STATE_FALL, 0, task->Panime_mode);
    }
    task->Pcontrol->state_timer++;
    if (!no_double_jump) {
        pl_input_double_jump(task);
    }
    if (task->Pcontrol->state_timer >= (unsigned short)(first - second)) {
        task->Pcontrol->state_timer = 0;
        pl_action_set(task, PLAYER_STATE_JUMP_APEX);
        if (task->Pcharacter == CHARACTER_SASUKE) {
            func_80038BC8(0x212);
        }
    }
}

int pl_interact_launcher_check(Task *task)
{
    Task *floor_task = task->Pcontrol->floor_task;
    unsigned short kind = (floor_task != NULL) ? floor_task->Etype : 0;

    if (kind == ACTOR_TAIKO) {
        PRINTF((">> taiko jump\n"));
        func_80038BC8(0x260);
        pl_input_high_jump_start(task);
        pl_action_set(task, PLAYER_STATE_JUMP);
        return 1;
    }
    return 0;
}

void pl_interact_height_lower(Task *task)
{
    func_8003454C(task, 1,
                  (short)(-g_pl_init_height_steps[task->Pcharacter]
                          / (((*anime_frame_count)((ObjSolid *)task->obj_head) - 1.0f)
                             / (task->Pcontrol->tm_axc + task->Ptm_inc)))
                      - 1,
                  g_pl_init_slide_heights[task->Pcharacter]);
}

void pl_interact_height_raise(Task *task)
{
    func_8003454C(task, 1,
                  (short)(g_pl_init_height_steps[task->Pcharacter]
                          / (((*anime_frame_count)((ObjSolid *)task->obj_head) - 1.0f)
                             / (task->Pcontrol->tm_axc + task->Ptm_inc)))
                      + 1,
                  g_pl_init_collision_heights[task->Pcharacter]);
}

int pl_interact_hang_space_free(float x, float y, float z)
{
    ColHit ray;

    if (func_80029E08(x, y + 6.0f, z) == COL_HIT) {
        PRINTF(("** hang_space 00 error **\n"));
        return 0;
    }
    if (func_80029E08(x, y + 18.5f, z) == COL_HIT) {
        return 0;
    }
    ray = func_8002EB10(x, y + 6.0f, y + 18.5f, z, 7.0f);
#ifndef JAPAN_0
    if (ray.result == COL_HIT) {
        return ray.result == 0;
    }
    ray = func_80030730(x, y + 6.0f, y + 18.5f, z, 7.0f);
#endif
    return ray.result == 0;
}

int pl_interact_ground_free_model(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    return pl_interact_hang_space_free(model->tx, model->ty, model->tz);
}

int pl_interact_ground_free_ahead(Vec3f *pos, Vec3f *dir)
{
    float x;
    float y;
    float z;

    if (pl_interact_hang_space_free(pos->x, pos->y, pos->z) == 0) {
        return 0;
    }
    x = dir->x * 76.0f * 0.1f + pos->x;
    y = dir->y * 76.0f * 0.1f + pos->y - 20.0f;
    z = dir->z * 76.0f * 0.1f + pos->z;
    return pl_interact_hang_space_free(x, y, z);
}

void pl_interact_model_drop_back(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
#ifdef JAPAN_0
    float x = 0.0f;
    float y = g_pl_init_collision_heights[task->Pcharacter] * -1.0f * model->sx;
    float z = -4.0f;
#else
    float x = model->sx * 0;
    float y = g_pl_init_collision_heights[task->Pcharacter] * -0.75f * model->sx;
    float z = model->sx * -180.0f;
#endif

    func_80033898(model->rx, model->ry, model->rz, &x, &y, &z);
#ifndef JAPAN_0
    PRINTF(("==== Vz[%f] ====\n", z));
#endif
    model->tx += x;
    model->ty += y;
    model->tz += z;
    pl_interact_raise_camera_blend((Task *)task, 16);
}
