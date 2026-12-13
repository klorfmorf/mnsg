#include "douchu/pl_init.h"
#include "common.h"
#include "douchu/pl_move.h"
#include "douchu/pl_action.h"
#include "douchu/pl_change.h"
#include "douchu/pl_state.h"
#include "douchu/pl_interact.h"
#include "douchu/pl_yae.h"
#include "douchu/pl_main.h"
#include "sys/gfx_util.h"
#include "sys/sys.h"
#include "sys/task.h"
#include "sys/wave_uty.h"
#include "unk.h"

void pl_init_respawn(Task *task);
void pl_init_clear_task_work(Task *task);

// clang-format off

// <<<<< data >>>>>
Task     *g_pl_init_task_view[1] = { NULL };

Task     *g_pl_init_player    = NULL;
Task     *g_pl_init_player_2    = NULL;
ObjSolid *g_pl_init_player_head    = NULL;
ObjSolid *g_pl_init_player_head_2    = NULL;
ObjSolid *g_pl_init_player_follow_object    = NULL;
ObjSolid *s_pl_init_player_follow_object_2    = NULL;
ObjSolid *g_pl_init_player_alpha_object    = NULL;
ObjSolid *s_pl_init_player_alpha_object_2    = NULL;
Task     *g_pl_init_camera_task    = NULL;
ObjSolid *g_pl_init_camera_object    = NULL;
ObjSolid *g_pl_init_light_objects[2] = { NULL, NULL };
ObjSolid *g_pl_init_joy_cam_model    = NULL;
Task     *g_pl_init_attack_holder    = NULL;
Task     *s_pl_init_attack_holder_2    = NULL;
float     g_pl_init_hit_vector[8] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };

unsigned short s_pl_init_collision_radii[4] = { 50, 65, 40, 40 };
unsigned short g_pl_init_collision_heights[4] = { 200, 160, 140, 180 };
short          g_pl_init_slide_heights[4] = { 120, 120, 100, 100 };
unsigned short g_pl_init_height_steps[4] = { 80, 40, 40, 80 };

Gfx s_pl_init_render_dl[] = {
    gsDPPipeSync(),
    gsDPPipelineMode(G_PM_NPRIMITIVE),
    gsDPSetAlphaDither(G_AD_DISABLE),
    gsDPSetColorDither(G_CD_MAGICSQ),
    gsDPSetCombineKey(G_CK_NONE),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetTextureConvert(G_TC_FILT),
    gsDPSetTextureLUT(G_TT_NONE),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK | G_LIGHTING),
    gsDPSetRenderMode(G_RM_AA_ZB_TEX_INTER, G_RM_AA_ZB_TEX_INTER2),
    gsDPSetEnvColor(0, 0, 0, 0),
    gsDPSetCombineLERP(TEXEL0, 0, SHADE, ENVIRONMENT, 1, ENVIRONMENT, TEXEL0, 0, TEXEL0, 0, SHADE, ENVIRONMENT, 1,
                       ENVIRONMENT, TEXEL0, 0),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsDPSetBlendColor(0, 0, 0, 0),
    gsSPEndDisplayList(),
};

Gfx s_pl_init_render_xlu_dl[] = {
    gsDPPipeSync(),
    gsDPPipelineMode(G_PM_NPRIMITIVE),
    gsDPSetAlphaDither(G_AD_DISABLE),
    gsDPSetColorDither(G_CD_MAGICSQ),
    gsDPSetCombineKey(G_CK_NONE),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetTextureConvert(G_TC_FILT),
    gsDPSetTextureLUT(G_TT_NONE),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK | G_LIGHTING),
    gsDPSetRenderMode(Z_UPD | G_RM_AA_ZB_XLU_INTER, Z_UPD | G_RM_AA_ZB_XLU_INTER2),
    gsDPSetCombineLERP(TEXEL0, 0, SHADE, ENVIRONMENT, 1, ENVIRONMENT, TEXEL0, 0, TEXEL0, 0, SHADE, ENVIRONMENT, 1,
                       ENVIRONMENT, TEXEL0, 0),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsDPSetBlendColor(0, 0, 0, 0),
    gsSPEndDisplayList(),
};

// clang-format on

void pl_init_rebind_files(void)
{
    Task *task = g_pl_init_player;
    ObjSolid *solid;

    if (task != NULL) {
        task->wave.data = func_800141C4(task->wave.wave_no);
        solid = task->obj_head;

        solid->SegWave[2].wave_no = g_sys->common_wave_no;
        solid->SegWave[1].wave_no = g_pl_change_model_file_ids[task->Pcharacter];
        solid->SegWave[1].data = g_pl_change_model_file_addrs[task->Pjoypad];
        pl_change_load_character_model(task, task->Pcharacter);
        pl_change_load_model_resources(task, 0, g_pl_state_res_load_entry);
    } else {
        PRINTF(("**** pl1D is NULL!! ****\n"));
    }
}

void pl_init_load_wave_list(void)
{
    unsigned short list[] = { FILE_COMMON_EFFECT, 0 };

    func_80013AC4(list);
}

void pl_init_clear_globals(void)
{
    g_pl_init_task_view[0] = NULL;
    (&g_pl_init_player)[1] = NULL;
    g_pl_init_player = NULL;
    (&g_pl_init_player_head)[1] = NULL;
    g_pl_init_player_head = NULL;
    (&g_pl_init_player_follow_object)[1] = NULL;
    g_pl_init_player_follow_object = NULL;
    (&g_pl_init_player_alpha_object)[1] = NULL;
    g_pl_init_player_alpha_object = NULL;
    g_pl_init_camera_task = NULL;
    g_pl_init_camera_object = 0;
    pl_change_clear_file_bufs();
}

void pl_init_reset_to_entry(void)
{
    Task *task = g_pl_init_player;

    if (task != NULL) {
        pl_change_clear_file_bufs();
        PRINTF(("PL_DEBUG1\n"));
        pl_interact_clear_pad(task);
        PRINTF(("PL_DEBUG2\n"));
        g_pl_init_player_head->tx = g_sys->next_entry.x;
        g_pl_init_player_head->ty = g_sys->next_entry.y - 2;
        g_pl_init_player_head->tz = g_sys->next_entry.z;
        PRINTF(("PL_DEBUG3\n"));
        task->Pangle = g_sys->next_entry.facing;
        task->Pcontrol->swim_yaw = task->Pangle << 6;
        PRINTF(("PL_DEBUG4\n"));
        if (task->Pcharacter != CHARACTER_EBISUMARU
            || task->Pcontrol->jyutu_time != JYUTU_UNTIMED) {
            g_pl_init_player_head->sz = 0.1f;
            g_pl_init_player_head->sx = g_pl_init_player_head->sy = g_pl_init_player_head->sz;
        }
        PRINTF(("PL_DEBUG5\n"));
        pl_init_respawn(task);
        PRINTF(("PL_DEBUG6\n"));
        g_pl_init_player_head->hidden = 0;
        PRINTF(("PL_DEBUG7\n"));
        g_pl_init_player_follow_object->tx = g_pl_init_player_alpha_object->tx =
            g_pl_init_player_head->tx;
        g_pl_init_player_follow_object->ty = g_pl_init_player_alpha_object->ty =
            g_pl_init_player_head->ty;
        g_pl_init_player_follow_object->tz = g_pl_init_player_alpha_object->tz =
            g_pl_init_player_head->tz;
        PRINTF(("PL_DEBUG8\n"));
    }
}

void pl_init_respawn(Task *task)
{
    pl_init_clear_task_work(task);
    PRINTF(("COMDEBUG1\n"));
    pl_init_set_body_height(task);
    PRINTF(("COMDEBUG2\n"));
    pl_move_update(task, task->Pmax_speed, task->Pmove_accel);
    PRINTF(("COMDEBUG3\n"));
    pl_move_apply(task);
    PRINTF(("COMDEBUG4\n"));
    if (pl_interact_in_mermaid_or_faint_state(task) != 0) {
        pl_yae_mermaid_enter(task);
        pl_action_set(task, PLAYER_STATE_MERMAID_IDLE);
        return;
    }
    PRINTF(("COMDEBUG5\n"));
    if (task->Pcharacter == CHARACTER_GOEMON) {
        if (task->Pcontrol->jyutu_time == 0) {
            task->Pcontrol->model_swap = 2;
        }
    }
    PRINTF(("COMDEBUG6\n"));
    if (pl_interact_ebisumaru_magic_on(task) != 0 || task->Pcontrol->jyutu_time == 0) {
        pl_action_set(task, PLAYER_STATE_IDLE);
    }
}

void pl_init_set_body_height(Task *task)
{
    unsigned char heights[] = { 105, 110, 90, 125 };

    task->Pcontrol->body_height = heights[task->Pcharacter];
}

void pl_init_clear_task_work(Task *task)
{
    PRINTF(("**** pl_tsk_buf_init ****\n"));
    task->Pmermaid = 0;
    task->Ppushed = 0;
    task->Pkill_request = 0;
    task->Pcamera = g_pl_init_camera_task;
    task->Paction_timer = 0;
    task->Punk_26 = 0;
    task->Pjoypad = 0;
    task->Pwall_group = 0;
    task->Pjimen = 1;
    task->Pceiling_hit = 0;
    task->Pwall_solid = 0;
    task->Pfloor_solid = 0;
    task->Ptalk_fg = 0;
    task->Pfacing_override = 0;
    task->Pinvincible_frames = 0;
    task->Pinteract_task = 0;
    task->Pweapon_switch_locked = 0;
    task->Pjoy_cam_request = 0;
    task->Pidle_frames = 0;
    task->Paccel_z = 0.0f;
    task->Paccel_y = 0.0f;
    task->Paccel_x = 0.0f;
    task->Pvel_z = 0.0f;
    task->Pvel_y = 0.0f;
    task->Pvel_x = 0.0f;
    task->Pground_normal.z = 0.0f;
    task->Pground_normal.x = 0.0f;
    task->Pvertical_speed = 0.0f;
    task->Pwall_normal_z = 0.0f;
    task->Pwall_normal_x = 0.0f;
    task->Pfloor_normal.z = 0.0f;
    task->Pfloor_normal.x = 0.0f;
    task->Ppush_z = 0.0f;
    task->Ppush_y = 0.0f;
    task->Ppush_x = 0.0f;
    task->Pmove_accel = 0.0f;
    task->Pmax_speed = 0.0f;
    task->Pground_normal.y = 1.0f;
    task->Pwall_normal_y = 1.0f;
    task->Pfloor_normal.y = 1.0f;
    task->Pcontrol->forced_move = 0;
    task->Pcontrol->forced_angle = 0;
    task->Pcontrol->forced_speed = 0.0f;
    task->Pcontrol->input_angle = 0;
    task->Pcontrol->raw_vel_x = task->Pcontrol->raw_vel_y = task->Pcontrol->raw_vel_z = 0.0f;
    task->Pcontrol->slide_flags = 0;
    task->Pcontrol->unk_19 = 0;
    task->Pcontrol->angle = 0;
    task->Pcontrol->speed = task->Pcontrol->speed_prev = task->Pcontrol->speed_prev2 = 0.0f;
    task->Pcontrol->state_step = task->Pcontrol->input_frames = task->Pcontrol->jump_cut = 0;
    task->Pcontrol->up_mode = 0;
    task->Pcontrol->state_timer = 0;
    task->Pcontrol->jump_start_y = 0;
    task->Pcontrol->aim_angle = 0;
    task->Pcontrol->charge_frames = 0;
    task->Pcontrol->interact_solid = 0;
    task->Pcontrol->up.x = task->Pcontrol->up.z = 0.0f;
    task->Pcontrol->up.y = 1.0f;
    task->Pcontrol->gravity = -PLAYER_GRAVITY;
    task->Pcontrol->water_task = 0;
    if (pl_interact_in_mermaid_or_faint_state(task) != 0) {
        task->Pcontrol->buoyancy = PLAYER_GRAVITY;
    } else {
        task->Pcontrol->buoyancy = 0.86666656f;
    }
    task->Pcontrol->water_height = 0.0f;
    task->Pcontrol->body_height = 0;
    task->Pcontrol->water_kind = 0;
    task->Pcontrol->contact_x = task->Pcontrol->contact_z = 0.0f;
    task->Pcontrol->contact_y = 1;
    task->Pcontrol->charge_level = 0;
    task->Pcontrol->changing_character = 0;
    task->Pcontrol->held_stick_angle = 0;
    task->Pcontrol->held_dir.x = 0.0f;
    task->Pcontrol->held_dir.x = task->Pcontrol->held_dir.y = task->Pcontrol->held_dir.z = 0.0f;
    task->Pcontrol->held_dir_frames = 0;
    task->Pcontrol->wall_task = NULL;
    task->Pcontrol->floor_task = 0;
    task->Pcontrol->walk_frames = 0;
    task->Pcontrol->ene_D = 0;
    task->Pcontrol->held_task = 0;
    task->Pcontrol->push_task = 0;
    task->Pcontrol->ladder_task = 0;
    task->Pcontrol->effect_tasks[0] = task->Pcontrol->effect_tasks[1] =
        task->Pcontrol->effect_tasks[2] = 0;
    task->Pcontrol->swim_pitch = task->Pcontrol->swim_turn = 0;
    task->Pcontrol->water_result = 0;
    task->Pcontrol->swim_speed = task->Pcontrol->velocity_length = 0;
    task->Pcontrol->afterline = NULL;
    pl_init_set_collision(task);
}

void pl_init_setup_task(Task *task)
{
    ObjSolid *solid = task->obj_head;

    pl_init_set_collision(task);
    solid->init_glist = (unsigned int)s_pl_init_render_dl | ANIME_GLIST_RELOAD;
    solid->header.pri = 2;
    task->Pprobe_height = 185;
    task->Pbox_probe_height = 180;
    task->Pcontrol->contact_x = solid->tx;
    task->Pcontrol->contact_y = solid->ty;
    task->Pcontrol->contact_z = solid->tz;
    task->Pfloor_normal.y = 1.0f;
    task->Pground_normal.y = 1.0f;
    task->Pfloor_normal.x = 0.0f;
    task->Pground_normal.x = 0.0f;
    task->Pfloor_normal.z = 0.0f;
    task->Pground_normal.z = 0.0f;
    task->Pcontrol->gravity = -PLAYER_GRAVITY;
    func_8001D394(&task->Pfloor_normal);
    func_80035214(task, pl_main_update_first);
    func_80035244(task, pl_main_task_to_last);
    task->Pstate = PLAYER_STATE_TIPTOE;
    if (g_sys_real.player_event_mode == 1) {
        pl_action_set(task, PLAYER_STATE_DEMO_IDLE);
        return;
    }
    pl_action_set(task, PLAYER_STATE_IDLE);
}

void pl_init_clear_controls(Task *task)
{
    PRINTF(("** Pl ctrl buf init **\n"));
    task->Pfacing_override = 0;
    task->Pcontrol->forced_move = 0;
    task->Pcontrol->forced_angle = 0;
    task->Pcontrol->forced_speed = 0.0f;
    task->Pcontrol->aim_angle = 0;
    task->Pweapon_switch_locked = 0;
}

void pl_init_set_collision(Task *task)
{
    task->hit_flags = 3;
    task->hit_by = 0;
    task->hit = 0;
    task->width = s_pl_init_collision_radii[task->Pcharacter];
    task->height = g_pl_init_collision_heights[task->Pcharacter];
    task->attack_offset_z = 0;
    task->offset_y = 0;
    task->offset_z = 0;
    task->hit_index = 0;
    task->hit_ref = 0;
    task->hit_kind = 0x14;
    task->contact = 0;
    task->anim_events = 0;
    task->attack_offset_y = task->attack_offset_z;
    task->attack_radius = task->attack_offset_z;
}
