#include "douchu/cam_mode.h"
#include "common.h"
#include "douchu/pl_init.h"
#include "douchu/cam_main.h"
#include "douchu/cam_update.h"
#include "douchu/cam_look.h"
#include "douchu/pl_main.h"
#include "sys/gfx_util.h"
#include "sys/math.h"
#include "sys/ride_floor.h"
#include "sys/sys.h"
#include "sys/vram.h"
#include "sys/xvram.h"
#include "unk.h"

#pragma intrinsic(sqrtf)

#ifdef JAPAN_0
void cam_mode_key_pitch(Task *, AnimeCamera *, unsigned short, unsigned short);
#else
unsigned char cam_mode_key_pitch(Task *, AnimeCamera *, unsigned short, unsigned short);
#endif

int cam_mode_key_shift(Task *, AnimeCamera *, Vec3f *, Vec3f *, unsigned short);
signed char cam_mode_clip_to_cone(AnimeCamera *, Vec3f *);
int cam_mode_joy_cam_settle(Task *, AnimeCamera *);
void cam_mode_move_to_point(Task *, AnimeCamera *, Vec3f *);
void cam_mode_limit_pitch(Task *, AnimeCamera *);
unsigned char cam_mode_key_tou_angle(Task *, AnimeCamera *);
unsigned short cam_mode_heikou_turn(Task *, AnimeCamera *);
void cam_mode_key_turn_blend(Task *, AnimeCamera *, unsigned short, unsigned short);
unsigned char cam_mode_key_turn_yaw(Task *, AnimeCamera *, unsigned short, unsigned short,
                                    unsigned short);
void cam_mode_key_pitch_follow(Task *, AnimeCamera *);
void cam_mode_key_take_copy(Task *, AnimeCamera *, AnimeCamera *);
signed char cam_mode_wall_between(Task *, AnimeCamera *);

// clang-format off

// <<<<< bss >>>>>
Vec3f          g_cam_mode_view_dir;
Vec3f          g_cam_mode_eye_offset;
float          g_cam_mode_eye_dist;
float          g_cam_mode_eye_ground_dist;
unsigned short g_cam_mode_eye_pitch;
unsigned short g_cam_mode_eye_yaw;
unsigned short g_cam_mode_point_yaw;
float          g_cam_mode_point_dist;
unsigned short g_cam_mode_key_yaw;
unsigned short g_cam_mode_key_point_yaw;
float          g_cam_mode_player_move;
float          s_cam_mode_near_limit;
unsigned short g_cam_mode_no_wall_probe;
unsigned short s_cam_mode_heikou_turned;
unsigned short s_cam_mode_pitch_no_return;
unsigned short s_cam_mode_pitch_floor;

// clang-format on

void cam_mode_key_move(Task *task, AnimeCamera *key)
{
    AnimeCamera from = *key;

    cam_mode_view_refresh(key);
    s_cam_mode_near_limit = g_cam_main_camera[0].near * 70.0f / 35.0f;
    cam_mode_limit_pitch(task, &from);
    if (task->exec[1] == cam_mode_update_g_tou || task->exec[1] == cam_mode_update_tou) {
        cam_mode_key_tou_angle(task, &from);
    }
    if (g_pl_init_player->Pvel_z * g_pl_init_player->Pvel_z
            + g_pl_init_player->Pvel_x * g_pl_init_player->Pvel_x
        > 0.1) {
        task->Cblocked_sides = 0;
    }
    s_cam_mode_heikou_turned = cam_mode_heikou_turn(task, &from);
    cam_mode_key_take_copy(task, key, &from);
}

void cam_mode_view_refresh(AnimeCamera *key)
{
    float diff;

    diff = key->eye.x - key->at.x;
    g_cam_mode_view_dir.x = diff;
    g_cam_mode_eye_offset.x = diff;
    diff = key->eye.y - key->at.y;
    g_cam_mode_eye_offset.y = diff;
    g_cam_mode_view_dir.y = diff;
    diff = key->eye.z - key->at.z;
    g_cam_mode_eye_offset.z = diff;
    g_cam_mode_view_dir.z = diff;
    g_cam_mode_eye_dist = sqrtf(g_cam_mode_eye_offset.z * g_cam_mode_eye_offset.z
                                + (g_cam_mode_eye_offset.x * g_cam_mode_eye_offset.x
                                   + g_cam_mode_eye_offset.y * g_cam_mode_eye_offset.y));
    g_cam_mode_eye_ground_dist = sqrtf(g_cam_mode_eye_offset.z * g_cam_mode_eye_offset.z
                                       + g_cam_mode_eye_offset.x * g_cam_mode_eye_offset.x);
    g_cam_mode_eye_pitch = func_80003A94(g_cam_mode_eye_offset.y, g_cam_mode_eye_ground_dist);
    g_cam_mode_eye_yaw = func_80003A94(g_cam_mode_eye_offset.z, g_cam_mode_eye_offset.x);
    func_8001D394(&g_cam_mode_view_dir);
}

unsigned short cam_mode_key_shift_view(Task *task, AnimeCamera *key, Vec3f *move, Vec3f *offset,
                                       unsigned short unused)
{
    unsigned short moved = cam_mode_key_shift(task, key, move, offset, unused);

    cam_mode_view_refresh(key);
    return moved;
}

int cam_mode_key_shift(Task *task, AnimeCamera *key, Vec3f *move, Vec3f *offset,
                       unsigned short unused)
{
    AnimeCamera to = *key;
    ColHit ray;
    float length;
    float dist;
    float reach;
    float step[3] = { 0.0f, 0.0f, 0.0f };

    if (move != NULL) {
        step[0] = move->x;
        step[1] = move->y;
        step[2] = move->z;
    }
    if (offset != NULL) {
        step[0] += offset->x;
        step[1] += offset->y;
        step[2] += offset->z;
        to.at.x += offset->x;
        to.at.y += offset->y;
        to.at.z += offset->z;
    }
    if (g_cam_mode_no_wall_probe == 0
        && g_cam_mode_eye_dist < task->Ctarget_distance * 220.0f / 140.0f) {
        length = sqrtf(step[0] * step[0] + step[1] * step[1] + step[2] * step[2]);
        if (!(ABS(length) < 1e-05)) {
            ray = func_8002C9D4(to.eye.x + step[0], to.eye.y + step[1], to.eye.z + step[2], step[0],
                                step[1], step[2], length);
            if (ray.result == COL_HIT) {
                dist = sqrtf(ray.hit_x * ray.hit_x + ray.hit_y * ray.hit_y + ray.hit_z * ray.hit_z);
                reach = dist;
                if (dist < length) {
                    reach = dist + 1.0f;
                }
                if (reach < length) {
                    step[0] += ray.hit_x * (reach / dist);
                    step[1] += ray.hit_y * (reach / dist);
                    step[2] += ray.hit_z * (reach / dist);
                } else {
                    step[0] = step[1] = step[2] = 0.0f;
                }
            }
        }
        if (cam_mode_clip_to_cone(key, (Vec3f *)step) != 1
            && func_80029E08(to.eye.x + step[0], to.eye.y + step[1], to.eye.z + step[2])
                   == COL_HIT) {
            return 0;
        }
    }
    if (cam_mode_clip_to_cone(key, (Vec3f *)step) == 0) {
        return 0;
    }
    to.eye.x += step[0];
    to.eye.y += step[1];
    to.eye.z += step[2];
    *key = to;
    return 1;
}

signed char cam_mode_clip_to_cone(AnimeCamera *key, Vec3f *move)
{
    float rel[3];
    float tangent;
    float dist;
    float a;
    float b;
    float c;
    float disc;
    float t;
    signed char result;

    rel[0] = move->x + key->eye.x - key->at.x;
    rel[1] = move->y + key->eye.y - key->at.y;
    rel[2] = move->z + key->eye.z - key->at.z;
    result = 1;
    tangent = func_80003DC0(0x800);
    dist = sqrtf(rel[0] * rel[0] + rel[2] * rel[2]);
    if (dist < ABS(rel[1] * tangent)) {
        disc = rel[1];
        tangent *= tangent;
        a = move->x * move->x + move->z * move->z - move->y * move->y * tangent;
        if (ABS(a) < 1e-05) {
            return 0;
        }
        b = (rel[0] * move->x + rel[2] * move->z - (*move).y * disc * tangent) * 2;
        t = -1.0f;
        c = rel[0] * rel[0] + rel[2] * rel[2] - disc * disc * tangent;
        disc = b * b - 4.0f * a * c;
        if (disc > 0.0f) {
            if (!(ABS(disc) < 1e-05)) {
                disc = sqrtf(disc);
                if (0.0f < a) {
                    t = -b - disc / (2 * a);
                } else {
                    t = disc / (2 * a) - b;
                }
            }
        }
        if (-1.0f < t && t < 0.0f) {
            result = -1;
            move->x *= 1.0f + t;
            move->y *= 1.0f + t;
            move->z *= 1.0f + t;
        } else {
            return 0;
        }
    }
    rel[0] = move->x + key->eye.x - key->at.x;
    rel[2] = move->z + key->eye.z - key->at.z;
    if (sqrtf(rel[0] * rel[0] + rel[2] * rel[2]) <= 0.1) {
        return 0;
    }
    return result;
}

unsigned short cam_mode_key_clamp_far(Task *task, AnimeCamera *key)
{
    float step[3];
    float move[3];
    unsigned short moved = 0;

    if (task->Ctarget_distance * 180.0f / 140.0f < g_cam_mode_eye_dist) {
        step[0] = step[1] = 0.0f;
        step[2] = -(float)task->Czoom_speed;
        if (task->Ctarget_distance * 180.0f / 140.0f - g_cam_mode_eye_dist > step[2]) {
            step[2] = task->Ctarget_distance * 180.0f / 140.0f - g_cam_mode_eye_dist;
        }
        func_8001D5B8((Vec3f *)step, (Vec3f *)move, &g_cam_mode_view_dir);
        moved = cam_mode_key_shift_view(task, key, (Vec3f *)move, NULL, 0);
        if (moved) {
            cam_mode_limit_pitch(task, key);
        }
    }
    cam_mode_view_refresh(key);
    return moved;
}

unsigned short cam_mode_key_clamp_near(Task *task, AnimeCamera *key)
{
    float step[3];
    float move[3];
    unsigned short moved = 0;

    if (g_cam_mode_eye_dist < task->Ctarget_distance) {
        step[0] = step[1] = 0.0f;
        step[2] = task->Czoom_speed;
        if (task->Ctarget_distance - g_cam_mode_eye_dist < step[2]) {
            step[2] = task->Ctarget_distance - g_cam_mode_eye_dist;
        }
        func_8001D5B8((Vec3f *)step, (Vec3f *)move, &g_cam_mode_view_dir);
        moved = cam_mode_key_shift_view(task, key, (Vec3f *)move, NULL, 0);
        if (moved) {
            cam_mode_limit_pitch(task, key);
        }
    }
    return moved;
}

unsigned short cam_mode_key_seek_dist(Task *task, AnimeCamera *key)
{
    float step[3];
    float move[3];
    unsigned short moved = 0;
    float limit;

    if (g_cam_mode_eye_dist != task->Ctarget_distance) {
        step[0] = step[1] = 0.0f;
        step[2] = task->Ctarget_distance - g_cam_mode_eye_dist;
        limit = task->Czoom_speed;
        if (limit < step[2]) {
            step[2] = limit;
        } else if (step[2] < -limit) {
            step[2] = -limit;
        }
        func_8001D5B8((Vec3f *)step, (Vec3f *)move, &g_cam_mode_view_dir);
        moved = cam_mode_key_shift_view(task, key, (Vec3f *)move, NULL, 0);
    }
    cam_mode_view_refresh(key);
    return moved;
}

unsigned short cam_mode_key_clamp_min(Task *task, AnimeCamera *key)
{
    float step[3];
    float move[3];
    unsigned short moved = 0;

    if (g_cam_mode_eye_dist < s_cam_mode_near_limit) {
        step[0] = step[1] = 0.0f;
        step[2] = task->Czoom_speed;
        if (s_cam_mode_near_limit - g_cam_mode_eye_dist < step[2]) {
            step[2] = s_cam_mode_near_limit - g_cam_mode_eye_dist;
        }
        func_8001D5B8((Vec3f *)step, (Vec3f *)move, &g_cam_mode_view_dir);
        moved = cam_mode_key_shift_view(task, key, (Vec3f *)move, NULL, 0);
        if (moved) {
            cam_mode_limit_pitch(task, key);
        }
    }
    return moved;
}

void cam_mode_update_follow(Task *task, ObjSolid *obj)
{
    AnimeCamera *key = (AnimeCamera *)(obj->AModel & ANIME_REF_MASK);

    if (task->Coccluded_sides) {
        task->Cyaw = task->Clook_angle;
        cam_mode_key_turn_blend(task, key, 0x120, 0x120);
    } else if (task->Cstill_frames > 20) {
        task->Clook_scale_target = 0;
        task->Cyaw = task->Clook_angle;
        cam_mode_key_turn_blend(task, key, 0x12, 0x200);
    } else {
        task->Cyaw = g_cam_mode_eye_yaw;
        task->Cyaw_speed = 0;
    }
    cam_mode_key_pitch_follow(task, key);
    cam_mode_key_clamp_far(task, key);
    if (g_cam_mode_player_move > 1.7 || task->Cstill_frames > 20
        || g_cam_mode_eye_ground_dist < s_cam_mode_near_limit || task->Coccluded_sides) {
        cam_mode_key_clamp_near(task, key);
    }
}

void cam_mode_update_siro(Task *task, ObjSolid *obj)
{
    AnimeCamera *key = (AnimeCamera *)(obj->AModel & ANIME_REF_MASK);

    if (task->Coccluded_sides) {
        task->Cyaw = task->Clook_angle;
        task->Cswing_away = 0;
        cam_mode_key_turn_blend(task, key, 0x120, 0x120);
    } else if (g_cam_mode_eye_ground_dist < s_cam_mode_near_limit
               && (unsigned short)(task->Clook_angle - g_cam_mode_eye_yaw + 0xB800) < 0x7000) {
        if ((task->Clook_angle - g_cam_mode_eye_yaw) & 0x8000) {
            task->Cyaw = task->Clook_angle - 0x4000;
        } else {
            task->Cyaw = task->Clook_angle + 0x4000;
        }
        task->Cswing_away = 1;
    } else if (task->Cstill_frames > 20) {
        task->Cyaw = task->Clook_angle;
        task->Clook_scale_target = 0;
        task->Cswing_away = 0;
        cam_mode_key_turn_blend(task, key, 0x12, 0x200);
    } else {
        task->Cyaw = g_cam_mode_eye_yaw;
        task->Cswing_away = 0;
        task->Cyaw_speed = 0;
    }
    cam_mode_key_pitch_follow(task, key);
    cam_mode_key_clamp_far(task, key);
    if ((task->Cstill_frames > 20 && (task->Cmode_flags & 0x10))
        || (g_pl_init_player->Pcontrol->slide_flags & 1)) {
        cam_mode_key_clamp_near(task, key);
    } else if (g_cam_mode_eye_ground_dist < s_cam_mode_near_limit || task->Cswing_away) {
        cam_mode_key_clamp_min(task, key);
    }
}

void cam_mode_update_heikou(Task *task, ObjSolid *obj)
{
    AnimeCamera *key = (AnimeCamera *)(obj->AModel & ANIME_REF_MASK);

    if (task->Coccluded_sides) {
        task->Cswing_away = 0;
        task->Cyaw = task->Clook_angle;
        cam_mode_key_turn_blend(task, key, 0x120, 0x120);
        task->Cyaw = g_cam_mode_eye_yaw;
    } else {
        task->Cyaw_speed = 0;
        cam_mode_key_turn_blend(task, key, 0x7800, 0x7800);
        if (task->Cturn_dir) {
            task->Cyaw = g_cam_mode_eye_yaw;
        }
        task->Cyaw_speed = 0;
    }
    cam_mode_key_pitch_follow(task, key);
    cam_mode_key_clamp_far(task, key);
    cam_mode_key_clamp_near(task, key);
}

void cam_mode_update_tou(Task *task, ObjSolid *obj)
{
    AnimeCamera *key = (AnimeCamera *)(obj->AModel & ANIME_REF_MASK);

    task->Cyaw = g_cam_mode_point_yaw;
    if ((task->Clook_angle - g_cam_mode_point_yaw) & 0x8000) {
        task->Cyaw -= task->Cyaw_shift;
    } else {
        task->Cyaw += task->Cyaw_shift;
    }
    if (g_pl_init_player->Pvel_z * g_pl_init_player->Pvel_z
            + g_pl_init_player->Pvel_x * g_pl_init_player->Pvel_x
        > 0.1) {
        cam_mode_key_turn_blend(task, key, 1, 0x30);
    }
    cam_mode_key_pitch_follow(task, key);
    cam_mode_key_clamp_far(task, key);
    cam_mode_key_clamp_near(task, key);
}

void cam_mode_update_g_tou(Task *task, ObjSolid *obj)
{
    AnimeCamera *key = (AnimeCamera *)(obj->AModel & ANIME_REF_MASK);

    task->Cyaw = g_cam_mode_point_yaw + 0x8000;
    if ((task->Clook_angle - g_cam_mode_point_yaw) & 0x8000) {
        task->Cyaw += task->Cyaw_shift;
    } else {
        task->Cyaw -= task->Cyaw_shift;
    }
    if (g_pl_init_player->Pvel_z * g_pl_init_player->Pvel_z
            + g_pl_init_player->Pvel_x * g_pl_init_player->Pvel_x
        > 0.1) {
        cam_mode_key_turn_blend(task, key, 1, 0x30);
    }
    cam_mode_key_pitch_follow(task, key);
    cam_mode_key_clamp_far(task, key);
    if (task->Ctarget_distance < g_cam_mode_point_dist) {
        cam_mode_key_clamp_near(task, key);
    }
}

void cam_mode_update_fixed(Task *task, ObjSolid *obj)
{
    ObjSolid *cam_obj = obj;
    float move[3];
    AnimeCamera *key;
    float dist;
    float half;

    key = (AnimeCamera *)cam_obj->AModel;
    key = (AnimeCamera *)((unsigned int)key & ANIME_REF_MASK);
    if (task->Cmode_flags & 2) {
        dist = g_cam_mode_point_dist;
    } else {
        func_80003DC0(task->Cpitch);
        dist = g_cam_mode_point_dist;
    }
    half = sqrtf(4900.0f - dist * dist);
    if (dist < 70.0f) {
        task->Cswing_away = 1;
    } else {
        task->Cswing_away = 0;
    }
    cam_mode_move_to_point(task, key, (Vec3f *)move);
    cam_mode_key_shift_view(task, key, (Vec3f *)move, NULL, 0x3F00);
}

void cam_mode_update_rail(Task *task, ObjSolid *obj)
{
    AnimeCamera *key = (AnimeCamera *)(obj->AModel & ANIME_REF_MASK);
    AnimeCamera saved = *key;
    unsigned short angle;
    float saved_d8;
    Vec3f point;
    signed char wall;
    Vec3f move;
    signed char rail_move = -1;

    if (g_cam_main_rail_key_count == 0) {
        return;
    }
    g_cam_mode_point_yaw = angle = cam_mode_point_angle(task, key);
    if (g_cam_mode_point_dist < 5.0f) {
        task->Cswing_away = 1;
    }
    if (task->Ctarget_distance < g_cam_mode_point_dist) {
        task->Cswing_away = 0;
    }
    if ((task->Cmode_flags & 8) || (task->Coccluded_sides & 0x80)
        || task->Ctarget_distance * 180.0f / 140.0f < g_cam_mode_point_dist || task->Cswing_away) {
        point.x = task->Cpoint_x;
        point.y = task->Cpoint_y;
        point.z = task->Cpoint_z;
        saved_d8 = task->Crail_dist;
        if (g_cam_mode_player_move > 1.7 && !(task->Coccluded_sides & 0x80)
            && task->Crail_radius <= task->Crail_max_radius) {
            task->Crail_radius += 6;
        }
        rail_move = cam_main_rail_move(task, key);
    }
    cam_mode_move_to_point(task, key, &move);
    cam_mode_key_shift_view(task, key, &move, NULL, 0x3F00);
    if (rail_move < 0) {
        if (cam_mode_wall_between(task, key)) {
            task->Coccluded_sides = 0x80;
        } else {
            task->Coccluded_sides &= 0x7F;
        }
        return;
    }
    wall = cam_mode_wall_between(task, key);
    if (wall) {
        if (task->Coccluded_sides & 0x80) {
            if (task->Crail_radius >= 41 && rail_move == 0) {
                task->Crail_radius -= 6;
            }
            task->Coccluded_sides = 0x80;
        } else {
            task->Cpoint_x = point.x;
            task->Cpoint_y = point.y;
            task->Cpoint_z = point.z;
            task->Crail_dist = saved_d8;
            *key = saved;
            if (cam_mode_wall_between(task, key)) {
                task->Coccluded_sides = 0x80;
            }
        }
    } else {
        task->Coccluded_sides &= 0x7F;
    }
}

void cam_mode_update_swim(Task *task, ObjSolid *obj)
{
    AnimeCamera *key = (AnimeCamera *)(obj->AModel & ANIME_REF_MASK);

    task->Cyaw = -0x4000 - g_pl_init_player->Pcontrol->swim_yaw;
    if (task->Cyaw_speed != 0
        && ((task->Cyaw_speed ^ (task->Cyaw - g_cam_mode_eye_yaw)) & 0x8000)) {
        task->Cyaw_speed = 0;
    }
    cam_mode_key_turn_blend(task, key, 0x12, 0x2D0);
    if (g_pl_init_player->Pcontrol->swim_speed < 0.1f) {
#ifdef JAPAN_0
        cam_mode_key_pitch(task, key, 3, 0x10);
#else
        cam_mode_key_pitch(task, key, 3, 0x60);
#endif
    }
    cam_mode_key_clamp_far(task, key);
    cam_mode_key_clamp_near(task, key);
}

void cam_mode_update_joy_cam(Task *task, ObjSolid *obj)
{
    AnimeCamera *key = (AnimeCamera *)(obj->AModel & ANIME_REF_MASK);
    unsigned short turn;
    unsigned short yaw;
    unsigned short tilt;
    unsigned short pitch;
    unsigned short moved;
    Vec3f move;
    float sin;
    float cos;

    task->Cflags = 0;
    if (task->Cjoy_step < 2) {
        if (task->Clook_blend_frames) {
            if (task->Clook_blend_frames < 3) {
                task->Clook_blend_frames = 0;
            } else {
                task->Clook_blend_frames -= 3;
            }
        }
        task->Clook_scale_target = 0;
        if (task->Clook_scale) {
            if (task->Clook_scale >= 3) {
                task->Clook_scale -= 3;
            } else {
                task->Clook_scale = 0;
            }
        }
    }
#ifndef JAPAN_0
    else {
        if (LIGHT_SOLID_WORK(g_pl_init_light_objects[0])->start_look_scale
            > task->Clook_scale_target) {
            task->Clook_scale_target =
                LIGHT_SOLID_WORK(g_pl_init_light_objects[0])->start_look_scale;
        }
        if (task->Clook_scale < task->Clook_scale_target) {
            if (task->Clook_scale_target - task->Clook_scale >= 8) {
                task->Clook_scale += 8;
            } else {
                task->Clook_scale = task->Clook_scale_target;
            }
        }
    }
#endif
    switch (task->Cjoy_step) {
        default:
            task->Clook_scale_target = 0x100;
            task->Czoom_level = 0;
            task->Cfocus_override = 0;
            break;
        case 0:
            g_cam_mode_no_wall_probe = 1;
            task->Coccluded_sides = task->Cblocked_sides = 0;
            cam_mode_key_seek_dist(task, key);
            task->Cyaw = task->Clook_angle;
            g_cam_mode_no_wall_probe = 1;
            task->Coccluded_sides = task->Cblocked_sides = 0;
            if (cam_mode_key_turn_yaw(task, key, 8, 0x80, 0xE00) == 0xFF) {
                task->Cjoy_step++;
            }
            break;
        case 1:
            g_cam_mode_no_wall_probe = 1;
            task->Coccluded_sides = task->Cblocked_sides = 0;
            cam_mode_key_seek_dist(task, key);
            task->Cflags |= 2;

            turn = (short)(g_sys_real.controller_copy.stick_x * 853.3333f);
            if ((short)turn > 0x200) {
                turn = 0x200;
            }
            if ((short)turn < -0x200) {
                turn = -0x200;
            }
            yaw = g_cam_mode_eye_yaw + turn;
            tilt = (short)(-g_sys_real.controller_copy.stick_y * 426.66666f);
            if ((short)tilt > 0x100) {
                tilt = 0x100;
            }
            if ((short)tilt < -0x100) {
                tilt = -0x100;
            }
            pitch = g_cam_mode_eye_pitch + tilt;
#ifdef JAPAN_0
            if (!(pitch & 0x8000)) {
                if (pitch > 0x3000) {
                    pitch = 0x3000;
                }
            } else if (pitch < 0xDA00) {
                pitch = 0xDA00;
            }
#else
            cam_update_clamp_pitch(&pitch);
#endif
            sin = func_80003D88(pitch, &cos);
            g_cam_mode_eye_ground_dist = g_cam_mode_eye_dist * cos;
            move.y = g_cam_mode_eye_dist * sin - g_cam_mode_eye_offset.y;
            sin = func_80003D88(yaw, &cos);
            move.x = g_cam_mode_eye_ground_dist * cos - g_cam_mode_eye_offset.x;
            move.z = g_cam_mode_eye_ground_dist * sin - g_cam_mode_eye_offset.z;
            cam_mode_key_shift_view(task, key, &move, NULL, 0x3F00);
            break;
        case 2:
            if (g_cam_main_modes[g_cam_update_mode_request].update == cam_mode_update_fixed) {
                task->Cyaw = func_80003A94(task->Cpoint_z - key->at.z, task->Cpoint_x - key->at.x);
            } else {
                task->Cyaw =
                    func_80003A94(LIGHT_SOLID_WORK(g_pl_init_light_objects[0])->start_view[2],
                                  LIGHT_SOLID_WORK(g_pl_init_light_objects[0])->start_view[0]);
            }
            task->Cmode = g_cam_update_mode_request;
            cam_update_set_pitch(task, key);
            task->Cmode = CAMERA_MODE_JOY_CAM;
            if (cam_mode_joy_cam_settle(task, key)) {
                task->Ctarget_blend_frames = 16;
#ifdef JAPAN_0
                func_80226D20();
#else
                func_80221FB0_5DD480();
#endif
            }
            break;
        case 3:
            task->Ctarget_distance =
                g_cam_main_modes[g_cam_update_mode_request].zooms[task->Czoom_level].distance;
            if (g_cam_main_modes[g_cam_update_mode_request].update == cam_mode_update_fixed
                && !(g_cam_main_modes[g_cam_update_mode_request].mode_flags & 4)) {
                task->Ctarget_distance = g_cam_mode_point_dist;
            }
#ifndef JAPAN_0
            if (g_cam_mode_eye_dist < s_cam_mode_near_limit) {
                g_cam_mode_no_wall_probe = 1;
            }
#endif
            moved = cam_mode_key_clamp_near(task, key);
            if (task->Ctarget_distance <= g_cam_mode_eye_dist || !moved) {
                task->Cjoy_step++;
            }
            break;
    }
}

int cam_mode_joy_cam_settle(Task *task, AnimeCamera *key)
{
    unsigned short settle;
    unsigned short diff;
    unsigned char blocked;

    g_cam_mode_no_wall_probe = 1;
    task->Coccluded_sides = task->Cblocked_sides = 0;
    blocked = cam_mode_key_turn_yaw(task, key, 8, 0x80, 0xE00);
    diff = func_80003A94(g_cam_main_camera[0].eye.z - g_pl_init_player_head->tz,
                         g_cam_main_camera[0].eye.x - g_pl_init_player_head->tx)
         - LIGHT_SOLID_WORK(g_pl_init_light_objects[0])->start_yaw;
    if (diff & 0x8000) {
        diff = 0x10000 - diff;
    }
    g_cam_mode_no_wall_probe = 1;
    task->Coccluded_sides = task->Cblocked_sides = 0;
    s_cam_mode_pitch_no_return = 0;
    cam_mode_key_pitch(task, key, 0x200, 0x600);
    settle = task->Cpitch - g_cam_mode_eye_pitch + 8;
    if (settle < 16 && (blocked == 0xFF || diff < 8)) {
        task->Cjoy_step++;
        return 1;
    }
    return 0;
}

void cam_mode_move_to_point(Task *task, AnimeCamera *key, Vec3f *move)
{
    float dx;
    float dy;
    float dz;
    float len;
    float scale;
    float sine;
    float x;
    float y;
    float z;
    float limit;

    x = task->Cpoint_x;
    z = task->Cpoint_z;
    if (task->Cmode_flags & 2) {
        y = task->Cpoint_y;
    } else {
        sine = func_80003DC0(task->Cpitch);
        y = sine * g_cam_mode_point_dist + key->at.y;
    }
    len = sqrtf(g_cam_mode_point_dist * g_cam_mode_point_dist + (y - key->at.y) * (y - key->at.y));
    if (task->Cmode_flags & 4) {
        limit = task->Ctarget_distance;
        if (limit < len) {
            scale = limit / len;
            dx = x - key->at.x;
            dy = y - key->at.y;
            dz = z - key->at.z;
            x = key->at.x + dx * scale;
            y = key->at.y + dy * scale;
            z = key->at.z + dz * scale;
        }
    }
    move->x = x - key->eye.x;
    move->y = y - key->eye.y;
    move->z = z - key->eye.z;
}

void cam_mode_limit_pitch(Task *task, AnimeCamera *key)
{
    float move[3];
    ColHit above;
    ColHit ray;
    unsigned short angle = 0xC000;
    float sin;
    float half;
    float cos;
    unsigned char clamped = 0;
    float depth;
    float diag;
    float slope;
    unsigned short pitch;
    unsigned short limit;
    float height;

    s_cam_mode_pitch_no_return = 0;
    s_cam_mode_pitch_floor = 0xC000;
    if (func_80029E08(key->eye.x, key->eye.y, key->eye.z) == 0) {
        g_cam_mode_no_wall_probe = 0;
        ray = func_8002A718(key->eye.x, key->eye.y, key->eye.z);
        if (ray.result == COL_HIT && func_8001D394((Vec3f *)&ray.normal_x)
            && ray.normal_y > 0.260794117) {
            s_cam_mode_pitch_floor = func_80003A94(g_cam_mode_eye_offset.y + 15.0f + ray.hit_y,
                                                   g_cam_mode_eye_ground_dist);
            if (ray.hit_y > -15.0f) {
                angle = s_cam_mode_pitch_floor;
            }
        }
    } else {
        g_cam_mode_no_wall_probe = 1;
        ray = func_8002A458(key->eye.x, key->eye.y, key->eye.z, 0.0f, -1.0f, 0.0f);
        if (ray.result == COL_HIT && func_8001D394((Vec3f *)&ray.normal_x)
            && ray.normal_y > 0.260794117 && ray.hit_y < 5.0f) {
            s_cam_mode_pitch_floor = angle =
                func_80003A94(g_cam_mode_eye_offset.y + ray.hit_y, g_cam_mode_eye_ground_dist);
        }
    }
    if (!g_pl_init_player->Pmermaid) {
        depth = g_cam_mode_eye_dist - key->near;
        half = func_80003DC0(key->fovy) * key->near;
        diag = sqrtf(((depth) * (depth)) + ((half) * (half)));
        pitch = func_80003A94(half, depth);
        slope = func_80003DC0(g_cam_mode_eye_pitch - pitch);
        height = slope * g_cam_mode_eye_ground_dist;
        above =
            func_80032850(key->eye.x, key->eye.y + height - g_cam_mode_eye_offset.y, key->eye.z);
        if (above.result == COL_HIT
            && above.hit_y < func_80003DC0(0x3000) * g_cam_mode_eye_ground_dist) {
            limit = func_80003A94(height + above.hit_y, g_cam_mode_eye_ground_dist) + pitch;
            if ((unsigned short)(limit + 0x4000) > 0x7000) {
                limit = 0x3000;
            }
            if ((unsigned short)(angle + 0x4000) < (unsigned short)(limit + 0x4000)) {
                s_cam_mode_pitch_floor = limit;
                angle = limit;
            }
        }
    }
    if ((unsigned short)(angle + 0x4000) > 0x7800) {
        angle = 0x3800;
    }
    if ((unsigned short)(angle + 0x4000) < 0x800) {
        angle = 0xC800;
    }
    if ((unsigned short)(g_cam_mode_eye_pitch + 0x4000) > 0x7800) {
        angle = 0x3800;
        clamped = 1;
    }
    if (clamped
        || (unsigned short)(g_cam_mode_eye_pitch + 0x4000) < (unsigned short)(angle + 0x4000)) {
        if (angle == s_cam_mode_pitch_floor) {
            s_cam_mode_pitch_no_return = 1;
        }
        if (task->Cpitch_speed & 0x8000) {
            task->Cpitch_speed = 0;
        }
        sin = func_80003D88(angle, &cos);
        move[0] = g_cam_mode_eye_dist * cos * g_cam_mode_eye_offset.x / g_cam_mode_eye_ground_dist
                - g_cam_mode_eye_offset.x;
        move[1] = g_cam_mode_eye_dist * sin - g_cam_mode_eye_offset.y;
        move[2] = g_cam_mode_eye_dist * cos * g_cam_mode_eye_offset.z / g_cam_mode_eye_ground_dist
                - g_cam_mode_eye_offset.z;
        if (cam_mode_key_shift_view(task, key, (Vec3f *)move, NULL, 0x3F00)
            && g_cam_mode_no_wall_probe) {
            g_cam_mode_no_wall_probe = func_80029E08(key->eye.x, key->eye.y, key->eye.z);
        }
    }
}

unsigned char cam_mode_key_tou_angle(Task *task, AnimeCamera *key)
{
    Vec3f move;
    float sin;
    float cos;
    unsigned short angle;
    unsigned char moved;

    g_cam_mode_point_yaw = cam_mode_point_angle(task, key);
    angle = g_cam_mode_key_yaw + g_cam_mode_point_yaw - g_cam_mode_key_point_yaw;

    if ((unsigned short)(angle - g_cam_mode_eye_yaw + 0x20) <= 0x40) {
        return 1;
    }
    sin = func_80003D88(angle, &cos);
    move.x = g_cam_mode_eye_ground_dist * cos - g_cam_mode_eye_offset.x;
    move.z = g_cam_mode_eye_ground_dist * sin - g_cam_mode_eye_offset.z;
    move.y = 0.0f;
    moved = cam_mode_key_shift_view(task, key, &move, NULL, 0x3F00);
    if (moved) {
        cam_mode_limit_pitch(task, key);
    }
    return moved;
}

unsigned short cam_mode_point_angle(Task *task, AnimeCamera *key)
{
    float dx = key->at.x - task->Cpoint_x;
    float dz = key->at.z - task->Cpoint_z;

    g_cam_mode_point_dist = sqrtf(dx * dx + dz * dz);
    return func_80003A94(dz, dx);
}

void cam_mode_turn_side_speed(Task *task, AnimeCamera *key, unsigned short dir, unsigned short step,
                              unsigned short limit)
{
    if (dir & 0x8000) {
        if (!(task->Cyaw_speed & 0x8000)) {
            task->Cyaw_speed = 0;
        }
        task->Cyaw_speed -= step;
        if ((task->Cyaw_speed + limit) & 0x8000) {
            task->Cyaw_speed = -limit;
        }
    } else {
        if (task->Cyaw_speed & 0x8000) {
            task->Cyaw_speed = 0;
        }
        task->Cyaw_speed += step;
        if (!((task->Cyaw_speed - limit) & 0x8000)) {
            task->Cyaw_speed = limit;
        }
    }
}

unsigned short cam_mode_heikou_turn(Task *task, AnimeCamera *key)
{
    Vec3f move;
    float sin;
    float cos;
    unsigned short step = 0x400;
    unsigned short diff = task->Cyaw - g_cam_mode_eye_yaw;
    unsigned short moved;

    if (task->Cswing_away) {
        task->Cyaw_speed = 0;

        if ((unsigned short)(diff + 0x20) <= 0x40) {
            g_cam_mode_eye_yaw = task->Cyaw;
            task->Cswing_away = task->Cyaw_speed = 0;
            return 1;
        }
        if (diff & 0x8000) {
            task->Cyaw_speed = 0x100;
        } else {
            task->Cyaw_speed = 0xFF00;
        }
        g_cam_mode_eye_yaw = task->Cyaw_speed + g_cam_mode_eye_yaw;
        if (!((task->Cyaw_speed ^ diff) & 0x8000)
            && ((task->Cyaw - g_cam_mode_eye_yaw) ^ diff) & 0x8000) {
            g_cam_mode_eye_yaw = task->Cyaw;
        }
    } else if (task->Cturn_dir) {
        if (task->Cturn_dir & 1) {
            if (task->Cturn_dir
                && (unsigned short)(task->Cturn_target_yaw - g_cam_mode_eye_yaw) < step) {
                step = task->Cturn_target_yaw - g_cam_mode_eye_yaw;
            }
        }
        if (task->Cturn_dir & 2) {
            if (task->Cturn_dir
                && (unsigned short)(g_cam_mode_eye_yaw - task->Cturn_target_yaw) < step) {
                step = task->Cturn_target_yaw - g_cam_mode_eye_yaw;
            } else {
                step = -step;
            }
        }
        g_cam_mode_eye_yaw += step;
    } else if (task->Coccluded_sides & 0x80) {
        cam_mode_turn_side_speed(task, key, (task->Coccluded_sides & 1) ? 1 : 0xFFFF, 0x120, 0x120);
        g_cam_mode_eye_yaw = task->Cyaw_speed + g_cam_mode_eye_yaw;
    } else {
        return 0;
    }
    sin = func_80003D88(g_cam_mode_eye_yaw, &cos);
    move.x = g_cam_mode_eye_ground_dist * cos - g_cam_mode_eye_offset.x;
    move.z = g_cam_mode_eye_ground_dist * sin - g_cam_mode_eye_offset.z;
    move.y = 0.0f;
    moved = cam_mode_key_shift_view(task, key, &move, NULL, 0x3F00);
    if (task->Cturn_dir && !moved) {
        task->Cturn_dir = 0;
    }
    if (moved) {
        cam_mode_limit_pitch(task, key);
    }
    return moved;
}

void cam_mode_key_turn_blend(Task *task, AnimeCamera *key, unsigned short step,
                             unsigned short limit)
{
    AnimeCamera copy = *key;
    unsigned short turned;

    if (s_cam_mode_heikou_turned == 0) {
        turned = cam_mode_key_turn_yaw(task, &copy, 0x20, step, limit);
        if (turned != 0xFF) {
            if (turned) {
                cam_mode_limit_pitch(task, &copy);
            }
            cam_mode_key_take_copy(task, key, &copy);
        }
    }
}

unsigned char cam_mode_key_turn_yaw(Task *task, AnimeCamera *key, unsigned short range,
                                    unsigned short step, unsigned short limit)
{
    Vec3f move;
    float sine;
    float cosine;
    unsigned short diff;

    diff = task->Cyaw - g_cam_mode_eye_yaw;
    if ((unsigned short)(diff + range) <= range * 2) {
        g_cam_mode_eye_yaw = task->Cyaw;
        task->Cyaw_speed = 0;
        task->Coccluded_sides = 0;
        return 0xFF;
    }
    if (((diff & 0x8000) ? task->Coccluded_sides & 1 : task->Coccluded_sides & 2)
        || ((diff & 0x8000) ? task->Cblocked_sides & 1 : task->Cblocked_sides & 2)) {
        if (!(task->Coccluded_sides & 0x80)) {
            task->Coccluded_sides = 0;
        }
    } else {
        cam_mode_turn_side_speed(task, key, diff, step, limit);
        g_cam_mode_eye_yaw = task->Cyaw_speed + g_cam_mode_eye_yaw;
        if (!((task->Cyaw_speed ^ diff) & 0x8000)
            && ((task->Cyaw - g_cam_mode_eye_yaw) ^ diff) & 0x8000) {
            g_cam_mode_eye_yaw = task->Cyaw;
        }
    }
    sine = func_80003D88(g_cam_mode_eye_yaw, &cosine);
    move.x = g_cam_mode_eye_ground_dist * cosine - g_cam_mode_eye_offset.x;
    move.z = g_cam_mode_eye_ground_dist * sine - g_cam_mode_eye_offset.z;
    move.y = 0.0f;
    return cam_mode_key_shift_view(task, key, &move, NULL, 0x3F00);
}

unsigned short cam_mode_pitch_step(Task *task, AnimeCamera *key, unsigned short step,
                                   unsigned short limit)
{
    unsigned short angle = g_cam_mode_eye_pitch;
    unsigned short diff = task->Cpitch - g_cam_mode_eye_pitch;

    if (diff) {
        if (diff & 0x8000) {
            if (s_cam_mode_pitch_no_return != 0) {
                return angle;
            }
            task->Cpitch_speed -= step;
#ifdef JAPAN_0
            if ((task->Cpitch_speed & 0x8000) && task->Cpitch_speed < -limit) {
#else
            if ((task->Cpitch_speed & 0x8000) && task->Cpitch_speed < (unsigned short)-limit) {
#endif
                task->Cpitch_speed = -limit;
            }
            angle += task->Cpitch_speed;
            if (s_cam_mode_pitch_floor != 0x8000
                && (unsigned short)(angle + 0x4000)
                       < (unsigned short)(s_cam_mode_pitch_floor + 0x4000)) {
                return angle;
            }
            if (task->Cpitch - angle == 0 || !((task->Cpitch - angle) & 0x8000)) {
                angle = task->Cpitch;
                task->Cpitch_speed = 0;
            }
        } else {
            task->Cpitch_speed += step;
#ifdef JAPAN_0
            if (!(task->Cpitch_speed & 0x8000) && task->Cpitch_speed < limit) {
#else
            if (!(task->Cpitch_speed & 0x8000) && task->Cpitch_speed > limit) {
#endif
                task->Cpitch_speed = limit;
            }
            angle += task->Cpitch_speed;
            if (task->Cpitch - angle == 0 || ((task->Cpitch - angle) & 0x8000)) {
                angle = task->Cpitch;
                task->Cpitch_speed = 0;
            }
        }
    }
    return angle;
}

void cam_mode_key_pitch_follow(Task *task, AnimeCamera *key)
{
    float dist;
    float cosine;
    Vec3f move;
    float sine;
    float horiz;

    if ((unsigned short)(g_cam_mode_eye_pitch + 0x4000)
        < (unsigned short)(g_cam_update_pitch_target + 0x4000)) {
        sine = func_80003D88(g_cam_update_pitch_target, &cosine);
        dist = g_cam_mode_eye_dist;
        horiz = dist * cosine;
        move.x =
            horiz * g_cam_mode_eye_offset.x / g_cam_mode_eye_ground_dist - g_cam_mode_eye_offset.x;
        move.y = dist * sine - g_cam_mode_eye_offset.y;
        move.z =
            horiz * g_cam_mode_eye_offset.z / g_cam_mode_eye_ground_dist - g_cam_mode_eye_offset.z;
        cam_mode_key_shift_view(task, key, &move, NULL, 0x3F00);
    }
    if (s_cam_mode_near_limit < g_cam_mode_eye_ground_dist) {
#ifdef JAPAN_0
        cam_mode_key_pitch(task, key, 3, 0x10);
#else
        cam_mode_key_pitch(task, key, 3, 0x60);
#endif
    } else {
        cam_mode_key_pitch(task, key, 0x120, 0x400);
    }
}

#ifdef JAPAN_0
void cam_mode_key_pitch(Task *task, AnimeCamera *key, unsigned short step, unsigned short limit)
#else
unsigned char cam_mode_key_pitch(Task *task, AnimeCamera *key, unsigned short step,
                                 unsigned short limit)
#endif
{
    Vec3f move;
    float horiz;
    float sine;
    float cosine;
    float dist;
    unsigned short angle;

    angle = cam_mode_pitch_step(task, key, step, limit);
    sine = func_80003D88(angle, &cosine);
    dist = g_cam_mode_eye_dist;
    horiz = dist * cosine;
    move.x = horiz * g_cam_mode_eye_offset.x / g_cam_mode_eye_ground_dist - g_cam_mode_eye_offset.x;
    move.y = dist * sine - g_cam_mode_eye_offset.y;
    move.z = horiz * g_cam_mode_eye_offset.z / g_cam_mode_eye_ground_dist - g_cam_mode_eye_offset.z;
#ifdef JAPAN_0
    cam_mode_key_shift_view(task, key, &move, NULL, 0x3F00);
#else
    return cam_mode_key_shift_view(task, key, &move, NULL, 0x3F00);
#endif
}

void cam_mode_key_take_copy(Task *task, AnimeCamera *key, AnimeCamera *from)
{
    ColHit ray;
    unsigned short side;
    unsigned short angle;

    if (task->Cmode_flags & 1) {
        task->Coccluded_sides = 0;
        return;
    }
    if (cam_mode_wall_between(task, from) == 0) {
        task->Coccluded_sides &= 0x7F;
        *key = *from;
        return;
    }
    if (!(task->Coccluded_sides & 0x80)) {
        side = cam_mode_wall_between(task, key);
        if (side != 0) {
            if (side & 0x80) {
                angle = func_80003A94(g_pl_init_player_follow_object->tz - key->eye.z,
                                      g_pl_init_player_follow_object->tx - key->eye.x);
                if ((angle
                     - func_80003A94(g_pl_init_player_follow_object->tz
                                         + g_pl_init_player->Pcontrol->raw_vel_z - key->eye.z,
                                     g_pl_init_player_follow_object->tx
                                         + g_pl_init_player->Pcontrol->raw_vel_x - key->eye.x))
                    & 0x8000) {
                    side = 1;
                } else {
                    side = 2;
                }
            }
            task->Coccluded_sides = side | 0x80;
            task->Cblocked_sides |= side;
            return;
        }
    }
    *key = *from;
}

signed char cam_mode_wall_between(Task *task, AnimeCamera *key)
{
    Vec3f dir;
    Vec3f side;
    float dist;
    float shift;
    unsigned short ground;
    unsigned short result;
    ColHit ray;

    result = 0;
    dir.x = key->eye.x - g_pl_init_player_follow_object->tx;
    dir.y = key->eye.y - (g_pl_init_player_follow_object->ty + 20.0f);
    dir.z = key->eye.z - g_pl_init_player_follow_object->tz;
    ground = func_80029E08(key->eye.x, key->eye.y, key->eye.z);
    if (task->Cturn_dir) {
        dist = sqrtf(dir.z * dir.z + (dir.x * dir.x + dir.y * dir.y));
        if (ground == 0) {
            func_8001D394(&dir);
            ray = func_8002C9D4(g_pl_init_player_follow_object->tx,
                                g_pl_init_player_follow_object->ty + 20.0f,
                                g_pl_init_player_follow_object->tz, dir.x, dir.y, dir.z, dist);
            if (ray.result == COL_HIT && sqrtf(ray.dist_sq) < dist) {
                result = 0x80;
            }
        }
        if (result) {
            task->Cturn_dir = 0;
        }
    } else if (ground == 0) {
        func_8001D460(&dir, &side, &g_cam_mode_view_dir);
        shift = func_80003DC0(key->fovy) * key->near * 0.75f;
        side.z -= key->near;
        side.x -= shift;
        func_8001D5B8(&side, &dir, &g_cam_mode_view_dir);
        dist = sqrtf(dir.z * dir.z + (dir.x * dir.x + dir.y * dir.y));
        func_8001D394(&dir);
        ray = func_8002C9D4(g_pl_init_player_follow_object->tx,
                            g_pl_init_player_follow_object->ty + 20.0f,
                            g_pl_init_player_follow_object->tz, dir.x, dir.y, dir.z, dist);
        if (ray.result == COL_HIT && sqrtf(ray.dist_sq) < dist) {
            result = 2;
        } else {
            side.x += shift * 2;
            func_8001D5B8(&side, &dir, &g_cam_mode_view_dir);
            func_8001D394(&dir);
            ray = func_8002C9D4(g_pl_init_player_follow_object->tx,
                                g_pl_init_player_follow_object->ty + 20.0f,
                                g_pl_init_player_follow_object->tz, dir.x, dir.y, dir.z, dist);
            if (ray.result == COL_HIT && sqrtf(ray.dist_sq) < dist) {
                result = 1;
            }
        }
    }
    return result;
}
