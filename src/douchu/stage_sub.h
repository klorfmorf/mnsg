#ifndef STAGE_SUB_H
#define STAGE_SUB_H

#include "common.h"
#include "structs.h"

void stage_sub_light_init(Task *task, Obj *obj);
#ifndef NO_PROTO_func_801FA3FC_5B630C
void stage_sub_light_color(unsigned char, unsigned char, unsigned char);
#endif
void stage_sub_set_position_camera(unsigned short stage, short x, short y, short z,
                                   unsigned short angle, int cam_dist, unsigned short cam_yaw);
void stage_sub_set_position(unsigned short stage, short x, short y, short z, unsigned short angle);
void stage_sub_set_start_position(unsigned short stage, short x, short y, short z,
                                  unsigned short angle, unsigned char mode);
void stage_sub_save_position_mode(unsigned short, unsigned char);
void stage_sub_load_position_mode(unsigned char);
void stage_sub_find_siro_area(void);
void stage_sub_start_at_origin(Task *parent, unsigned short stage);
void stage_sub_restart_player(Task *parent);
void stage_sub_finish_place(void);
void stage_sub_add_object(Task *parent, unsigned short stage);
void stage_sub_setup(Task *task, unsigned short stage_no);
void stage_sub_panorama_part(float *out, Vec3f *dir, float width, float height);
void stage_sub_obj_kirikae_hit(unsigned short state, Task *wall_task);
void stage_sub_request_exit(void);
void stage_sub_stop_player(void);
void stage_sub_lock_input(void);
void stage_sub_clear_pad(void);
void stage_sub_find_siro_place(void);

extern ObjSpritePart g_stage_sub_minimap_arrows[16];

#endif  // STAGE_SUB_H
