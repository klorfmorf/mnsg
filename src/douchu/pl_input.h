#ifndef PL_INPUT_H
#define PL_INPUT_H

#include "common.h"
#include "structs.h"

void pl_input_teeter(Task *task);
void pl_input_idle(Task *);
void pl_input_talk_wait_end(Task *task);
unsigned char pl_input_walk_state_for_stick(Task *task);
int pl_input_stick_walk_1_2(Task *task);
int pl_input_stick_walk_1_8(Task *task);
int pl_input_stick_walk_1_2_t20(Task *task);
void pl_input_stick_walk_fixed(Task *task);
void pl_input_jump_start(Task *task);
void pl_input_high_jump_start(Task *);
void pl_input_hop_start(Task *task);
void pl_input_fall_start(Task *task);
void pl_input_fall_start_cont(Task *task);
void pl_input_stop_speed_1(Task *);
void pl_input_clear_forced_move(Task *task);
int pl_input_double_jump(Task *);
int pl_input_is_turning_back(Task *task);
void pl_input_chonmage_kougeki_setup(Task *);
void pl_input_stop_velocity(Task *task);
void pl_input_die_start(Task *task);
void pl_input_die_halt(Task *);
void pl_input_recover_invincible(Task *task);
void pl_input_invincible_60(Task *);
void pl_input_stop_speed_2(Task *task);
void pl_input_speed_1_2_a(Task *task);
void pl_input_speed_1_8(Task *task);
void pl_input_speed_1_2_b(Task *task);
void pl_input_speed_jump(Task *);
void pl_input_fall_setup(Task *task);
void pl_input_hang_start(Task *task);
void pl_input_walk(Task *task);
void pl_input_attack_wait_end(Task *task);
void pl_input_slow_down(Task *task, float step);
int pl_input_angle_dist_test(unsigned short angle, unsigned short other, unsigned short range);
void pl_input_turn_to_target(Task *task, unsigned short max_step);
float pl_input_stick_speed(Task *, float, float, float);
void pl_input_bounce_step(Task *task, unsigned char act, float jump_speed);
int pl_input_combo_attack_step(Task *task, unsigned char kind, unsigned char first,
                               unsigned char second);
int pl_input_finisher_attack_step(Task *task, unsigned char act);
int pl_input_air_attack_step(Task *task);
int pl_input_prone_attack_step(Task *task);
void pl_input_attack_start(Task *task, unsigned char pose);
void pl_input_freeze(Task *task);
void pl_input_freeze_then_die(Task *task);
void pl_input_shrink_away(Task *task);
void pl_input_wait_then_die(Task *task);
int pl_input_use_heal_item(Task *task);
int pl_input_can_jump(Task *task);

extern unsigned char g_pl_input_teeter_states[];
extern PlayerPart *g_pl_input_weapon_parts[4][3];

#endif  // PL_INPUT_H
