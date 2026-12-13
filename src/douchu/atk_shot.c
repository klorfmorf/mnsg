#include "douchu/atk_shot.h"
#include "common.h"
#include "douchu/pl_move.h"
#include "douchu/pl_action.h"
#include "douchu/pl_change.h"
#include "douchu/pl_input.h"
#include "douchu/atk_main.h"
#include "douchu/atk_sub.h"
#include "sys/gfx_data.h"
#include "sys/gfx_util.h"
#include "sys/obj_alloc.h"
#include "sys/solid_atari.h"
#include "sys/sys.h"
#include "sys/task.h"
#include "sys/vram.h"
#include "data/common_effect.h"
#include "data/goemon_model.h"
#include "data/item_effect.h"
#include "data/sasuke_model.h"
#include "data/yae_model.h"
#include "unk.h"

void atk_shot_bazooka_fire(Task *, unsigned char, int);
int atk_shot_bazooka_is_count_over(Task *task);
void atk_shot_bazooka_anim_start(ObjSolid *obj, PlayerAnim *anim);
void atk_shot_bazooka_shot_blast(Task *shot, Task *player);
void atk_shot_bazooka_shot_fly(Task *task, int homing);
int atk_shot_bazooka_trail_step(Task *task);
void atk_shot_bazooka_shot_start(Task *, unsigned char, int, unsigned short, unsigned short,
                                 unsigned short);
void atk_shot_bazooka_shot_set_model(Task *, Task *, int);
void atk_shot_bazooka_muzzle_start(Task *, Task *, int);
void atk_shot_bazooka_shot_step(Task *, int);
ObjSolid *atk_shot_bazooka_get_aim_solid(Task *, unsigned short);
int atk_shot_bazooka_is_max_speed(Task *, float);
void atk_shot_bazooka_anim_step(ObjSolid *, PlayerAnim *);
void atk_shot_bazooka_muzzle_step(Task *, Obj *);
int atk_shot_gokkan_no_kunai_is_count_over(Task *task);
void atk_shot_gokkan_no_kunai_send_off(Task *, Task *);
void atk_shot_gokkan_no_kunai_set_model(Task *, Task *, int);
void atk_shot_gokkan_no_kunai_step(Task *, int, unsigned short);
void atk_shot_gokkan_no_kunai_set_fade_look(Task *task, ObjSolid *obj, int mode, Gfx *list,
                                            unsigned char *alpha);
void atk_shot_kira_set_model(Task *effect, Task *player, ObjSolid *base, int index);
void atk_shot_kira_task(Task *, Obj *);
void atk_shot_kira_step(Task *);
int atk_shot_gokkan_no_kunai_spread_is_over(Task *task);
void atk_shot_gokkan_no_kunai_spread_send_off(Task *, Task *, int, int);
void atk_shot_gokkan_no_kunai_spread_set_model(Task *, Task *, int, int);
void atk_shot_gokkan_no_kunai_spread_fan_dir(ObjSolid *, float *, float *, float *, int, int);
void atk_shot_lockon_check_end(Task *);
int atk_shot_lockon_shots_flying(Task *);
ObjSolid *atk_shot_lockon_find_mark(Task *, Obj *);
void atk_shot_lockon_set_marks(Task *, Task *, Obj *, Task *, int);
void atk_shot_bazooka_spread_fire(Task *, unsigned char, int);
int atk_shot_bazooka_steer_at_aim(Task *, ObjSolid *, ObjSolid *, float, float);
void atk_shot_jyutu_kira_set_model(Task *, Task *, int);
void atk_shot_saiya_aura_crown_model(Task *, Task *);
void atk_shot_saiya_aura_ring_model(Task *, Task *);
void atk_shot_saiya_aura_ring_step(Task *, ObjSolid *);
void atk_shot_fly(Task *, ObjSolid *, float);
void atk_shot_lockon_find_targets(Task *, Task *, int, unsigned short, float, Task **);
float atk_shot_lockon_distance_sq(ObjSolid *, ObjSolid *, float);
short atk_shot_lockon_yaw_diff(Task *, ObjSolid *);
int atk_shot_lockon_limit_index(float, float *);
void atk_shot_lockon_store_target(int, float, Task *, float *, Task **);

// clang-format off

// <<<<< data >>>>>
ObjSetup s_atk_shot_bazooka_shot_model = { ANIME_MODEL(g_yae_model_bazooka_shot_dl), D_8006D920, 0.1f, 0.1f, 0.1f, 0.0f, 0.0f, 0.0f, ANGLE_BILLBOARD, ANGLE_BILLBOARD, ANGLE_BILLBOARD, 0, FILE_YAE_MODEL, 0, 5 };

ObjSetup s_atk_shot_bazooka_puff_model = { ANIME_MODEL(g_common_effect_smoke_dl), 0, 0.03f, 0.03f, 0.03f, 0.0f, 0.0f, 0.0f, ANGLE_BILLBOARD, ANGLE_BILLBOARD, ANGLE_BILLBOARD, 0, FILE_COMMON_EFFECT, FILE_ITEM_EFFECT, 10 };

ObjSetup s_atk_shot_gokkan_no_kunai_model = { ANIME_MODEL(g_sasuke_model_gokkan_no_kunai_dl), D_8006D920, 0.16f, 0.16f, 0.16f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, FILE_SASUKE_MODEL, FILE_ITEM_EFFECT, 5 };

ObjSetup s_atk_shot_lockon_mark_model = { ANIME_MODEL(g_yae_model_lockon_mark_dl), D_8006D920, 0.1f, 0.1f, 0.1f, 0.0f, 0.0f, 0.0f, ANGLE_BILLBOARD, ANGLE_BILLBOARD, ANGLE_BILLBOARD, 0, FILE_YAE_MODEL, FILE_ITEM_EFFECT, 10 };

PlayerAnimFrame s_atk_shot_bazooka_puff_anim[9] = {
    { (unsigned int) g_item_effect_tex_smoke_3, 3 },
    { (unsigned int) g_item_effect_tex_smoke_4, 3 },
    { (unsigned int) g_item_effect_tex_smoke_5, 3 },
    { (unsigned int) g_item_effect_tex_smoke_6, 3 },
    { (unsigned int) g_item_effect_tex_smoke_7, 3 },
    { (unsigned int) g_item_effect_tex_smoke_8, 3 },
    { (unsigned int) g_item_effect_tex_smoke_9, 3 },
    { (unsigned int) g_item_effect_tex_smoke_10, 3 },
    { 0, 0 },
};

Vec3f s_atk_shot_bazooka_muzzle_offsets[3] = {
    { -19.15f, 112.75f, 116.83f },
    { -19.15f, 112.75f, 116.83f },
    { -27.44f, 57.13f, 166.29f },
};

unsigned char s_atk_shot_bazooka_puff_red[3] = { 0xD0, 0x9E, 0x90 };

unsigned char s_atk_shot_bazooka_puff_green[3] = { 0xD0, 0xB3, 0x80 };

unsigned char s_atk_shot_bazooka_puff_blue[3] = { 0xD0, 0xC2, 0xA0 };

unsigned char s_atk_shot_lockon_mark_red[3] = { 0x1D, 0xFF, 0xFD };

unsigned char s_atk_shot_lockon_mark_green[3] = { 0xFF, 0xFF, 0x18 };

unsigned char s_atk_shot_lockon_mark_blue[3] = { 0x9C, 0x00, 0xFD };

Gfx g_atk_shot_weapon_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetTextureConvert(G_TC_FILT),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR),
    gsDPSetRenderMode(G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2),
    gsDPPipeSync(),
    gsSPEndDisplayList(),
};

PlayerAnimFrame s_atk_shot_unused_anim[4] = {
    { (unsigned int) g_common_effect_tex_weapon_silver, 2 },
    { 0, 0 },
    { (unsigned int) g_common_effect_tex_weapon_gold, 2 },
    { 0, 0 },
};
// clang-format on

void atk_shot_bazooka_fire_stand(Task *task, unsigned char kind)
{
    atk_shot_bazooka_fire(task, kind, ATTACK_POSE_STAND);
}

void atk_shot_bazooka_fire_air(Task *task, unsigned char kind)
{
    atk_shot_bazooka_fire(task, kind, ATTACK_POSE_AIR);
}

void atk_shot_bazooka_fire_prone(Task *task, unsigned char kind)
{
    atk_shot_bazooka_fire(task, kind, ATTACK_POSE_PRONE);
}

void atk_shot_bazooka_fire(Task *task, unsigned char kind, int pose)
{
    Task *blast;
    Task *player = task->PAplayer;

    if (atk_shot_bazooka_is_count_over(task)) {
        PRINTF(("** BAZOOKA CNT OVER **\n"));
        return;
    }
    atk_shot_bazooka_shot_start(task, kind, pose, 0, 0, 0);
    blast = (Task *)func_80034E08(task, atk_shot_bazooka_muzzle_step, 0);
    if (blast == NULL) {
        PRINTF(("** BAZOOKA TSK FAIL01 **\n"));
        return;
    }
    atk_sub_init_work(blast, task, 0);
    if (func_80035EEC(blast, 2, 3) == NULL) {
        PRINTF(("** BAZOOKA SLD FAIL01 **\n"));
        blast->PAquit = 1;
    } else {
        atk_shot_bazooka_muzzle_start(blast, player, pose);
    }
}

int atk_shot_bazooka_is_count_over(Task *task)
{
    return atk_main_count(task, ATK_KIND_BAZOOKA) + atk_main_count(task, ATK_KIND_BAZOOKA_AIR)
             + atk_main_count(task, ATK_KIND_BAZOOKA_PRONE)
             + atk_main_count(task, ATK_KIND_BAZOOKA_SPREAD)
             + atk_main_count(task, ATK_KIND_BAZOOKA_SPREAD_AIR)
             + atk_main_count(task, ATK_KIND_BAZOOKA_SPREAD_PRONE)
        >= 3;
}

void atk_shot_bazooka_shot_start(Task *task, unsigned char kind, int pose, unsigned short rot_y,
                                 unsigned short rot_x, unsigned short index)
{
    unsigned short aim_y;
    Obj *obj;
    Task *player = task->PAplayer;
    ObjSolid *model = (ObjSolid *)player->obj_head;
    Task *shot;
    float x;
    float y;
    float z;
    Task *header;
    Vec3f *accel;
    Task *attack;

    header = task;
    shot = (Task *)func_80034E08(header, g_atk_main_task_funcs[kind], 0);
    if (shot == NULL) {
        PRINTF(("** BAZOOKA TSK FAIL00 **\n"));
        return;
    }
    attack = shot;
    atk_sub_init_work(attack, task, kind);
    obj = func_80035EEC(attack, 2, 6);
    if (obj == NULL) {
        PRINTF(("** BAZOOKA SLD FAIL00 **\n"));
        attack->PAquit = 1;
        return;
    }
    atk_shot_bazooka_shot_set_model(attack, player, pose);
    x = 0.0f;
    y = 0.0f;
    z = 1.0f;
    aim_y = rot_y;
    if (rot_x != 0) {
        func_80033898(rot_x, aim_y, 0, &x, &y, &z);
    }
    func_80033898(model->rx, model->ry, model->rz, &x, &y, &z);
    accel = &attack->PAaccel;
    accel->x = x;
    accel->y = y;
    accel->z = z;
    shot->PAbazooka_aim_rx = rot_x;
    shot->PAbazooka_aim_ry = aim_y;
    shot->PAbazooka_aim_rz = 0;
    shot->PAbazooka_player_rx = model->rx;
    shot->PAbazooka_player_ry = model->ry;
    shot->PAbazooka_player_rz = model->rz;
    atk_sub_set_collision(attack, 2, -1, 0x16, 30, 0, 0);
    pl_change_add_ryo(-1);
    attack->PAcount = 90;
    attack->PAindex = index;
}

void atk_shot_bazooka_shot_set_model(Task *shot, Task *player, int pose)
{
    ObjSolid *model = (ObjSolid *)shot->obj_head;
    ObjSolid *next = (ObjSolid *)model->header.next;
    ObjSolid *player_model = (ObjSolid *)player->obj_head;
    Vec3f *offset;

    atk_sub_object_setup(model, &s_atk_shot_bazooka_shot_model, 0);
    model->SegWave[1].data = g_pl_change_model_file_addrs[player->Pjoypad];
    offset = &s_atk_shot_bazooka_muzzle_offsets[pose];
    atk_sub_place_offset(player_model, model, offset->x, offset->y, offset->z);
    atk_sub_set_effect_model(next, 5);
}

void atk_shot_bazooka_muzzle_start(Task *blast, Task *player, int pose)
{
    ObjSolid *puff = (ObjSolid *)blast->obj_head;
    ObjSolid *player_model = (ObjSolid *)player->obj_head;
    Vec3f offsets[3] = {
        { 10.0f, 5.0f, 5.0f },
        { -5.0f, 3.0f, -5.0f },
        { -7.0f, -5.0f, -7.0f },
    };
    Vec3f *muzzle = &s_atk_shot_bazooka_muzzle_offsets[pose];
    unsigned char *alpha = blast->PAblast_alpha;
    unsigned char *anims = &blast->PAblast_anim(0);
    int i;

    for (i = 0; i < 3; i++) {
        atk_sub_object_setup_list(puff, &s_atk_shot_bazooka_puff_model, 2,
                                  DLIST_SOLID_WORK(puff)->list);
        atk_shot_bazooka_anim_start(puff, (PlayerAnim *)&anims[i * 8]);
        atk_sub_place_offset(player_model, puff, offsets[i].x + muzzle->x, offsets[i].y + muzzle->y,
                             offsets[i].z + muzzle->z);
        puff->sx = puff->sy = puff->sz = 0.07f;
        alpha[i] = 0xFF;
        pl_action_build_tint_dl(0, DLIST_SOLID_WORK(puff)->list, g_atk_main_xlu_env_dl, 0, 0, 0,
                                s_atk_shot_bazooka_puff_red[i], s_atk_shot_bazooka_puff_green[i],
                                s_atk_shot_bazooka_puff_blue[i], alpha[i]);
        puff = (ObjSolid *)puff->header.next;
    }
}

void atk_shot_bazooka_nop(void) {}

void atk_shot_bazooka_task(Task *task, Obj *obj)
{
    atk_shot_bazooka_shot_step(task, 0);
}

void atk_shot_bazooka_air_task(Task *task, Obj *obj)
{
    atk_shot_bazooka_shot_step(task, 0);
}

void atk_shot_bazooka_prone_task(Task *task, Obj *obj)
{
    atk_shot_bazooka_shot_step(task, 0);
}

void atk_shot_bazooka_shot_step(Task *task, int homing)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    ObjSolid *next = (ObjSolid *)model->header.next;
    Task *player = task->PAplayer;
    ObjSolid *puff = (ObjSolid *)next->header.next;
    unsigned char *alpha;
    Gfx *list;
    int pad1[2];
    float x;
    float y;
    float z;
    ColHit ray;
    int pad2[5];
    int i;
    int pad3[4];

    switch (task->PAstate) {
        case 0:
            if (--task->PAcount <= 0) {
                task->PAquit = 1;
                break;
            }
            atk_shot_bazooka_shot_fly(task, homing);
            if (task->hit != NULL) {
                if (task->PAbazooka_target != NULL) {
                    MARKER_SOLID_WORK((ObjSolid *)task->PAbazooka_target)->released = 1;
                }
                task->PAstate++;
                atk_shot_bazooka_shot_blast(task, player);
                break;
            }
            ray = func_8002A458(model->tx, model->ty, model->tz, task->PAvel.x, task->PAvel.y,
                                task->PAvel.z);
            if (ray.result == COL_HIT) {
                model->tx += ray.hit_x;
                model->ty += ray.hit_y;
                model->tz += ray.hit_z;
                if (task->PAbazooka_target != NULL) {
                    MARKER_SOLID_WORK((ObjSolid *)task->PAbazooka_target)->released = 1;
                }
                atk_shot_bazooka_shot_blast(task, player);
                task->PAstate++;
            }
            atk_sub_put_on_ground(model, next);
            atk_shot_bazooka_trail_step(task);
            alpha = task->PAbazooka_puff_alpha;
            for (i = 0; i < 4; i++) {
                if (alpha[i] <= 0) {
                    break;
                }
                puff = (ObjSolid *)puff->header.next;
            }
            if (puff == NULL) {
                break;
            }
            if (++task->PAspawn_timer < 2) {
                break;
            }
            task->PAspawn_timer = 0;
            list = DLIST_SOLID_WORK(puff)->list;
            atk_sub_object_setup_list(puff, &s_atk_shot_bazooka_puff_model, 2, list);
            atk_shot_bazooka_anim_start(puff, (PlayerAnim *)&task->PAbazooka_puff_anim(i));
            x = 0.0f, y = 1.0f, z = -2.0f;
            if (task->PAbazooka_aim_rx != 0) {
                func_80033898(task->PAbazooka_aim_rx, task->PAbazooka_aim_ry,
                              task->PAbazooka_aim_rz, &x, &y, &z);
            }
            func_80033898(task->PAbazooka_player_rx, task->PAbazooka_player_ry,
                          task->PAbazooka_player_rz, &x, &y, &z);
            puff->tx = model->tx + x;
            puff->ty = model->ty + y;
            puff->tz = model->tz + z;
            alpha[i] = 0xF0;
            pl_action_build_tint_dl(0, list, g_atk_main_xlu_env_dl, 0, 0, 0, 0xE0, 0xE0, 0xE0,
                                    alpha[i]);
            break;
        case 1:
            next->hidden = 1;
            atk_main_frames_step_model(model, 10);
            alpha = &task->PAbazooka_alpha;
            atk_sub_lower_byte(alpha, 0x18, 0);
            pl_action_build_tint_dl(0, (Gfx *)&task->PAbazooka_list, g_atk_main_xlu_env_dl, 0, 0, 0,
                                    0xFF, 0xFF, 0xFF, *alpha);
            if (atk_sub_anim_advance(model, 1.0f)) {
                task->PAquit = 1;
            }
            if (atk_shot_bazooka_trail_step(task) == 4) {
                task->PAquit = 1;
            }
            break;
        case 2:
            task->PAquit = 1;
            break;
    }
}

void atk_shot_bazooka_shot_blast(Task *shot, Task *player)
{
    Task *attack = shot;
    ObjSolid *model = (ObjSolid *)attack->obj_head;
    Gfx *list = (Gfx *)&shot->PAbazooka_list;
    unsigned char *alpha = &shot->PAbazooka_alpha;

    func_80034680(model, (unsigned int)g_yae_model_bazooka_blast + ANIME_KIND_ANIME,
                  (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY), 0.3f, 0.3f,
                  0.3f, model->tx, model->ty, model->tz, 0, 0, 0, 0, FILE_YAE_MODEL,
                  FILE_ITEM_EFFECT);
    atk_main_frames_start(model, 10, s_atk_shot_bazooka_puff_anim);
    model->SegWave[1].data = g_pl_change_model_file_addrs[player->Pjoypad];
    model->header.pri = 10;
    *alpha = 0xFF;
    pl_action_build_tint_dl(0, list, g_atk_main_xlu_env_dl, 0, 0, 0, 0xFF, 0xFF, 0xFF, *alpha);
    model->tx -= attack->PAvel.x;
    model->ty -= attack->PAvel.y;
    model->tz -= attack->PAvel.z;
    attack->PAvel.x *= -1.0;
    attack->PAvel.y *= -1.0;
    attack->PAvel.z *= -1.0;
    func_8001DB04(&model->rx, &attack->PAvel.x, 0x300, 0, 0);
}

void atk_shot_bazooka_shot_fly(Task *task, int homing)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    ObjSolid *mark;

    switch (homing) {
        case 0:
            PRINTF(("  [%d]linear\n", task->PAindex));
            atk_shot_fly(task, model, 6.0f);
            break;
        case 1:
            PRINTF(("  [%d]homing\n", task->PAindex));
            switch (task->PAhoming_state) {
                case 0:
                    mark = atk_shot_bazooka_get_aim_solid(task, task->PAindex);
                    if (mark != NULL) {
                        task->PAhoming_state = 2;
                        task->PAbazooka_target = mark;
                        atk_shot_fly(task, model, 6.0f);
                    } else {
                        task->PAhoming_state = 1;
                        atk_shot_fly(task, model, 6.0f);
                    }
                    break;
                case 1:
                    atk_shot_fly(task, model, 6.0f);
                    break;
                case 2:
                    if (!atk_shot_bazooka_is_max_speed(task, 6.0f)) {
                        PRINTF(("NOT YET MAX\n"));
                        atk_shot_fly(task, model, 6.0f);
                    } else {
                        PRINTF(("GET MAX\n"));
                        atk_shot_bazooka_steer_at_aim(task, model, task->PAbazooka_target, 0.6f,
                                                      6.0f);
                    }
                    break;
            }
            break;
    }
}

ObjSolid *atk_shot_bazooka_get_aim_solid(Task *task, unsigned short index)
{
    Task *lock_on = atk_main_find(task->PAplayer, ATK_KIND_LOCKON);
    ObjSolid *mark;
    int i;

    if (lock_on == NULL) {
        PRINTF(("** no aim D!!\n"));
        return NULL;
    }
    mark = (ObjSolid *)lock_on->obj_head;
    if (mark == NULL) {
        return NULL;
    }
    for (i = 0; i < 3; i++) {
        if (i == index && MARKER_SOLID_WORK(mark)->shots != 0) {
            PRINTF(("** [%d]:aim_sld = [%x]\n", i, mark));
            return mark;
        }
        mark = (ObjSolid *)mark->header.next;
    }
    return NULL;
}

int atk_shot_bazooka_is_max_speed(Task *task, float speed)
{
    int fast = 0;

    if (speed * speed <= task->PAvel.z * task->PAvel.z
                             + (task->PAvel.x * task->PAvel.x + task->PAvel.y * task->PAvel.y)) {
        PRINTF((">>>> OVER\n"));
        fast = 1;
    } else {
        PRINTF((">>>> UNDER\n"));
    }
    return fast;
}

int atk_shot_bazooka_trail_step(Task *task)
{
    ObjSolid *puff = (ObjSolid *)task->obj_head->next->next;
    int gone = 0;
    int i;
    unsigned char *alpha;

    for (i = 0; i < 4; i++) {
        alpha = &task->PAbazooka_puff_alpha[i];
        atk_shot_bazooka_anim_step(puff, (PlayerAnim *)&task->PAbazooka_puff_anim(i));
        if (atk_sub_lower_byte(alpha, 30, 0)) {
            gone++;
        } else {
            puff->sx += 0.006f;
            puff->sy = puff->sz = puff->sx;
            pl_action_build_tint_dl(0, DLIST_SOLID_WORK(puff)->list, g_atk_main_xlu_env_dl, 0, 0, 0,
                                    0xE0, 0xE0, 0xE0, *alpha);
        }
        puff = (ObjSolid *)puff->header.next;
    }
    return gone;
}

void atk_shot_bazooka_anim_start(ObjSolid *obj, PlayerAnim *anim)
{
    anim->frames = s_atk_shot_bazooka_puff_anim;
    anim->index = 0;
    anim->timer = -1;
    atk_shot_bazooka_anim_step(obj, anim);
}

void atk_shot_bazooka_anim_step(ObjSolid *obj, PlayerAnim *anim)
{
    atk_main_frames_step(obj, 10, anim->frames, &anim->index, &anim->timer);
}

void atk_shot_bazooka_muzzle_step(Task *task, Obj *obj)
{
    ObjSolid *puff = (ObjSolid *)obj;
    int gone = 0;
    int i;
    unsigned char *alpha;

    switch (task->PAstate) {
        case 0:
            for (i = 0; i < 3; i++) {
                alpha = &task->PAblast_alpha[i];
                atk_shot_bazooka_anim_step(puff, (PlayerAnim *)&task->PAblast_anim(i));
                if (atk_sub_lower_byte(alpha, 15, 0)) {
                    gone++;
                } else {
                    puff->sx += 0.008f;
                    puff->sy = puff->sz = puff->sx;
                    pl_action_build_tint_dl(0, DLIST_SOLID_WORK(puff)->list, g_atk_main_xlu_env_dl,
                                            0, 0, 0, s_atk_shot_bazooka_puff_red[i],
                                            s_atk_shot_bazooka_puff_green[i],
                                            s_atk_shot_bazooka_puff_blue[i], *alpha);
                }
                puff = (ObjSolid *)puff->header.next;
            }
            if (gone == 3) {
                task->PAquit = 1;
            }
            break;
        case 1:
            task->PAquit = 1;
            break;
    }
}

void atk_shot_quit_task(Task *task, Obj *obj)
{
    task->PAquit = 1;
}

void atk_shot_gokkan_no_kunai_start(Task *task, unsigned char kind)
{
    Task *player = task->PAplayer;
    int mode = player->Pstate == PLAYER_STATE_THROW_GOKKAN_NO_KUNAI_PRONE
            || player->Pstate == PLAYER_STATE_THROW_GOKKAN_NO_KUNAI_SPREAD_PRONE;
    Task *attack;
    ObjSolid *model;
    Task *effect;
    int i;

    if (atk_shot_gokkan_no_kunai_is_count_over(task)) {
        PRINTF(("** KUNAI CNT OVER **\n"));
        return;
    }
    attack = (Task *)func_80034E08(task, g_atk_main_task_funcs[kind], 0);
    if (attack == NULL) {
        PRINTF(("** KUNAI TSK FAIL00 **\n"));
        return;
    }
    atk_sub_init_work(attack, task, kind);
    atk_shot_gokkan_no_kunai_send_off(attack, player);
    if (func_80035EEC(attack, 2, 2) == NULL) {
        PRINTF(("** KUNAI SLD FAIL00 **\n"));
        attack->PAquit = 1;
        return;
    }
    atk_shot_gokkan_no_kunai_set_model(attack, player, mode);
    model = (ObjSolid *)attack->obj_head;
    func_8001DB04(&model->rx, &attack->PAvel.x, 0, 0x100, 0);
    for (i = 0; i < 3; i++) {
        effect = (Task *)func_80034E08(attack, atk_shot_kira_task, 0);
        if (effect == NULL) {
            PRINTF(("** KIRA TSK FAIL00 **\n"));
            return;
        }
        atk_sub_init_work(effect, task, 0);
        effect->PAkira_parent = attack;
        if (func_80035EEC(effect, 2, 1) == NULL) {
            PRINTF(("** KIRA SLD FAIL00 **\n"));
            effect->PAquit = 1;
            return;
        }
    }
    pl_change_add_ryo(-1);
}

int atk_shot_gokkan_no_kunai_is_count_over(Task *task)
{
    return atk_main_count(task, ATK_KIND_GOKKAN_NO_KUNAI) >= 3;
}

void atk_shot_gokkan_no_kunai_send_off(Task *attack, Task *player)
{
    ObjSolid *model = (ObjSolid *)player->obj_head;
    float x;
    float y;
    float z;

    x = 0.0f;
    y = 0.0f;
    z = 8.0f;
    func_80033898(model->rx, model->ry, model->rz, &x, &y, &z);
    attack->PAvel.x = x;
    attack->PAvel.y = y;
    attack->PAvel.z = z;
    attack->PAcount = 60;
    attack->PAspawn_timer = 1;
    atk_sub_set_collision(attack, 2, -1, 26, 50, 0, 0);
}

void atk_shot_gokkan_no_kunai_set_model(Task *attack, Task *player, int mode)
{
    ObjSolid *model = (ObjSolid *)attack->obj_head;
    ObjSolid *next = (ObjSolid *)model->header.next;
    ObjSolid *player_model = (ObjSolid *)player->obj_head;
    Vec3f offsets[2] = { { 0.0f, 80.0f, 50.0f }, { 0.0f, 50.0f, 60.0f } };

    atk_sub_object_setup(model, &s_atk_shot_gokkan_no_kunai_model, 0);
    model->SegWave[1].data = g_pl_change_model_file_addrs[player->Pjoypad];
    atk_sub_place_offset(player_model, model, offsets[mode].x, offsets[mode].y, offsets[mode].z);
    atk_sub_set_effect_model(next, 5);
}

void atk_shot_gokkan_no_kunai_task(Task *task, Obj *obj)
{
    atk_shot_gokkan_no_kunai_step(task, 3, 1);
}

void atk_shot_gokkan_no_kunai_step(Task *task, int count, unsigned short period)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    ObjSolid *next = (ObjSolid *)model->header.next;
    Task *effect = task->next;
    ObjSolid *effect_model;
    Task *player = task->PAplayer;
    int i;
    ColHit ray;
    Gfx *dl;

    switch (task->PAstate) {
        case 0:
            if (--task->PAcount <= 0) {
                task->PAquit = 1;
                break;
            }
            model->tx += task->PAvel.x;
            model->ty += task->PAvel.y;
            model->tz += task->PAvel.z;
            if (task->hit != NULL) {
                atk_shot_gokkan_no_kunai_set_fade_look(task, model, 0, (Gfx *)&task->PAkunai_list,
                                                       &task->PAkunai_alpha[0]);
                atk_shot_gokkan_no_kunai_set_fade_look(task, next, 1, (Gfx *)&task->PAkunai_list2,
                                                       &task->PAkunai_alpha[1]);
                atk_sub_copy_pos(model, next);
                atk_sub_copy_rot(model, next);
                atk_sub_copy_scale(model, next);
                task->hit_ref = 0;
                task->PAstate++;
                break;
            }
#ifndef JAPAN_0
            if (task->PAcount != 59) {
#endif
                ray = func_8002A458(model->tx, model->ty, model->tz, task->PAvel.x, task->PAvel.y,
                                    task->PAvel.z);
                if (ray.result == COL_HIT) {
                    model->tx += ray.hit_x;
                    model->ty += ray.hit_y;
                    model->tz += ray.hit_z;
                    atk_shot_gokkan_no_kunai_set_fade_look(
                        task, model, 0, (Gfx *)&task->PAkunai_list, &task->PAkunai_alpha[0]);
                    atk_shot_gokkan_no_kunai_set_fade_look(
                        task, next, 1, (Gfx *)&task->PAkunai_list2, &task->PAkunai_alpha[1]);
                    atk_sub_copy_pos(model, next);
                    atk_sub_copy_rot(model, next);
                    atk_sub_copy_scale(model, next);
                    task->hit_ref = 0;
                    task->PAstate++;
                    break;
                }
#ifndef JAPAN_0
            }
#endif
            atk_sub_put_on_ground(model, next);
            if (count == 0) {
                break;
            }
            for (i = 0; i < count; i++) {
                effect_model = (ObjSolid *)effect->obj_head;
                if (effect_model == NULL) {
                    PRINTF((">>kira no sld\n"));
                    return;
                }
                if (KIRA_SOLID_WORK(effect_model)->alpha <= 0) {
                    break;
                }
                effect = effect->next;
            }
            if (i == count) {
                PRINTF(("no KIRA generate\n"));
                break;
            }
            if (++task->PAspawn_timer < period) {
                break;
            }
            task->PAspawn_timer = 0;
            atk_shot_kira_set_model((Task *)effect, player, model, i);
            break;
        case 1:
            atk_sub_anim_advance(model, 1.0f);
            atk_sub_anim_advance(next, 1.0f);
            atk_sub_lower_byte(&task->PAkunai_alpha[0], 12, 0);
            if (atk_sub_lower_byte(&task->PAkunai_alpha[1], 12, 0)) {
                task->PAquit = 1;
            }
            dl = (Gfx *)((unsigned int)g_atk_sub_xlu_prim_dl | ANIME_GLIST_RELOAD
                         | ANIME_GLIST_COPY);
            pl_action_build_tint_dl(1, (Gfx *)&task->PAkunai_list, dl, 0, 0, 0xAA, 0, 0x56, 0xFF,
                                    task->PAkunai_alpha[0]);
            pl_action_build_tint_dl(1, (Gfx *)&task->PAkunai_list2, dl, 0x28, 0xD4, 0xFF, 0xFF,
                                    0xFF, 0xFF, task->PAkunai_alpha[1]);
            break;
        case 2:
            break;
    }
}

void atk_shot_gokkan_no_kunai_set_fade_look(Task *task, ObjSolid *obj, int mode, Gfx *list,
                                            unsigned char *alpha)
{
    Task *player = task->PAplayer;
    unsigned char *color;
    unsigned int ids[2] = { (unsigned int)g_sasuke_model_gokkan_no_kunai_fade_1,
                            (unsigned int)g_sasuke_model_gokkan_no_kunai_fade_2 };
    unsigned char colors[2][7] = {
        { 0xFF, 0x00, 0x00, 0xAA, 0x00, 0x56, 0xFF },
        { 0xFF, 0x28, 0xD4, 0xFF, 0xFF, 0xFF, 0xFF },
    };

    func_80034680(obj, ids[mode] + ANIME_KIND_ANIME,
                  (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY), 0.15f, 0.15f,
                  0.15f, obj->tx, obj->ty, obj->tz, obj->rx, obj->ry, obj->rz, 0, FILE_SASUKE_MODEL,
                  FILE_ITEM_EFFECT);
    obj->SegWave[1].data = g_pl_change_model_file_addrs[player->Pjoypad];
    obj->header.pri = 10;
    color = colors[mode];
    *alpha = color[0];
    pl_action_build_tint_dl(
        1, list,
        (Gfx *)((unsigned int)g_atk_sub_xlu_prim_dl | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY),
        color[1], color[2], color[3], color[4], color[5], color[6], color[0]);
    task->PAvel.x *= -1.0;
    task->PAvel.y *= -1.0;
    task->PAvel.z *= -1.0;
    func_8001DB04(&obj->rx, &task->PAvel.x, 0x300, 0, 0);
}

void atk_shot_kira_set_model(Task *effect, Task *player, ObjSolid *base, int index)
{
    ObjSolid *model = (ObjSolid *)effect->obj_head;
    Gfx *list;
    unsigned int ids[4] = { (unsigned int)g_sasuke_model_kira_1 + ANIME_KIND_ANIME,
                           (unsigned int)g_sasuke_model_kira_2 + ANIME_KIND_ANIME,
                           (unsigned int)g_sasuke_model_kira_3 + ANIME_KIND_ANIME,
                           (unsigned int)g_sasuke_model_kira_4 + ANIME_KIND_ANIME };

    list = (Gfx *)&effect->PAkira_list;
    func_80034680(model, ids[index],
                  (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY), 0.3f, 0.3f,
                  0.3f, 0.0f, 0.0f, 0.0f, ANGLE_BILLBOARD, ANGLE_BILLBOARD, ANGLE_BILLBOARD, 0,
                  FILE_COMMON_EFFECT, FILE_ITEM_EFFECT);
    atk_main_frames_start(model, 9, g_atk_sub_effect_anim);
    model->SegWave[1].wave_no = FILE_SASUKE_MODEL;
    model->SegWave[1].data = g_pl_change_model_file_addrs[player->Pjoypad];
    model->header.pri = 10;
    atk_sub_place_offset(base, model, 0.0f, -50.0f, 0.0f);
    KIRA_SOLID_WORK(model)->alpha = 0xFF;
    pl_action_build_tint_dl(
        1, list,
        (Gfx *)((unsigned int)g_atk_sub_xlu_prim_dl | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY), 0xD1,
        0xFF, 0xFF, 0, 0xBA, 0xFF, KIRA_SOLID_WORK(model)->alpha);
}

void atk_shot_kira_task(Task *task, Obj *obj)
{
    atk_shot_kira_step(task);
}

void atk_shot_kira_step(Task *task)
{
    Task *attack = task->PAkira_parent;
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (attack != NULL) {
        if (attack->PAstate > 0) {
            task->PAquit = 1;
        }
        atk_sub_anim_advance(model, 0.6f);
        if (!atk_sub_lower_byte(&KIRA_SOLID_WORK(model)->alpha, 0x56, 0)) {
            pl_action_build_tint_dl(1, (Gfx *)&task->PAkira_list,
                                    (Gfx *)((unsigned int)g_atk_sub_xlu_prim_dl | ANIME_GLIST_RELOAD
                                            | ANIME_GLIST_COPY),
                                    0xD1, 0xFF, 0xFF, 0, 0xBA, 0xFF, KIRA_SOLID_WORK(model)->alpha);
        }
    }
}

void atk_shot_gokkan_no_kunai_spread_start(Task *task, unsigned char kind)
{
    Task *header = task;
    TaskFunc func;
    Task *player = task->PAplayer;
    Task *attack_header;
    int spread;
    int step;
    Task *attack;
    ObjSolid *model;
    Task *effect;
    int i;

    if (player->Pstate == PLAYER_STATE_THROW_GOKKAN_NO_KUNAI_SPREAD_AIR) {
        spread = 1;
    } else if (player->Pstate == PLAYER_STATE_THROW_GOKKAN_NO_KUNAI_SPREAD_PRONE) {
        spread = 2;
    } else {
        spread = 0;
    }
    if (atk_shot_gokkan_no_kunai_spread_is_over(header)) {
        PRINTF(("** KUNAI CNT OVER **\n"));
        return;
    }
    for (step = 0; step < 3; step++) {
        func = g_atk_main_task_funcs[kind];
        attack = (Task *)func_80034E08(header, func, 0);
        if (attack == NULL) {
            PRINTF(("** KUNAI_STORE TSK FAIL00[%d] **\n", step));
            return;
        }
        atk_sub_init_work(attack, task, kind);
        atk_shot_gokkan_no_kunai_spread_send_off(attack, player, spread, step);
        attack_header = attack;
        if (func_80035EEC(attack_header, 2, 2) == NULL) {
            PRINTF(("** KUNAI_STORE SLD FAIL00[%d] **\n", step));
            attack->PAquit = 1;
            return;
        }
        atk_shot_gokkan_no_kunai_spread_set_model(attack, player, spread, step);
        model = (ObjSolid *)attack->obj_head;
        func_8001DB04(&model->rx, &attack->PAvel.x, 0, 0x100, 0);
        for (i = 0; i < 3; i++) {
            effect = (Task *)func_80034E08(attack_header, atk_shot_kira_task, 0);
            if (effect == NULL) {
                PRINTF(("** KIRA_STORE TSK FAIL00:[%d] **\n", i));
                return;
            }
            atk_sub_init_work(effect, task, 0);
            effect->PAkira_parent = attack;
            if (func_80035EEC(effect, 2, 1) == NULL) {
                PRINTF(("** KIRA_STORE SLD FAIL00:[%d] **\n", i));
                effect->PAquit = 1;
                return;
            }
        }
    }
    pl_change_add_ryo(-3);
}

int atk_shot_gokkan_no_kunai_spread_is_over(Task *task)
{
    return atk_main_count(task, ATK_KIND_GOKKAN_NO_KUNAI_SPREAD) >= 3;
}

void atk_shot_gokkan_no_kunai_spread_send_off(Task *attack, Task *player, int mode, int step)
{
    ObjSolid *model = (ObjSolid *)player->obj_head;
    float x;
    float y;
    float z;

    x = 0.0f;
    y = 0.0f;
    z = 8.0f;
    atk_shot_gokkan_no_kunai_spread_fan_dir(model, &x, &y, &z, mode, step);
    attack->PAvel.x = x;
    attack->PAvel.y = y;
    attack->PAvel.z = z;
    attack->PAcount = 45;
    attack->PAspawn_timer = 1;
    atk_sub_set_collision(attack, 2, -1, 26, 50, 0, 0);
}

void atk_shot_gokkan_no_kunai_spread_set_model(Task *attack, Task *player, int mode, int step)
{
    ObjSolid *model = (ObjSolid *)attack->obj_head;
    ObjSolid *next = (ObjSolid *)model->header.next;
    ObjSolid *player_model = (ObjSolid *)player->obj_head;
    Vec3f offsets[3] = { { 0.0f, 80.0f, 50.0f }, { 0.0f, 0.0f, 50.0f }, { 0.0f, 50.0f, 60.0f } };
    float x;
    float y;
    float z;

    atk_sub_object_setup(model, &s_atk_shot_gokkan_no_kunai_model, 0);
    model->SegWave[1].data = g_pl_change_model_file_addrs[player->Pjoypad];
    x = offsets[mode].x * player_model->sx;
    y = offsets[mode].y * player_model->sy;
    z = offsets[mode].z * player_model->sz;
    atk_shot_gokkan_no_kunai_spread_fan_dir(player_model, &x, &y, &z, mode, step);
    model->tx = player_model->tx + x;
    model->ty = player_model->ty + y;
    model->tz = player_model->tz + z;
    atk_sub_set_effect_model(next, 5);
}

void atk_shot_gokkan_no_kunai_spread_fan_dir(ObjSolid *obj, float *x, float *y, float *z, int mode,
                                             int step)
{
    switch (mode) {
        case 0:
            func_80033898(0, step * 0x40 + 0x3C0, 0, x, y, z);
            break;
        case 1:
            func_80033898(step * 0x40 + 0x3C0, 0, 0, x, y, z);
            break;
        case 2:
            func_80033898(0x3C0, step * 0x40 + 0x3C0, 0, x, y, z);
            break;
    }
    func_80033898(obj->rx, obj->ry, obj->rz, x, y, z);
}

void atk_shot_gokkan_no_kunai_spread_task(Task *task, Obj *obj)
{
    atk_shot_gokkan_no_kunai_step(task, 3, 1);
}

void atk_shot_lockon_start(Task *task, unsigned char kind)
{
    Task *attack = (Task *)func_80034E08(task, g_atk_main_task_funcs[kind], 0);

    if (attack == NULL) {
        PRINTF(("** LOCK_ON TSK FAIL00 **\n"));
        return;
    }
    atk_sub_init_work(attack, task, kind);
    if (func_80035EEC(attack, 2, 3) == NULL) {
        PRINTF(("** LOCK_ON SLD FAIL00 **\n"));
        attack->PAquit = 1;
        return;
    }
    PRINTF((">> lockon init end\n"));
}

void atk_shot_lockon_step(Task *task, Obj *obj)
{
    Task *player = task->PAplayer;
    ObjSolid *mark = (ObjSolid *)obj;
    int i;
    int step;
    LockOnTargets targets;
    unsigned char *color;
    Gfx *dl;
    ObjSolid *marked;

    atk_shot_lockon_check_end(task);
    if (!atk_shot_lockon_shots_flying(task)) {
        for (i = 0; i < 3; i++) {
            targets.task[i] = NULL;
            targets.marked[i] = 0;
        }
        atk_shot_lockon_find_targets(player, D_8015CC30.parents[6], 0, 0xC0, 1000.0f, targets.task);
        for (i = 0; i < 3; i++) {
            MARKER_SOLID_WORK(mark)->shots = 0;
            mark = (ObjSolid *)mark->header.next;
        }
        for (i = 0; i < 3; i++) {
            if (targets.task[i] != NULL) {
                marked = atk_shot_lockon_find_mark(targets.task[i], obj);
                if (marked != NULL) {
                    MARKER_SOLID_WORK(marked)->shots++;
                    targets.marked[i]++;
                }
            }
        }
        for (i = 0; i < 3; i++) {
            if (targets.task[i] != NULL && targets.marked[i] == 0) {
                atk_shot_lockon_set_marks(task, targets.task[i], obj, player, i);
                targets.marked[i]++;
            }
        }
        mark = (ObjSolid *)obj;
    }
    for (i = 0; i < 3; i++) {
        if (MARKER_SOLID_WORK(mark)->released || MARKER_SOLID_WORK(mark)->shots == 0) {
            mark->hidden = 1;
            MARKER_SOLID_WORK(mark)->target = NULL;
        } else {
            color = task->PAlockon_color;
            dl = (Gfx *)&task->PAlockon_list;
            mark->hidden = 0;
            atk_sub_copy_pos((ObjSolid *)MARKER_SOLID_WORK(mark)->target->obj_head, mark);
            task->PAcount++;
            step = (task->PAcount / 3) % 3;
            color[1] = s_atk_shot_lockon_mark_red[step];
            color[2] = s_atk_shot_lockon_mark_green[step];
            color[3] = s_atk_shot_lockon_mark_blue[step];
            pl_action_build_tint_dl(0, dl, g_atk_main_xlu_env_dl, 0, 0, 0, color[1], color[2],
                                    color[3], color[0]);
        }
        mark = (ObjSolid *)mark->header.next;
    }
}

void atk_shot_lockon_check_end(Task *task)
{
    Task *player = task->PAplayer;

    if (player->Pcharacter == CHARACTER_YAE && D_8015C5D8.weapon == 3) {
        if (player->Pcontrol->charge_level == 2) {
            return;
        }
        if (atk_shot_lockon_shots_flying(task)) {
            return;
        }
        if (player->Pstate >= PLAYER_STATE_BAZOOKA_SPREAD
            && player->Pstate < PLAYER_STATE_NINGYO_HENGE_START) {
            return;
        }
    }
    task->PAquit = 1;
}

int atk_shot_lockon_shots_flying(Task *task)
{
    return atk_main_count(task->PAholder, ATK_KIND_BAZOOKA_SPREAD)
        || atk_main_count(task->PAholder, ATK_KIND_BAZOOKA_SPREAD_AIR)
        || atk_main_count(task->PAholder, ATK_KIND_BAZOOKA_SPREAD_PRONE);
}

ObjSolid *atk_shot_lockon_find_mark(Task *task, Obj *marks)
{
    ObjSolid *mark = (ObjSolid *)marks;
    Obj *head;
    Task *marked;
    Obj *marked_head;

    if (task == NULL) {
        return NULL;
    }
    head = task->obj_head;
    while (mark->header.next != NULL) {
        marked = MARKER_SOLID_WORK(mark)->target;
        if (marked != NULL) {
            marked_head = marked->obj_head;
            if (head == marked_head) {
                return mark;
            }
        }
        mark = (ObjSolid *)mark->header.next;
    }
    return NULL;
}

void atk_shot_lockon_set_marks(Task *lock_on, Task *target, Obj *marks, Task *player, int index)
{
    ObjSolid *mark = (ObjSolid *)marks;
    ObjSolid *target_model = (ObjSolid *)target->obj_head;
    unsigned char *color;
    Gfx *dl;

    while (mark->header.next != NULL) {
        if (MARKER_SOLID_WORK(mark)->shots == 0) {
            dl = (Gfx *)&lock_on->PAlockon_list;
            color = lock_on->PAlockon_color;
            atk_sub_object_setup_list(mark, &s_atk_shot_lockon_mark_model, 2, dl);
            mark->SegWave[1].data = g_pl_change_model_file_addrs[player->Pjoypad];
            atk_sub_copy_pos(target_model, mark);
            MARKER_SOLID_WORK(mark)->target = target;
            MARKER_SOLID_WORK(mark)->shots++;
            color[0] = 0xFF;
            color[1] = s_atk_shot_lockon_mark_red[0];
            color[2] = s_atk_shot_lockon_mark_green[0];
            color[3] = s_atk_shot_lockon_mark_blue[0];
            pl_action_build_tint_dl(0, dl, g_atk_main_xlu_env_dl, 0, 0, 0, color[1], color[2],
                                    color[3], color[0]);
        }
        mark = (ObjSolid *)mark->header.next;
    }
}

void atk_shot_bazooka_spread_fire_stand(Task *task, unsigned char kind)
{
    atk_shot_bazooka_spread_fire(task, kind, ATTACK_POSE_STAND);
}

void atk_shot_bazooka_spread_fire_air(Task *task, unsigned char kind)
{
    atk_shot_bazooka_spread_fire(task, kind, ATTACK_POSE_AIR);
}

void atk_shot_bazooka_spread_fire_prone(Task *task, unsigned char kind)
{
    atk_shot_bazooka_spread_fire(task, kind, ATTACK_POSE_PRONE);
}

void atk_shot_bazooka_spread_fire(Task *task, unsigned char kind, int pose)
{
    Task *blast;
    Task *player = task->PAplayer;
    unsigned short rot_y[3] = { 0, 0x3C0, 0x40 };
    unsigned short rot_x[3] = { 0x3D0, 0x3D0, 0x3D0 };
    int i;

    if (atk_shot_bazooka_is_count_over(task)) {
        PRINTF(("** BAZOOKA CNT OVER **\n"));
        return;
    }
    for (i = 0; i < 3; i++) {
        atk_shot_bazooka_shot_start(task, kind, pose, rot_y[i], rot_x[i], i);
    }
    blast = (Task *)func_80034E08(task, atk_shot_bazooka_muzzle_step, 0);
    if (blast == NULL) {
        PRINTF(("** BAZOOKA TSK FAIL01 **\n"));
        return;
    }
    atk_sub_init_work(blast, task, 0);
    if (func_80035EEC(blast, 2, 3) == NULL) {
        PRINTF(("** BAZOOKA SLD FAIL01 **\n"));
        blast->PAquit = 1;
    } else {
        atk_shot_bazooka_muzzle_start((Task *)blast, player, pose);
    }
}

void atk_shot_bazooka_spread_task(Task *task, Obj *obj)
{
    atk_shot_bazooka_shot_step(task, 1);
}

void atk_shot_bazooka_spread_air_task(Task *task, Obj *obj)
{
    atk_shot_bazooka_shot_step(task, 1);
}

void atk_shot_bazooka_spread_prone_task(Task *task, Obj *obj)
{
    atk_shot_bazooka_shot_step(task, 1);
}

int atk_shot_bazooka_steer_at_aim(Task *attack, ObjSolid *model, ObjSolid *target, float accel,
                                  float max_speed)
{
    Vec3f dir;

    if (target == NULL) {
        PRINTF(("**** no aim sld!! \n"));
        return 0;
    }
    dir.x = target->tx - model->tx;
    dir.y = target->ty - model->ty + 100.0f * model->sy;
    dir.z = target->tz - model->tz;
    func_8001D394(&dir);
    attack->PAaccel.x = dir.x * accel;
    attack->PAaccel.y = dir.y * accel;
    attack->PAaccel.z = dir.z * accel;
    atk_shot_fly(attack, model, max_speed);
}

void atk_shot_jyutu_kira_start(Task *task, unsigned char kind)
{
    Task *player = task->PAplayer;
    Task *attack;
    unsigned char *color;
    unsigned char *start;
    Gfx *setup;
    int i;
    unsigned char colors[4][7] = {
        { 0x00, 0xFF, 0xFF, 0xFF, 0xA4, 0x00, 0x59 },
        { 0x00, 0xFF, 0xFF, 0xFF, 0xA4, 0x00, 0x59 },
        { 0x00, 0xFF, 0xFF, 0xFF, 0xA4, 0x00, 0x59 },
        { 0x00, 0xFE, 0x3C, 0x98, 0x4F, 0x00, 0x6A },
    };

    if (atk_main_count(task, ATK_KIND_JYUTU_KIRA)) {
        PRINTF(("JYUTU_KIRA EXIST!![%d]\n", kind));
        return;
    }
    for (i = 0; i < 4; i++) {
        attack = (Task *)func_80034E08(task, g_atk_main_task_funcs[kind], 0);
        if (attack == NULL) {
            PRINTF(("**** JYUTU_KIRA QUIT 0 ****\n"));
            return;
        }
        if (func_80035EEC(attack, 2, 1) == NULL) {
            PRINTF(("**** JYUTU_KIRA QUIT 1 ****\n"));
            attack->PAquit = 1;
            return;
        }
        start = colors[i];
        setup =
            (Gfx *)((unsigned int)g_atk_sub_xlu_prim_dl | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
        atk_shot_jyutu_kira_set_model(attack, player, i);
        color = attack->PAjyutu_color;
        atk_sub_copy_bytes_7(color, start);
        pl_action_build_tint_dl(1, (Gfx *)&attack->PAjyutu_list, setup, color[1], color[2],
                                color[3], color[4], color[5], color[6], color[0]);
        atk_sub_init_work(attack, task, kind);
        attack->PAindex = i;
    }
}

void atk_shot_jyutu_kira_set_model(Task *attack, Task *player, int index)
{
    ObjSolid *model = (ObjSolid *)attack->obj_head;
    ObjSolid *player_model = (ObjSolid *)player->obj_head;
    unsigned int ids[4] = { (unsigned int)g_common_effect_jyutu_kira_1 + ANIME_KIND_ANIME,
                           (unsigned int)g_common_effect_jyutu_kira_2 + ANIME_KIND_ANIME,
                           (unsigned int)g_common_effect_jyutu_kira_3 + ANIME_KIND_ANIME,
                           (unsigned int)g_common_effect_jyutu_kira_4 + ANIME_KIND_ANIME };

    func_80034680(
        model, ids[index],
        (Gfx *)((unsigned int)&attack->PAjyutu_list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY),
        player_model->sx, player_model->sy, player_model->sz, player_model->tx, player_model->ty,
        player_model->tz, player_model->rx, player_model->ry, player_model->rz, 0,
        FILE_COMMON_EFFECT, FILE_ITEM_EFFECT);
    model->header.pri = 10;
    if (index == 3) {
        model->rx = model->ry = model->rz = ANGLE_BILLBOARD;
    }
}

void atk_shot_jyutu_kira_step(Task *task, ObjSolid *obj)
{
    Task *player = task->PAplayer;
    ObjSolid *player_model = (ObjSolid *)player->obj_head;
    unsigned char *color;

    switch (task->PAstate) {
        case 0:
            color = task->PAjyutu_color;
            if (atk_sub_raise_byte(color, 0x18, 0xFF)) {
                task->PAstate = 2;
            }
            break;
        case 1:
            break;
        case 2:
            color = task->PAjyutu_color;
            if (atk_sub_lower_byte(color, 12, 0)) {
                task->PAquit = 1;
            }
            break;
    }
    color = task->PAjyutu_color;
    atk_sub_anim_advance(obj, 0.5f);
    atk_sub_copy_pos(player_model, obj);
    atk_sub_copy_scale(player_model, obj);
    pl_action_build_tint_dl(
        1, (Gfx *)&task->PAjyutu_list,
        (Gfx *)((unsigned int)g_atk_sub_xlu_prim_dl | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY),
        color[1], color[2], color[3], color[4], color[5], color[6], color[0]);
}

void atk_shot_saiya_aura_start(Task *task, unsigned char kind)
{
    Task *part;
    Task *player = task->PAplayer;
    Task *attack;
    unsigned char *color;
    Gfx *setup;
    int i;
    unsigned char flash[7] = { 0xFF, 0xFF, 0xFF, 0x63, 0xFF, 0xFF, 0x00 };
    unsigned char fade[7] = { 0xF0, 0xFF, 0xFF, 0x63, 0xFF, 0xFF, 0x00 };

    if (atk_main_count(task, ATK_KIND_SAIYA_AURA)) {
        PRINTF(("SAIYA_AURA EXIST!!\n"));
        return;
    }
    attack = (Task *)func_80034E08(task, g_atk_main_task_funcs[kind], 0);
    if (attack == NULL) {
        PRINTF(("**** SAIYA_AURA_CROWN QUIT 0 ****\n"));
        return;
    }
    atk_sub_init_work(attack, task, kind);
    if (func_80035EEC(attack, 2, 1) == NULL) {
        PRINTF(("**** SAIYA_AURA_CROWN QUIT 1 ****\n"));
        part->PAquit = 1;
        return;
    }
    atk_shot_saiya_aura_crown_model(attack, player);
    color = attack->PAaura_color;
    atk_sub_copy_bytes_7(color, flash);
    setup = (Gfx *)((unsigned int)g_atk_sub_xlu_prim_dl | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    pl_action_build_tint_dl(1, (Gfx *)&attack->PAaura_list, setup, color[1], color[2], color[3],
                            color[4], color[5], color[6], color[0]);
    for (i = 0; i < 5; i++) {
        part = (Task *)func_80034E08(attack, atk_shot_saiya_aura_ring_step, 0);
        if (part == NULL) {
            PRINTF(("**** SAIYA_AURA_RING QUIT 0 ****\n"));
            return;
        }
        atk_sub_init_work(part, task, 0);
        part->PAindex = i;
        part->PAcount = i * 5.0f;
        if (func_80035EEC(part, 2, 1) == NULL) {
            PRINTF(("**** SAIYA_AURA_RING QUIT 1 ****\n"));
            part->PAquit = 1;
            return;
        }
        atk_shot_saiya_aura_ring_model(part, player);
        color = part->PAaura_color;
        atk_sub_copy_bytes_7(color, fade);
        pl_action_build_tint_dl(1, (Gfx *)&part->PAaura_list, setup, color[1], color[2], color[3],
                                color[4], color[5], color[6], color[0]);
    }
}

void atk_shot_saiya_aura_crown_model(Task *attack, Task *player)
{
    ObjSolid *model = (ObjSolid *)attack->obj_head;
    ObjSolid *player_model = (ObjSolid *)player->obj_head;

    func_80034680(
        model, (unsigned int)g_goemon_model_aura_crown + ANIME_KIND_ANIME,
        (Gfx *)((unsigned int)&attack->PAaura_list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY), 0.1f,
        0.1f, 0.1f, player_model->tx, player_model->ty, player_model->tz, player_model->rx,
        player_model->ry, player_model->rz, 0, FILE_GOEMON_MODEL, FILE_ITEM_EFFECT);
    model->SegWave[1].data = g_pl_change_model_file_addrs[player->Pjoypad];
    model->header.pri = 10;
}

void atk_shot_saiya_aura_crown_step(Task *task, ObjSolid *obj)
{
    Task *player = task->PAplayer;
    ObjSolid *player_model = (ObjSolid *)player->obj_head;
    unsigned char step;
    float speed;
    unsigned char *color;

    if ((player->Pstate == PLAYER_STATE_ISSHOKU_SOKUHATSU_START && player_model->time >= 11.0f)
        || player->Pstate == PLAYER_STATE_ISSHOKU_SOKUHATSU_END) {
        speed = 2.0f;
    } else {
        speed = 1.0f;
    }
    switch (task->PAstate) {
        case 0:
            color = task->PAaura_color;
            step = 28.333334f * speed;
            atk_sub_lower_byte(color, step, 0);
            if (atk_sub_anim_advance(obj, 1 * speed)) {
                color[0] = 0xFF;
            }
            if (player->Pstate != PLAYER_STATE_ISSHOKU_SOKUHATSU_START
                && player->Pstate != PLAYER_STATE_ISSHOKU_SOKUHATSU_END) {
                task->PAstate = 1;
            }
            break;
        case 1:
            atk_sub_anim_advance(obj, 2.0f);
            color = task->PAaura_color;
            if (atk_sub_lower_byte(color, 14, 0)) {
                task->PAquit = 1;
            }
            break;
    }
    color = task->PAaura_color;
    atk_sub_copy_pos(player_model, obj);
    pl_action_build_tint_dl(
        1, (Gfx *)&task->PAaura_list,
        (Gfx *)((unsigned int)g_atk_sub_xlu_prim_dl | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY),
        color[1], color[2], color[3], color[4], color[5], color[6], color[0]);
}

void atk_shot_saiya_aura_ring_model(Task *attack, Task *player)
{
    ObjSolid *model = (ObjSolid *)attack->obj_head;
    ObjSolid *player_model = (ObjSolid *)player->obj_head;

    func_80034680(
        model, (unsigned int)g_goemon_model_aura_ring + ANIME_KIND_ANIME,
        (Gfx *)((unsigned int)&attack->PAaura_list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY), 0.1f,
        0.1f, 0.1f, player_model->tx, player_model->ty, player_model->tz, player_model->rx,
        player_model->ry, player_model->rz, 0, FILE_COMMON_EFFECT, FILE_ITEM_EFFECT);
    atk_main_frames_start(model, 9, g_atk_sub_effect_anim);
    model->SegWave[1].wave_no = FILE_GOEMON_MODEL;
    model->SegWave[1].data = g_pl_change_model_file_addrs[player->Pjoypad];
    model->header.pri = 10;
}

void atk_shot_saiya_aura_ring_step(Task *task, ObjSolid *obj)
{
    Task *player = task->PAplayer;
    ObjSolid *player_model = (ObjSolid *)player->obj_head;
    unsigned char step;
    float speed;
    unsigned char *color;

    if ((player->Pstate == PLAYER_STATE_ISSHOKU_SOKUHATSU_START && player_model->time >= 11.0f)
        || player->Pstate == PLAYER_STATE_ISSHOKU_SOKUHATSU_END) {
        speed = 2.0f;
    } else {
        speed = 1.0f;
    }
    switch (task->PAstate) {
        case 0:
            task->PAcount--;
            if (task->PAcount == 0) {
                task->PAstate = 1;
            }
            break;
        case 1:
            color = task->PAaura_color;
            step = 11.2f * speed;
            atk_sub_lower_byte(color, step, 0x10);
            if (atk_sub_anim_advance(obj, 1 * speed)) {
                color[0] = 0xF0;
            }
            if (player->Pstate == PLAYER_STATE_ISSHOKU_SOKUHATSU_START
                && player_model->time >= 10.0f) {
                task->PAstate = 2;
            }
            break;
        case 2:
            atk_sub_anim_advance(obj, 2.0f);
            color = task->PAaura_color;
            if (atk_sub_lower_byte(color, 5, 0x10)) {
                task->PAquit = 1;
            }
            break;
    }
    color = task->PAaura_color;
    atk_sub_copy_pos(player_model, obj);
    pl_action_build_tint_dl(
        1, (Gfx *)&task->PAaura_list,
        (Gfx *)((unsigned int)g_atk_sub_xlu_prim_dl | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY),
        color[1], color[2], color[3], color[4], color[5], color[6], color[0]);
}

void atk_shot_fly(Task *task, ObjSolid *obj, float max_speed)
{
    Vec3f dir;

    task->PAvel.x += task->PAaccel.x;
    task->PAvel.y += task->PAaccel.y;
    task->PAvel.z += task->PAaccel.z;
    if (max_speed * max_speed
        <= task->PAvel.z * task->PAvel.z
               + (task->PAvel.x * task->PAvel.x + task->PAvel.y * task->PAvel.y)) {
        dir.x = task->PAvel.x;
        dir.y = task->PAvel.y;
        dir.z = task->PAvel.z;
        func_8001D394(&dir);
        task->PAvel.x = dir.x * max_speed;
        task->PAvel.y = dir.y * max_speed;
        task->PAvel.z = dir.z * max_speed;
    }
    PRINTF(("V[%f][%f][%f]\n", task->PAvel.x, task->PAvel.y, task->PAvel.z));
    obj->tx += task->PAvel.x;
    obj->ty += task->PAvel.y;
    obj->tz += task->PAvel.z;
}

void atk_shot_lockon_find_targets(Task *player, Task *list, int unused, unsigned short max_angle,
                                  float range, Task **targets)
{
    ObjSolid *from = (ObjSolid *)player->obj_head;
    unsigned short depth = list->priority;
    Task *task;
    ObjSolid *model;
    float dist;
    int index = -1;
    float dists[3];
    Task *tasks[3];
    Task *object;
    short yaw;
    int i;

    for (i = 0; i < 3; i++) {
        dists[i] = 0.0f;
        tasks[i] = NULL;
        targets[i] = NULL;
    }
    for (task = list->next; task != NULL; task = task->next) {
        if (task->priority <= depth) {
            break;
        }
        object = (Task *)task;
        model = (ObjSolid *)task->obj_head;
        if (object->Eflags_08 & 0x800000) {
            continue;
        }
        dist = atk_shot_lockon_distance_sq(model, from, range);
        if (!(dist < 0)) {
            index = atk_shot_lockon_limit_index(dist, dists);
            if (index >= 0) {
                yaw = atk_shot_lockon_yaw_diff(player, model);
                if (yaw <= max_angle) {
                    atk_shot_lockon_store_target(index, dist, task, dists, tasks);
                }
            }
        }
    }
    for (i = 0; i < 3; i++) {
        targets[i] = tasks[i];
    }
}

float atk_shot_lockon_distance_sq(ObjSolid *model, ObjSolid *from, float range)
{
    float dx = DRACAM_DIST(model->tx, from->tx);
    float dy = DRACAM_DIST(model->ty, from->ty);
    float dz = DRACAM_DIST(model->tz, from->tz);
    float dist_sq;

    if (range < dx || range < dy || range < dz) {
        return -1.0f;
    }
    dist_sq = dx * dx + dy * dy + dz * dz;
    if (range * range < dist_sq) {
        return -1.0f;
    }
    return dist_sq;
}

short atk_shot_lockon_yaw_diff(Task *task, ObjSolid *obj)
{
    short diff =
        (short)(task->Pangle & ANGLE_MASK) - pl_move_dir_to_point(task, obj->tx, obj->ty, obj->tz);
    short dist = ABS(diff);

    if (dist > ANGLE_HALF) {
        dist = ANGLE_FULL - dist;
    }
    return dist;
}

int atk_shot_lockon_limit_index(float value, float *limits)
{
    int i;

    for (i = 0; i < 3; i++) {
        if (limits[i] == 0.0f) {
            return i;
        }
        if (value < limits[i]) {
            return i;
        }
    }
    return -1;
}

void atk_shot_lockon_store_target(int index, float dist, Task *task, float *dists, Task **tasks)
{
    dists[index] = dist;
    tasks[index] = task;
}
