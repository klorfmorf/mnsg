#include "douchu/cam_main.h"
#include "common.h"
#include "segments.h"
#include "douchu/pl_init.h"
#include "douchu/cam_update.h"
#include "douchu/cam_mode.h"
#include "douchu/cam_look.h"
#include "douchu/pl_main.h"
#include "sys/amem.h"
#include "sys/gfx_data.h"
#include "sys/gfx_util.h"
#include "sys/math.h"
#include "sys/obj_alloc.h"
#include "sys/rom_trans.h"
#include "sys/sys.h"
#include "sys/task.h"
#include "sys/xvram.h"
#include "unk.h"

#pragma intrinsic(sqrtf)

void cam_main_stage_config(AnimeCamera *camera);
void cam_main_task_reset(Task *, ObjSolid *);
void cam_main_shift_player_near(Task *task, AnimeCamera *key);
void cam_main_shift_player_pitch(Task *task, AnimeCamera *key);
void cam_main_key_fixed(Task *task, AnimeCamera *key);
void cam_main_key_behind(Task *task, AnimeCamera *key);
void cam_main_key_behind_offset(Task *task, AnimeCamera *key);
int cam_main_key_try_fixed(Task *, AnimeCamera *);
void cam_main_shift_player_objects(Task *, float);
unsigned short cam_main_point_facing(Task *, AnimeCamera *, unsigned short, unsigned short);
void cam_main_key_place_eye(Task *task, AnimeCamera *key);
void cam_main_rail_setup(Task *, AnimeCamera *);
int cam_main_rail_find_point(Task *task);
float cam_main_rail_distance_to(unsigned char point, float distance);
void cam_main_rail_find_near(Task *task, AnimeCamera *key);
void cam_main_rail_add_point(Vec3f *, unsigned char, unsigned char, float);

// clang-format off

// <<<<< data >>>>>
unsigned char g_cam_main_rail_key_count = 0;

Vp s_cam_main_viewport = { { { 770, 578, 511, 0 }, { 640, 382, 511, 0 } } };

AnimeCamera s_cam_main_config_siro = {
    { 350.0f, 17.0f, 250.0f },
    { 0.0f, 0.0f, 0.0f },
    0,
    0x17C0,
    15.0f,
    1500.0f,
    { 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f },
    32,
    32,
    0,
    0,
    &s_cam_main_viewport,
    3,
    8, 16, 312, 224,
    -160.0f,
    -120.0f,
    160.0f,
    120.0f,
};

AnimeCamera s_cam_main_config_machi = {
    { 350.0f, 17.0f, 250.0f },
    { 0.0f, 0.0f, 0.0f },
    0,
    0x1840,
    15.0f,
    2000.0f,
    { 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f },
    32,
    32,
    0,
    0,
    &s_cam_main_viewport,
    3,
    8, 16, 312, 224,
    -160.0f,
    -120.0f,
    160.0f,
    120.0f,
};

AnimeCamera s_cam_main_config_other = {
    { 350.0f, 17.0f, 250.0f },
    { 0.0f, 0.0f, 0.0f },
    0,
    0x1400,
    35.0f,
    3000.0f,
    { 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f },
    32,
    32,
    0,
    0,
    &s_cam_main_viewport,
    3,
    8, 16, 312, 224,
    -160.0f,
    -120.0f,
    160.0f,
    120.0f,
};

// <<<<< bss >>>>>
AnimeCamera     g_cam_main_camera[1];
AnimeCamera     g_cam_main_light_camera;
CameraRail      s_cam_main_rail_keys[30];
float           s_cam_main_rail_lengths[30];
float           s_cam_main_rail_length;
Vec3f           s_cam_main_rail_dirs[30];
unsigned char   s_cam_main_rail_point_count;
CameraRailPoint s_cam_main_rail_points[10];
unsigned char   s_cam_main_rail_candidate_count;
float           s_cam_main_rail_candidates[70];

// clang-format on

Task *cam_main_get_camera(Task *task)
{
    return task->Pcamera;
}

void cam_main_task_idle(Task *task, Obj *obj) {}

void cam_main_task_start(void)
{
    cam_main_stage_config(g_cam_main_camera);
    g_cam_main_camera->fovy =
        func_80003A94(289.0f, 240.0f / func_80003DC0(g_cam_main_camera->fovy));
#ifndef JAPAN_0
    g_cam_main_light_camera = g_cam_main_camera[0];
#endif
    g_pl_init_camera_task = (Task *)func_80035854(
        cam_main_task_idle, (unsigned int)g_cam_main_camera + ANIME_KIND_CAMERA, D_8006D920, 250.0f,
        15.0f, 250.0f, 0, 0, 0, 1.0f, 1.0f, 1.0f, 0, 0);
    g_pl_init_camera_object = (ObjSolid *)g_pl_init_camera_task->obj_head;
    g_pl_init_light_objects[0] = (ObjSolid *)func_80035EEC(g_pl_init_camera_task, 2, 1);
    func_80035A5C(g_pl_init_camera_task, (unsigned int)&g_cam_main_light_camera + ANIME_KIND_CAMERA,
                  D_8006E0F0, 0.0f, 0.0f, 0.0f, 0, 0, 0, 1.0f, 1.0f, 1.0f, 0, 0, 0);
    g_pl_init_light_objects[0]->hidden = 1;
    g_pl_init_joy_cam_model = (ObjSolid *)func_80035EEC(g_pl_init_camera_task, 2, 1);
    func_80035A5C(g_pl_init_camera_task, 0, NULL, 0.0f, 0.0f, 0.0f, 0, 0, 0, 1.0f, 1.0f, 1.0f, 0, 0,
                  0);
    g_pl_init_joy_cam_model->hidden = 1;
    g_pl_init_player->Pcamera = g_pl_init_camera_task;
    g_pl_init_player->Pjoypad = 0;
    g_pl_init_camera_task->Cactive = 1;
    g_sys_real.culling_disabled = 1;
}

void cam_main_stage_config(AnimeCamera *camera)
{
    float joy_distance;
    float swim_distance;

    if (g_sys_real.intended_stage_group == STAGE_GROUP_SIRO
        || g_sys_real.intended_stage_group == STAGE_GROUP_SHOP) {
        *camera = s_cam_main_config_siro;
        joy_distance = 32.5f;
        swim_distance = 40.0f;
    } else if (g_sys_real.intended_stage_group == STAGE_GROUP_MACHI) {
        *camera = s_cam_main_config_machi;
        joy_distance = 32.5f;
        swim_distance = 40.0f;
    } else {
        *camera = s_cam_main_config_other;
        joy_distance = 33.0f;
        swim_distance = 85.0f;
    }
    g_cam_main_modes[CAMERA_MODE_JOY_CAM].zooms[0].distance = joy_distance;
    g_cam_main_modes[CAMERA_MODE_SWIM].zooms[0].distance = swim_distance;
}

void cam_main_reset_to_stage(unsigned char mode)
{
    cam_main_stage_config(g_cam_main_camera);
    cam_main_task_reset(g_pl_init_camera_task, (ObjSolid *)g_pl_init_camera_task->obj_head);
}

void cam_main_ease_fov(Task *task, AnimeCamera *key)
{
    AnimeCamera config;
    unsigned short step;

    cam_main_stage_config(&config);
    step = config.fovy - key->fovy;
    if ((short)step > 0x100) {
        step = 0x100;
    }
    if ((short)step < -0x100) {
        step = -0x100;
    }
    key->fovy += step;
}

void cam_main_task_reset(Task *task, ObjSolid *obj)
{
    void (*steps[])(Task *, AnimeCamera *) = {
        cam_main_shift_player_near, cam_main_shift_player_pitch, cam_main_key_fixed,
        cam_main_key_behind,        cam_main_key_behind_offset,
    };
    float dir[3];
    float move[3];
    float sin;
    float cos;
    AnimeCamera *key = (AnimeCamera *)(obj->AModel & ANIME_REF_MASK);
    ObjSolid *model = obj;
    float distance;
    unsigned char mode = task->Cmode;
    unsigned char turn = task->Centry_param;
    unsigned char rail = task->Crail_index;
    int i;

    distance = task->Ctarget_distance;

    // clang-format off
    for (i = 1; i < 37; i++) { task->work.words[i] = 0; }
    // clang-format on

    task->Centry_param = turn;
    task->Cunk_50 = key->at.y;
    task->Crail_index = rail;
    g_pl_init_camera_object->header.pri = 0;
    task->Cunk_35 = 0x20;
    task->Cunk_36 = 8;
    task->Cunk_37 = 0x1C;
    task->Cunk_38 = 150;
    task->Cunk_3a = 4000;
    task->Ccurrent_mode = CAMERA_MODE_NONE;
    cam_main_set_mode(task, mode);
    task->Ctarget_distance = g_cam_main_modes[task->Cmode].zooms[task->Czoom_level].distance;
    task->Cpitch = g_cam_main_modes[task->Cmode].zooms[task->Czoom_level].pitch;
    task->Crail_max_radius = task->Crail_radius = task->Ctarget_distance * 180.0f / 140.0f;
    sin = func_80003F30(g_pl_init_player->Pangle + ANGLE_HALF, &cos);
    dir[0] = sin;
    dir[2] = cos;
    dir[1] = 0.0f;
    func_8001D718((Vec3f *)dir, (Vec3f *)move, &g_pl_init_player->Pground_normal);
    task->Clook_angle = func_80003A94(move[2], move[0]);
    g_cam_mode_eye_dist = task->Ctarget_distance;
    if (distance != 0.0f && task->exec[1] == cam_mode_update_siro) {
        g_cam_mode_eye_dist = distance;
    }
    task->Cyaw = ((task->Centry_param & 7) << 13) + task->Clook_angle;
    model->tx = 0.0f;
    model->ty = 0.0f;
    model->tz = 0.0f;
    steps[task->Centry_param >> 3](task, key);
    cam_main_key_place_eye(task, key);
    task->Cmode_bytes[1] = 0x88;
    task->Cunk_3e = 0x5A;
    task->Cunk_3f = 0x25;
    task->Cunk_40 = 120;
    task->Cunk_42 = 5000;
    task->Czoom_speed = 5;
    task->Czoom_changed = 0;
    task->Cfreeze_player = 0;
    func_80035214(task, cam_update_task_update);
    func_80035244(task, cam_look_task_late);
    g_pl_init_player->Pcontrol->held_dir_frames = 0;
    task->Clook_scale_target = task->Clook_scale = 0x100;
    for (i = 0; i < 15; i++) {
        task->Clook_blend_frames = 0;
        if (task->exec[0] != NULL && !((unsigned int)task->exec[0] & 0x800000)) {
            task->exec[0](task, task->obj_head);
        }
        if (task->exec[1] != NULL && !((unsigned int)task->exec[1] & 0x800000)) {
            task->exec[1](task, task->obj_head);
        }
        if (task->exec[2] != NULL && !((unsigned int)task->exec[2] & 0x800000)) {
            task->exec[2](task, task->obj_head);
        }
    }
}

void cam_main_shift_player_near(Task *task, AnimeCamera *key)
{
    cam_main_shift_player_objects(task, 20.0f);
    cam_main_key_try_fixed(task, key);
}

void cam_main_shift_player_pitch(Task *task, AnimeCamera *key)
{
    cam_main_shift_player_objects(task, func_80003D28(task->Cpitch) * task->Ctarget_distance);
    cam_main_key_try_fixed(task, key);
}

void cam_main_key_fixed(Task *task, AnimeCamera *key)
{
    cam_main_key_try_fixed(task, key);
}

void cam_main_key_behind(Task *task, AnimeCamera *key)
{
    if (!cam_main_key_try_fixed(task, key)) {
        cam_main_point_facing(task, key, 0, (task->Centry_param & 7) << 7);
    }
}

void cam_main_key_behind_offset(Task *task, AnimeCamera *key)
{
    if (!cam_main_key_try_fixed(task, key)) {
        cam_main_point_facing(task, key, task->Cyaw_shift, (task->Centry_param & 7) << 7);
    }
}

int cam_main_key_try_fixed(Task *task, AnimeCamera *key)
{
    if (task->exec[1] == cam_mode_update_rail) {
        cam_main_rail_setup(task, key);
    }
    if (task->exec[1] == cam_mode_update_rail || task->exec[1] == cam_mode_update_fixed) {
        task->Cyaw_shift = 0;
        cam_main_point_facing(task, key, 0, (task->Centry_param & 7) << 7);
        return 1;
    }
    return 0;
}

void cam_main_shift_player_objects(Task *task, float distance)
{
    float dir[3];
    float move[3];
    float sin;
    float cos;

    sin = func_80003F30(g_pl_init_player->Pangle, &cos);
    dir[0] = sin;
    dir[2] = cos;
    dir[1] = 0.0f;
    func_8001D718((Vec3f *)dir, (Vec3f *)move, &g_pl_init_player->Pground_normal);
    g_pl_init_player_head->tx = g_pl_init_player_follow_object->tx =
        g_pl_init_player_alpha_object->tx = g_pl_init_player_head->tx + move[0] * distance;
    g_pl_init_player_head->ty = g_pl_init_player_follow_object->ty =
        g_pl_init_player_alpha_object->ty = g_pl_init_player_head->ty + move[1] * distance;
    g_pl_init_player_head->tz = g_pl_init_player_follow_object->tz =
        g_pl_init_player_alpha_object->tz = g_pl_init_player_head->tz + move[2] * distance;
}

unsigned short cam_main_point_facing(Task *task, AnimeCamera *key, unsigned short step,
                                     unsigned short offset)
{
    AnimeCamera config;
    Vec3f dir;
    Vec3f view;
    float speed;
    unsigned short angle;
    float cos;

    key->at.x = g_pl_init_player_head->tx;
    key->at.z = g_pl_init_player_head->tz;
    task->Cyaw = g_cam_mode_point_yaw = cam_mode_point_angle(task, key);
    if (task->exec[1] == cam_mode_update_tou) {
        task->Cyaw += 0x8000;
    } else if (!offset && !step && g_cam_mode_point_dist < g_cam_mode_eye_dist) {
        g_cam_mode_eye_dist = g_cam_mode_point_dist;
    }
    dir.x = func_80003F30(g_pl_init_player->Pangle + ANGLE_HALF, &cos);
    dir.z = cos;
    dir.y = 0.0f;
    func_8001D718(&dir, &view, &g_pl_init_player->Pground_normal);
    angle = func_80003A94(view.z, view.x);
    if ((angle - task->Cyaw) & 0x8000) {
        task->Cyaw += step;
    } else {
        task->Cyaw -= step;
    }
    task->Cyaw += offset;
    return task->Cyaw;
}

void cam_main_key_place_eye(Task *task, AnimeCamera *key)
{
    ColHit ray;
    float scale;
    float dist;
    float sine;
    float cosine;
    Vec3f *offset;

    sine = func_80003D88(task->Cyaw, &cosine);
    g_cam_mode_eye_ground_dist = func_80003D28(task->Cpitch) * g_cam_mode_eye_dist;
    g_cam_mode_eye_offset.x = g_cam_mode_eye_ground_dist * cosine;
    g_cam_mode_eye_offset.z = g_cam_mode_eye_ground_dist * sine;
    g_cam_mode_eye_offset.y = func_80003CC8(task->Cpitch) * g_cam_mode_eye_dist;
    key->at.x = g_pl_init_player_head->tx;
    key->at.y = g_pl_init_player_head->ty;
    key->at.z = g_pl_init_player_head->tz;
    ray = func_8002C9D4(key->at.x, key->at.y, key->at.z, g_cam_mode_eye_offset.x,
                        g_cam_mode_eye_offset.y, g_cam_mode_eye_offset.z, 2000.0f);
    if (ray.result == COL_HIT) {
        dist = sqrtf(ray.hit_x * ray.hit_x + ray.hit_y * ray.hit_y + ray.hit_z * ray.hit_z);
        scale = 1.0 - (dist + 1.0) / g_cam_mode_eye_dist;
        if (0.0f < scale) {
            g_cam_mode_eye_offset.x *= scale;
            g_cam_mode_eye_offset.y *= scale;
            g_cam_mode_eye_offset.z *= scale;
        }
    }
    offset = &g_cam_mode_eye_offset;
    key->eye.x = offset->x + key->at.x;
    key->eye.y = offset->y + key->at.y;
    key->eye.z = offset->z + key->at.z;
}

void cam_main_rail_setup(Task *task, AnimeCamera *key)
{
    unsigned char i;
    unsigned char next;
    unsigned short angle;
    unsigned short best;
    unsigned char j;
    unsigned char nearest;
    Vec3f *dir;
    float length;
    Vec3f facing;
    Vec3f view;
    unsigned short diff;
    float cos;
    CameraRailPoint *entry;
    float base;

    task->Centry_param &= 0xF8;
    for (i = 0, dir = s_cam_main_rail_dirs; i < g_cam_main_rail_key_count; i++, dir++) {
        if (i == g_cam_main_rail_key_count - 1) {
            if (s_cam_main_rail_keys[g_cam_main_rail_key_count - 1].closed) {
                next = 0;
            } else {
                break;
            }
        } else {
            next = i + 1;
        }
        dir->x = (float)s_cam_main_rail_keys[i].x - (float)s_cam_main_rail_keys[next].x;
        dir->y = (float)s_cam_main_rail_keys[i].y - (float)s_cam_main_rail_keys[next].y;
        dir->z = (float)s_cam_main_rail_keys[i].z - (float)s_cam_main_rail_keys[next].z;
        length = sqrtf(dir->z * dir->z + (dir->x * dir->x + dir->y * dir->y));
        s_cam_main_rail_length = s_cam_main_rail_lengths[i] =
            (i ? s_cam_main_rail_lengths[i - 1] : 0) + length;
        func_8001D394(dir);
    }
    cam_main_rail_find_near(task, key);
    if (s_cam_main_rail_point_count >= 2) {
        best = 0xFFFF;
        view.x = func_80003F30(g_pl_init_player->Pangle + ANGLE_HALF, &cos);
        view.y = 0;
        view.z = cos;
        func_8001D718(&view, &facing, &g_pl_init_player->Pground_normal);
        angle = func_80003A94(facing.z, facing.x);
        for (j = 0; j < s_cam_main_rail_point_count; j++) {
            diff = angle - s_cam_main_rail_points[j].angle;
            if (diff & 0x8000) {
                diff = -diff;
            }
            if (diff < best) {
                best = diff;
                nearest = j;
            }
        }
    } else {
        nearest = j;
    }
    entry = &s_cam_main_rail_points[nearest];
    task->Cpoint_x = entry->x;
    task->Cpoint_y = entry->y;
    task->Cpoint_z = entry->z;
    i = entry->section;
    base = i ? s_cam_main_rail_lengths[i - 1] : 0;
    task->Crail_dist = entry->distance + base;
    if (task->Crail_dist >= s_cam_main_rail_length) {
        task->Crail_dist -= s_cam_main_rail_length;
    }
}

signed char cam_main_rail_move(Task *task, AnimeCamera *key)
{
    float limit = 6.0f;
    unsigned char i;
    unsigned char j;
    unsigned char next;
    unsigned char section;
    float best;
    unsigned char nearest;
    float diff;
    float pos;
    float target;
    float along;
    float start;
    signed char result = -1;
    signed char moved = 0;
    float t;
    CameraRailPoint *point;
    CameraRail *from;
    CameraRail *to;

    cam_main_rail_find_near(task, key);
    if (cam_main_rail_find_point(task) == 0) {
        return result;
    }
    best = 1000000.0f;
    for (i = 0; i < s_cam_main_rail_candidate_count; i++) {
        if (s_cam_main_rail_point_count >= 2) {
            for (j = 0; j < s_cam_main_rail_point_count; j++) {
                diff = cam_main_rail_distance_to(j, s_cam_main_rail_candidates[i]);
                if (ABS(diff) < ABS(best)) {
                    nearest = j;
                    best = diff;
                    along = s_cam_main_rail_candidates[i];
                }
            }
        } else {
            diff = cam_main_rail_distance_to(0, s_cam_main_rail_candidates[i]);
            if (ABS(diff) < ABS(best)) {
                nearest = 0;
                best = diff;
                along = s_cam_main_rail_candidates[i];
            }
        }
    }
    if (task->Coccluded_sides & 0x80) {
        limit *= 2;
    }
    if (limit < ABS(best)) {
        if (best < -limit) {
            best = -limit;
        }
        if (limit < best) {
            best = limit;
        }
        pos = along + best;
        target = pos;
        if (pos < 0) {
            if (s_cam_main_rail_keys[g_cam_main_rail_key_count - 1].closed) {
                target = s_cam_main_rail_lengths[g_cam_main_rail_key_count - 1] + pos;
            } else {
                target = 0;
            }
        } else if (s_cam_main_rail_keys[g_cam_main_rail_key_count - 1].closed) {
            if (s_cam_main_rail_lengths[g_cam_main_rail_key_count - 1] < pos) {
                target = pos - s_cam_main_rail_lengths[g_cam_main_rail_key_count - 1];
            }
        } else if (s_cam_main_rail_lengths[g_cam_main_rail_key_count - 2] < pos) {
            target = s_cam_main_rail_lengths[g_cam_main_rail_key_count - 2];
        }
        start = 0;
        for (section = 0; section < g_cam_main_rail_key_count; section++) {
            if (section == g_cam_main_rail_key_count - 1) {
                if (s_cam_main_rail_keys[g_cam_main_rail_key_count - 1].closed) {
                    next = 0;
                } else {
                    break;
                }
            } else {
                next = section + 1;
            }
            if (target < s_cam_main_rail_lengths[section]) {
                break;
            }
            start = s_cam_main_rail_lengths[section];
        }
        along = target;
        t = (along - start)
          / (s_cam_main_rail_lengths[section]
             - (section ? s_cam_main_rail_lengths[section - 1] : 0));
        point = &s_cam_main_rail_points[nearest];
        from = &s_cam_main_rail_keys[next];
        to = &s_cam_main_rail_keys[section];
        point->x = ((float)from->x - (float)to->x) * t + (float)to->x;
        point->y = ((float)from->y - (float)to->y) * t + (float)to->y;
        point->z = ((float)from->z - (float)to->z) * t + (float)to->z;
        point->distance = (s_cam_main_rail_lengths[section]
                           - (section ? s_cam_main_rail_lengths[section - 1] : 0))
                        * t;
        point->section = section;
        moved = 1;
    }
    task->Cpoint_x = s_cam_main_rail_points[nearest].x;
    task->Cpoint_y = s_cam_main_rail_points[nearest].y;
    task->Cpoint_z = s_cam_main_rail_points[nearest].z;
    section = s_cam_main_rail_points[nearest].section;
    task->Crail_dist = (section ? s_cam_main_rail_lengths[section - 1] : 0)
                     + s_cam_main_rail_points[nearest].distance;
    if (task->Crail_dist >= s_cam_main_rail_length) {
        task->Crail_dist -= s_cam_main_rail_length;
    }
    result = moved;
    return result;
}

int cam_main_rail_find_point(Task *task)
{
    unsigned char i;
    unsigned char next;
    float dx;
    float dy;
    float dz;
    float rx;
    float ry;
    float rz;
    float t;
    float off;

    for (i = 0; i < g_cam_main_rail_key_count; i++) {
        if (i == g_cam_main_rail_key_count - 1) {
            if (s_cam_main_rail_keys[g_cam_main_rail_key_count - 1].closed) {
                next = 0;
            } else {
                break;
            }
        } else {
            next = i + 1;
        }
        if (task->Crail_dist < s_cam_main_rail_lengths[i]) {
            t = (task->Crail_dist - (i ? s_cam_main_rail_lengths[i - 1] : 0))
              / (s_cam_main_rail_lengths[i] - (i ? s_cam_main_rail_lengths[i - 1] : 0));
            task->Cpoint_x =
                (float)s_cam_main_rail_keys[i].x
                + ((float)s_cam_main_rail_keys[next].x - (float)s_cam_main_rail_keys[i].x) * t;
            task->Cpoint_y =
                (float)s_cam_main_rail_keys[i].y
                + ((float)s_cam_main_rail_keys[next].y - (float)s_cam_main_rail_keys[i].y) * t;
            task->Cpoint_z =
                (float)s_cam_main_rail_keys[i].z
                + ((float)s_cam_main_rail_keys[next].z - (float)s_cam_main_rail_keys[i].z) * t;
            break;
        }
    }
    if (i >= g_cam_main_rail_key_count) {
        return 0;
    }
    s_cam_main_rail_candidate_count = 0;
    for (i = 0; i < g_cam_main_rail_key_count; i++) {
        if (i == g_cam_main_rail_key_count - 1) {
            if (s_cam_main_rail_keys[g_cam_main_rail_key_count - 1].closed) {
                next = 0;
            } else {
                break;
            }
        } else {
            next = i + 1;
        }
        dx = s_cam_main_rail_keys[next].x - s_cam_main_rail_keys[i].x;
        rx = task->Cpoint_x - s_cam_main_rail_keys[i].x;
        if ((dx >= 0 ? rx : -rx) < 0) {
            continue;
        }
        dy = s_cam_main_rail_keys[next].y - s_cam_main_rail_keys[i].y;
        ry = task->Cpoint_y - s_cam_main_rail_keys[i].y;
        if ((dy >= 0 ? ry : -ry) < 0) {
            continue;
        }
        dz = s_cam_main_rail_keys[next].z - s_cam_main_rail_keys[i].z;
        rz = task->Cpoint_z - s_cam_main_rail_keys[i].z;
        if ((dz >= 0 ? rz : -rz) < 0) {
            continue;
        }
        if (ABS(dx) > ABS(dz)) {
            if (ABS(dx) > ABS(dy)) {
                t = rx / dx;
                off = dy * t;
                if (ABS(off - ry) >= 0.1 || ABS(dz * t - rz) >= 0.1) {
                    continue;
                }
            } else {
                t = ry / dy;
                off = dx * t;
                if (ABS(off - rx) >= 0.1 || ABS(dz * t - rz) >= 0.1) {
                    continue;
                }
            }
        } else {
            if (ABS(dz) > ABS(dy)) {
                t = rz / dz;
                off = dx * t;
                if (ABS(off - rx) >= 0.1 || ABS(dy * t - ry) >= 0.1) {
                    continue;
                }
            } else {
                t = ry / dy;
                off = dx * t;
                if (ABS(off - rx) >= 0.1 || ABS(dz * t - rz) >= 0.1) {
                    continue;
                }
            }
        }
        if (s_cam_main_rail_candidate_count >= 3) {
            PRINTF(("ERROR!! tou_lens_max が TOU_LENS_MAX を超えました。\n"));
            break;
        }
        s_cam_main_rail_candidates[s_cam_main_rail_candidate_count] =
            (i ? s_cam_main_rail_lengths[i - 1] : 0)
            + (s_cam_main_rail_lengths[i] - (i ? s_cam_main_rail_lengths[i - 1] : 0)) * t;
        s_cam_main_rail_candidate_count++;
    }
    return s_cam_main_rail_candidate_count;
}

float cam_main_rail_distance_to(unsigned char point, float distance)
{
    CameraRailPoint *entry = &s_cam_main_rail_points[point];
    float pos =
        (entry->section ? s_cam_main_rail_lengths[entry->section - 1] : 0.0f) + entry->distance;
    float result = pos - distance;
    float diff = result;
    float other;

    if (s_cam_main_rail_keys[g_cam_main_rail_key_count - 1].closed) {
        other =
            s_cam_main_rail_lengths[g_cam_main_rail_key_count - 1] - (diff < 0.0f ? -diff : diff);
        if (other < (diff < 0.0f ? -diff : diff)) {
            result = diff > 0.0f ? -other : other;
        }
    }
    return result;
}

void cam_main_rail_find_near(Task *task, AnimeCamera *key)
{
    float radius_sq;
    float rel[3];
    float local[3];
    Vec3f *dir = s_cam_main_rail_dirs;
    float radius;
    float best;
    float nearest[3];
    float sum_sq;
    float dist;

    float half;
    float inside;
    ObjSolid *player;
    Vec3f *near_dir;
    unsigned char near_i;
    unsigned char near_next;
    unsigned char i;
    unsigned char next;
    CameraRail *rail;

    radius = task->Crail_radius;
    s_cam_main_rail_point_count = 0;
    best = 100000.0f;
    for (i = 0; i < g_cam_main_rail_key_count; i++, dir++) {
        radius_sq = radius * radius;
        if (i == g_cam_main_rail_key_count - 1) {
            if (s_cam_main_rail_keys[g_cam_main_rail_key_count - 1].closed) {
                next = 0;
            } else {
                break;
            }
        } else {
            next = i + 1;
        }
        player = g_pl_init_player_head;
        rail = &s_cam_main_rail_keys[next];
        rel[0] = player->tx - rail->x;
        rel[1] = player->ty - rail->y;
        rel[2] = player->tz - rail->z;
        func_8001D460((Vec3f *)rel, (Vec3f *)local, dir);
        sum_sq = local[0] * local[0] + local[1] * local[1];
        dist = sqrtf(sum_sq);
        if (dist < best) {
            nearest[0] = nearest[1] = 0;
            nearest[2] = local[2];
            best = dist;
            near_i = i;
            near_next = next;
        }
        if (sum_sq < radius_sq) {
            inside = radius_sq - sum_sq;
            half = sqrtf(inside);
            if (0.0f <= local[2] + half
                && local[2] - half
                       < s_cam_main_rail_lengths[i] - (i ? s_cam_main_rail_lengths[i - 1] : 0.0f)) {
                if (local[2] < half) {
                    if (i + 2 == g_cam_main_rail_key_count
                        && !s_cam_main_rail_keys[g_cam_main_rail_key_count - 1].closed) {
                        cam_main_rail_add_point(dir, i, next, 0.0f);
                    }
                } else {
                    cam_main_rail_add_point(dir, i, next, local[2] - half);
                }
                if (s_cam_main_rail_lengths[i] - (i ? s_cam_main_rail_lengths[i - 1] : 0.0f)
                    < local[2] + half) {
                    if (!i && !s_cam_main_rail_keys[g_cam_main_rail_key_count - 1].closed) {
                        cam_main_rail_add_point(dir, i, next,
                                                s_cam_main_rail_lengths[i]
                                                    - (i ? s_cam_main_rail_lengths[i - 1] : 0.0f));
                    }
                } else {
                    cam_main_rail_add_point(dir, i, next, local[2] + half);
                }
            }
        }
    }
    if (s_cam_main_rail_point_count == 0) {
        half = nearest[2];
        if (half < 0.0f) {
            half = 0.0f;
        }
        if (s_cam_main_rail_lengths[near_i] - (near_i ? s_cam_main_rail_lengths[near_i - 1] : 0.0f)
            < half) {
            half = s_cam_main_rail_lengths[near_i]
                 - (near_i ? s_cam_main_rail_lengths[near_i - 1] : 0.0f);
        }
        near_dir = &s_cam_main_rail_dirs[near_i];
        cam_main_rail_add_point(near_dir, near_i, near_next, half);
    }
}

void cam_main_rail_add_point(Vec3f *dir, unsigned char section, unsigned char key, float distance)
{
    Vec3f pos;
    Vec3f offset;
    CameraRail *rail;
    CameraRailPoint *point;
    unsigned short angle;
    unsigned char count;
    float start;

    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = distance;
    if (s_cam_main_rail_point_count < 10) {
        func_8001D5B8(&offset, &pos, dir);
        rail = &s_cam_main_rail_keys[key];
        pos.x += rail->x;
        pos.y += rail->y;
        pos.z += rail->z;
        angle = func_80003A94(pos.z - g_pl_init_player_head->tz, pos.x - g_pl_init_player_head->tx);
        count = s_cam_main_rail_point_count;
        point = &s_cam_main_rail_points[count];
        point->angle = angle;
        point->x = pos.x;
        point->y = pos.y;
        point->z = pos.z;
        start = section ? s_cam_main_rail_lengths[section - 1] : 0.0f;
        point->distance = s_cam_main_rail_lengths[section] - start - offset.z;
        point->section = section;
        s_cam_main_rail_point_count = count + 1;
    } else {
        PRINTF(("ERROR!! rail_tpt_max が RAIL_TPT_MAX を超えました。\n"));
    }
}

void cam_main_rail_load(Task *task)
{
    unsigned char *file = amemAlloc(g_sys->memory_blocks, FILE_RAM_SIZE(file_7));
    unsigned int *offsets;
    CameraRail *key;
    CameraRail *end;

    func_80001C00(FILE_7, file);
    offsets = (unsigned int *)(file + (unsigned int)D_88);
    key = (CameraRail *)(offsets[task->Crail_index] - FILE_RAM_START(file_7) + (unsigned int)file);
    end = (CameraRail *)(offsets[task->Crail_index + 1] - FILE_RAM_START(file_7)
                         + (unsigned int)file);
    if (end - key >= 30) {
        PRINTF(("ERROR!! rail_no_max が RAIL_MAX を超えてます。\n"));
        end = key + 30;
    }
    g_cam_main_rail_key_count = 0;
    while (key < end) {
        s_cam_main_rail_keys[g_cam_main_rail_key_count++] = *key;
        key++;
    }
    amemFree(g_sys->memory_blocks, file);
}

// clang-format off
CameraMode g_cam_main_modes[CAMERA_MODE_COUNT] = {
    { "SIRO", 0, 1, 3, { { 40.0f, 0x900 }, { 70.0f, 0x900 }, { 100.0f, 0x900 } }, cam_mode_update_siro, 0x0 },
    { "DOUCHYU", 0, 1, 3, { { 50.0f, 0x700 }, { 80.0f, 0x700 }, { 120.0f, 0x700 } }, cam_mode_update_siro, 0x0 },
    { "MACHI", 0, 1, 3, { { 40.0f, 0x40 }, { 50.0f, 0xA0 }, { 70.0f, 0x140 } }, cam_mode_update_siro, 0x0 },
    { "SEMAI", 0, 1, 3, { { 40.0f, 0x500 }, { 50.0f, 0x500 }, { 60.0f, 0x500 } }, cam_mode_update_siro, 0x0 },
    { "HEIKOU", 0, 0, 3, { { 40.0f, 0x100 }, { 50.0f, 0x100 }, { 70.0f, 0x300 } }, cam_mode_update_heikou, 0x0 },
    { "TOU", 0, 2, 3, { { 80.0f, 0x80 }, { 160.0f, 0x240 }, { 260.0f, 0x700 } }, cam_mode_update_tou, 0x0 },
    { "G_TOU", 0, 2, 3, { { 80.0f, 0x80 }, { 160.0f, 0x240 }, { 260.0f, 0x700 } }, cam_mode_update_g_tou, 0x0 },
    { "TOU2", 0, 2, 3, { { 80.0f, 0x80 }, { 160.0f, 0x240 }, { 260.0f, 0x700 } }, cam_mode_update_tou, 0x2AAA },
    { "G_TOU2", 0, 2, 3, { { 80.0f, 0x80 }, { 160.0f, 0x240 }, { 260.0f, 0x700 } }, cam_mode_update_g_tou, 0x2AAA },
    { "SWIM", 0, 0, 1, { { 40.0f, 0x100 }, { 0.0f, 0x0 }, { 0.0f, 0x0 } }, cam_mode_update_swim, 0x0 },
    { "UPDOWN", 0, 2, 3, { { 50.0f, 0x100 }, { 95.0f, 0x100 }, { 140.0f, 0x300 } }, cam_mode_update_fixed, 0x0 },
    { "KOTEI", 2, 2, 3, { { 50.0f, 0x100 }, { 95.0f, 0x100 }, { 140.0f, 0x300 } }, cam_mode_update_fixed, 0x0 },
    { "KOTEI2", 6, 1, 3, { { 100.0f, 0x100 }, { 230.0f, 0x100 }, { 350.0f, 0x100 } }, cam_mode_update_fixed, 0x0 },
    { "KOTEI3", 4, 1, 3, { { 100.0f, 0x100 }, { 230.0f, 0x400 }, { 350.0f, 0x800 } }, cam_mode_update_fixed, 0x0 },
    { "TOU_H", 0, 1, 3, { { 100.0f, 0x100 }, { 160.0f, 0x300 }, { 250.0f, 0xC00 } }, cam_mode_update_tou, 0x0 },
    { "G_TOU_H", 0, 1, 3, { { 100.0f, 0x100 }, { 160.0f, 0x300 }, { 250.0f, 0xC00 } }, cam_mode_update_g_tou, 0x0 },
    { "RAIL", 2, 0, 1, { { 100.0f, 0x100 }, { 0.0f, 0x0 }, { 0.0f, 0x0 } }, cam_mode_update_rail, 0x0 },
    { "JOY CAM", 0, 0, 1, { { 23.0f, 0xFE00 }, { 0.0f, 0x0 }, { 0.0f, 0x0 } }, cam_mode_update_joy_cam, 0x0 },
};
// clang-format on

void cam_main_set_mode(Task *task, unsigned char mode)
{
    CameraMode *info;

    if (mode == CAMERA_MODE_COUNT) {
        mode = CAMERA_MODE_SIRO;
    }
    if (task->Ccurrent_mode != mode) {
        info = &g_cam_main_modes[mode];
        task->Cstill_frames = 0xFF;
        task->Cmode_flags = info->mode_flags;
        task->Czoom_changed = 1;
        if (task->Ccurrent_mode != CAMERA_MODE_JOY_CAM) {
            task->Czoom_level = info->zoom;
        } else {
            task->Czoom_level = 0;
        }
        if (mode != CAMERA_MODE_JOY_CAM) {
            task->Clook_scale_target = 0x100;
        }
        task->Cyaw_shift = info->yaw_shift;
        task->exec[1] = info->update;
        task->Cblocked_sides = task->Cswing_away = 0;
        if (task->exec[1] == cam_mode_update_heikou) {
            task->Cyaw = g_cam_mode_eye_yaw;
        }
    }
    task->Cmode = mode;
    task->Ccurrent_mode = mode;
}
