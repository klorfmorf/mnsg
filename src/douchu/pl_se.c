#include "douchu/pl_se.h"
#include "common.h"
#include "sys/gfx_util.h"
#include "sys/sd_main.h"
#include "sys/solid_atari.h"
#include "unk.h"

// clang-format off

// <<<<< data >>>>>
unsigned short s_pl_se_voice_ids[][4] = {
    { 0x201, 0x201, 0x201, 0x201 }, { 0x379, 0x36B, 0x38B, 0x39F }, { 0x37A, 0x36C, 0x38C, 0x3A0 }, { 0x37A, 0x36D, 0x38C, 0x3A1 },
    { 0x383, 0x361, 0x388, 0x399 }, { 0x374, 0x362, 0x388, 0x39A }, { 0x374, 0x363, 0x388, 0x39B }, { 0x37F, 0x36E, 0x38F, 0x3A4 },
    { 0x377, 0x368, 0x389, 0x39D }, { 0x378, 0x36A, 0x392, 0x3A5 }, { 0x382, 0x364, 0x38A, 0x39E }, { 0x382, 0x364, 0x38A, 0x39E },
    { 0x378, 0x36A, 0x392, 0x3A5 }, { 0x381, 0x35B, 0x387, 0x396 }, { 0x37C, 0x35C, 0x387, 0x397 }, { 0x371, 0x35D, 0x387, 0x398 },
    { 0x381, 0x35B, 0x201, 0x396 }, { 0x37C, 0x35C, 0x201, 0x397 }, { 0x371, 0x35D, 0x201, 0x398 }, { 0x37B, 0x35E, 0x393, 0x3A6 },
    { 0x376, 0x35F, 0x393, 0x3A2 }, { 0x372, 0x35F, 0x393, 0x3A2 }, { 0x37D, 0x36F, 0x390, 0x3A3 }, { 0x37E, 0x370, 0x395, 0x39C },
    { 0x3A8, 0x3A9, 0x3AA, 0x3AB }, { 0x376, 0x364, 0x394, 0x39E }, { 0x376, 0x369, 0x393, 0x39D }, { 0x20B, 0x208, 0x210, 0x214 },
    { 0x20C, 0x209, 0x210, 0x215 }, { 0x20D, 0x20A, 0x211, 0x216 }, { 0x217, 0x217, 0x218, 0x217 }, { 0x205, 0x208, 0x210, 0x214 },
    { 0x20B, 0x208, 0x210, 0x214 }, { 0x21D, 0x21D, 0x21F, 0x21D }, { 0x21E, 0x21E, 0x220, 0x21E }, { 0x228, 0x228, 0x228, 0x228 },
    { 0x20B, 0x208, 0x213, 0x214 }, { 0x202, 0x202, 0x202, 0x202 }, { 0x157, 0x156, 0x158, 0x159 }, { 0x288, 0x288, 0x288, 0x288 },
    { 0x2B6, 0x28A, 0x2B8, 0x28A }, { 0x2B7, 0x28B, 0x2B9, 0x28B }, { 0x279, 0x279, 0x279, 0x279 }, { 0x27A, 0x27A, 0x27A, 0x27A },
    { 0x25B, 0x25B, 0x25B, 0x25B }, { 0x2AF, 0x2AF, 0x2AF, 0x2AF }, { 0x217, 0x36B, 0x220, 0x21E }, { 0x380, 0x36C, 0x38B, 0x3A7 },
    { 0x201, 0x360, 0x38E, 0x201 }, { 0x201, 0x364, 0x201, 0x201 }, { 0x201, 0x365, 0x201, 0x201 }, { 0x201, 0x365, 0x201, 0x201 },
    { 0x201, 0x217, 0x201, 0x201 }, { 0x201, 0x201, 0x201, 0x201 }, { 0x20F, 0x201, 0x201, 0x201 },
};

unsigned short s_pl_se_anim_sounds_1[] = { 30, 27, 0xFFFF, 0xFFFF };

unsigned short s_pl_se_anim_sounds_2[] = { 30, 28, 0xFFFF, 0xFFFF };

unsigned short s_pl_se_anim_sounds_3[] = { 30, 29, 0xFFFF, 0xFFFF };

unsigned short s_pl_se_anim_sounds_4[] = { 8, 0xFFFF, 0xFFFF, 0xFFFF };

unsigned short s_pl_se_anim_sounds_5[] = { 35, 0xFFFF, 0xFFFF, 0xFFFF };

unsigned short s_pl_se_anim_sounds_6[] = { 46, 47, 48, 33 };

unsigned short s_pl_se_anim_sounds_7[] = { 49, 50, 0xFFFF, 0xFFFF };

unsigned short s_pl_se_anim_sounds_8[] = { 51, 0xFFFF, 0xFFFF, 0xFFFF };

unsigned short s_pl_se_anim_sounds_9[] = { 52, 0xFFFF, 0xFFFF, 0xFFFF };

unsigned short s_pl_se_anim_sounds_10[] = { 53, 54, 0xFFFF, 0xFFFF };

unsigned short s_pl_se_anim_sounds_11[] = { 30, 36, 0xFFFF, 0xFFFF };

unsigned short s_pl_se_anim_sounds_12[] = { 37, 0xFFFF, 0xFFFF, 0xFFFF };

unsigned short s_pl_se_anim_sounds_13[] = { 25, 0xFFFF, 0xFFFF, 0xFFFF };

unsigned short s_pl_se_anim_sounds_14[] = { 39, 0xFFFF, 0xFFFF, 0xFFFF };

unsigned short s_pl_se_anim_sounds_15[] = { 40, 41, 0xFFFF, 0xFFFF };

unsigned short s_pl_se_anim_sounds_16[] = { 42, 43, 0xFFFF, 0xFFFF };

unsigned short s_pl_se_anim_sounds_17[] = { 44, 0xFFFF, 0xFFFF, 0xFFFF };

unsigned short s_pl_se_anim_sounds_18[] = { 45, 0xFFFF, 0xFFFF, 0xFFFF };

unsigned short *s_pl_se_anim_sounds[] = {
    NULL, s_pl_se_anim_sounds_1, s_pl_se_anim_sounds_2, s_pl_se_anim_sounds_3, s_pl_se_anim_sounds_4, s_pl_se_anim_sounds_5,
    s_pl_se_anim_sounds_6, s_pl_se_anim_sounds_7, s_pl_se_anim_sounds_8, s_pl_se_anim_sounds_9, s_pl_se_anim_sounds_10, s_pl_se_anim_sounds_11,
    s_pl_se_anim_sounds_12, s_pl_se_anim_sounds_13, s_pl_se_anim_sounds_14, s_pl_se_anim_sounds_15, s_pl_se_anim_sounds_16, s_pl_se_anim_sounds_17,
    s_pl_se_anim_sounds_18,
};

unsigned short s_pl_se_random_sounds_1[] = { 3, 1, 2, 3 };

unsigned short s_pl_se_random_sounds_2[] = { 3, 4, 5, 6 };

unsigned short s_pl_se_random_sounds_3[] = { 2, 9, 10, 0 };

unsigned short s_pl_se_random_sounds_4[] = { 3, 13, 14, 15 };

unsigned short s_pl_se_random_sounds_5[] = { 3, 16, 17, 18 };

unsigned short s_pl_se_random_sounds_6[] = { 3, 19, 20, 21 };

unsigned short *s_pl_se_random_sounds[] = {
    NULL, s_pl_se_random_sounds_1, s_pl_se_random_sounds_2, s_pl_se_random_sounds_3, s_pl_se_random_sounds_4, s_pl_se_random_sounds_5,
    s_pl_se_random_sounds_6,
};

// <<<<< bss >>>>>
unsigned char s_pl_se_anim_sound_hits[1][4];

// clang-format on

void pl_se_play_voice(Task *task, unsigned short index)
{
    func_80038BC8(s_pl_se_voice_ids[index][task->Pcharacter]);
}

void pl_se_play_anim_sounds(Task *task, unsigned char index)
{
    unsigned short *table;
    int i;

    if (task->anim_events != 0) {
        table = s_pl_se_anim_sounds[index];
        if (table != NULL) {
            for (i = 0; i < 4; i++) {
                s_pl_se_anim_sound_hits[task->Pjoypad][i] = 0;
            }
            func_80032B20(task, s_pl_se_anim_sound_hits[task->Pjoypad], task->Ptm_inc,
                          task->Pcontrol->tm_axc, task->Panime_mode);
            for (i = 0; i < 4; i++) {
                if (s_pl_se_anim_sound_hits[task->Pjoypad][i] != 0 && table[i] != 0xFFFF) {
                    pl_se_play_voice(task, table[i]);
                }
            }
        }
    }
}

void pl_se_play_random_sound(Task *task, int index)
{
    unsigned short *entry;

    if (index == 0) {
        PRINTF(("** RND SE is DUMMY **\n"));
        return;
    }
    entry = s_pl_se_random_sounds[index];
    if (entry[0] == 0) {
        PRINTF(("** RND SE no exist **\n"));
        return;
    }
    pl_se_play_voice(task, entry[func_8001DA08(entry[0]) + 1]);
}
