#include "douchu/pl_collision.h"
#include "common.h"
#include "douchu/pl_init.h"
#include "douchu/pl_interact.h"
#include "douchu/pl_main.h"
#include "douchu/pl_move.h"
#include "sys/gfx_util.h"
#include "sys/math.h"
#include "sys/ride_floor.h"
#include "sys/ride_wall.h"
#include "sys/sys.h"
#include "sys/vram.h"
#include "sys/vram_wall.h"
#include "sys/xvram.h"
#include "unk.h"

#pragma intrinsic(sqrtf)

// clang-format off

// <<<<< data >>>>>
int s_pl_collision_unused = 0;

int g_pl_collision_fall_check_on = 1;

// <<<<< bss >>>>>
ColHit s_pl_collision_ground_ray;
int s_pl_collision_fall_check;
int s_pl_collision_unused_2;
Vec3f s_pl_collision_up;
unsigned short s_pl_collision_player_ground_kind;
Vec3f s_pl_collision_restore_pos;
int s_pl_collision_restore_pending;
// clang-format on

int pl_collision_step(Task *task, Vec3f *pos, Vec3f *move);
int pl_collision_obj_at_point(float mode, float x, float y, float z);
ColHit pl_collision_ray_vs_object(float mode, float x, float y, float z, float dir_x, float dir_y, float dir_z);
void pl_collision_probe_hang_ledge(Task *task, ObjSolid *obj, Vec3f *pos, Vec3f *dir, Vec3f *points, Vec3f *down);
void pl_collision_move_level_dir(Task *task, ObjSolid *obj, Vec3f *move, Vec3f *moved, Vec3f *dir);
float pl_collision_probe_walls(Task *task, ObjSolid *obj, Vec3f *pos, Vec3f *dir, Vec3f *points, Vec3f *moved);
void pl_collision_probe_floor(Task *task, ObjSolid *obj, Vec3f *pos, Vec3f *dir, Vec3f *points, Vec3f *down);
void pl_collision_probe_ceiling(Task *task, ObjSolid *obj, Vec3f *pos, Vec3f *move, Vec3f *offset, Vec3f *dir);

int pl_collision_probe_ground(Task *task, Vec3f *pos, Vec3f *move)
{
    int hit;
    int result;
    ColHit ray;
    float saved[3];
    float offset[3];
    float x;
    float check;
    float hi;
    float place[3];
    unsigned short facing;
    float radius;
    int inside;
    ObjSolid *obj = (ObjSolid *)task->obj_head;

    s_pl_collision_restore_pending = 0;
    g_pl_move_ground_normal_x = g_pl_move_ground_normal_z = 0.0f;
    g_pl_move_ground_normal_y = 1.0f;
    saved[0] = move->x;
    saved[1] = move->y;
    saved[2] = move->z;
    facing = task->Pangle;
    result = pl_collision_step(task, pos, move);
    if (g_pl_move_shove_kind != 0
        && !(((x = pos->x) < 0 ? -pos->x : pos->x) < 1e-05 && ABS(pos->y) < 1e-05
             && ABS(pos->z) < 1e-05)) {
        result = pl_collision_step(task, pos, (Vec3f *)saved);
    }
    if (g_pl_move_shove_kind != 0) {
        offset[0] = 0;
        offset[0] = func_80003F30(task->Pangle, &offset[2]);
        offset[0] = offset[0] * (65.0f * obj->sx + 1.0f);
        offset[2] = offset[2] * (65.0f * obj->sz + 1.0f);
        offset[1] = obj->sy * 180.0f;
        place[0] = offset[0] + (obj->tx + pos->x);
        place[1] = offset[1] + (obj->ty + pos->y);
        place[2] = offset[2] + (obj->tz + pos->z);
        radius = obj->sx * 170.0f;
        inside = func_80029E08(place[0], place[1], place[2]);
        if (inside == 0) {
            ray = func_8002EB10(place[0], place[1] + 50.0f * obj->sy, place[1] + 165.0f * obj->sy,
                                place[2], radius);
            hit = ray.result;
            if (hit == 0) {
                pos->x += offset[0];
                pos->y += offset[1];
                pos->z += offset[2];
                pl_interact_raise_camera_blend(g_pl_init_camera_task, 16);
#ifndef JAPAN_0
                g_pl_move_ground_kind = 1;
#endif
            } else {
                PRINTF(("************* BURA NOHIT ********************\n"));
                g_pl_move_shove_kind = 0;
            }
        } else {
            PRINTF(("************* BURA NOHIT ********************\n"));
            g_pl_move_shove_kind = 0;
        }
    }
    if (g_pl_move_shove_kind == 0) {
        task->Pangle = facing;
        if (s_pl_collision_restore_pending != 0) {
            pos->x = s_pl_collision_restore_pos.x;
            pos->y = s_pl_collision_restore_pos.y;
            pos->z = s_pl_collision_restore_pos.z;
        }
    }
    s_pl_collision_ground_ray = func_80032850(pos->x + obj->tx, pos->y + obj->ty, pos->z + obj->tz);
    g_pl_move_ground_hit = s_pl_collision_ground_ray.result;
    if (s_pl_collision_ground_ray.result == COL_HIT) {
        g_pl_move_ground_normal_x = s_pl_collision_ground_ray.normal_x;
        g_pl_move_ground_normal_y = s_pl_collision_ground_ray.normal_y;
        g_pl_move_ground_normal_z = s_pl_collision_ground_ray.normal_z;
        func_8001D394((Vec3f *)&g_pl_move_ground_normal_x);
        g_pl_move_ground_height =
            s_pl_collision_ground_ray.hit_y - (task->Pcontrol->body_height - 40.0f) * obj->sy;
        check = s_pl_collision_ground_ray.hit_y;
        hi = g_pl_move_ground_height;
        if (g_pl_move_ground_height >= 0) {
            g_pl_move_on_ground = 1;
            g_pl_move_probe_ground_task = s_pl_collision_ground_ray.obj;
            if (g_pl_move_ground_kind == 0) {
                PRINTF(("DEBUG WATER HI1 check [%f] hi [%f]\n", check, hi));
                g_pl_move_ground_hit_normal.y = g_pl_move_plane_normal_y = 1.0f;
                g_pl_move_plane_normal_x = g_pl_move_plane_normal_z = 0.0f;
                g_pl_move_ground_hit_normal.z = g_pl_move_plane_normal_x;
                g_pl_move_ground_hit_normal.x = g_pl_move_plane_normal_x;
            }
        } else {
            g_pl_move_on_ground = 0;
        }
    } else {
        g_pl_move_on_ground = 0;
    }
    return result;
}

int pl_collision_step(Task *task, Vec3f *pos, Vec3f *move)
{
    ObjSolid *obj = (ObjSolid *)task->obj_head;
    Vec3f dir;
    float scale;
    Vec3f points[6];
    Vec3f moved;
    int pad[5];
    Vec3f down;
    float value;
    float out[3];
    float step[3];
    float length;
    float speed;
    unsigned short steer;
    int pad2[3];
    Vec3f saved;
    int pad3[2];

    g_pl_move_plane_normal_x = task->Pfloor_normal.x;
    g_pl_move_plane_normal_y = task->Pfloor_normal.y;
    g_pl_move_plane_normal_z = task->Pfloor_normal.z;
    g_pl_move_wall_normal_x = task->Pwall_normal_x;
    g_pl_move_wall_normal_y = task->Pwall_normal_y;
    g_pl_move_wall_normal_z = task->Pwall_normal_z;
    g_pl_move_plane_point_x = task->Pcontrol->contact_x;
    g_pl_move_plane_point_y = task->Pcontrol->contact_y;
    g_pl_move_plane_point_z = task->Pcontrol->contact_z;
    value = task->Pground_normal.x;
    g_pl_move_ground_hit_normal.x = value;
    s_pl_collision_up.x = value;
    value = task->Pground_normal.y;
    g_pl_move_ground_hit_normal.y = value;
    s_pl_collision_up.y = value;
    value = task->Pground_normal.z;
    g_pl_move_ground_hit_normal.z = value;
    s_pl_collision_up.z = value;
    value = move->x;
    pos->x = value;
    step[0] = value;
    value = task->Pvertical_speed + move->y;
    pos->y = value;
    step[1] = value;
    value = move->z;
    pos->z = value;
    step[2] = value;
    length = sqrtf(step[0] * step[0] + step[1] * step[1] + step[2] * step[2]);
    s_pl_collision_player_ground_kind = task->Pjimen;
    task->Pcontrol->contact_flags = 0;
    g_pl_move_wall_kind = g_pl_move_ground_kind = g_pl_move_shove_kind = g_pl_move_on_ground = 0;
    g_pl_move_wall_model = g_pl_move_ground_model = g_pl_move_shove_model = NULL;
    g_pl_move_wall_task = g_pl_move_ground_task = NULL;
    g_pl_move_wall_obj_kind = 0;
    s_pl_collision_fall_check = g_pl_collision_fall_check_on;
    if (task->Pcontrol->water_kind != 0) {
        s_pl_collision_fall_check = 0;
    }
    down.x = 0.0f;
    down.y = -1.0f;
    down.z = 0.0f;
    pl_collision_move_level_dir(task, obj, pos, &moved, &dir);
    saved.x = dir.x;
    saved.y = dir.y;
    saved.z = dir.z;
#ifndef JAPAN_0
    pl_collision_probe_ceiling(task, obj, pos, &dir, points, &down);
#endif
    speed = pl_collision_probe_walls(task, obj, pos, &dir, points, &moved);
    if (length < speed) {
        if (g_pl_move_wall_obj_kind != 0) {
            speed = length;
        } else {
            speed = 0.0f;
        }
    }
    if (length > 0.01 && speed > 0.0f) {
#ifdef JAPAN_0
        scale = speed / length;
#endif
        if (g_pl_move_wall_normal_y < 0.260794117) {
#ifndef JAPAN_0
            scale = speed / length;
#endif
            steer = func_8001CD4C((Vec3f *)out, (Vec3f *)step, &task->Pground_normal,
                                  (Vec3f *)&task->Pwall_normal_x, scale);
            if ((steer & 0x400) && steer >= 0x431) {
                g_pl_move_steer_mode = 1;
            }
        } else {
#ifndef JAPAN_0
            scale = speed / length;
#endif
            func_8001CF5C((Vec3f *)out, (Vec3f *)step, &task->Pground_normal,
                          (Vec3f *)&task->Pwall_normal_x, scale);
            g_pl_move_steer_mode = 2;
            g_pl_move_wall_kind = 0;
            g_pl_move_wall_model = NULL;
            g_pl_move_wall_task = NULL;
            s_pl_collision_up.x = g_pl_move_wall_normal_x;
            s_pl_collision_up.y = g_pl_move_wall_normal_y;
            s_pl_collision_up.z = g_pl_move_wall_normal_z;
            if (task->Pvertical_speed > 0.0f) {
                task->Pvertical_speed = 0.0f;
            }
            s_pl_collision_player_ground_kind = 1;
        }
#ifdef JAPAN_0
        out[1] += task->Pvertical_speed * scale;
#endif
        pos->x += out[0];
        pos->y += out[1];
        pos->z += out[2];
        pl_collision_move_level_dir(task, obj, pos, &moved, &dir);
#ifdef JAPAN_0
        speed = pl_collision_probe_walls(task, obj, pos, &dir, points, &moved);
        pos->y += task->Pvertical_speed * speed / length;
        pl_collision_probe_ceiling(task, obj, pos, &dir, points, &down);
#else
        pl_collision_probe_walls(task, obj, pos, &dir, points, &moved);
#endif
        pl_collision_probe_floor(task, obj, pos, &dir, points, &down);
    } else {
        pl_collision_probe_ceiling(task, obj, pos, &dir, points, &down);
        pl_collision_probe_floor(task, obj, pos, &dir, points, &down);
        if (g_pl_move_wall_kind != 0 && g_pl_move_ground_kind != 0) {
            task->Pcontrol->contact_flags |= 1;
        }
    }
    if (s_pl_collision_fall_check != 0 && g_pl_move_ground_kind == 0
#ifndef JAPAN_0
        && !pl_interact_in_ladder_state(task)
#endif
        && (task->Pceiling_hit != 0 || pos->y < 0.0f)
#ifndef JAPAN_0
        && g_sys_real.intended_stage_id != 0x1E1
#endif
        && g_sys_real.intended_stage_group != STAGE_GROUP_MACHI) {
        if (s_pl_collision_restore_pending == 0) {
            s_pl_collision_restore_pos.x = pos->x;
            s_pl_collision_restore_pos.y = pos->y;
            s_pl_collision_restore_pos.z = pos->z;
            s_pl_collision_restore_pending++;
        }
        pl_collision_probe_hang_ledge(task, obj, pos, &saved, points, &down);
    }
    return (int)g_pl_move_ground_model;
}

void pl_collision_move_level_dir(Task *task, ObjSolid *obj, Vec3f *move, Vec3f *moved, Vec3f *dir)
{
    float x;
    float abs_length;
    Vec3f *frame;
    unsigned short facing;
    float scale;
    float sin;
    float length_sq;
    float cos;
    float length;

    moved->x = move->x;
    moved->y = move->y;
    moved->z = move->z;
    frame = &s_pl_collision_up;
    func_8001D898(move, dir, frame);
    length_sq = dir->z * dir->z + dir->x * dir->x;
    length = sqrtf(length_sq);
    abs_length = ABS(length);
    if (abs_length < 1e-5) {
        facing = task->Pangle;
        sin = func_80003F30(facing, &cos);
        x = sin * 70.0f;
        dir->x = x;
        dir->z = cos * 70.0f;
    } else {
        scale = 70.0f / length;
        dir->x *= scale;
        dir->z *= scale;
    }
    dir->y = 0.0f;
}

float pl_collision_probe_walls(Task *task, ObjSolid *obj, Vec3f *pos, Vec3f *dir, Vec3f *points,
                               Vec3f *moved)
{
    ColHit ray;
    float probe[3];
    Vec3f ends[3];
    int result;
    float hit_x, hit_y, hit_z;
    float normal_x, normal_y, normal_z;
    Vec3f *end;
    float fall;
    float point[3];
    float place[3];
    float size;
    float half;
    float best;
    float dist;
#ifndef JAPAN_0
    float near_dist;
#endif
    float radius;
    float centre[3];
    unsigned short kind;
    unsigned char i;
    unsigned char j;
    float top;
    ObjSolid *model;

    i = 0;
    top = 50.0f;
    best = -1.0f;
    size = task->Pprobe_height;
    half = size * 0.5;
    if (half < 50.0f) {
        top = size;
    }
    if (pl_interact_in_mermaid_state(task)) {
        radius = obj->sx * 150.0f;
#ifndef JAPAN_0
    } else if (pl_interact_in_ladder_state(task)) {
        radius = obj->sx * 30.0f;
#endif
    } else {
        radius = obj->sx * 70.0f;
    }
    place[0] = pos->x;
    place[1] = pos->y;
    place[2] = pos->z;
    PRINTF(("DEBUG pl bura [%f,%f,%f]\n", place[0], place[1], place[2]));
    points[0].x = points[1].x = points[2].x = dir->x;
    points[0].z = points[1].z = points[2].z = dir->z;
    points[0].x += dir->z;
    points[0].z -= dir->x;
    points[1].x -= dir->z;
    points[1].z += dir->x;
    points[3].x = points[0].x;
    points[3].z = points[0].z;
    points[4].x = points[1].x;
    points[4].z = points[1].z;

    // clang-format off
    points[5].x = points[2].x; points[5].z = points[2].z;
    // clang-format on
    ends[0].x = points[0].x * obj->sx;
    ends[0].z = points[0].z * obj->sz;
    model = obj;
    ends[1].x = points[1].x * model->sx;
    ends[1].z = points[1].z * model->sz;
    ends[2].x = points[2].x * model->sx;
    ends[2].z = points[2].z * model->sz;
    points[0].y = points[1].y = points[2].y = top;
    points[3].y = points[4].y = points[5].y = 165.0f;
    ends[0].y = ends[1].y = ends[2].y = 0.0f;
    centre[0] = pos->x + obj->tx;
    centre[1] = pos->y + obj->ty;
    centre[2] = pos->z + obj->tz;
    ray = func_80030730(centre[0], centre[1] + top * obj->sy, centre[1] + 165.0f * obj->sy,
                        centre[2], radius);
    result = ray.result;
    if (result == COL_HIT) {
        g_pl_move_wall_obj_kind = 0;
        hit_x = ray.hit_x;
        hit_y = ray.hit_y;
        hit_z = ray.hit_z;
        best = hit_x * hit_x + hit_y * hit_y + hit_z * hit_z;
        place[0] = pos->x + hit_x;
        place[1] = pos->y + hit_y;
        place[2] = pos->z + hit_z;
        normal_x = ray.normal_x;
        normal_y = ray.normal_y;
        normal_z = ray.normal_z;
        g_pl_move_wall_normal_x = normal_x;
        g_pl_move_wall_normal_y = normal_y;
        g_pl_move_wall_normal_z = normal_z;
        g_pl_move_wall_kind = ray.group;
        g_pl_move_wall_model = ray.solid;
        g_pl_move_wall_task = ray.obj;
    }
    centre[0] = pos->x + obj->tx;
    centre[1] = pos->y + obj->ty;
    centre[2] = pos->z + obj->tz;
    ray = func_8002EB10(centre[0], centre[1] + top * obj->sy, centre[1] + 165.0f * obj->sy,
                        centre[2], radius);
    result = ray.result;
    if (result == COL_HIT) {
#ifdef JAPAN_0
        g_pl_move_wall_obj_kind = 0;
#endif
        hit_x = ray.hit_x;
        hit_y = ray.hit_y;
        hit_z = ray.hit_z;
#ifdef JAPAN_0
        best = hit_x * hit_x + hit_y * hit_y + hit_z * hit_z;
        {
#else
        near_dist = hit_x * hit_x + hit_y * hit_y + hit_z * hit_z;
        if (best <= near_dist) {
            g_pl_move_wall_obj_kind = 0;
            best = near_dist;
#endif
            place[0] = pos->x + hit_x;
            place[1] = pos->y + hit_y;
            place[2] = pos->z + hit_z;
            normal_x = ray.normal_x;
            normal_y = ray.normal_y;
            normal_z = ray.normal_z;
            g_pl_move_wall_normal_x = normal_x;
            g_pl_move_wall_normal_y = normal_y;
            g_pl_move_wall_normal_z = normal_z;
            g_pl_move_wall_kind = ray.group;
            g_pl_move_wall_model = ray.solid;
            g_pl_move_wall_task = ray.obj;
        }
    }
    for (j = 0; j < 6; j++) {
        probe[0] = points[j].x * obj->sx;
        probe[1] = points[j].y * obj->sy;
        probe[2] = points[j].z * obj->sz;
        fall = task->Pvertical_speed;
        if (fall < 0.0f) {
            probe[1] -= fall;
        }
        point[0] = probe[0] + obj->tx;
        point[1] = probe[1] + obj->ty;
        point[2] = probe[2] + obj->tz;
        kind = pl_collision_obj_at_point(i, point[0], point[1], point[2]);
        if (kind == COL_HIT) {
            end = &ends[i];
            ray =
                pl_collision_ray_vs_object(i, point[0], point[1], point[2], end->x, end->y, end->z);
            result = ray.result;
            if (result == COL_HIT) {
                ray.hit_x -= pos->x;
#ifdef JAPAN_0
                ray.hit_y -= pos->y;
#endif
                ray.hit_z -= pos->z;
            }
        } else {
            ray = pl_collision_ray_vs_object(i, point[0] + (*pos).x, point[1] + (*pos).y,
                                             point[2] + (*pos).z, moved->x, moved->y, moved->z);
        }
        result = ray.result;
        if (result == COL_HIT) {
            hit_x = ray.hit_x;
            hit_y = ray.hit_y;
            hit_z = ray.hit_z;
            dist = hit_x * hit_x + hit_y * hit_y + hit_z * hit_z;
            if (best < dist) {
                g_pl_move_wall_obj_kind = kind;
                best = dist;
                place[0] = pos->x + hit_x;
                place[1] = pos->y + hit_y;
                place[2] = pos->z + hit_z;
                normal_x = ray.normal_x;
                normal_y = ray.normal_y;
                normal_z = ray.normal_z;
                g_pl_move_wall_normal_x = normal_x;
                g_pl_move_wall_normal_y = normal_y;
                g_pl_move_wall_normal_z = normal_z;
                g_pl_move_wall_kind = ray.group;
                g_pl_move_wall_model = ray.solid;
                g_pl_move_wall_task = ray.obj;
            }
        }
        if (++i >= 3) {
            i = 0;
        }
    }
    pos->x = place[0];
    pos->y = place[1];
    pos->z = place[2];
    if (best > 0.0f) {
        best = sqrtf(best);
    }
    return best;
}

void pl_collision_probe_floor(Task *task, ObjSolid *obj, Vec3f *pos, Vec3f *dir, Vec3f *points,
                              Vec3f *down)
{
    ColHit ray;
    int inside;
    int result;
    int drop;
    float probe[3];
    float place[3];
    float scale_x, scale_z, lift;
    unsigned short step, height;
    float offset[3];
    unsigned short bit;
    int i;
    Vec3f *point;
    unsigned short kind;

    place[0] = pos->x;
    place[1] = pos->y;
    place[2] = pos->z;
    points[0].x = points[1].z = dir->x;
    points[0].z = points[3].x = dir->z;
    points[2].x = points[3].z = -dir->x;
    points[2].z = points[1].x = -dir->z;
    points[4].x = points[4].z = points[0].y = points[1].y = points[2].y = points[3].y =
        points[4].y = 0.0f;
    scale_x = obj->sx * 0.7;
    scale_z = obj->sz * 0.7;
    step = obj->sy * 185.0f;
    offset[1] = obj->sy * -30.0f;
    offset[0] = offset[2] = 0.0f;
    if (s_pl_collision_player_ground_kind == 0 || task->Pvertical_speed > 0.0f
        || task->Pmermaid != 0) {
        offset[1] = 0.0f;
    }
    task->Pcontrol->contact_flags = 0;
    point = &points[4];
    point->x *= scale_x;
    point->z *= scale_z;
    probe[0] = pos->x + (obj->tx + point->x);
    probe[1] = pos->y + (obj->ty + point->y);
    probe[2] = pos->z + (obj->tz + point->z);
    bit = 1;
    for (height = step; height < step * 6; height += step) {
        inside = func_80029E08(probe[0], probe[1] + height, probe[2]);
        if (inside == 0) {
            height += 1;
            break;
        }
    }
    lift = height;
    ray = func_8002C9D4(probe[0], probe[1] + lift, probe[2], down->x, down->y, down->z,
                        (height + 2) - offset[1]);
    result = ray.result;
    drop = -height;
#ifdef JAPAN_0
    if (result == COL_HIT && offset[1] + drop <= ray.hit_y) {
#else
    if (ray.normal_y != 0.0f && result == COL_HIT && offset[1] + drop <= ray.hit_y
        && ray.normal_y >= 0.260794117) {
#endif
        task->Pcontrol->contact_flags |= 0x10;
        g_pl_move_ground_model = NULL;
        g_pl_move_ground_task = NULL;
        ray.hit_y = lift + ray.hit_y;
        place[0] = pos->x + ray.hit_x;
        place[1] = pos->y + ray.hit_y;
        place[2] = pos->z + ray.hit_z;
        g_pl_move_ground_hit_normal.x = ray.normal_x;
        g_pl_move_ground_hit_normal.y = ray.normal_y;
        g_pl_move_ground_hit_normal.z = ray.normal_z;
        g_pl_move_ground_hit_point.x = probe[0] + ray.hit_x;
        g_pl_move_ground_hit_point.y = probe[1] + ray.hit_y;
        g_pl_move_ground_hit_point.z = probe[2] + ray.hit_z;
        if (g_pl_move_ground_hit_normal.x != g_pl_move_plane_normal_x
            || g_pl_move_ground_hit_normal.y != g_pl_move_plane_normal_y
            || g_pl_move_ground_hit_normal.z != g_pl_move_plane_normal_z
            || !(ABS((g_pl_move_plane_normal_x * g_pl_move_plane_point_x
                      + g_pl_move_plane_normal_y * g_pl_move_plane_point_y
                      + g_pl_move_plane_normal_z * g_pl_move_plane_point_z)
                     - (g_pl_move_ground_hit_point.z * g_pl_move_ground_hit_normal.z
                        + (g_pl_move_ground_hit_normal.x * g_pl_move_ground_hit_point.x
                           + g_pl_move_ground_hit_normal.y * g_pl_move_ground_hit_point.y)))
                 < 1e-05)) {
            g_pl_move_plane_normal_x = g_pl_move_ground_hit_normal.x;
            g_pl_move_plane_normal_y = g_pl_move_ground_hit_normal.y;
            g_pl_move_plane_normal_z = g_pl_move_ground_hit_normal.z;
            g_pl_move_plane_point_x = g_pl_move_ground_hit_point.x;
            g_pl_move_plane_point_y = g_pl_move_ground_hit_point.y;
            g_pl_move_plane_point_z = g_pl_move_ground_hit_point.z;
        }
        if (g_pl_move_ground_model == NULL) {
            kind = ray.group;
            g_pl_move_ground_kind = kind;
            if (g_pl_move_ground_kind == 0) {
                g_pl_move_ground_kind = 1;
            }
            g_pl_move_ground_model = ray.solid;
            g_pl_move_ground_task = ray.obj;
            s_pl_collision_fall_check = 0;
        }
    }
    for (i = 0; i < 4; i++, bit <<= 1) {
        point = &points[i];
        point->x *= scale_x;
        point->z *= scale_z;
        probe[0] = pos->x + (obj->tx + point->x);
        probe[1] = pos->y + (obj->ty + point->y);
        probe[2] = pos->z + (obj->tz + point->z);
        if (1) {
            if (func_80029E08(probe[0] + offset[0], (probe[1] + offset[1]) - 2.0f,
                              probe[2] + offset[2])
                == COL_HIT) {
                task->Pcontrol->contact_flags |= bit;
            }
        }
    }
    if (g_pl_move_ground_kind == 0) {
        task->Pcontrol->contact_flags = 0;
    }
    pos->x = place[0];
    pos->y = place[1];
    pos->z = place[2];
}

void pl_collision_probe_ceiling(Task *task, ObjSolid *obj, Vec3f *pos, Vec3f *move, Vec3f *offset,
                                Vec3f *dir)
{
    ColHit ray;
    float length;
    int drop;
    int result;
    float from[3];
    float to[3];
    float hit_x, hit_y, hit_z;
    unsigned short height;
    float depth;

    to[0] = pos->x;
    to[1] = pos->y;
    to[2] = pos->z;
    offset->y = task->Pprobe_height * obj->sy;
    task->Pcontrol->contact_flags &= 0xF0FF;
    height = obj->sy * 120.0f;
    from[0] = pos->x + obj->tx;
    from[1] = pos->y + (obj->ty + offset->y);
    from[2] = pos->z + obj->tz;
    depth = height;
    length = height + 2;
    ray = func_8002C9D4(from[0], from[1] - depth, from[2], -dir->x, -dir->y, -dir->z, length);
    result = ray.result;
    if (result == COL_HIT && ray.hit_y <= depth) {
        task->Pcontrol->contact_flags |= 0x100;
        drop = -height;
        ray.hit_y += drop;
        hit_x = ray.hit_x;
        hit_y = ray.hit_y;
        hit_z = ray.hit_z;
        to[0] = pos->x + hit_x;
        to[1] = pos->y + hit_y;
        to[2] = pos->z + hit_z;
        if (task->Pvertical_speed > 0.0f) {
            task->Pvertical_speed = 0.0f;
        }
    }
    pos->x = to[0];
    pos->y = to[1];
    pos->z = to[2];
}

void pl_collision_probe_hang_ledge(Task *task, ObjSolid *obj, Vec3f *pos, Vec3f *dir, Vec3f *points,
                                   Vec3f *down)
{
    ColHit ray;
    ColHit wall;
    float point[3];
    float start[3];
    Vec3f sides[4];
    Vec3f starts[4];
    Vec3f facing;
    float shift[3];
    int prev;
    float hit_y;
    int pad[1];
    float floor_pos[3];
    float wall_pos[3];
    float offset[3];
    int pad2[3];
    float place[3];
    float ahead[3];
    float reach[3];
    unsigned char hits[4];
    Vec3f normals[3];
    Vec3f zeros[5];
    float cos;
    float sin;
    int i;
    unsigned short angle;
    int pad3;

    place[0] = pos->x;
    place[1] = pos->y;
    place[2] = pos->z;
    hits[0] = 0;
    hits[1] = 0;
    hits[2] = 0;
    hits[3] = 0;
    PRINTF(("PL_BURA END \n"));
    reach[0] = dir->x * 160.0f / 70.0f;
    reach[2] = dir->z * 160.0f / 70.0f;
    points[0].x = points[1].x = reach[0];
    points[0].z = points[1].z = reach[2];
    zeros[0].x = zeros[1].x = zeros[0].z = zeros[1].z = 0.0f;
    points[0].x += dir->z;
    points[0].z -= dir->x;
    points[1].x -= dir->z;
    points[1].z += dir->x;
    points[0].y = points[1].y = task->Pbox_probe_height;
    sides[0].x = sides[1].x = dir->z;
    sides[0].z = sides[1].z = dir->x;
    sides[0].x += dir->z;
    sides[0].z -= dir->x;
    sides[1].x -= dir->z;
    sides[1].z += dir->x;
    sides[0].y = sides[1].y = task->Pbox_probe_height;
    starts[0].x = starts[1].x = 0.0f;
    starts[0].z = starts[1].z = 0.0f;
    starts[0].x += dir->z;
    starts[0].z -= dir->x;
    starts[1].x -= dir->z;
    starts[1].z += dir->x;
    starts[0].y = starts[1].y = task->Pbox_probe_height;
    ahead[0] = dir->x;
    ahead[1] = dir->y;
    ahead[2] = dir->z;
    for (i = 0; i < 2; i++) {
        points[i].x *= obj->sx;
        point[0] = points[i].x;
        points[i].y *= obj->sy;
        point[1] = points[i].y;
        points[i].z *= obj->sz;
        point[2] = points[i].z;
        starts[i].x *= obj->sx;
        start[0] = starts[i].x;
        starts[i].y *= obj->sy;
        start[1] = starts[i].y;
        starts[i].z *= obj->sz;
        start[2] = starts[i].z;
        floor_pos[0] = pos->x + (obj->tx + ((Vec3f *)point)->x);
#ifdef JAPAN_0
        floor_pos[1] = pos->y + (obj->ty + ((Vec3f *)point)->y) + obj->sy * -30.0f;
#else
        floor_pos[1] = pos->y + (obj->ty + ((Vec3f *)point)->y);
#endif
        floor_pos[2] = pos->z + (obj->tz + ((Vec3f *)point)->z);
        wall_pos[0] = pos->x + (obj->tx + ((Vec3f *)start)->x);
#ifdef JAPAN_0
        wall_pos[1] = pos->y + (obj->ty + ((Vec3f *)start)->y) + obj->sy * -30.0f;
#else
        wall_pos[1] = pos->y + (obj->ty + ((Vec3f *)start)->y);
#endif
        wall_pos[2] = pos->z + (obj->tz + ((Vec3f *)start)->z);
#ifdef JAPAN_0
        ray = func_8002C9D4(floor_pos[0], floor_pos[1] + 70.0f * obj->sy, floor_pos[2], down->x,
                            down->y, down->z, 70.0f * obj->sy);
#else
        ray = func_8002C9D4(floor_pos[0], floor_pos[1] + 30.0f * obj->sy, floor_pos[2], down->x,
                            down->y, down->z, 30.0f * obj->sy);
#endif
        if (ray.result == COL_HIT && (ray.group == 0x9F || ray.group == 0x9A)) {
            hit_y = ray.hit_y;
#ifdef JAPAN_0
            hit_y += 70.0f * obj->sy;
#else
            hit_y += 30.0f * obj->sy;
#endif
            ray.hit_y = hit_y;
            if (place[1] < pos->y + hit_y && ray.normal_y == 1.0) {
                if (i < 2) {
                    wall = func_8002C9D4(wall_pos[0], wall_pos[1], wall_pos[2], ahead[0], ahead[1],
                                         ahead[2], obj->sx * 160.0f);
                } else {
                    wall = func_8002C9D4(wall_pos[0], wall_pos[1], wall_pos[2], -ahead[0],
                                         -ahead[1], -ahead[2], obj->sx * 160.0f);
                }
                if (wall.result == COL_HIT && wall.normal_y <= 0.0 && wall.normal_y > -0.1) {
                    prev = i - 1;
                    if ((i & 1) == 0) {
                        hits[i] = 1;
                        normals[i].x = wall.normal_x;
                        normals[i].y = wall.normal_y;
                        normals[i].z = wall.normal_z;
                    } else if (hits[i - 1] != 0 && wall.normal_x == normals[prev].x
                               && wall.normal_y == normals[prev].y
                               && wall.normal_z == normals[prev].z) {
                        sides[i].x *= obj->sx;
                        sides[i].y *= obj->sy;
                        sides[i].z *= obj->sz;
                        offset[0] = wall_pos[0] + wall.hit_x - (obj->tx + pos->x) - sides[i].x;
#ifdef JAPAN_0
                        offset[1] = wall_pos[1] + wall.hit_y - (obj->ty + pos->y) - sides[i].y
                                  + ray.hit_y;
#else
                        offset[1] = pos->y + ray.hit_y;
#endif
                        offset[2] = wall_pos[2] + wall.hit_z - (obj->tz + pos->z) - sides[i].z;
                        g_pl_move_shove_kind = wall.group;
                        if (g_pl_move_shove_kind == 0) {
                            g_pl_move_shove_kind = 1;
                        }
                        g_pl_move_shove_model = wall.solid;
                        func_8001D394((Vec3f *)&wall.normal_x);
                        func_8001D898((Vec3f *)&wall.normal_x, &facing, &s_pl_collision_up);
                        facing.y = 0.0f;
                        func_8001D394(&facing);
                        task->Pangle =
                            (func_800040A8(facing.x, facing.z) + ANGLE_HALF) & ANGLE_MASK;
                        angle = task->Pangle - ANGLE_HALF;
                        sin = func_80003F30(angle, &cos);
                        shift[0] = sin * 65.0f;
                        shift[2] = cos * 65.0f;
                        if (i & 1) {
                            shift[0] += -cos * 70.0f;
                            shift[2] += sin * 70.0f;
                        } else {
                            shift[0] += cos * 70.0f;
                            shift[2] += -sin * 70.0f;
                        }
                        shift[0] = sides[i].x + ((Vec3f *)shift)->x * obj->sx;
                        shift[2] = sides[i].z + ((Vec3f *)shift)->z * obj->sz;
                        shift[1] = 0.0f;
                        place[0] = ((Vec3f *)shift)->x + ((Vec3f *)offset)->x;
                        place[1] = ((Vec3f *)shift)->y + ((Vec3f *)offset)->y;
                        place[2] = ((Vec3f *)shift)->z + ((Vec3f *)offset)->z;
                        break;
                    }
                }
            }
        }
    }
    pos->x = place[0];
    pos->y = place[1];
    pos->z = place[2];
}

int pl_collision_obj_at_point(float mode, float x, float y, float z)
{
    if (g_sys_real.player_event_mode != 0) {
        return 0;
    }
    if (mode != 2.0f
        || ((g_sys_real.intended_stage_group == STAGE_GROUP_MACHI
             || g_sys_real.intended_stage_group == STAGE_GROUP_SHOP)
            && func_8021A67C_5D5B4C(x, y, z) != NULL)) {
        return COL_HIT;
    }
    return 0;
}

ColHit pl_collision_ray_vs_object(float mode, float x, float y, float z, float dir_x, float dir_y,
                                  float dir_z)
{
    static ColHit miss;
    static ColHit hit;
    float dx;
    float dy;
    float dz;
    float radius;
    float b;
    float c;
    float root;
    float t;
    float length;
    float dir_length;

    miss.result = 0;
    dir_length = sqrtf(dir_x * dir_x + dir_y * dir_y + dir_z * dir_z);
    if (g_sys_real.player_event_mode) {
        return miss;
    }
    if (mode != 2.0f
        || (g_sys_real.intended_stage_group != STAGE_GROUP_MACHI
            && g_sys_real.intended_stage_group != STAGE_GROUP_SHOP)
        || (hit.obj = (Task *)func_8021A67C_5D5B4C(x, y, z)) == NULL) {
        return miss;
    }
    hit.solid = (ObjSolid *)hit.obj->obj_head;
    hit.x = x;
    hit.y = y;
    hit.z = z;
    hit.move_x = dir_x;
    hit.move_y = dir_y;
    hit.move_z = dir_z;
    hit.hit_x = -dir_x;
    hit.hit_y = -dir_y;
    hit.hit_z = -dir_z;
    func_8001D394((Vec3f *)&dir_x);
    dx = x - hit.solid->tx;
    dy = y - hit.solid->ty;
    dz = z - hit.solid->tz;
    radius = hit.obj->Ecol_width;
    c = dx * dx + dy * dy + dz * dz - radius * radius;
    b = (dx * dir_x + dy * dir_y + dz * dir_z) * 2;
    radius = b * b - 4.0f * c;
    if (radius < 0.0f) {
        return miss;
    }
    if (radius == 0.0f) {
        t = -b * 0.05;
    } else {
        root = sqrtf(radius);
        t = -(b + root) * 0.05;
        if (t > 0.0f) {
            t = -(b - root) * 0.05;
            if (t > 0.0f) {
                return miss;
            }
        }
    }
    hit.hit_x = t * dir_x;
    hit.hit_y = t * dir_y;
    hit.hit_z = t * dir_z;
    hit.normal_x = -(hit.hit_x + dx);
    hit.normal_y = -(hit.hit_y + dy);
    hit.normal_z = -(hit.hit_z + dz);
    func_8001D394((Vec3f *)&hit.normal_x);
    hit.group = 0xF2;
    hit.result = COL_HIT;
    length = sqrtf(hit.hit_x * hit.hit_x + hit.hit_y * hit.hit_y + hit.hit_z * hit.hit_z);
    if (miss.result == COL_HIT
        && length < sqrtf(miss.hit_x * miss.hit_x + miss.hit_y * miss.hit_y
                          + miss.hit_z * miss.hit_z)) {
        return miss;
    }
    return hit;
}
