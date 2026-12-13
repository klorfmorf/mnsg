#ifndef PL_CHANGE_H
#define PL_CHANGE_H

#include "common.h"
#include "structs.h"

void pl_change_init_memory(void);
int pl_change_load_act_data(Task *task, unsigned char act);
int pl_change_load_act_file(Task *task, unsigned int file, unsigned char slot);
void pl_change_clear_file_bufs(void);
int pl_change_load_character_model(Task *task, unsigned char character);
int pl_change_load_model_resources(Task *task, unsigned char count, unsigned char *entry);
int pl_change_add_ryo(short amount);
int pl_change_add_health(signed char count);
int pl_change_read_c_buttons(Task *task);
void pl_change_rename_objects(Task *task);
void pl_change_set_character(Task *task, unsigned char character);
void pl_change_start_as_character(Task *task, unsigned char character);

extern unsigned short g_pl_change_model_file_ids[];
extern int g_pl_change_model_file_addrs[];

#endif  // PL_CHANGE_H
