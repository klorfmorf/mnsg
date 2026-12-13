#include "douchu/cam_look.h"
#include "common.h"
#include "douchu/pl_init.h"
#include "douchu/pl_move.h"
#include "douchu/cam_main.h"
#include "douchu/cam_update.h"
#include "douchu/cam_mode.h"
#include "douchu/pl_interact.h"
#include "douchu/pl_main.h"
#include "sys/anime.h"
#include "sys/gfx_data.h"
#include "sys/gfx_util.h"
#include "sys/math.h"
#include "sys/sys.h"
#include "data/ebisumaru_model.h"
#include "data/goemon_model.h"
#include "data/sasuke_model.h"
#include "data/yae_model.h"
#include "unk.h"

void cam_look_joy_cam_enter(Task *task);
void cam_look_joy_cam_exit(Task *task);
int cam_look_joy_cam_allowed(Task *task);

#pragma intrinsic(sqrtf)

void cam_look_zoom_buttons(Task *task, AnimeCamera *key);
void cam_look_turn_player_objects(Task *task, AnimeCamera *key);
void cam_look_joy_cam_show_model(void);
void cam_look_joy_cam_look_angles(unsigned short *yaw, unsigned short *pitch);
void cam_look_joy_cam_turn_light(unsigned short yaw, unsigned short pitch);
void cam_look_joy_cam_turn_model(unsigned short yaw, unsigned short pitch);

// clang-format off

// <<<<< data >>>>>
unsigned int s_cam_look_joy_cam_parts_1[] = {
    (unsigned int) g_goemon_model_head_dl,
    0,
};

unsigned int s_cam_look_joy_cam_parts_2[] = {
    (unsigned int) g_ebisumaru_model_head_dl,
    (unsigned int) g_ebisumaru_model_head_2_dl,
    0,
};

unsigned int s_cam_look_joy_cam_parts_3[] = {
    (unsigned int) g_sasuke_model_head_dl,
    (unsigned int) g_sasuke_model_head_2_dl,
    (unsigned int) g_sasuke_model_head_3_dl,
    0,
};

unsigned int s_cam_look_joy_cam_parts_4[] = {
    (unsigned int) g_yae_model_head_dl,
    (unsigned int) g_yae_model_head_2_dl,
    (unsigned int) g_yae_model_head_3_dl,
    (unsigned int) g_yae_model_head_4_dl,
    (unsigned int) g_yae_model_head_5_dl,
    (unsigned int) g_yae_model_head_6_dl,
    (unsigned int) g_yae_model_head_7_dl,
    0,
};

unsigned int s_cam_look_joy_cam_parts_5[] = {
    (unsigned int) g_goemon_model_isshoku_head_dl,
    0,
};

unsigned int *s_cam_look_joy_cam_part_lists[] = {
    s_cam_look_joy_cam_parts_1, s_cam_look_joy_cam_parts_2, s_cam_look_joy_cam_parts_3, s_cam_look_joy_cam_parts_4, s_cam_look_joy_cam_parts_5,
};

unsigned int s_cam_look_joy_cam_model_ids[] = {
    (unsigned int) g_goemon_model_joy_cam_head,
    (unsigned int) g_ebisumaru_model_joy_cam_head,
    (unsigned int) g_sasuke_model_joy_cam_head,
    (unsigned int) g_yae_model_joy_cam_head,
    (unsigned int) g_goemon_model_isshoku_head_dl,
};

LookLimits s_cam_look_look_limits[4] = {
    { 0xEC00, 0x0800, 0x3000, 0xF000, 0xD000, 0, 0x3000 }, { 0xEC00, 0x0800, 0x3000, 0xF000, 0xD000, 0, 0x3000 },
    { 0xEC00, 0x0200, 0x3000, 0xF000, 0xD000, 0, 0x3000 }, { 0xEC00, 0x0800, 0x3000, 0xF000, 0xD000, 0, 0x3000 },
};

// <<<<< bss >>>>>
unsigned char s_cam_look_joy_cam_saved_draw;

// clang-format on

void cam_look_task_late(Task *task, ObjSolid *obj)
{
    AnimeCamera *key = (AnimeCamera *)(obj->AModel & ANIME_REF_MASK);

    cam_look_turn_player_objects(task, key);
    if (obj->hidden == 0) {
        cam_look_zoom_buttons(task, key);
        if (task->Cactive) {
            task->Crequested_mode = task->Cmode = g_cam_update_mode_request;
            // clang-format off
            if (g_cam_update_mode_request) {}
            // clang-format on
            cam_look_joy_cam_show_model();
        }
    }
}

void cam_look_key_orbit(Task *task, unsigned short angle, float offset, float depth)
{
    ObjSolid *obj = (ObjSolid *)task->obj_head;
    AnimeCamera *key = (AnimeCamera *)(obj->AModel & ANIME_REF_MASK);
    float limit;
    float step[3];
    float move[3];
    float height;
    float length;
    float side;

    step[0] = step[1] = 0.0f;
    step[2] = g_cam_mode_eye_dist;
    limit = func_80003CC8(0x800) * g_cam_mode_eye_dist;
    if (limit < 0.1) {
        limit = 0.1f;
    }
    height = g_cam_mode_eye_dist - ABS(g_cam_mode_eye_offset.y);
    length = sqrtf(g_cam_mode_eye_ground_dist * g_cam_mode_eye_ground_dist + height * height);
    step[2] += depth;
    if (offset != 0.0f) {
        float square;
        float width;

        if (length - offset < limit
            && ((g_cam_mode_view_dir.y >= 0.0f) ? 0x8000 : 0) == ((angle - 0x4000) & 0x8000)) {
            if (length < limit) {
                angle = (g_cam_mode_view_dir.y >= 0.0f) ? 0x8000 : 0;
                offset = limit - length;
            } else {
                offset = limit - length;
            }
        }
        square = offset * offset;
        width = sqrtf(g_cam_mode_eye_dist * g_cam_mode_eye_dist - square / 4);
        side = offset * width / g_cam_mode_eye_dist;
        step[2] = g_cam_mode_eye_dist - square / (2 * g_cam_mode_eye_dist);
        step[0] = func_80003CC8(angle) * -side;
        step[1] = func_80003D28(angle) * side;
    }
    if (step[2] <= 1.0f) {
        step[2] = 1.0f;
    }
    if (step[2] >= 20000.0f) {
        step[2] = 20000.0f;
    }
    func_8001D5B8((Vec3f *)step, (Vec3f *)move, &g_cam_mode_view_dir);
    move[0] -= g_cam_mode_eye_offset.x;
    move[1] -= g_cam_mode_eye_offset.y;
    move[2] -= g_cam_mode_eye_offset.z;
    g_cam_mode_no_wall_probe = 1;
    cam_mode_key_shift_view(task, key, (Vec3f *)move, NULL, 0x3F00);
    if ((TaskFunc)((unsigned int)task->exec[1] & ~0x800000) != cam_mode_update_fixed) {
        if (!(ABS(offset) < 1e-05)) {
            task->Cyaw = g_cam_mode_eye_yaw;
            task->Cpitch = g_cam_mode_eye_pitch;
        }
        task->Cpitch_kept = 1;
    }
    task->Crequested_mode = task->Cmode = g_cam_update_mode_request;
}

void cam_look_zoom_buttons(Task *task, AnimeCamera *key)
{
    float step[3];
    float move[3];
    float last_distance = task->Ctarget_distance;
    unsigned short held;
    unsigned short pressed;
    unsigned short turn;
    unsigned short eighth = 0x2000;
    int can_look;
    float moved;
    int right;
    int left;
    float accel = 2.0f;
    float min_speed = -10.0f;
    float max_speed = 10.0f;

    moved = 0.0f;
    held = g_sys_real.controller_copy.button_held_down;
    pressed = g_sys_real.controller_copy.button_pressed;
    turn = 0;
    can_look = cam_look_joy_cam_allowed(g_pl_init_player);
    if (!can_look && task->Cfocus_override) {
        cam_look_joy_cam_exit(task);
    }
    if (!task->Czoom_changed && (held & R_TRIG)) {
        if (task->Czoom_level == 0) {
#ifdef JAPAN_0
            if (held & U_CBUTTONS) {
#else
            if ((pressed & U_CBUTTONS) && g_sys_real.intended_stage_id != 0x1AF) {
#endif
                g_pl_init_player->Pjoy_cam_request = 1;
                can_look = cam_look_joy_cam_allowed(g_pl_init_player);
                if (can_look && task->Cmode != CAMERA_MODE_JOY_CAM) {
                    cam_look_joy_cam_enter(task);
                }
            }
        } else if (pressed & U_CBUTTONS) {
            task->Czoom_level--;
            task->Czoom_changed = 1;
        }
        if (pressed & D_CBUTTONS) {
            if (task->Cfocus_override) {
                cam_look_joy_cam_exit(task);
            } else if (task->Czoom_level + 1 < g_cam_main_modes[task->Cmode].zoom_count) {
                task->Czoom_level++;
                task->Czoom_changed = 1;
            }
        }
    }
    if (task->Czoom_changed) {
        if (task->Ctarget_distance
            != g_cam_main_modes[task->Cmode].zooms[task->Czoom_level].distance) {
            if (g_cam_main_modes[task->Cmode].zooms[task->Czoom_level].distance
                < task->Ctarget_distance) {
                task->Cdistance_speed -= accel;
                if (task->Cdistance_speed < min_speed) {
                    task->Cdistance_speed = min_speed;
                }
                task->Ctarget_distance += task->Cdistance_speed;
                if (task->Ctarget_distance
                    <= g_cam_main_modes[task->Cmode].zooms[task->Czoom_level].distance) {
                    task->Ctarget_distance =
                        g_cam_main_modes[task->Cmode].zooms[task->Czoom_level].distance;
                    task->Cdistance_speed = 0.0f;
                }
            } else {
                task->Cdistance_speed += accel;
                if (task->Cdistance_speed > max_speed) {
                    task->Cdistance_speed = max_speed;
                }
                task->Ctarget_distance += task->Cdistance_speed;
                if (task->Ctarget_distance
                    >= g_cam_main_modes[task->Cmode].zooms[task->Czoom_level].distance) {
                    task->Ctarget_distance =
                        g_cam_main_modes[task->Cmode].zooms[task->Czoom_level].distance;
                    task->Cdistance_speed = 0.0f;
                }
            }
        }
        moved = task->Ctarget_distance - last_distance;
    }
    if (moved != 0.0f) {
        step[0] = step[1] = 0.0f;
        step[2] = moved;
        func_8001D5B8((Vec3f *)step, (Vec3f *)move, &g_cam_mode_view_dir);
        cam_mode_key_shift_view(task, key, (Vec3f *)move, NULL, 0);
        if ((TaskFunc)((unsigned int)task->exec[1] & ~0x800000) != cam_mode_update_fixed) {
            task->Cpitch = g_cam_mode_eye_pitch;
            task->Cpitch_kept = 1;
        }
    } else {
        task->Czoom_changed = 0;
    }
    if (task->Cturn_dir
        && (unsigned short)(task->Cturn_target_yaw - g_cam_mode_eye_yaw + 0x20) < 0x40) {
        task->Cturn_dir = 0;
    }
    if (held & R_TRIG) {
        if (pressed & L_CBUTTONS) {
            turn = 1;
        }
        if (pressed & R_CBUTTONS) {
            turn |= 2;
        }
        if ((turn & 3) == 0 && (turn & 3) == 3) {
            turn = 0;
        }
        if (turn) {
            task->Cturn_dir = turn;
            right = (turn & 1) ? eighth : 0;
            left = (turn & 2) ? eighth : 0;
            task->Cturn_target_yaw = task->Clook_angle
                                   + ((g_cam_mode_eye_yaw - task->Clook_angle + 0x1000) & 0xE000)
                                   + right - left;
        }
    }
}

int cam_look_joy_cam_allowed(Task *task)
{
#ifdef JAPAN_0
    if (!pl_interact_in_idle_state(task)) {
        return 0;
    }
    if (task->Ppushed != 0 || task->Pcontrol->velocity_length > 0.08) {
#else
    if (!pl_interact_in_idle_state(task) || func_8003F1D8() || task->Ppushed != 0
        || task->Pcontrol->velocity_length > 0.08 || g_pl_init_camera_task->Cstill_frames == 0) {
#endif
        return 0;
    }
    return 1;
}

void cam_look_joy_cam_enter(Task *task)
{
    LIGHT_SOLID_WORK(g_pl_init_light_objects[0])->look_yaw =
        LIGHT_SOLID_WORK(g_pl_init_light_objects[0])->look_pitch = 0;
    LIGHT_SOLID_WORK(g_pl_init_light_objects[0])->start_view[0] =
        g_cam_main_camera[0].eye.x - g_cam_main_camera[0].at.x;
    LIGHT_SOLID_WORK(g_pl_init_light_objects[0])->start_view[1] =
        g_cam_main_camera[0].eye.y - g_cam_main_camera[0].at.y;
    LIGHT_SOLID_WORK(g_pl_init_light_objects[0])->start_view[2] =
        g_cam_main_camera[0].eye.z - g_cam_main_camera[0].at.z;
#ifndef JAPAN_0
    LIGHT_SOLID_WORK(g_pl_init_light_objects[0])->start_yaw =
        func_80003A94(g_cam_main_camera[0].eye.z - g_pl_init_player_head->tz,
                      g_cam_main_camera[0].eye.x - g_pl_init_player_head->tx);
    LIGHT_SOLID_WORK(g_pl_init_light_objects[0])->start_look_scale =
        g_pl_init_camera_task->Clook_scale;
#endif
    task->Cjoy_step = 0;
    task->Cfocus_override = 1;
    task->Ctarget_blend_frames = 4;
    func_80221F70_5DD440();
}

void cam_look_joy_cam_exit(Task *task)
{
    if (task->Cjoy_step < 2) {
        task->Cjoy_step = 2;
    }
}

void cam_look_turn_player_objects(Task *task, AnimeCamera *key)
{
    float sin;
    float cos;
    unsigned short angle;

#ifdef JAPAN_0
    if (g_pl_init_player->Pstate < PLAYER_STATE_HOT_IDLE
        || g_pl_init_player->Pstate >= PLAYER_STATE_TIPTOE) {
#else
    if (g_pl_init_player->Pstate < PLAYER_STATE_HOT_IDLE
        || g_pl_init_player->Pstate >= PLAYER_STATE_TIPTOE || (g_sys_real.player_event_mode & 3)) {
#endif
        task->Cidle_face_angle = g_pl_init_player->Pangle;
        return;
    }
    if (!(task->Cidle_face_angle & 0x400)) {
        angle = pl_move_angle_to_point(g_pl_init_player, key->eye.x, key->eye.y, key->eye.z, &sin,
                                       &cos);
        task->Cidle_face_angle = angle | 0x400;
    }
    func_8001DB04(&g_pl_init_player_follow_object->rx, &g_pl_init_player->Pcontrol->up.x, 0,
                  task->Cidle_face_angle & ANGLE_MASK, 0);
    func_8001DB04(&g_pl_init_player_head->rx, &g_pl_init_player->Pcontrol->up.x, 0,
                  task->Cidle_face_angle & ANGLE_MASK, 0);
    func_8001DB04(&g_pl_init_player_alpha_object->rx, &g_pl_init_player->Pground_normal.x, 0,
                  task->Cidle_face_angle & ANGLE_MASK, 0);
    task->Cidle_face_angle |= 0x8000;
}

void cam_look_joy_cam_show_model(void)
{
    unsigned int ids[15];
    unsigned short yaw;
    unsigned short pitch;
    unsigned char i;
    unsigned char j;
    unsigned char index;
    unsigned int *parts;

    ids[1] = (unsigned int)D_8006DFF8;
    ids[3] = (unsigned int)D_8006E000;
    ids[5] = (unsigned int)D_8006E008;
    ids[7] = (unsigned int)D_8006E010;
    ids[9] = (unsigned int)D_8006E018;
    ids[11] = (unsigned int)D_8006E020;
    ids[13] = (unsigned int)D_8006E028;
    if (g_pl_init_camera_task->Cfocus_override == 0) {
        return;
    }
    index = g_pl_init_player->Pcharacter;
    if (!index && g_pl_init_player->Pcontrol->jyutu_time) {
        index = 4;
    }
    s_cam_look_joy_cam_saved_draw = g_pl_init_player_head->header.pri;
    *g_pl_init_joy_cam_model = *g_pl_init_player_head;
    g_pl_init_joy_cam_model->header.next = NULL;
    if (index != 4) {
        g_pl_init_joy_cam_model->AModel = s_cam_look_joy_cam_model_ids[index] + ANIME_KIND_ANIME;
    } else {
        g_pl_init_joy_cam_model->AModel = s_cam_look_joy_cam_model_ids[index] + ANIME_KIND_MODEL;
    }

    parts = s_cam_look_joy_cam_part_lists[index];
    // clang-format off
    for (j = 0, i = 0; parts[i] != 0; i++, j += 2) { ids[j] = parts[i]; }
    // clang-format on
    ids[j] = 0;
    anime_locate_joint(g_pl_init_joy_cam_model, g_pl_init_player_head, parts[0]);
    anime_swap_models(g_pl_init_player_head, g_pl_init_player_head->AModel, ids);
    g_pl_init_camera_task->Chead_swap_index = index + 1;
    yaw = pitch = 0;
    if (g_pl_init_camera_task->Cjoy_step == 1) {
        cam_look_joy_cam_look_angles(&yaw, &pitch);
    }
    cam_look_joy_cam_turn_light(yaw, pitch);
    cam_look_joy_cam_turn_model(LIGHT_SOLID_WORK(g_pl_init_light_objects[0])->look_yaw,
                                LIGHT_SOLID_WORK(g_pl_init_light_objects[0])->look_pitch);
    g_pl_init_light_objects[0]->hidden = g_pl_init_camera_object->hidden;
    g_pl_init_light_objects[0]->header.pri = 8;
    g_pl_init_light_objects[0]->init_glist =
        (unsigned int)D_8006E0F0 | ANIME_GLIST_COPY | ANIME_GLIST_LOOKAT;
    gDPSetColorImage(&D_8006E0F0[1], G_IM_FMT_RGBA, g_sys->frame_buffer_bits_per_pixel,
                     SCREEN_WIDTH,
                     (unsigned int)g_frame_buffers[g_sys->current_frame_buffer] + 0x80000000);
    osWritebackDCache(&D_8006E0F0[1], sizeof(Gfx));
    g_cam_main_light_camera = g_cam_main_camera[0];
    if (g_cam_main_light_camera.near > 15.0f) {
        g_cam_main_light_camera.near = 15.0f;
        g_cam_main_light_camera.far = 2000.0f;
        g_pl_init_player_head->header.pri = 9;
        g_pl_init_joy_cam_model->header.pri = g_pl_init_player_head->header.pri;
    } else {
        g_pl_init_light_objects[0]->hidden = 1;
    }
}

void cam_look_joy_cam_look_angles(unsigned short *yaw, unsigned short *pitch)
{
    float dir[3];
    float move[3];
    float sin;
    float cos;
    unsigned short facing;
    unsigned short view_yaw;
    unsigned short view_pitch;
    unsigned char character;
    LookLimits *limits;

    character = g_pl_init_player->Pcharacter;
    sin = func_80003F30(g_pl_init_player->Pangle, &cos);
    dir[0] = sin;
    dir[2] = cos;
    dir[1] = 0.0f;
    func_8001D718((Vec3f *)dir, (Vec3f *)move, &g_pl_init_player->Pground_normal);
    facing = func_80003A94(move[0], move[2]);
    view_yaw = func_80003A94(-g_cam_mode_eye_offset.x, -g_cam_mode_eye_offset.z);
    *yaw = view_yaw - facing;
    view_pitch = func_80003A94(g_cam_mode_eye_offset.y, g_cam_mode_eye_ground_dist);
    *pitch = view_pitch - (g_pl_init_player->Pvel_y_halves.lo << 6);
    if ((*yaw + 0x4000) & 0x8000) {
        *yaw += 0x8000;
        *pitch = -*pitch;
        limits = &s_cam_look_look_limits[character];
        *pitch += limits->back_pitch;
        if ((short)*pitch < (short)limits->back_low) {
            *pitch = limits->back_low;
        }
        if ((short)*pitch > (short)limits->back_high) {
            *pitch = limits->back_high;
        }
        if ((short)*yaw > (short)limits->back_yaw) {
            *yaw = limits->back_yaw;
        }
        if ((short)*yaw < -(short)limits->back_yaw) {
            *yaw = -limits->back_yaw;
        }
    } else {
        limits = &s_cam_look_look_limits[character];
        if ((short)*pitch < (short)limits->pitch_low) {
            *pitch = limits->pitch_low;
        }
        if ((short)*pitch > (short)limits->pitch_high) {
            *pitch = limits->pitch_high;
        }
        if ((short)*yaw > (short)limits->yaw_limit) {
            *yaw = limits->yaw_limit;
        }
        if ((short)*yaw < -(short)limits->yaw_limit) {
            *yaw = -limits->yaw_limit;
        }
    }
}

void cam_look_joy_cam_turn_light(unsigned short yaw, unsigned short pitch)
{
    unsigned short yaw_step = yaw - LIGHT_SOLID_WORK(g_pl_init_light_objects[0])->look_yaw;
    unsigned short pitch_step;

    if ((short)yaw_step > 0x200) {
        yaw_step = 0x200;
    }
    if ((short)yaw_step < -0x200) {
        yaw_step = -0x200;
    }
    pitch_step = pitch - LIGHT_SOLID_WORK(g_pl_init_light_objects[0])->look_pitch;
    if ((short)pitch_step > 0x100) {
        pitch_step = 0x100;
    }
    if ((short)pitch_step < -0x100) {
        pitch_step = -0x100;
    }
    LIGHT_SOLID_WORK(g_pl_init_light_objects[0])->look_yaw += yaw_step;
    LIGHT_SOLID_WORK(g_pl_init_light_objects[0])->look_pitch += pitch_step;
}

void cam_look_joy_cam_turn_model(unsigned short yaw, unsigned short pitch)
{
    float rot[4][4];
    float m[4][4];
    unsigned char index;

    func_8001E2BC(m, g_pl_init_player_head);
    func_8001E4A4(rot, (pitch >> 6) & ANGLE_MASK, (yaw >> 6) & ANGLE_MASK, 0);
    func_8001F2D8(m, rot);
    func_8001EEF4(NULL, NULL, NULL, &g_pl_init_joy_cam_model->rx, &g_pl_init_joy_cam_model->ry,
                  &g_pl_init_joy_cam_model->rz, NULL, NULL, NULL, rot);
    g_pl_init_joy_cam_model->hidden = 0;
    index = g_pl_init_camera_task->Chead_swap_index - 1;
    if (index == 3) {
        if ((short)pitch > 0) {
            g_pl_init_joy_cam_model->time = 0.0f;
        } else {
            g_pl_init_joy_cam_model->time =
                (anime_frame_count(g_pl_init_joy_cam_model) - 1.0f)
                * ((float)(short)pitch / (short)s_cam_look_look_limits[index].back_low);
        }
    }
}

void cam_look_joy_cam_hide_model(void)
{
    unsigned int ids[15];
    unsigned char index;
    unsigned int *parts;
    unsigned char i;
    unsigned char j;

    ids[0] = (unsigned int)D_8006DFF8;
    ids[2] = (unsigned int)D_8006E000;
    ids[4] = (unsigned int)D_8006E008;
    ids[6] = (unsigned int)D_8006E010;
    ids[8] = (unsigned int)D_8006E018;
    ids[10] = (unsigned int)D_8006E020;
    ids[12] = (unsigned int)D_8006E028;
    if (g_pl_init_camera_task->Chead_swap_index != 0) {
        index = g_pl_init_camera_task->Chead_swap_index - 1;
        parts = s_cam_look_joy_cam_part_lists[index];

        // clang-format off
        for (j = 0, i = 0; parts[i] != 0; i++, j += 2) { ids[j + 1] = parts[i]; }
        // clang-format on

        ids[j] = 0;
        anime_swap_models(g_pl_init_player_head, g_pl_init_player_head->AModel, ids);
        g_pl_init_player_head->header.pri = s_cam_look_joy_cam_saved_draw;
    }
    g_pl_init_camera_task->Chead_swap_index = 0;
    g_pl_init_joy_cam_model->hidden = 1;
    g_pl_init_light_objects[0]->hidden = g_pl_init_joy_cam_model->hidden;
    if (g_pl_init_camera_task->Cidle_face_angle & 0x8000) {
        func_8001DB04(&g_pl_init_player_follow_object->rx, &g_pl_init_player->Pcontrol->up.x, 0,
                      g_pl_init_player->Pangle, 0);
        func_8001DB04(&g_pl_init_player_head->rx, &g_pl_init_player->Pcontrol->up.x, 0,
                      g_pl_init_player->Pangle, 0);
    }
    g_pl_init_camera_task->Cidle_face_angle &= 0x7FFF;
}
