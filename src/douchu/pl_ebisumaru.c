#include "douchu/pl_ebisumaru.h"
#include "common.h"
#include "douchu/pl_action.h"
#include "douchu/pl_se.h"
#include "douchu/pl_input.h"
#include "douchu/pl_interact.h"
#include "sys/anime.h"
#include "unk.h"

void pl_ebisumaru_camera_anim_step(Task *task, unsigned char action);
int pl_ebisumaru_chibi_ebisun_grow_step(Task *, float, float, float);

void pl_ebisumaru_miito_no_kozuchi_1(Task *task, ObjSolid *obj)
{
    pl_input_combo_attack_step(task, 0x10, PLAYER_STATE_MIITO_NO_KOZUCHI_2,
                               PLAYER_STATE_MIITO_NO_KOZUCHI_1_STOP);
}

void pl_ebisumaru_miito_no_kozuchi_2(Task *task, ObjSolid *obj)
{
    pl_input_combo_attack_step(task, 0x11, PLAYER_STATE_MIITO_NO_KOZUCHI_3,
                               PLAYER_STATE_MIITO_NO_KOZUCHI_2_STOP);
}

void pl_ebisumaru_miito_no_kozuchi_3(Task *task, ObjSolid *obj)
{
    pl_input_finisher_attack_step(task, PLAYER_STATE_MIITO_NO_KOZUCHI_3_STOP);
}

void pl_ebisumaru_miito_no_kozuchi_1_stop(Task *task, ObjSolid *obj)
{
    pl_input_attack_wait_end(task);
}

void pl_ebisumaru_miito_no_kozuchi_2_stop(Task *task, ObjSolid *obj)
{
    pl_input_attack_wait_end(task);
}

void pl_ebisumaru_miito_no_kozuchi_3_stop(Task *task, ObjSolid *obj)
{
    pl_input_attack_wait_end(task);
}

void pl_ebisumaru_miito_no_kozuchi_air(Task *task, ObjSolid *obj)
{
    pl_input_air_attack_step(task);
}

void pl_ebisumaru_miito_no_kozuchi_prone(Task *task, ObjSolid *obj)
{
    pl_input_prone_attack_step(task);
}

void pl_ebisumaru_karakuri_camera(Task *task, ObjSolid *obj)
{
    pl_ebisumaru_camera_anim_step(task, PLAYER_STATE_IDLE);
}

void pl_ebisumaru_karakuri_camera_prone(Task *task, ObjSolid *obj)
{
    pl_ebisumaru_camera_anim_step(task, PLAYER_STATE_PRONE_IDLE);
}

void pl_ebisumaru_camera_anim_step(Task *task, unsigned char action)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;

    task->hit_flags &= ~1;
    if ((*anime_frame_count)(head)-1.0f <= head->time) {
        task->hit_flags |= 1;
        task->Pcontrol->forced_move = 0;
        task->hit_kind = 20;
        pl_action_set(task, action);
    }
}

// clang-format off
void pl_ebisumaru_chibi_ebisun_start(Task *task, Obj *obj) { pl_ebisumaru_chibi_ebisun_grow_step(task, 0.001171875f, 20.0f, 0.025f); }
// clang-format on

void pl_ebisumaru_chibi_ebisun_end(Task *task, Obj *obj)
{
    if (pl_ebisumaru_chibi_ebisun_grow_step(task, 0.001171875f, 12.0f, 0.1f)) {
        task->Pcontrol->jyutu_time = 0;
    }
}

int pl_ebisumaru_chibi_ebisun_grow_step(Task *task, float rate, float start, float scale)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

#ifndef JAPAN_0
    if (task->Pcontrol->water_kind == 0) {
        task->Pcontrol->buoyancy = 0.0f;
        task->Pvertical_speed = 0.0f;
        task->Pvel_y = 0.0f;
    }
#endif
    task->hit_flags &= ~1;
    pl_se_play_anim_sounds(task, 0xD);
    switch (task->Pcontrol->state_timer) {
        case 0:
            if (12.0f <= model->time) {
                task->Pcontrol->state_timer++;
            }
            break;
        case 1:
            if (20.0f <= model->time) {
                task->Pcontrol->state_timer++;
            } else {
                model->sy = model->sz = model->sx =
                    pl_interact_parabola(model->time, rate, start, 0.025f);
            }
            break;
        case 2:
            break;
    }
    if ((*anime_frame_count)(model)-1.0f <= model->time) {
        model->sx = model->sy = model->sz = scale;
        task->hit_flags |= 1;
        pl_action_set(task, PLAYER_STATE_IDLE);
        task->Pcontrol->gravity = -PLAYER_GRAVITY;
        task->Pcontrol->forced_move = 0;
        pl_interact_script_release();
        return 1;
    }
    return 0;
}
