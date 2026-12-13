#include "douchu/cam_update.h"
#include "common.h"
#include "douchu/pl_init.h"
#include "douchu/cam_main.h"
#include "douchu/cam_mode.h"
#include "douchu/cam_look.h"
#include "sys/gfx_util.h"
#include "sys/math.h"
#include "sys/sys.h"
#include "unk.h"

#pragma intrinsic(sqrtf)

int cam_update_place_key(Task *task, AnimeCamera *motion);
void cam_update_ease_width(Task *task, AnimeCamera *motion);
int cam_update_follow_facing(Task *task);

// clang-format off

// <<<<< data >>>>>
unsigned char s_cam_update_object_hidden = 0;

// <<<<< bss >>>>>
unsigned short g_cam_update_pitch_target;
unsigned char  g_cam_update_mode_request;

// clang-format on

void cam_update_task_update(Task *task, ObjSolid *obj)
{
    AnimeCamera *motion = (AnimeCamera *)(obj->AModel & ANIME_REF_MASK);

    if (g_pl_init_camera_object->hidden != 0) {
        s_cam_update_object_hidden = g_pl_init_camera_object->hidden;
    }
    g_pl_init_player->Pjoy_cam_request = 0;
    g_cam_mode_player_move = CAMERA_SOLID_WORK(g_pl_init_camera_object)->player_dist;
    CAMERA_SOLID_WORK(g_pl_init_camera_object)->player_dist = 0.0f;
    if (g_cam_mode_player_move < 0.0001
        && (g_sys_real.player_controller[0].stick_magnitude < 0.1
            || ((g_pl_init_player->Pcontrol->forced_move & 2)
                && g_pl_init_player->Pcontrol->forced_speed < 0.1))) {
        if (task->Cstill_frames != 0xFF) {
            task->Cstill_frames++;
        }
    } else {
        task->Cstill_frames = 0;
        task->Clook_scale_target = 0x100;
    }
    cam_mode_view_refresh(motion);
    g_cam_mode_key_point_yaw = cam_mode_point_angle(task, motion);
    g_cam_mode_key_yaw = func_80003A94(motion->eye.z - motion->at.z, motion->eye.x - motion->at.x);
    task->exec[1] = (TaskFunc)((unsigned int)task->exec[1] & 0xFF7FFFFF);
    if (obj->hidden != 0 || task->Cactive == 0 || g_pl_init_player->Ptalk_fg >= 4
        || task->exec[2] != cam_look_task_late) {
        task->exec[1] = (TaskFunc)((unsigned int)task->exec[1] | 0x800000);
    }
    if (obj->hidden != 0 || task->Cactive == 0 || g_pl_init_player->Ptalk_fg >= 4) {
        return;
    }
    cam_main_ease_fov(task, motion);
    if ((task->Crequested_mode != task->Ccurrent_mode || task->Cmode == task->Ccurrent_mode)
        && task->Crequested_mode != CAMERA_MODE_NONE) {
        task->Cmode = task->Crequested_mode;
    }
    g_cam_update_mode_request = task->Cmode;
    if (g_pl_init_player->Pmermaid != 0) {
        task->Cmode = CAMERA_MODE_SWIM;
    }
    if (task->Cfocus_override != 0) {
        task->Cmode = CAMERA_MODE_JOY_CAM;
    }
    if (task->Ccurrent_mode != task->Cmode) {
        cam_main_set_mode(task, task->Cmode);
        task->Cflags = 0;
        task->Czoom_changed = 1;
    } else {
        cam_main_set_mode(task, task->Cmode);
    }
    task->Cunk_03 = 0;
    cam_mode_view_refresh(motion);
    cam_update_place_key(task, motion);
    cam_mode_view_refresh(motion);
    cam_update_ease_width(task, motion);
    cam_update_set_pitch(task, motion);
    cam_update_follow_facing(task);
    if (task->exec[1] == NULL || ((unsigned int)task->exec[1] & 0x800000)
        || task->Cmode == CAMERA_MODE_JOY_CAM) {
        return;
    }
    cam_mode_key_move(task, motion);
}

int cam_update_place_key(Task *task, AnimeCamera *motion)
{
    float sin;
    float q;
    Vec3f v;
    Vec3f out;
    float scaled;
    float root;
    float target[3];
    float dist;
    float *offset = CAMERA_SOLID_WORK((ObjSolid *)task->obj_head)->offset;
    unsigned int angle;

    angle = func_80003A94(240.0f, 289.0f / func_80003DC0(motion->fovy));
    scaled = (float)angle * 0.55;
    sin = func_80003DC0(scaled);
    dist = task->Clook_scale * (g_cam_mode_eye_dist * sin) / 256;
    v.z = func_80003D88(task->Clook_angle, &v.x);
    v.y = 0.0f;
    func_8001D394(&v);
    func_8001D460(&v, &out, &g_cam_mode_view_dir);
    out.z = 0.0f;
    if (task->Cmode != CAMERA_MODE_JOY_CAM) {
        target[0] = g_pl_init_player_follow_object->tx - motion->eye.x;
        target[1] = (g_pl_init_player_head->ty + g_pl_init_player_follow_object->ty) * 0.5
                  - motion->eye.y + 20.0;
        target[2] = g_pl_init_player_follow_object->tz - motion->eye.z;
    } else {
        target[0] = g_pl_init_joy_cam_model->tx - motion->eye.x;
        target[1] = (g_pl_init_player_head->ty + g_pl_init_player_follow_object->ty) * 0.5
                  - motion->eye.y + 20.0;
        target[2] = g_pl_init_joy_cam_model->tz - motion->eye.z;
    }
    if (task->Clook_angle == task->Csettled_look_angle || task->Clook_blend_frames == 0) {
        offset[0] = out.x;
        offset[1] = out.y;
        task->Clook_blend_frames = 0;
        task->Csettled_look_angle = task->Clook_angle;
    } else {
        offset[0] = offset[0] + (out.x - offset[0]) / (task->Clook_blend_frames + 1.0f);
        offset[1] = offset[1] + (out.y - offset[1]) / (task->Clook_blend_frames + 1.0f);
        task->Clook_blend_frames--;
    }
    root = sqrtf(g_cam_mode_eye_dist * g_cam_mode_eye_dist - dist * dist * 0.25);
    if ((g_cam_mode_eye_dist < 0.0f ? -g_cam_mode_eye_dist : g_cam_mode_eye_dist) < 0.00001) {
        return 0;
    }
    q = dist * root / g_cam_mode_eye_dist;
    out.x = offset[0] * -q;
    out.y = offset[1] * -q;
    out.z = -dist * dist / (2 * root);
    func_8001D5B8(&out, &v, &g_cam_mode_view_dir);
    target[0] += v.x;
    target[1] += v.y;
    target[2] += v.z;
    if (task->Ctarget_blend_frames != 0) {
        target[0] = (target[0] + g_cam_mode_eye_offset.x) / (task->Ctarget_blend_frames + 1.0f)
                  - g_cam_mode_eye_offset.x;
        target[1] = (target[1] + g_cam_mode_eye_offset.y) / (task->Ctarget_blend_frames + 1.0f)
                  - g_cam_mode_eye_offset.y;
        target[2] = (target[2] + g_cam_mode_eye_offset.z) / (task->Ctarget_blend_frames + 1.0f)
                  - g_cam_mode_eye_offset.z;
        task->Ctarget_blend_frames--;
    }
    v.x = motion->eye.x - motion->at.x;
    v.y = motion->eye.y - motion->at.y;
    v.z = motion->eye.z - motion->at.z;
    g_cam_update_pitch_target = func_80003A94(v.y, sqrtf(v.z * v.z + v.x * v.x));
    motion->at.x = target[0] + motion->eye.x;
    motion->at.y = target[1] + motion->eye.y;
    motion->at.z = target[2] + motion->eye.z;
    return 0;
}

void cam_update_ease_width(Task *task, AnimeCamera *motion)
{
    if (task->Clook_scale_target < task->Clook_scale) {
        if (task->Clook_scale - task->Clook_scale_target < 16) {
            task->Clook_scale = task->Clook_scale_target;
        } else {
            task->Clook_scale -= 16;
        }
    } else {
        if (task->Clook_scale < task->Clook_scale_target) {
            task->Clook_scale += 2;
        }
        if (task->Clook_scale_target < task->Clook_scale) {
            task->Clook_scale = task->Clook_scale_target;
        }
    }
}

void cam_update_set_pitch(Task *task, AnimeCamera *motion)
{
    Vec3f out;
    Vec3f dir;
    unsigned short angle;

    angle = g_cam_main_modes[task->Cmode].zooms[task->Czoom_level].pitch;
    if (g_pl_init_player->Pcontrol->water_kind != 0) {
        angle = 0x600;
    }
    task->Cpitch = angle;
    if (task->Cmode != CAMERA_MODE_JOY_CAM) {
        dir.x = motion->eye.x - g_pl_init_player_follow_object->tx;
        dir.z = motion->eye.z - g_pl_init_player_follow_object->tz;
        dir.y = 0.0f;
        if (func_8001D394(&dir)) {
            func_8001D460(&g_pl_init_player->Pfloor_normal, &out, &dir);
            out.x = 0.0f;
            if (out.z < 0.0f) {
                if (func_8001D394(&out)) {
                    if (task->Cmode_h != 0) {
                        func_80003A94(-out.z, out.y);
                    }
                }
            }
        }
    }
    cam_update_clamp_pitch(&task->Cpitch);
}

void cam_update_clamp_pitch(unsigned short *angle)
{
    if (!(*angle & 0x8000)) {
        if (*angle >= 0x3001) {
            *angle = 0x3000;
        }
    } else if (*angle < 0xDA00) {
        *angle = 0xDA00;
    }
}

int cam_update_follow_facing(Task *task)
{
    Vec3f vec;
    Vec3f out;
    float speed;
    float abs_speed;
    float cos;
    unsigned short angle;

    func_80003D88(task->Cpitch, &cos);
    speed = g_cam_mode_eye_dist * cos;
    if (speed < 0.0f) {
        abs_speed = -speed;
    } else {
        abs_speed = speed;
    }
    if (abs_speed < 0.00001) {
        return;
    }
    vec.x = func_80003F30(g_pl_init_player->Pangle + ANGLE_HALF, &cos);
    vec.z = cos;
    vec.y = 0.0f;
    func_8001D718(&vec, &out, &g_pl_init_player->Pground_normal);
    angle = func_80003A94(out.z, out.x);
    if ((unsigned short)(angle - task->Clook_angle + 0x800) >= 0x1000
        && (unsigned short)(angle - task->Clast_look_angle + 0x800) < 0x1000) {
        task->Cturn_frames++;
    } else {
        task->Cturn_frames = 0;
    }
    if (task->Cturn_frames >= 5) {
        task->Cturn_frames = 4;
        task->Clook_angle = angle;
        task->Clook_blend_frames = 30;
    }
    task->Clast_look_angle = angle;
}
