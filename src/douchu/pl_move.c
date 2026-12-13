#include "douchu/pl_move.h"
#include "common.h"
#include "douchu/atk_main.h"
#include "douchu/cam_main.h"
#include "douchu/cam_update.h"
#include "douchu/pl_collision.h"
#include "douchu/pl_init.h"
#include "douchu/pl_interact.h"
#include "douchu/pl_main.h"
#include "sys/gfx_util.h"
#include "sys/math.h"
#include "sys/ride_floor.h"
#include "sys/sys.h"
#include "sys/vram.h"
#include "sys/xvram.h"
#include "unk.h"

int pl_move_read_stick(Task *task, float speed);
unsigned short pl_move_swim_steer(Task *task, float *vel);

#pragma intrinsic(sqrtf)

// clang-format off

// <<<<< bss >>>>>
float s_pl_move_head_delta_x;
float s_pl_move_head_delta_y;
float s_pl_move_head_delta_z;
Controller *s_pl_move_pad;
Controller s_pl_move_pad_copy;
unsigned short g_pl_move_wall_obj_kind;
unsigned short s_pl_move_floor_result;
ObjSolid *g_pl_move_wall_model;
ObjSolid *g_pl_move_ground_model;
ObjSolid *g_pl_move_shove_model;
Task *g_pl_move_wall_task;
Task *g_pl_move_ground_task;
Task *g_pl_move_probe_ground_task;
unsigned short g_pl_move_wall_kind;
unsigned short g_pl_move_ground_kind;
unsigned short g_pl_move_shove_kind;
unsigned short g_pl_move_on_ground;
unsigned char g_pl_move_ground_hit;
Vec3f g_pl_move_ground_hit_normal;
int s_pl_move_unused_1;
Vec3f g_pl_move_ground_hit_point;
float g_pl_move_plane_normal_x;
float g_pl_move_plane_normal_y;
float g_pl_move_plane_normal_z;
float g_pl_move_plane_point_x;
float g_pl_move_plane_point_y;
float g_pl_move_plane_point_z;
float g_pl_move_wall_normal_x;
float g_pl_move_wall_normal_y;
float g_pl_move_wall_normal_z;
float g_pl_move_ground_normal_x;
float g_pl_move_ground_normal_y;
float g_pl_move_ground_normal_z;
int s_pl_move_unused_2;
Vec3f g_pl_move_head_move;
int s_pl_move_unused_3;
Vec3f s_pl_move_body_move;
float g_pl_move_ground_height;
unsigned char g_pl_move_steer_mode;
// clang-format on

int pl_move_by_view(Task *task, float *move, float dir_x, float dir_y, float speed);
int pl_move_stick_heading(Task *, float *, Vec3f *, Vec3f *, Vec3f *, float, float, float);
unsigned char pl_move_place_shadow(Task *task);
unsigned short pl_move_walk(Task *task, float max_speed, float speed);
unsigned short pl_move_find_floor(Task *task, Vec3f *out, Vec3f *move);

int pl_move_update(Task *task, float max_speed, float speed)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    ObjSolid *body = (ObjSolid *)head->header.next;
    ObjSolid *third = (ObjSolid *)body->header.next;
    Task *camera = task->Pcamera;
    ObjSolid *lead;
    float check;
    float hi;
    unsigned short heading;
    float dir[3];
    float out[3];
    float dist;
    float wave;
    float bob;
    float sin;
    float length;
    short pitch;

    lead = g_pl_init_player_head;
    s_pl_move_head_delta_x = lead->tx;
    s_pl_move_head_delta_y = lead->ty;
    s_pl_move_head_delta_z = lead->tz;
    if (camera->Cactive == 0) {
        camera = task->Pcamera = g_pl_init_camera_task;
    }
    if (!(ABS(head->tx - body->tx) < 1e-05) || !(ABS(head->tz - body->tz) < 1e-05)
        || !(ABS(head->tx - third->tx) < 1e-05) || !(ABS(head->tz - third->tz) < 1e-05)) {
        PRINTF(("WARNNING!! WARP PLAYER LOCATION!!\n"));
        func_8001C970(body, head);
        func_8001C970(third, head);
    }
    head->tx += task->Ppush_x;
    head->ty += task->Ppush_y;
    head->tz += task->Ppush_z;
    body->tx += task->Ppush_x;
    body->tz += task->Ppush_z;
    third->tx += task->Ppush_x;
    third->tz += task->Ppush_z;
    task->Ppush_x = 0.0f;
    task->Ppush_y = 0.0f;
    task->Ppush_z = 0.0f;
    if (task->Ppush_x != 0 || task->Ppush_y != 0 || task->Ppush_z != 0) {
        task->Ppushed = 1;
    } else {
        task->Ppushed = 0;
    }
    s_pl_move_floor_result = 0;
    g_pl_move_steer_mode = 0;
    g_pl_move_ground_hit = 0;
    if (camera->Cfreeze_player) {
        task->Pvel_x = task->Pvel_y = task->Pvel_z = 0.0f;
        task->Paccel_x = task->Paccel_y = task->Paccel_z = 0.0f;
        return 0;
    }
    s_pl_move_pad = &g_sys_real.player_controller[task->Pjoypad];
    s_pl_move_pad_copy = *s_pl_move_pad;
    heading = pl_move_walk(task, max_speed, speed);
    if (task->Pceiling_hit) {
        task->Pvel_x = task->Pvel_y = task->Pvel_z = task->Paccel_x = task->Paccel_y =
            task->Paccel_z = 0.0f;
        heading = ANGLE_NONE;
    }
    if (heading != ANGLE_NONE) {
        task->Pangle = heading;
    }
    if (task->Pcontrol->water_kind) {
        task->Pvel_x += GROUND_WORK(task->Pcontrol->water_task)->move.x;
        task->Pvel_y += GROUND_WORK(task->Pcontrol->water_task)->move.y;
        task->Pvel_z += GROUND_WORK(task->Pcontrol->water_task)->move.z;
    }
    if (0.0f < task->Pvertical_speed && task->Pground_normal.y < 0.0f) {
        task->Pvertical_speed = 0.0f;
    }
    g_pl_move_ground_kind = 0;
    s_pl_move_body_move.x = task->Pvel_x;
    s_pl_move_body_move.y = task->Pvel_y;
    s_pl_move_body_move.z = task->Pvel_z;
    pl_collision_probe_ground(task, &g_pl_move_head_move, &s_pl_move_body_move);
    if (task->Pmermaid && !g_pl_move_on_ground
        && (!g_pl_move_ground_hit || g_pl_move_ground_height < task->Pcontrol->water_height)) {
        check = g_pl_move_ground_height;
        hi = task->Pcontrol->water_height;
        PRINTF(("DEBUG WATER HI2 check [%f] hi [%f]\n", check, hi));
        task->Pvertical_speed = 0;
        task->Pground_normal.z = 0;
        task->Pground_normal.x = 0;
        g_pl_move_head_move.z = 0;
        g_pl_move_head_move.y = 0;
        g_pl_move_head_move.x = 0;
        s_pl_move_body_move.z = 0;
        s_pl_move_body_move.y = 0;
        s_pl_move_body_move.x = 0;
        g_pl_move_ground_hit_normal.x = 0;
        g_pl_move_ground_hit_normal.z = 0;
        task->Pcontrol->swim_speed = 0;
        pl_collision_probe_ground(task, &g_pl_move_head_move, &s_pl_move_body_move);
        if (task->Pjimen && !g_pl_move_ground_kind && 0.0f < g_pl_move_head_move.y) {
            g_pl_move_head_move.y = 0.0f;
        }
        task->Pground_normal.y = 1.0f;
        g_pl_move_ground_hit_normal.y = 1.0f;
        task->Pcontrol->swim_pitch = 0;
    }
    s_pl_move_floor_result = pl_move_find_floor(task, &s_pl_move_body_move, &g_pl_move_head_move);
    task->Pvel_x = g_pl_move_head_move.x;
    task->Pvel_y = g_pl_move_head_move.y;
    task->Pvel_z = g_pl_move_head_move.z;
    task->Pcontrol->raw_vel_x = s_pl_move_body_move.x;
    task->Pcontrol->raw_vel_y = s_pl_move_body_move.y;
    task->Pcontrol->raw_vel_z = s_pl_move_body_move.z;
#ifndef JAPAN_0
    if (g_pl_move_on_ground && !task->Pmermaid) {
        task->Pcontrol->velocity_length = sqrtf(g_pl_move_head_move.z * g_pl_move_head_move.z
                                                + g_pl_move_head_move.x * g_pl_move_head_move.x);
    } else
#endif
        if (g_pl_move_steer_mode == 0) {
        dist = sqrtf(g_pl_move_head_move.z * g_pl_move_head_move.z
                     + (g_pl_move_head_move.x * g_pl_move_head_move.x
                        + g_pl_move_head_move.y * g_pl_move_head_move.y));
        task->Pcontrol->velocity_length = dist;
#ifdef JAPAN_0
    } else if (g_pl_move_steer_mode == 1) {
#else
    } else if (g_pl_move_steer_mode == 1 && !(task->Pcontrol->slide_flags & 1)) {
#endif
        task->Pcontrol->velocity_length = task->Pvel_y;
        task->Pvel_x = 0;
        task->Pvel_z = 0;
    }
    if (g_pl_move_ground_kind || (g_pl_move_on_ground && !task->Pmermaid)) {
        task->Pground_normal.x = g_pl_move_ground_hit_normal.x;
        task->Pground_normal.y = g_pl_move_ground_hit_normal.y;
        task->Pground_normal.z = g_pl_move_ground_hit_normal.z;
    }
    if (g_pl_move_shove_kind
        || ((g_pl_move_ground_kind || g_pl_move_shove_kind) && task->Pvertical_speed <= 0.0f)) {
        task->Pvertical_speed = 0.0f;
    }
    if (!task->Pmermaid
        && (!(g_pl_move_ground_kind || g_pl_move_shove_kind) || 0.0f < task->Pvertical_speed)) {
        task->Pvertical_speed += task->Pcontrol->gravity;
        if (task->Pvertical_speed < -8.0f) {
            task->Pvertical_speed = -8.0f;
        }
    }
    if (g_pl_move_on_ground) {
        task->Pcontrol->slide_flags = 0;
        if ((task->Pcontrol->water_kind & 0x80) || 0.0f <= task->Pvertical_speed) {
            g_pl_move_on_ground |= 0x80;
        }
        if (!(g_pl_move_on_ground & 0x80) || head->sy * 40.0f < g_pl_move_ground_height) {
            if (!task->Pmermaid && task->Pvertical_speed < 0.0f) {
                task->Pvertical_speed *= 0.8;
            }
            if (!task->Pmermaid) {
                task->Pvertical_speed += task->Pcontrol->buoyancy;
            }
            if (2.0 < task->Pvertical_speed) {
                task->Pvertical_speed = 2.0f;
            }
            if (task->Pmermaid && task->Pcontrol->water_height <= 40.0f * head->sy) {
                task->Pvertical_speed = 0;
            }
            g_pl_move_on_ground &= ~0x80;
        } else {
            if (!g_pl_move_ground_kind) {
                wave = func_80003E10(g_sys_real.game_loops_count << 5);
                bob = wave * 7.0f;
                task->Pvertical_speed =
                    g_pl_init_player_head->sy * bob
                    + (g_pl_move_ground_height - 40.0f * g_pl_init_player_head->sy * 0.5);
            }
            g_pl_move_on_ground |= 0x80;
        }
        task->Pcontrol->water_task = g_pl_move_probe_ground_task;
    } else if (task->Pcontrol->water_kind && !g_pl_move_ground_kind) {
        task->Pvertical_speed *= 0.5;
    }
    task->Pcontrol->water_height = g_pl_move_ground_height;
    if (g_pl_move_wall_kind) {
        task->Pcontrol->held_dir.x = task->Pcontrol->held_dir.y = task->Pcontrol->held_dir.z = 0.0f;
    }
    if (g_pl_move_ground_hit) {
        atk_main_start(task, ATK_KIND_CROWN);
        atk_main_start(task, ATK_KIND_CROWN_RISE);
    }
    task->Pcontrol->water_kind = g_pl_move_on_ground;
    task->Pcontrol->water_result = g_pl_move_ground_hit;
    task->Pfloor_normal.x = g_pl_move_plane_normal_x;
    task->Pfloor_normal.y = g_pl_move_plane_normal_y;
    task->Pfloor_normal.z = g_pl_move_plane_normal_z;
    task->Pcontrol->contact_x = g_pl_move_plane_point_x;
    task->Pcontrol->contact_y = g_pl_move_plane_point_y;
    task->Pcontrol->contact_z = g_pl_move_plane_point_z;
    task->Pwall_normal_x = g_pl_move_wall_normal_x;
    task->Pwall_normal_y = g_pl_move_wall_normal_y;
    task->Pwall_normal_z = g_pl_move_wall_normal_z;
    task->Pcontrol->water_normal[0] = g_pl_move_ground_normal_x;
    task->Pcontrol->water_normal[1] = g_pl_move_ground_normal_y;
    task->Pcontrol->water_normal[2] = g_pl_move_ground_normal_z;
    if (!task->Pmermaid) {
        task->Pcontrol->swim_yaw = task->Pangle << 6;
        task->Pcontrol->swim_turn = 0;
        sin = func_80003F30(task->Pangle, &dir[0]);
        dir[2] = sin;
        dir[1] = 0.0f;
        func_8001D718((Vec3f *)dir, (Vec3f *)out, (Vec3f *)&task->Pground_normal.x);
        length = sqrtf(out[0] * out[0] + out[1] * out[1]);
        pitch = func_80003A94(-out[1], length);
        task->Pcontrol->swim_pitch = pitch;
    }
    task->Pwall_group = g_pl_move_wall_kind;
    task->Pwall_solid = g_pl_move_wall_model;
    task->Pcontrol->wall_task = g_pl_move_wall_task;
    task->Pjimen = g_pl_move_ground_kind;
    task->Pfloor_solid = g_pl_move_ground_model;
    task->Pcontrol->floor_task = g_pl_move_ground_task;
    task->Pceiling_hit = g_pl_move_shove_kind;
}

int pl_move_apply(Task *task)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    ObjSolid *body = (ObjSolid *)head->header.next;
    Task *camera;

    camera = task->Pcamera;
    if (camera->Cfreeze_player) {
        return 0;
    }
    head->tx += g_pl_move_head_move.x;
    head->ty += g_pl_move_head_move.y;
    head->tz += g_pl_move_head_move.z;
    body->tx += s_pl_move_body_move.x;
    body->ty += s_pl_move_body_move.y;
    body->tz += s_pl_move_body_move.z;
    s_pl_move_head_delta_x = g_pl_init_player_head->tx - s_pl_move_head_delta_x;
    s_pl_move_head_delta_z = g_pl_init_player_head->tz - s_pl_move_head_delta_z;
    if (task->Pcontrol->water_kind && !task->Pmermaid) {
        s_pl_move_head_delta_y = 0;
    } else {
        s_pl_move_head_delta_y = g_pl_init_player_head->ty - s_pl_move_head_delta_y;
    }
    CAMERA_SOLID_WORK(g_pl_init_camera_object)->player_dist =
        sqrtf(s_pl_move_head_delta_x * s_pl_move_head_delta_x
              + s_pl_move_head_delta_y * s_pl_move_head_delta_y
              + s_pl_move_head_delta_z * s_pl_move_head_delta_z);
    switch (task->Pcontrol->up_mode) {
        case 0:
            task->Pcontrol->up.z = 0.0f;
            task->Pcontrol->up.x = task->Pcontrol->up.z;
            task->Pcontrol->up.y = 1.0f;
            break;
        case 1:
            func_8001D230(&task->Pcontrol->up, 0.0f, 1.0f, 0.0f, 3);
            break;
        case 2:
            func_8001D230(&task->Pcontrol->up, task->Pground_normal.x, task->Pground_normal.y,
                          task->Pground_normal.z, 1);
            break;
        case 3:
            task->Pcontrol->up.x = task->Pground_normal.x;
            task->Pcontrol->up.y = task->Pground_normal.y;
            task->Pcontrol->up.z = task->Pground_normal.z;
            break;
        case 4:
            break;
    }
    func_8001DB04(&body->rx, &task->Pcontrol->up.x, 0, task->Pangle, 0);
    func_8001DB04(&head->rx, &task->Pcontrol->up.x, 0, task->Pangle, 0);
    pl_move_place_shadow(task);
    return 1;
}

unsigned short pl_move_walk(Task *task, float max_speed, float speed)
{
    unsigned short heading;
    unsigned short angle;
    unsigned short diff;
    unsigned short prev_heading;
    float length;
    int pad1;
    Vec3f saved;
    Vec3f flat;
    float flat_length;
    float out[3];
    Vec3f local;
    int pad2[3];
    float fall_length;
    int pad3;
    float accel_length;
    float fall_y;
    float value;
    float scale;
    float stick;
    float ratio;
    int pad4;
    float press;
    unsigned short slope_angle;
    unsigned short grip_angle;
    float slope;
    float grip;
    int pad5;
    float friction;
    int pad6[3];
    float accel_y;
    int pad7[3];
    float damp;

    task->Paccel_x = 0;
    task->Paccel_y = 0;
    task->Paccel_z = 0;
    task->Pcontrol->input_angle = ANGLE_NONE;
    if (task->Pmermaid) {
        return pl_move_swim_steer(task, &task->Pvel_x);
    }
    if (task->Pcontrol->slide_flags & 1) {
        speed = s_pl_move_pad->stick_magnitude;
        max_speed = 4.0f;
    }
    heading = pl_move_read_stick(task, speed);
    switch (task->Pjimen) {
        case 0x95:
        case 0x9A:
            slope_angle = 0x100;
            grip_angle = 0x50;
            friction = 0.3f;
            friction *= 1.0;
            break;
        case 0x99:
            slope_angle = 0x60;
            grip_angle = 0x50;
            friction = 0.3f;
            friction *= 0.7;
            break;
        case 0x94:
            slope_angle = 0x90;
            grip_angle = 0x50;
            friction = 0.3f;
            friction *= 1.2;
            break;
        case 0x8E:
            slope_angle = 0x40;
            grip_angle = 0x30;
            friction = 0.3f;
            friction *= 0.5;
            break;
        case 0x9F:
        default:
            slope_angle = 0x70;
            grip_angle = 0x50;
            friction = 0.3f;
            friction *= 1.0;
            break;
    }
    slope = func_80003EA0(slope_angle);
    grip = func_80003EA0(grip_angle);
    if (task->Pcontrol->water_kind
        && (!(task->Pcontrol->water_kind & 0x80)
            || g_pl_init_player_head->sy * 40.0f < task->Pcontrol->water_height)) {
        task->Pvel_x = task->Pvel_z = task->Paccel_x = task->Paccel_z = 0.f;
    }
    accel_length = 0.0f;
    prev_heading = 0;
    if ((!task->Pcontrol->water_kind && task->Pjimen && task->Pvertical_speed <= 0.0f)
        || (task->Pcontrol->forced_move & 2)) {
        if (task->Pground_normal.y < 0.260794117) {
            task->Pvel_x = task->Pvel_y = task->Pvel_z = 0.f;
        } else {
            out[0] = task->Pvel_x;
            out[1] = task->Pvel_y;
            out[2] = task->Pvel_z;
            func_8001D394((Vec3f *)out);
            func_8001D898((Vec3f *)out, &local, &task->Pground_normal);
            if (0.95 < local.y) {
                task->Pvel_x = task->Pvel_y = task->Pvel_z = 0.0f;
            } else {
                local.y = 0.0f;
                func_8001D394(&local);
                func_8001D718(&local, (Vec3f *)&task->Pvel_x, &task->Pground_normal);
                task->Pvel_x *= task->Pcontrol->velocity_length;
                task->Pvel_y *= task->Pcontrol->velocity_length;
                task->Pvel_z *= task->Pcontrol->velocity_length;
            }
        }
        if (task->Pcontrol->water_result || task->Pjimen == 0x9A || task->Pjimen == 0x95
            || task->Pjimen == 0x81
            || grip < (task->Pground_normal.y < 0.0f ? -task->Pground_normal.y
                                                     : task->Pground_normal.y)) {
            task->Pcontrol->slide_flags |= 2;
        } else {
            task->Pcontrol->slide_flags &= ~2;
        }
        if (!(task->Pcontrol->slide_flags & 1)) {
            if (task->Pcontrol->slide_flags == 0 && 0.0001 < task->Pcontrol->velocity_length
                && (task->Pcontrol->contact_flags & 0x1F) != 0x1F) {
                func_8001D898((Vec3f *)&task->Pvel_x, &local, &task->Pground_normal);
                local.y = 0.0f;
                if (func_8001D394(&local)) {
                    func_8001D718(&local, (Vec3f *)out, &task->Pground_normal);
                    if (out[1] < -func_80003E10(slope_angle)) {
                        task->Pcontrol->slide_flags |= 1;
                    }
                }
            }
        } else {
            accel_length =
                sqrtf(task->Paccel_z * task->Paccel_z
                      + (task->Paccel_x * task->Paccel_x + task->Paccel_y * task->Paccel_y));
            prev_heading = heading;
            task->Paccel_x = task->Paccel_y = task->Paccel_z = 0.f;
        }
        accel_y = task->Paccel_y;
        // clang-format off
        out[0] = out[2] = 0.f; out[1] = -3.8f;
        // clang-format on
        func_8001D898((Vec3f *)out, &local, &task->Pground_normal);
        fall_y = local.y;
        local.y = 0.0f;
        ratio = fall_y / -3.8;
        fall_length = sqrtf(local.z * local.z + local.x * local.x);
        func_8001D718(&local, (Vec3f *)out, &task->Pground_normal);
        if (ABS(fall_length) < 1e-05) {
            scale = 0.0f;
        } else {
            scale = (friction * fall_y + fall_length) / fall_length;
            if (scale < 0.0f) {
                scale = 0.0f;
            }
        }
        if (task->Pjimen == 0x9A || task->Pjimen == 0x95) {
            ratio = 1.0f;
            scale = 0.0f;
        }
        task->Paccel_x = out[0] * scale + task->Paccel_x * ratio;
        task->Paccel_y = out[1] * scale + task->Paccel_y * ratio;
        task->Paccel_z = out[2] * scale + task->Paccel_z * ratio;
        length = sqrtf(task->Pvel_z * task->Pvel_z
                       + (task->Pvel_x * task->Pvel_x + task->Pvel_y * task->Pvel_y));
        if (!(task->Pcontrol->slide_flags & 1) || (task->Pcontrol->slide_flags & 2)) {
            if (length <= 0.03) {
                task->Pvel_x = task->Pvel_y = task->Pvel_z = 0.f;
                if (task->Pcontrol->slide_flags & 1) {
                    task->Pcontrol->slide_flags |= 8;
                }
            } else {
                func_8001D898((Vec3f *)&task->Paccel_x, &local, &task->Pground_normal);
                press = (local.y + fall_y) / -3.8;
                if (task->Pcontrol->slide_flags & 2) {
                    damp = 1.0f;
                } else {
                    stick = (task->Pcontrol->forced_move & 2)
                              ? task->Pcontrol->forced_speed
                              : g_sys_real.player_controller[0].stick_magnitude;
                    damp = 1.0 - stick / 0.6;
                    if (0.1 < sqrtf(local.z * local.z + local.x * local.x)) {
                        func_8001D898((Vec3f *)&task->Pvel_x, &flat, &task->Pground_normal);
                        if (((func_800040A8(flat.x, flat.z) - func_800040A8(local.x, local.z)
                              + 0x40)
                             & ANGLE_MASK)
                            > 0x80) {
                            task->Pvel_x = task->Pvel_y = task->Pvel_z = 0.0f;
                            damp = 1.0f;
                        }
                    }
                }
                if (damp < 0.0) {
                    damp = 0;
                }
                scale = (length - damp * friction * press) / length;
                if (((task->Pjimen == 0x9A || task->Pjimen == 0x95)
                     && (g_sys_real.player_controller[0].stick_magnitude < 0.1
                         || ((g_pl_init_player->Pcontrol->forced_move & 2)
                             && g_pl_init_player->Pcontrol->forced_speed < 0.1)))
                    || scale < 0.0f) {
                    scale = 0.0f;
                }
                if (1.0f < scale) {
                    scale = 1.0f;
                }
                task->Pvel_x *= scale;
                task->Pvel_y *= scale;
                task->Pvel_z *= scale;
            }
        }
        task->Pvel_x += task->Paccel_x;
        task->Pvel_z += task->Paccel_z;
        task->Pvel_y += task->Paccel_y;
        length = sqrtf(task->Pvel_z * task->Pvel_z
                       + (task->Pvel_x * task->Pvel_x + task->Pvel_y * task->Pvel_y));
        if (max_speed < length) {
            length = max_speed / length;
            task->Pvel_x *= length;
            task->Pvel_z *= length;
            task->Pvel_y *= length;
        }
        if (task->Pcontrol->slide_flags == 0
            && ((task->Pcontrol->contact_flags & 0x1F) != 0x1F
                || pl_interact_ebisumaru_magic_on(task))
            && (task->Pcontrol->contact_flags & 0x1F) != 0x1F && 0.0f <= accel_y
            && task->Pvel_y < 0.0f && task->Paccel_y < -0.05) {
            task->Pcontrol->slide_flags |= 1;
        }
        if ((task->Pcontrol->slide_flags & 1) && (task->Pcontrol->slide_flags & 2)
            && !(task->Pcontrol->slide_flags & 8) && length < 0.5) {
            task->Pcontrol->slide_flags |= 4;
        } else {
            task->Pcontrol->slide_flags &= ~4;
        }
        if (task->Pcontrol->slide_flags & 8) {
            task->Pvel_x = task->Pvel_y = task->Pvel_z = 0.f;
            heading = ANGLE_NONE;
        }
    } else {
        task->Pcontrol->slide_flags &= ~2;
        if (task->Paccel_y < 0.f) {
            saved.x = task->Pground_normal.x;
            saved.y = task->Pground_normal.y;
            saved.z = task->Pground_normal.z;
            task->Pground_normal.x = 0.0f;
            task->Pground_normal.y = 1.0f;
            task->Pground_normal.z = 0.0f;
            heading = pl_move_read_stick(task, speed);
            task->Pground_normal.x = saved.x;
            task->Pground_normal.y = saved.y;
            task->Pground_normal.z = saved.z;
        }
        if (!((task->Pcontrol->velocity_length < 0.0f ? -task->Pcontrol->velocity_length
                                                      : task->Pcontrol->velocity_length)
              < 1e-05)
            && !(task->Pcontrol->slide_flags & 1)) {
            if (task->Pcontrol->velocity_length <= 0.3f) {
                task->Pvel_x = task->Pvel_z = 0.0f;
            } else {
                func_8001D898((Vec3f *)&task->Paccel_x, &local, &task->Pground_normal);
                stick = (task->Pcontrol->forced_move & 2)
                          ? task->Pcontrol->forced_speed
                          : g_sys_real.player_controller[0].stick_magnitude;
                damp = 1.0 - stick / 0.6;
                if (0.1 < sqrtf(local.z * local.z + local.x * local.x)) {
                    func_8001D898((Vec3f *)&task->Pvel_x, &flat, &task->Pground_normal);
                    if (((func_800040A8(flat.x, flat.z) - func_800040A8(local.x, local.z) + 0x40)
                         & ANGLE_MASK)
                        > 0x80) {
                        task->Pvel_x = task->Pvel_y = task->Pvel_z = 0.0f;
                        damp = 1.0f;
                    }
                }
                if (damp < 0.0) {
                    damp = 0.0f;
                }
                scale = (task->Pcontrol->velocity_length - damp * friction)
                      / task->Pcontrol->velocity_length;
                if (scale < 0.0f) {
                    scale = 0.0f;
                }
                task->Pvel_x *= scale;
                task->Pvel_z *= scale;
            }
        }
        task->Pvel_x += task->Paccel_x;
        task->Pvel_z += task->Paccel_z;
        length = sqrtf(task->Pvel_z * task->Pvel_z + task->Pvel_x * task->Pvel_x);
        if (max_speed < length) {
            length = max_speed / length;
            task->Pvel_x *= length;
            task->Pvel_z *= length;
        }
    }
    task->Pvel_y = 0.0f;
    if (task->Pcontrol->unk_19 & 2) {
        func_8001D898((Vec3f *)&task->Pwall_normal_x, &local, &task->Pground_normal);
        if (ABS(value = sqrtf(local.z * local.z + local.x * local.x)) < 1e-05) {
            local.x = 0.0f;
            local.y = 3.1f;
            local.z = 0.0f;
            func_8001D718(&local, (Vec3f *)out, (Vec3f *)&task->Pwall_normal_x);
        } else {
            value = 3.1 / value;
            local.x *= value;
            local.z *= value;
            local.y = 0.0f;
            func_8001D718(&local, (Vec3f *)out, &task->Pground_normal);
        }
        task->Pvel_x += out[0];
        task->Pvel_y += out[1];
        task->Pvel_z += out[2];
    }
    task->Pcontrol->unk_19 = 0;
    if (task->Pcontrol->slide_flags & 1) {
        heading = task->Pangle;
        if (0.03 <= length) {
            func_8001D898((Vec3f *)&task->Pvel_x, &flat, &task->Pground_normal);
            flat_length = sqrtf(flat.z * flat.z + flat.x * flat.x);
            angle = func_800040A8(flat.x, flat.z);
            prev_heading -= angle;
            accel_length = func_80003E10(prev_heading) * accel_length;
            angle += (unsigned short)(int)(32.0f * accel_length);
            flat.x = func_80003E10(angle) * flat_length;
            flat.z = func_80003EA0(angle) * flat_length;
            func_8001D718(&flat, (Vec3f *)&task->Pvel_x, &task->Pground_normal);
        } else {
            angle = heading;
        }
        diff = (heading - angle) & ANGLE_MASK;
        if (((diff + 8) & 0x1FF) < 0x10) {
            if ((diff + 0x100) & 0x200) {
                heading = (angle + ANGLE_HALF) & ANGLE_MASK;
            } else {
                heading = angle;
            }
        } else if (diff & 0x100) {
            heading = (heading + 8) & ANGLE_MASK;
        } else {
            heading = (heading - 8) & ANGLE_MASK;
        }
    }
    return heading;
}

int pl_move_read_stick(Task *task, float speed)
{
    Task *camera = task->Pcamera;
    Controller *pad;
    float dir_x;
    float dir_y;

    task->Paccel_x = 0.0f;
    task->Paccel_y = 0.0f;
    task->Paccel_z = 0.0f;
    if (camera->Cflags & 2) {
        return ANGLE_NONE;
    }
    pad = s_pl_move_pad;
    if (pad->stick_magnitude == 0.0f && !(task->Pcontrol->forced_move & 1)) {
        g_pl_init_camera_task->Cswing_away = 0;
        task->Pcontrol->held_dir_frames = 0;
        return ANGLE_NONE;
    }
    dir_x = -pad->stick_x;
    dir_y = pad->stick_y;
    if (pad->stick_magnitude != 0.0f) {
        dir_x /= pad->stick_magnitude;
        dir_y /= pad->stick_magnitude;
    }
    if (speed != 0.0f) {
        return pl_move_by_view(task, &task->Paccel_x, dir_x, dir_y, speed);
    }
    return ANGLE_NONE;
}

int pl_move_by_view(Task *task, float *move, float dir_x, float dir_y, float speed)
{
    Task *camera = task->Pcamera;
    ObjSolid *obj = (ObjSolid *)camera->obj_head;
    AnimeCamera *key = (AnimeCamera *)(obj->AModel & ANIME_REF_MASK);
    Vec3f *view = &task->Pcontrol->held_dir;
    unsigned char timer;
    Vec3f front;
    float local[3];
    float cos;
    Vec3f dir;
    float length;
    unsigned short angle;
    unsigned short stick_angle;
    float sin;

    dir.x = key->eye.x - key->at.x;
    dir.y = key->eye.y - key->at.y;
    dir.z = key->eye.z - key->at.z;
    stick_angle = func_800040A8(s_pl_move_pad->stick_y, s_pl_move_pad->stick_x);
    func_8001D394(&dir);
    func_8001D460(view, (Vec3f *)local, &dir);
    if (g_pl_init_camera_task->Cswing_away != 0) {
        task->Pcontrol->held_dir_frames = 79;
    }
    timer = task->Pcontrol->held_dir_frames;
    if (timer == 0 || (view->x == 0.0f && view->z == 0.0f) || (local[0] == 0.0f && local[1] == 0.0f)
        || s_pl_move_pad->stick_magnitude < 0.3
        || ((task->Pcontrol->held_stick_angle - stick_angle + 5) & ANGLE_MASK) > 10) {
        view->x = dir.x;
        view->y = dir.y;
        view->z = dir.z;
        task->Pcontrol->held_stick_angle = stick_angle;
        task->Pcontrol->held_dir_frames = 0;
    } else {
        length = sqrtf(local[0] * local[0] + local[1] * local[1]);
        if (task->Pcontrol->held_dir_frames < 35
            && !(((length < 0.0f) ? -length : length) < 1e-05)) {
            angle = (float)func_80003A94(length, local[2]) * (task->Pcontrol->held_dir_frames - 1)
                  / task->Pcontrol->held_dir_frames;
            sin = func_80003CC8(angle);
            length = sin / length;
            local[0] *= length;
            local[1] *= length;
            cos = func_80003D28(angle);
            local[2] = cos;
            func_8001D5B8((Vec3f *)local, view, &dir);
            func_8001D394(view);
        }
        task->Pcontrol->held_dir_frames--;
    }
    front.x = view->x;
    front.y = view->y;
    front.z = view->z;
    return pl_move_stick_heading(task, move, &task->Pground_normal, view, &front, dir_x, dir_y,
                                 speed);
}

int pl_move_stick_heading(Task *task, float *move, Vec3f *up, Vec3f *view, Vec3f *front,
                          float dir_x, float dir_y, float speed)
{
    Vec3f view_local;
    float view_length;
    float front_length;
    int front_angle;
    Vec3f front_local;
    float local[3];
    float cos;
    float sin;
    int view_angle;
    int stick_angle;
    int angle;
    float hold_sin;
    unsigned short heading;

    func_8001D394(up);
    stick_angle = func_800040A8(-dir_x, dir_y);
    func_8001D898(front, &view_local, up);
    view_length = sqrtf(view_local.z * view_local.z + view_local.x * view_local.x);
    if (!(ABS(view_length) < 1e-05)) {
        view_angle = func_800040A8(-view_local.x, view_local.z);
        if (func_8001D460(up, &front_local, view)) {
            front_length = sqrtf(front_local.y * front_local.y + front_local.x * front_local.x);
            if (!(ABS(front_length) < 1e-05)) {
                front_angle = func_800040A8(front_local.x, front_local.y);
                angle = -(stick_angle + view_angle - front_angle);
            } else {
                angle = -(stick_angle + view_angle);
            }
        } else {
            angle = -(stick_angle + view_angle);
        }
    } else {
        angle = -stick_angle;
    }
    angle &= ANGLE_MASK;
    sin = func_80003F30(angle, &cos);
    local[0] = sin * speed;
    local[2] = cos * speed;
    local[1] = 0;
    if (dir_x == 0 && dir_y == 0) {
        angle = ANGLE_NONE;
    }
    task->Pcontrol->input_angle = angle;
    if (task->Pcontrol->forced_move & 1) {
        hold_sin = func_80003F30(task->Pcontrol->forced_angle, &cos);
        local[0] = task->Pcontrol->forced_speed * hold_sin;
        local[2] = task->Pcontrol->forced_speed * cos;
        angle =
            (task->Pcontrol->forced_angle & ANGLE_NONE) ? ANGLE_NONE : task->Pcontrol->forced_angle;
    }
    heading = angle;
    func_8001D718((Vec3f *)local, (Vec3f *)move, up);
    return heading;
}

unsigned short pl_move_swim_steer(Task *task, float *vel)
{
    float facing[3];
    float sin;
    float cos;
    unsigned short turn = (int)(s_pl_move_pad->stick_x * 96.0f);
    unsigned short pitch;
    unsigned short angle;

    if (!turn || (!task->Pcontrol->swim_turn && ((task->Pcontrol->swim_turn & ~turn) & 0x8000))) {
        task->Pcontrol->swim_turn = 0;
    } else {
        task->Pcontrol->swim_turn += turn;
    }
    if ((short)task->Pcontrol->swim_turn > 720) {
        task->Pcontrol->swim_turn = 720;
    }
    if ((short)task->Pcontrol->swim_turn < -720) {
        task->Pcontrol->swim_turn = -720;
    }
    task->Pcontrol->swim_yaw += task->Pcontrol->swim_turn;
    vel[0] = func_80003CC8(task->Pcontrol->swim_yaw);
    vel[2] = func_80003D28(task->Pcontrol->swim_yaw);
    vel[1] = 0.0f;
    pitch = (int)(s_pl_move_pad->stick_y * -23893.334f);
    angle =
        ((task->Pcontrol->water_height < 10.0f) ? 0x800 : 0) + pitch - task->Pcontrol->swim_pitch;
    if ((short)angle > 0x300) {
        angle = 0x300;
    }
    if ((short)angle < -0x300) {
        angle = -0x300;
    }
    task->Pcontrol->swim_pitch += angle;
    if ((short)task->Pcontrol->swim_pitch > 0x3800) {
        task->Pcontrol->swim_pitch = 0x3800;
    }
    if ((short)task->Pcontrol->swim_pitch < -0x3800) {
        task->Pcontrol->swim_pitch = -0x3800;
    }
    sin = func_80003D88(task->Pcontrol->swim_pitch, &cos);
    task->Pground_normal.x = vel[0] * sin;
    task->Pground_normal.z = vel[2] * sin;
    task->Pground_normal.y = cos;
    func_8001D394(&task->Pground_normal);
    vel[0] *= cos;
    vel[2] *= cos;
    vel[1] = -sin;
    func_8001D394((Vec3f *)vel);
    vel[0] *= task->Pcontrol->swim_speed;
    vel[1] *= task->Pcontrol->swim_speed;
    vel[2] *= task->Pcontrol->swim_speed;
    task->Pcontrol->swim_speed *= 0.9;
    task->Pcontrol->up_mode = 4;
    if (task->Pcontrol->swim_speed < 0.1f) {
        task->Pcontrol->swim_speed = 0.0f;
        task->Pcontrol->swim_pitch = 0;
        task->Pground_normal.x = 0.0f;
        task->Pground_normal.z = 0.0f;
        task->Pground_normal.y = 1.0f;
    }
    facing[0] = func_80003CC8(task->Pcontrol->swim_yaw);
    facing[2] = func_80003D28(task->Pcontrol->swim_yaw);
    facing[1] = 0.0f;
    sin = func_80003D88((int)((short)task->Pcontrol->swim_pitch * 10240.0f / 14336.0f), &cos);
    task->Pcontrol->up.x = facing[0] * sin;
    task->Pcontrol->up.z = facing[2] * sin;
    task->Pcontrol->up.y = cos;
    func_8001D394(&task->Pcontrol->up);
    return (task->Pcontrol->swim_yaw >> 6) & ANGLE_MASK;
}

unsigned short pl_move_find_floor(Task *task, Vec3f *out, Vec3f *move)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    ObjSolid *base = (ObjSolid *)model->header.next;
    float x;
    float y;
    float z;
    float bottom;
    float limit;
    ColHit water;
    ColHit ray;
    unsigned short grounded = 1;
    float down = model->sy * -30.0f;
    float across;
    float d;
    float a;
    float surface;
    x = move->x + model->tx;
    y = move->y + model->ty;
    z = move->z + model->tz;
    if (task->Pcontrol->water_kind != 0 && task->Pmermaid == 0) {
        y = (task->Pcontrol->body_height - 40.0f) * model->sy + y;
    }
    if (task->Pmermaid == 0 && g_pl_move_ground_kind == 0
        && (task->Pstate < PLAYER_STATE_LADDER_CLIMB_UP
            || task->Pstate >= PLAYER_STATE_LADDER_CLIMB_ONTO_TOP_START)) {
        if (!(ABS(task->Pfloor_normal.y) < 1e-05) || g_pl_move_on_ground != 0) {
            a = task->Pfloor_normal.z;
            d = task->Pcontrol->contact_z * a
              + (task->Pfloor_normal.x * task->Pcontrol->contact_x
                 + task->Pfloor_normal.y * task->Pcontrol->contact_y);
            bottom = -((x * task->Pfloor_normal.x + z * a) - d) / (*task).Pfloor_normal.y;
            across = sqrtf(move->z * move->z + move->x * move->x);

            limit = func_80004058(0x3D0) * across;
            limit = base->ty + limit;
            if (bottom < limit) {
                bottom = limit;
            }
            bottom += down;
        } else {
            bottom = model->ty;
            bottom += down;
        }
        if (y < bottom) {
            bottom = y;
        }
        y += 2.1;
        ray = func_8002C9D4(x, y, z, 0, -1.0f, 0, y - bottom);
        water = func_80032850(x, bottom, z);
        if (water.result == COL_HIT) {
            surface =
                (bottom + water.hit_y) - ((float)task->Pcontrol->body_height - 20.0) * model->sy;
            if (ray.result != COL_HIT || y + ray.hit_y < surface) {
                ray.result = COL_HIT;
                ray.normal_z = 0.0f;
                ray.normal_x = 0.0f;
                ray.hit_z = 0.0f;
                ray.hit_x = 0.0f;
                ray.normal_y = 1.0f;
                ray.hit_y = surface - y;
            }
        }
        if (ray.result == COL_HIT && -(y - bottom) < ray.hit_y) {
            a = g_pl_move_plane_normal_x * g_pl_move_plane_point_x
              + g_pl_move_plane_normal_y * g_pl_move_plane_point_y
              + g_pl_move_plane_normal_z * g_pl_move_plane_point_z;
            bottom = y + ray.hit_y;
            surface = ray.normal_x * x + ray.normal_y * bottom + ray.normal_z * z;
            if (!(ABS(a - surface) < 1e-05)) {
                g_pl_move_plane_normal_x = ray.normal_x;
                g_pl_move_plane_normal_y = ray.normal_y;
                g_pl_move_plane_normal_z = ray.normal_z;
                g_pl_move_plane_point_x = x + ray.hit_x;
                g_pl_move_plane_point_y = y + ray.hit_y;
                g_pl_move_plane_point_z = z + ray.hit_z;
            }
            y += ray.hit_y;
        } else {
            y = bottom - down;
            grounded = 0;
        }
    }
    out->x = x - base->tx;
    out->y = y - base->ty;
    out->z = z - base->tz;
    if (task->Pmermaid == 0 && out->y > 6.0f) {
        out->y = 6.0f;
    }
    return grounded;
}

unsigned char pl_move_place_shadow(Task *task)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    ObjSolid *body;
    ObjSolid *shadow;
    float x;
    float y;
    float z;
    ColHit ray;
    Vec3f normal;
    float shrink;
    unsigned char hidden;

    body = (ObjSolid *)head->header.next;
    shadow = (ObjSolid *)body->header.next;
    y = body->ty;
    x = body->tx;
    z = body->tz;
    y += 10.0f;
    hidden = shadow->hidden;
    shadow->hidden = 1;
    ray = func_8002A718(x, y, z);
    if (ray.result == COL_HIT) {
        normal.x = ray.normal_x;
        normal.y = ray.normal_y;
        normal.z = ray.normal_z;
        shadow->tx = ray.hit_x + x;
        shadow->ty = ray.hit_y + y;
        shadow->tz = ray.hit_z + z;
        shrink = (head->ty - shadow->ty) * 0.007;
        if (0.7 < shrink) {
            shrink = 0.7f;
        }
        shadow->sx = shadow->sz = (1.0f - shrink) * head->sx;
        shadow->sy = 0.0001f;
        func_8001D394(&normal);
        func_8001DB04(&shadow->rx, &normal.x, 0, task->Pangle, 0);
        shadow->hidden = hidden;
    } else {
        shadow->tx = x;
        shadow->ty = y;
        shadow->tz = z;
    }
    return shadow->hidden;
}

int pl_move_dir_to_point(Task *task, float x, float y, float z)
{
    return func_8001D14C((ObjSolid *)task->obj_head, &task->Pground_normal, x, y, z);
}

unsigned short pl_move_angle_to_point(Task *task, float x, float y, float z, float *sin_out,
                                      float *cos_out)
{
    Obj *head = task->obj_head;
    ObjSolid *obj = (ObjSolid *)head->next;
    Vec3f view;
    Vec3f local;
    Vec3f up;
    Vec3f up_view;
    Vec3f diff;
    Vec3f dir;
    int yaw;
    float dist;
    int angle;
    int pitch;
    float up_dist;

    up.x = task->Pground_normal.x;
    up.y = task->Pground_normal.x;
    up.z = task->Pground_normal.x;
    func_8001D394(&up);
    view.x = g_cam_main_camera[0].eye.x - g_cam_main_camera[0].at.x;
    view.y = g_cam_main_camera[0].eye.y - g_cam_main_camera[0].at.y;
    view.z = g_cam_main_camera[0].eye.z - g_cam_main_camera[0].at.z;
    func_8001D394(&view);
    yaw = 0;
    func_8001D898(&view, &local, &task->Pground_normal);
    dist = sqrtf(local.z * local.z + local.x * local.x);
    if (!((dist < 0.0f ? -dist : dist) < 0.00001)) {
        yaw = func_800040A8(-local.x, local.z);
    }
    pitch = 0;
    if (func_8001D460(&up, &up_view, &view)) {
        up_dist = sqrtf(up_view.y * up_view.y + up_view.x * up_view.x);
        if (!((up_dist < 0.0f ? -up_dist : up_dist) < 0.00001)) {
            pitch = func_800040A8(up_view.x, up_view.y);
        }
    }
    diff.x = x - obj->tx;
    diff.y = y - obj->ty;
    diff.z = z - obj->tz;
    func_8001D898(&diff, &dir, &task->Pground_normal);
    angle = func_800040A8(dir.x, dir.z);
    *sin_out = func_80003F30((yaw + pitch - angle) & ANGLE_MASK, cos_out);
    return angle;
}

void pl_move_steer_to_point(Task *task, float x, float y, float z, float magnitude)
{
    float sin;
    float cos;

    task->Pangle = pl_move_angle_to_point(task, x, y, z, &sin, &cos);
    g_sys_real.player_input_locked |= 1;
    g_sys_real.player_controller[task->Pjoypad].stick_magnitude = magnitude;
    g_sys_real.player_controller[task->Pjoypad].stick_x = magnitude * cos;
    g_sys_real.player_controller[task->Pjoypad].stick_y = magnitude * sin;
}

float pl_move_push_toward(Task *task, float x, float y, float z, float speed)
{
    Obj *head = task->obj_head;
    ObjSolid *obj = (ObjSolid *)head->next;
    int angle;
    float dist;
    Vec3f to;
    Vec3f diff;
    Vec3f local;
    float local_x;
    float local_z;

    to.x = x;
    to.y = y;
    to.z = z;
    diff.x = to.x - obj->tx;
    diff.y = to.y - obj->ty;
    diff.z = to.z - obj->tz;
    func_8001D898(&diff, &local, &task->Pground_normal);
    local_x = local.x;
    local_z = local.z;
    angle = func_800040A8(local_x, local_z);
    local.y = 0.0f;
    task->Pcontrol->forced_move = 1;
    dist = sqrtf(local.z * local.z + local.x * local.x);
    if (dist != 0.0f) {
        task->Pcontrol->forced_angle = angle;
        task->Pcontrol->forced_speed = speed;
    } else {
        task->Pcontrol->forced_angle = ANGLE_NONE;
        task->Pcontrol->forced_speed = 0.0f;
    }
    g_sys_real.player_controller[task->Pjoypad].stick_magnitude = task->Pcontrol->forced_speed;
    return dist;
}
