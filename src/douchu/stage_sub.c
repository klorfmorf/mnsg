#include "douchu/stage_sub.h"
#include "common.h"
#include "douchu/pl_init.h"
#include "douchu/cam_main.h"
#include "douchu/stage_main.h"
#include "douchu/pl_main.h"
#include "sys/math.h"
#include "sys/obj_alloc.h"
#include "sys/solid_atari.h"
#include "sys/sys.h"
#include "sys/task.h"
#include "sys/vram.h"
#include "data/hud_pic.h"
#include "unk.h"

void stage_sub_light_follow(Task *, Obj *);
void stage_sub_start_player(Task *);
void stage_sub_load_value(void);

// clang-format off

// <<<<< data >>>>>
StageFloor s_stage_sub_siro_area_0[] = {
    { 0x00, 0, 0 }, { 0x0C, 0, 1 }, { 0x02, 0, 0 }, { 0x03, 0, 0 }, { 0x04, 0, 0 }, { 0x05, 0, 0 }, { 0x06, 0, 0 },
    { 0x07, 0, 0 }, { 0x08, 0, 0 }, { 0x09, 0, 0 }, { 0x0A, 1, 0 }, { 0x0B, 1, 0 }, { 0x0C, 1, 1 }, { 0x0D, 1, 0 },
    { 0x0E, 1, 0 }, { 0x0F, 1, 0 }, { 0x10, 1, 0 }, { 0x11, 1, 0 }, { 0x12, 1, 0 }, { 0x1A, 1, 2 }, { 0x14, 1, 0 },
    { 0x15, 1, 0 }, { 0x16, 2, 0 }, { 0x1A, 2, 2 }, { 0x28, 2, 0 }, { 0xFF, 0, 0 },
};

StageFloor s_stage_sub_siro_area_1[] = {
    { 0x30, 0, 4 }, { 0x2F, 1, 0 }, { 0x31, 1, 0 }, { 0x32, 1, 0 }, { 0x33, 1, 0 }, { 0x34, 1, 0 }, { 0x35, 1, 0 },
    { 0x36, 1, 0 }, { 0x30, 1, 4 }, { 0x30, 1, 4 }, { 0x39, 1, 0 }, { 0x3A, 1, 0 }, { 0x3B, 1, 0 }, { 0x3C, 1, 3 },
    { 0x3C, 2, 3 }, { 0x3E, 2, 0 }, { 0x3F, 2, 0 }, { 0x40, 2, 0 }, { 0x41, 2, 0 }, { 0x42, 2, 0 }, { 0x43, 2, 0 },
    { 0x44, 2, 0 }, { 0x45, 2, 0 }, { 0x46, 2, 0 }, { 0x49, 2, 5 }, { 0x49, 3, 5 }, { 0xFF, 0, 0 },
};

StageFloor s_stage_sub_siro_area_2[] = {
    { 0x5A, 0, 0 }, { 0x5B, 0, 0 }, { 0x5C, 0, 0 }, { 0x5D, 0, 0 }, { 0x5E, 0, 0 }, { 0x5F, 0, 0 }, { 0x60, 1, 0 },
    { 0x61, 1, 0 }, { 0x62, 1, 0 }, { 0x63, 1, 0 }, { 0x64, 1, 0 }, { 0x65, 1, 0 }, { 0x66, 1, 0 }, { 0x67, 1, 0 },
    { 0x6E, 1, 0 }, { 0x68, 2, 0 }, { 0x69, 2, 0 }, { 0x6A, 2, 0 }, { 0x6B, 2, 0 }, { 0x6C, 2, 0 }, { 0x6D, 2, 0 },
    { 0x6F, 2, 6 }, { 0x6F, 3, 6 }, { 0x70, 3, 0 }, { 0x71, 3, 0 }, { 0xFF, 0, 0 },
};

StageFloor s_stage_sub_siro_area_3[] = {
    { 0x91, 0, 7 }, { 0x81, 1, 0 }, { 0x82, 1, 0 }, { 0x83, 1, 0 }, { 0x85, 1, 0 }, { 0x86, 1, 0 }, { 0x87, 1, 0 },
    { 0x89, 1, 0 }, { 0x91, 1, 7 }, { 0x98, 1, 8 }, { 0x8A, 2, 9 }, { 0x8B, 2, 0 }, { 0x8C, 2, 0 }, { 0x8D, 2, 0 },
    { 0x8E, 2, 0 }, { 0x90, 2, 0 }, { 0x91, 2, 7 }, { 0x91, 2, 7 }, { 0x94, 2, 0 }, { 0x95, 2, 0 }, { 0x96, 2, 0 },
    { 0x97, 2, 0 }, { 0x98, 2, 8 }, { 0x99, 2, 0 }, { 0x8A, 3, 9 }, { 0x9D, 3, 0 }, { 0xFF, 0, 0 },
};

StageFloor s_stage_sub_siro_area_4[] = {
    { 0xB3, 0, 0 }, { 0xB4, 0, 0 }, { 0xBF, 0, 0 }, { 0xC0, 0, 0 }, { 0xC1, 0, 0 }, { 0xA8, 1, 0 }, { 0xA9, 1, 0 },
    { 0xAA, 1, 0 }, { 0xAB, 1, 0 }, { 0xAC, 1, 0 }, { 0xAD, 1, 0 }, { 0xAE, 1, 0 }, { 0xAF, 1, 0 }, { 0xB0, 1, 0 },
    { 0xB1, 1, 0 }, { 0xB2, 1, 0 }, { 0xB5, 1, 0 }, { 0xB6, 1, 0 }, { 0xB7, 1, 0 }, { 0xB8, 1, 0 }, { 0xB9, 1, 0 },
    { 0xBA, 1, 0 }, { 0xBB, 1, 0 }, { 0xBC, 1, 0 }, { 0xBD, 1, 0 }, { 0xBE, 1, 0 }, { 0xFF, 0, 0 },
};

StageFloor *s_stage_sub_siro_stages[5] = {
    s_stage_sub_siro_area_0,
    s_stage_sub_siro_area_1,
    s_stage_sub_siro_area_2,
    s_stage_sub_siro_area_3,
    s_stage_sub_siro_area_4,
};

ObjSpritePart g_stage_sub_minimap_frames[] = {
    { 0xC001, 64, 32, 0, 0, 0x0, 0x0 },
    { 0xC002, 64, 64, 0, 0, 0x0, 0x0 },
    { 0xC003, 8, 8, 0, 0, 0x300, 0x300 },
    { 0xC004, 16, 32, 0, 0, 0x600, 0x0 },
};

ObjSpritePart g_stage_sub_minimap_arrows[] = {
    { 0xC005, 8, 8, 0, 0, 0x0, 0x300 },
    { 0xC005, 8, 8, 0, 0, 0x100, 0x300 },
    { 0xC005, 8, 8, 0, 0, 0x200, 0x300 },
    { 0xC005, 8, 8, 0, 0, 0x300, 0x300 },
    { 0xC005, 8, 8, 0, 0, 0x400, 0x300 },
    { 0xC005, 8, 8, 0, 0, 0x500, 0x300 },
    { 0xC003, 8, 8, 0, 0, 0x300, 0x300 },
    { 0xC003, 8, 8, 0, 0, 0x400, 0x300 },
    { 0xC005, 8, 8, 0, 0, 0x600, 0x0 },
    { 0xC005, 8, 8, 0, 0, 0x600, 0x100 },
    { 0xC005, 8, 8, 0, 0, 0x600, 0x200 },
    { 0xC005, 8, 8, 0, 0, 0x600, 0x300 },
    { 0xC005, 8, 8, 0, 0, 0x700, 0x0 },
    { 0xC005, 8, 8, 0, 0, 0x700, 0x100 },
    { 0xC005, 8, 8, 0, 0, 0x700, 0x200 },
    { 0xC005, 8, 8, 0, 0, 0x700, 0x300 },
};

ObjSpriteTex g_stage_sub_minimap_textures[] = {
    { 64, 32, 0x10, 0, 0, NULL, 0x0, 0 },
    { 64, 32, 0x10, 0, 0, (void *) WAVE_SEGMENT_ADDR, 0x0, 0 },
    { 64, 64, 0x1, 0, 0, (void *) WAVE_SEGMENT_ADDR, 0x0, 0 },
    { 64, 32, 0x10, 0, 0, g_hud_pic_kiseru_silver, FILE_HUD_PIC, 0 },
    { 64, 32, 0x10, 0, 0, g_hud_pic_onigiri, FILE_HUD_PIC, 0 },
    { 64, 32, 0x10, 0, 0, g_hud_pic_camera, FILE_HUD_PIC, 0 },
};

unsigned short s_stage_sub_area_starts_douchu[6] = { 0, 6, 13, 20, 30, 0xFFFF };

unsigned short s_stage_sub_area_starts_siro[6] = { 0, 47, 90, 128, 168, 0xFFFF };

unsigned short s_stage_sub_area_starts_machi[6] = { 0, 9, 9, 23, 27, 0xFFFF };

StageIdleType s_stage_sub_stage_values[] = {
    { 0x12E, 1 }, { 0x12F, 1 }, { 0x14A, 1 }, { 0x85, 1 }, { 0x8B, 1 }, { 0x95, 1 },
    { 0x97, 1 }, { 0xBB, 1 }, { 0x14B, 2 }, { 0x14C, 2 }, { 0x14D, 2 }, { 0xFFFF, 0 },
};
// clang-format on

void stage_sub_light_init(Task *task, Obj *obj)
{
    stage_sub_light_color(0xFF, 0xFF, 0xFF);
    obj->pri = 0;
    obj->s_pri = 1;
    func_8003521C(stage_sub_light_follow);
}

void stage_sub_light_follow(Task *task, Obj *obj)
{
    float x;
    float y;
    float z;
    Task *player;
    Task *camera;
    ObjSolid *cam_obj;
    AnimeCamera *key;
    float dist;

    if (g_sys->player_exists == 1 && (player = g_pl_init_player) != NULL) {
        camera = cam_main_get_camera(player);
        cam_obj = (ObjSolid *)camera->obj_head;
        key = (AnimeCamera *)(cam_obj->AModel & ANIME_REF_MASK);

        if (0) {
        }

        x = key->eye.x - key->at.x;
        y = key->eye.y - key->at.y;
        z = key->eye.z - key->at.z;
        func_80033898(0, 0x100, 0, &x, &y, &z);
        dist = _nsqrtf(x * x + y * y + z * z);
        x = x / dist * 50.0f;
        z = z / dist * 50.0f;
        x = key->eye.x + x - key->at.x;
        y = key->eye.y + 30.0f - key->at.y;
        z = key->eye.z + z - key->at.z;
        dist = _nsqrtf(x * x + y * y + z * z);
        x = x / dist * 10.0f;
        y = y / dist * 10.0f;
        z = z / dist * 10.0f;

        g_stage_main_light.dir[0] = x;
        g_stage_main_light.dir[1] = y;
        g_stage_main_light.dir[2] = z;
    }
}

void stage_sub_set_next_position(unsigned short stage, unsigned short posi_extra, short x, short y,
                                 short z, unsigned short angle)
{
    g_sys->next_stage_id = stage;
    g_sys->next_entry.camera_yaw_step = posi_extra;
    g_sys->next_entry.x = x;
    g_sys->next_entry.y = y;
    g_sys->next_entry.z = z;
    g_sys->next_entry.facing = angle;
}

void stage_sub_light_color(unsigned char r, unsigned char g, unsigned char b)
{
    g_stage_main_light.col[0] = r;
    g_stage_main_light.col[1] = g;
    g_stage_main_light.col[2] = b;
}

void stage_sub_set_position_camera(unsigned short stage, short x, short y, short z,
                                   unsigned short angle, int cam_dist, unsigned short cam_yaw)
{
    stage_sub_set_start_position(stage, x, y, z, angle, 0);
    g_sys_real.stage_change_cam_distance = cam_dist;
    g_sys_real.stage_change_cam_yaw_step = cam_yaw;
    g_sys_real.stage_change_flags |= STAGE_CHANGE_SET_CAMERA;
}

void stage_sub_set_position(unsigned short stage, short x, short y, short z, unsigned short angle)
{
    stage_sub_set_start_position(stage, x, y, z, angle, 0);
}

void stage_sub_set_start_position(unsigned short stage, short x, short y, short z,
                                  unsigned short angle, unsigned char mode)
{
    g_sys->next_stage_id = stage;
    g_sys->next_entry.x = x;
    g_sys->next_entry.y = y;
    g_sys->next_entry.z = z;
    g_sys->next_entry.facing = angle;
    PRINTF_DEAD(("SET START POSI %d,%d,%d,%d \n", x, y, z, angle));
    if (mode) {
        g_sys->stage_change_flags = STAGE_CHANGE_HIDE_CAMERA;
    } else {
        g_sys->stage_change_flags = STAGE_CHANGE_START;
    }
}

void stage_sub_save_position(unsigned short scene)
{
    stage_sub_save_position_mode(scene, 0);
}

void stage_sub_save_position_mode(unsigned short scene, unsigned char alternate)
{
    g_sys->entry.x = g_pl_init_player_head->tx;
    g_sys->entry.y = g_pl_init_player_head->ty;
    g_sys->entry.z = g_pl_init_player_head->tz;
    g_sys->entry.facing = g_pl_init_player->Pangle;
    g_sys->next_stage_id = scene;
    if (alternate) {
        g_sys->stage_change_flags = STAGE_CHANGE_SUSPEND_PLAYER | STAGE_CHANGE_HIDE_CAMERA;
    } else {
        g_sys->stage_change_flags = STAGE_CHANGE_SUSPEND_PLAYER;
    }
}

void stage_sub_load_position(void)
{
    stage_sub_load_position_mode(0);
}

void stage_sub_load_position_mode(unsigned char alternate)
{
    g_sys->next_stage_id = g_sys->prev_stage_id;
    g_sys->next_entry.x = g_sys->prev_entry.x;
    g_sys->next_entry.y = g_sys->prev_entry.y;
    g_sys->next_entry.z = g_sys->prev_entry.z;
    g_sys->next_entry.facing = g_sys->prev_entry.facing;
    PRINTF(("NEXT POSI %d,%d,%d,%d \n", g_sys->next_entry.x, g_sys->next_entry.y,
            g_sys->next_entry.z, g_sys->next_entry.facing));
    if (alternate) {
        g_sys->stage_change_flags = STAGE_CHANGE_HIDE_CAMERA;
    } else {
        g_sys->stage_change_flags = STAGE_CHANGE_START;
    }
}

void stage_sub_find_siro_area(void)
{
    unsigned short i = 0;
    unsigned short place;
    StageFloor *stages;

    stage_sub_load_value();
    if (g_sys->intended_stage_group == STAGE_GROUP_DOUCHU
        || g_sys->intended_stage_group == STAGE_GROUP_SIRO
        || g_sys->intended_stage_group == STAGE_GROUP_MACHI) {
        if (g_sys->intended_stage_group == STAGE_GROUP_DOUCHU) {
            while (s_stage_sub_area_starts_douchu[i] <= g_sys->intended_stage_group_index) {
                i++;
            }
            g_sys->map_area_index = i - 1;
            g_sys->map_area = g_sys->map_area_index;
        }
        if (g_sys->intended_stage_group == STAGE_GROUP_SIRO) {
            while (s_stage_sub_area_starts_siro[i] <= g_sys->intended_stage_group_index) {
                i++;
            }
            g_sys->map_area_index = i - 1;
            g_sys->map_area = g_sys->map_area_index;
            PRINTF(("SIRO_NO PRINT %d \n", g_sys->map_area));
            i = 0;
            place = 0;
            stages = s_stage_sub_siro_stages[g_sys->map_area];
            while (stages[i].stage_id != g_sys->intended_stage_id && stages[i].stage_id != 0xFF) {
                i++;
                place++;
                if (stages[i - 1].floor != stages[i].floor) {
                    place = 0;
                }
            }
            PRINTF(("SIRO_NO COUNT %d\n", i));
            if (stages[i].stage_id != 0xFF) {
                g_sys_real.map_floor_split = stages[i].split;
                if (g_sys_real.map_floor_split == 0) {
                    g_sys->map_floor = s_stage_sub_siro_stages[g_sys->map_area][i].floor;
                    g_sys->map_cell = place;
                    PRINTF(("FLOOR_ROOM_NO %d\n", place));
                    D_8015C608.area_map_flags[g_sys->map_area]
                                             [g_sys->map_floor * 8 + g_sys->map_cell / 8] |=
                        1 << (g_sys->map_cell % 8);
                    PRINTF(("SIRO FLAG ON 1 %d,%d,%08x,%08x \n", g_sys->map_floor, g_sys->map_cell,
                            D_8015C608.area_map_flags[g_sys->map_area]
                                                     [g_sys->map_floor * 8 + g_sys->map_cell / 8],
                            D_8015C608.area_map_flags));
                }
            }
        }
        if (g_sys->intended_stage_group == STAGE_GROUP_MACHI) {
            while (s_stage_sub_area_starts_machi[i] <= g_sys->intended_stage_group_index) {
                i++;
            }
            g_sys->map_area_index = i - 1;
            g_sys->map_area = g_sys->map_area_index;
        }
    }
}

void stage_sub_start_at_origin(Task *parent, unsigned short stage_no)
{
    unsigned short saved_no;
    unsigned short saved_nai_no;
    unsigned short saved_kind;

    g_sys->next_stage_id = g_sys->next_entry.x = g_sys->next_entry.y = g_sys->next_entry.z = 0;
    g_sys->next_entry.facing = 0;
    saved_no = g_sys->intended_stage_id;
    saved_kind = g_sys->intended_stage_group;
    saved_nai_no = g_sys->intended_stage_group_index;
    g_sys->intended_stage_id = stage_no;
    PRINTF(("DEBUG 1\n"));
    stage_main_set_stage();
    PRINTF(("DEBUG 2\n"));
    stage_main_files_in_use();
    PRINTF(("DEBUG 3\n"));
    stage_main_load_files(0);
    PRINTF(("DEBUG 4\n"));
    g_sys->skybox_manager_task = NULL;
    if (g_stage_main_backdrops[g_sys->current_stage_group].ids_w[g_sys->current_stage_group_index]
        != 0) {
        g_sys->skybox_manager_task = func_80034E08(parent, stage_main_backdrop_init, 0);
    }
    PRINTF(("DEBUG 5\n"));
    stage_main_set_mesh();
    PRINTF(("DEBUG 6\n"));
    g_sys->unk_cf8f8 = (ObjSolid *)func_80035EEC(parent, 2, 1);
    stage_main_model(parent, g_sys->unk_cf8f8);
    PRINTF(("DEBUG 7\n"));
    stage_sub_start_player(parent);
    g_sys->intended_stage_id = saved_no;
    g_sys->intended_stage_group = saved_kind;
    g_sys->intended_stage_group_index = saved_nai_no;
}

void stage_sub_restart_player(Task *task)
{
    D_80168F60 = NULL;
    D_80168F64 = NULL;
    stage_sub_start_player(task);
}

void stage_sub_start_player(Task *task)
{
    D_8015CC30.parents[0] = NULL;
    D_8015CC30.parents[1] = NULL;
    D_8015CC30.parents[3] = NULL;
    D_8015CC30.parents[4] = NULL;
    D_8015CC30.parents[5] = NULL;
    D_8015CC30.parents[6] = NULL;
    D_8015CC30.parents[7] = NULL;
    D_8015CC30.parents[8] = NULL;
    pl_init_load_wave_list();
    g_sys->player_event_mode = 1;
    g_sys->player_exists = 0;
    D_8015C5D8.unk_00 = 1;
    pl_init_clear_globals();
    g_pl_init_task_view[0] = func_80034E08(task, pl_main_starter_init, 0);
}

void stage_sub_finish_place(void)
{
    pl_init_reset_to_entry();
    g_sys->player_input_locked = 1;
}

void stage_sub_add_object(Task *task, unsigned short stage_no)
{
    unsigned short saved_no = g_sys->intended_stage_id;
    unsigned short saved_nai_no = g_sys->intended_stage_group_index;
    unsigned short saved_kind = g_sys->intended_stage_group;

    g_sys->player_exists = 0;
    g_sys->intended_stage_id = stage_no;
    stage_main_set_stage();
    stage_main_files_in_use();
    stage_main_load_files(0);
    g_sys->unk_cf8fc = (ObjSolid *)func_80035EEC(task, 2, 1);
    stage_main_model(task, g_sys->unk_cf8fc);
    g_sys->intended_stage_id = saved_no;
    g_sys->intended_stage_group_index = saved_nai_no;
    g_sys->intended_stage_group = saved_kind;
}

void stage_sub_setup(Task *task, unsigned short stage_no)
{
    unsigned short saved_no = g_sys->intended_stage_id;
    unsigned short saved_nai_no = g_sys->intended_stage_group_index;
    unsigned short saved_kind = g_sys->intended_stage_group;

    g_sys->intended_stage_id = stage_no;
    g_sys->player_exists = 0;
    PRINTF(("DEBUGS 1\n"));
    stage_main_set_stage();
    PRINTF(("DEBUGS 2\n"));
    stage_main_files_in_use();
    PRINTF(("DEBUGS 3\n"));
    stage_main_load_files(0);
    g_sys->skybox_manager_task = NULL;
    if (g_stage_main_backdrops[g_sys->current_stage_group].ids_w[g_sys->current_stage_group_index]
        != 0) {
        g_sys->skybox_manager_task = func_80034E08(task, stage_main_backdrop_init, 0);
    }
    PRINTF(("DEBUG 5\n"));
    stage_main_set_mesh();
    PRINTF(("DEBUG 6\n"));
    stage_main_model(task, (ObjSolid *)func_80035EEC(task, 2, 1));
    PRINTF(("DEBUG 7\n"));
    g_sys->intended_stage_id = saved_no;
    g_sys->intended_stage_group_index = saved_nai_no;
    g_sys->intended_stage_group = saved_kind;
}

void stage_sub_panorama_part(float *out, Vec3f *dir, float width, float height)
{
    unsigned short pitch;
    unsigned short yaw;

    if (dir->x == 0.0f && dir->z == 0.0f) {
        yaw = 0;
    } else {
        yaw = func_800040A8(dir->x, dir->z) & ANGLE_MASK;
    }
    pitch = func_800040A8(dir->y, sqrtf(dir->z * dir->z + dir->x * dir->x)) & ANGLE_MASK;
    out[0] = width - width / 1024 * yaw;

    // clang-format off
    if (pitch <= 0x100) { out[1] = height / 2 - (height / 4 - height / 4 / 256 * pitch);
    } else {
        out[1] = height / 2 - (height / 4 + height / 4 / 256 * (0x400 - pitch));
    }
    // clang-format on
}

void stage_sub_obj_kirikae_hit(unsigned short state, Task *wall_task)
{
    if (g_sys->stage_change_flags == 0 && g_sys->trigger_id == 0) {
        PRINTF(("OBJ_KIRIKAE_HIT \n"));
        if (state == 0x10 && wall_task != NULL) {
            wall_task->Ebuf02H[1] = 1;
        } else if (state == 0x11) {
            PRINTF(("VRAM HIT %d \n", state));
            g_sys->trigger_id = state;
        }
    }
}

void stage_sub_request_exit(void)
{
    g_sys_real.player_dead = 0x80;
}

void stage_sub_stop_player(void)
{
    g_pl_init_task_view[0]->status |= TASK_STATUS_SUSPEND_UPDATE;
    stage_sub_lock_input();
}

void stage_sub_lock_input(void)
{
    g_sys->player_input_locked = 1;
    stage_sub_clear_pad();
}

void stage_sub_clear_pad(void)
{
    g_sys_real.player_controller[0].button_held_down = 0;
    g_sys_real.player_controller[0].button_pressed = 0;
    g_sys_real.player_controller[0].stick_raw_x = 0;
    g_sys_real.player_controller[0].stick_raw_y = 0;
    g_sys_real.player_controller[0].stick_magnitude = 0.0f;
    g_sys_real.player_controller[0].stick_x = 0.0f;
    g_sys_real.player_controller[0].stick_y = 0.0f;
}

void stage_sub_find_siro_place(void)
{
    int set = 1;

    if (g_sys_real.intended_stage_group != STAGE_GROUP_SIRO) {
        return;
    }
    switch (g_sys_real.map_floor_split) {
        case 0:
            set = 0;
            break;
        case 1:
#ifdef JAPAN_0
            if (-80.0f < g_pl_init_player_head->ty) {
#else
            if (-150.0f < g_pl_init_player_head->ty) {
#endif
                g_sys->map_floor = 1;
                g_sys->map_cell = 2;
            } else {
                g_sys->map_floor = 0;
                g_sys->map_cell = 1;
            }
            break;
        case 2:
            if (-80.0f < g_pl_init_player_head->ty) {
                g_sys->map_floor = 2;
                g_sys->map_cell = 1;
            } else {
                g_sys->map_floor = 1;
                g_sys->map_cell = 9;
            }
            break;
        case 3:
            if (130.0f < g_pl_init_player_head->ty) {
                g_sys->map_floor = 2;
                g_sys->map_cell = 0;
            } else {
                g_sys->map_floor = 1;
                g_sys->map_cell = 12;
            }
            break;
        case 4:
            if (120.0f < g_pl_init_player_head->ty) {
                if (-100.0f < g_pl_init_player_head->tz) {
                    g_sys->map_floor = 1;
                    g_sys->map_cell = 8;
                } else {
                    g_sys->map_floor = 1;
                    g_sys->map_cell = 7;
                }
            } else {
                g_sys->map_floor = 0;
                g_sys->map_cell = 0;
            }
            break;
        case 5:
            if (305.0f < g_pl_init_player_head->ty) {
                g_sys->map_floor = 3;
                g_sys->map_cell = 0;
            } else {
                g_sys->map_floor = 2;
                g_sys->map_cell = 10;
            }
            break;
        case 6:
            if (392.0f < g_pl_init_player_head->ty) {
                g_sys->map_floor = 3;
                g_sys->map_cell = 0;
            } else {
                g_sys->map_floor = 2;
                g_sys->map_cell = 6;
            }
            break;
        case 7:
            if (-115.0f < g_pl_init_player_head->ty) {
                if (283.0f < g_pl_init_player_head->tx) {
                    g_sys->map_floor = 2;
                    g_sys->map_cell = 7;
                } else {
                    g_sys->map_floor = 2;
                    g_sys->map_cell = 6;
                }
            } else if (-372.0f < g_pl_init_player_head->ty) {
                g_sys->map_floor = 1;
                g_sys->map_cell = 7;
            } else {
                g_sys->map_floor = 0;
                g_sys->map_cell = 0;
            }
            break;
        case 8:
            if (-120.0f < g_pl_init_player_head->ty) {
                g_sys->map_floor = 2;
                g_sys->map_cell = 12;
            } else {
                g_sys->map_floor = 1;
                g_sys->map_cell = 8;
            }
            break;
        case 9:
            if (100.0f < g_pl_init_player_head->ty) {
                g_sys->map_floor = 3;
                g_sys->map_cell = 0;
            } else {
                g_sys->map_floor = 2;
                g_sys->map_cell = 0;
            }
            break;
    }
    if (set) {
        D_8015C608.area_map_flags[g_sys->map_area][g_sys->map_floor * 8 + g_sys->map_cell / 8] |=
            1 << (g_sys->map_cell % 8);
    }
}

void stage_sub_load_value(void)
{
    unsigned char i;

    g_sys_real.stage_player_idle_type = 0;
    i = 0;
    while (s_stage_sub_stage_values[i].stage_id != 0xFFFF) {
        if (g_sys_real.intended_stage_id == s_stage_sub_stage_values[i].stage_id) {
            g_sys_real.stage_player_idle_type = s_stage_sub_stage_values[i].type;
            return;
        }
        i++;
    }
}

double stage_sub_atan2(double x)
{
    double r;
    int sign;
    int i;

    r = 0.0;
    if (x > 1.0) {
        sign = 1;
        x = 1.0 / x;
    } else if (x < -1.0) {
        sign = -1;
        x = 1.0 / x;
    } else {
        sign = 0;
    }
    for (i = 24; i > 0; i--) {
        r = (i * i * x * x) / ((2 * i + 1) + r);
    }
    if (sign > 0) {
        return 1.57079632 - x / (1.0 + r);
    }
    if (sign < 0) {
        return -1.57079632 - x / (1.0 + r);
    }
    return x / (1.0 + r);
}
