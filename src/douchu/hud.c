#include "douchu/hud.h"
#include "common.h"
#include "douchu/pl_init.h"
#include "sys/obj_alloc.h"
#include "sys/pal.h"
#include "sys/sprite.h"
#include "sys/sys.h"
#include "sys/task.h"
#include "unk.h"

void hud_update(Task *task, ObjSolid *obj);

// clang-format off

// <<<<< data >>>>>
ObjSpritePart s_hud_unused_parts[27] = {
    { 0xC000, 16, 16, 0, 0, 0x0, 0x0 },
    { 0xC000, 16, 16, 0, 0, 0x200, 0x0 },
    { 0xC000, 16, 16, 0, 0, 0x400, 0x0 },
    { 0xC000, 16, 16, 0, 0, 0x600, 0x0 },
    { 0xC000, 16, 16, 0, 0, 0x0, 0x200 },
    { 0xC000, 16, 16, 0, 0, 0x200, 0x200 },
    { 0xC000, 16, 16, 0, 0, 0x400, 0x200 },
    { 0xC000, 16, 16, 0, 0, 0x600, 0x200 },
    { 0xC000, 32, 32, 0, 0, 0x0, 0x0 },
    { 0xC000, 32, 32, 0, 0, 0x400, 0x0 },
    { 0xC000, 64, 32, 0, 0, 0x0, 0x0 },
    { 0x4000, 16, 16, 0, 0, 0x400, 0x200 },
    { 0x0000, 16, 16, 16, 0, 0x400, 0x200 },
    { 0x0000, 16, 16, 32, 0, 0x400, 0x200 },
    { 0x0000, 16, 16, 48, 0, 0x400, 0x200 },
    { 0x0000, 16, 16, 64, 0, 0x400, 0x200 },
    { 0x0000, 16, 16, 80, 0, 0x400, 0x200 },
    { 0x0000, 16, 16, 96, 0, 0x400, 0x200 },
    { 0x0000, 16, 16, 112, 0, 0x400, 0x200 },
    { 0x0000, 16, 16, 8, 16, 0x400, 0x200 },
    { 0x0000, 16, 16, 24, 16, 0x400, 0x200 },
    { 0x0000, 16, 16, 40, 16, 0x400, 0x200 },
    { 0x0000, 16, 16, 56, 16, 0x400, 0x200 },
    { 0x0000, 16, 16, 72, 16, 0x400, 0x200 },
    { 0x0000, 16, 16, 88, 16, 0x400, 0x200 },
    { 0x0000, 16, 16, 104, 16, 0x400, 0x200 },
    { 0x8000, 16, 16, 120, 16, 0x400, 0x200 },
};

ObjSpritePart s_hud_backdrop[9] = {
    { 0x4012, 32, 32, 16, 191, 0x400, 0x0 },
    { 0x0000, 32, 32, 48, 191, 0x400, 0x0 },
    { 0x0000, 32, 32, 80, 191, 0x400, 0x0 },
    { 0x0000, 32, 32, 112, 191, 0x400, 0x0 },
    { 0x0000, 32, 32, 144, 191, 0x400, 0x0 },
    { 0x0000, 32, 32, 176, 191, 0x400, 0x0 },
    { 0x0000, 32, 32, 208, 191, 0x400, 0x0 },
    { 0x0000, 32, 32, 240, 191, 0x400, 0x0 },
    { 0x8000, 32, 32, 272, 191, 0x400, 0x0 },
};

ObjSpritePart s_hud_panel[7] = {
    { 0x4006, 16, 16, 165, 207, 0x600, 0x200 },
    { 0x0000, 16, 16, 129, 207, 0x600, 0x0 },
    { 0x4007, 16, 16, 60, 207, 0x600, 0x0 },
    { 0x4012, 32, 32, 25, 191, 0x0, 0x0 },
    { 0x4013, 64, 32, 193, 191, 0x0, 0x0 },
    { 0x4014, 40, 32, 257, 191, 0x0, 0x0 },
    { 0xC015, 48, 16, 221, 185, 0x0, 0x0 },
};

ObjSpritePart s_hud_digit_0[1] = { { 0xC001, 16, 16, 0, 0, 0x600, 0x0 } };

ObjSpritePart s_hud_digit_1[1] = { { 0xC001, 16, 16, 0, 0, 0x600, 0x200 } };

ObjSpritePart s_hud_digit_2[1] = { { 0xC002, 16, 16, 0, 0, 0x600, 0x0 } };

ObjSpritePart s_hud_digit_3[1] = { { 0xC002, 16, 16, 0, 0, 0x600, 0x200 } };

ObjSpritePart s_hud_digit_4[1] = { { 0xC003, 16, 16, 0, 0, 0x600, 0x0 } };

ObjSpritePart s_hud_digit_5[1] = { { 0xC003, 16, 16, 0, 0, 0x600, 0x200 } };

ObjSpritePart s_hud_digit_6[1] = { { 0xC004, 16, 16, 0, 0, 0x600, 0x0 } };

ObjSpritePart s_hud_digit_7[1] = { { 0xC004, 16, 16, 0, 0, 0x600, 0x200 } };

ObjSpritePart s_hud_digit_8[1] = { { 0xC005, 16, 16, 0, 0, 0x600, 0x0 } };

ObjSpritePart s_hud_digit_9[1] = { { 0xC005, 16, 16, 0, 0, 0x600, 0x200 } };

ObjSpritePart s_hud_face_goemon[1] = { { 0xC010, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart s_hud_face_ebisumaru[1] = { { 0xC010, 24, 24, 0, 0, 0x300, 0x0 } };

ObjSpritePart s_hud_face_sasuke[1] = { { 0xC011, 24, 24, 0, 0, 0x300, 0x0 } };

ObjSpritePart s_hud_face_yae[1] = { { 0xC011, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart s_hud_kiseru_1[1] = { { 0xC001, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart s_hud_kiseru_2[1] = { { 0xC001, 24, 24, 0, 0, 0x300, 0x0 } };

ObjSpritePart s_hud_kiseru_3[1] = { { 0xC002, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart s_hud_chain_kiseru[1] = { { 0xC002, 24, 24, 0, 0, 0x300, 0x0 } };

ObjSpritePart s_hud_koban[1] = { { 0xC003, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart s_hud_honoo_no_koban[1] = { { 0xC003, 24, 24, 0, 0, 0x300, 0x0 } };

ObjSpritePart s_hud_kozuchi_1[1] = { { 0xC008, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart s_hud_kozuchi_2[1] = { { 0xC008, 24, 24, 0, 0, 0x300, 0x0 } };

ObjSpritePart s_hud_kozuchi_3[1] = { { 0xC009, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart s_hud_miito_no_kozuchi[1] = { { 0xC009, 24, 24, 0, 0, 0x300, 0x0 } };

ObjSpritePart s_hud_karakuri_camera[1] = { { 0xC00F, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart s_hud_kunai_1[1] = { { 0xC006, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart s_hud_kunai_2[1] = { { 0xC006, 24, 24, 0, 0, 0x300, 0x0 } };

ObjSpritePart s_hud_kunai_3[1] = { { 0xC007, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart s_hud_gokkan_no_kunai[1] = { { 0xC007, 24, 24, 0, 0, 0x300, 0x0 } };

ObjSpritePart s_hud_hanabi_bakudan[1] = { { 0xC00A, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart s_hud_katana_1[1] = { { 0xC004, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart s_hud_katana_2[1] = { { 0xC004, 24, 24, 0, 0, 0x300, 0x0 } };

ObjSpritePart s_hud_katana_3[1] = { { 0xC005, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart s_hud_bazooka[1] = { { 0xC005, 24, 24, 0, 0, 0x300, 0x0 } };

ObjSpritePart s_hud_koryuuta_no_fue[1] = { { 0xC014, 24, 24, 0, 0, 0x500, 0x0 } };

ObjSpritePart s_hud_heal_item_1[1] = { { 0xC00D, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart s_hud_heal_item_2[1] = { { 0xC00D, 24, 24, 0, 0, 0x300, 0x0 } };

ObjSpritePart s_hud_heal_item_3[1] = { { 0xC00E, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart s_hud_armor_a_1[1] = { { 0xC00A, 24, 24, 0, 0, 0x300, 0x0 } };

ObjSpritePart s_hud_armor_a_2[1] = { { 0xC018, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart s_hud_armor_a_3[1] = { { 0xC018, 24, 24, 0, 0, 0x300, 0x0 } };

ObjSpritePart s_hud_armor_b_1[1] = { { 0xC00E, 24, 24, 0, 0, 0x300, 0x0 } };

ObjSpritePart s_hud_armor_b_2[1] = { { 0xC017, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart s_hud_armor_b_3[1] = { { 0xC017, 24, 24, 0, 0, 0x300, 0x0 } };

ObjSpritePart s_hud_armor_hits_1[1] = { { 0xC008, 16, 16, 0, 0, 0x600, 0x0 } };

ObjSpritePart s_hud_armor_hits_2[1] = { { 0xC008, 16, 16, 0, 0, 0x600, 0x200 } };

ObjSpritePart s_hud_armor_hits_3[1] = { { 0xC009, 16, 16, 0, 0, 0x600, 0x0 } };

ObjSpritePart s_hud_armor_hits_4[1] = { { 0xC009, 16, 16, 0, 0, 0x600, 0x200 } };

ObjSpritePart s_hud_armor_hits_5[1] = { { 0xC00A, 16, 16, 0, 0, 0x600, 0x0 } };

ObjSpritePart s_hud_armor_hits_6[1] = { { 0xC00A, 16, 16, 0, 0, 0x600, 0x200 } };

ObjSpritePart s_hud_armor_hits_7[1] = { { 0xC00B, 16, 16, 0, 0, 0x600, 0x0 } };

ObjSpritePart s_hud_armor_hits_8[1] = { { 0xC00B, 16, 16, 0, 0, 0x600, 0x200 } };

ObjSpritePart s_hud_locked_hearts[20] = {
    { 0x4001, 8, 8, 60, 191, 0x200, 0x300 },
    { 0x4001, 8, 8, 68, 191, 0x200, 0x300 },
    { 0x4001, 8, 8, 76, 191, 0x200, 0x300 },
    { 0x4001, 8, 8, 84, 191, 0x200, 0x300 },
    { 0x4001, 8, 8, 92, 191, 0x200, 0x300 },
    { 0x4001, 8, 8, 100, 191, 0x200, 0x300 },
    { 0x4001, 8, 8, 108, 191, 0x200, 0x300 },
    { 0x4001, 8, 8, 116, 191, 0x200, 0x300 },
    { 0x4001, 8, 8, 124, 191, 0x200, 0x300 },
    { 0x4001, 8, 8, 132, 191, 0x200, 0x300 },
    { 0x4001, 8, 8, 60, 199, 0x200, 0x300 },
    { 0x4001, 8, 8, 68, 199, 0x200, 0x300 },
    { 0x4001, 8, 8, 76, 199, 0x200, 0x300 },
    { 0x4001, 8, 8, 84, 199, 0x200, 0x300 },
    { 0x4001, 8, 8, 92, 199, 0x200, 0x300 },
    { 0x4001, 8, 8, 100, 199, 0x200, 0x300 },
    { 0x4001, 8, 8, 108, 199, 0x200, 0x300 },
    { 0x4001, 8, 8, 116, 199, 0x200, 0x300 },
    { 0x4001, 8, 8, 124, 199, 0x200, 0x300 },
    { 0xC001, 8, 8, 132, 199, 0x200, 0x300 },
};

ObjSpritePart s_hud_empty_hearts[20] = {
    { 0x4001, 8, 8, 132, 199, 0x100, 0x300 },
    { 0x4001, 8, 8, 124, 199, 0x100, 0x300 },
    { 0x4001, 8, 8, 116, 199, 0x100, 0x300 },
    { 0x4001, 8, 8, 108, 199, 0x100, 0x300 },
    { 0x4001, 8, 8, 100, 199, 0x100, 0x300 },
    { 0x4001, 8, 8, 92, 199, 0x100, 0x300 },
    { 0x4001, 8, 8, 84, 199, 0x100, 0x300 },
    { 0x4001, 8, 8, 76, 199, 0x100, 0x300 },
    { 0x4001, 8, 8, 68, 199, 0x100, 0x300 },
    { 0x4001, 8, 8, 60, 199, 0x100, 0x300 },
    { 0x4001, 8, 8, 132, 191, 0x100, 0x300 },
    { 0x4001, 8, 8, 124, 191, 0x100, 0x300 },
    { 0x4001, 8, 8, 116, 191, 0x100, 0x300 },
    { 0x4001, 8, 8, 108, 191, 0x100, 0x300 },
    { 0x4001, 8, 8, 100, 191, 0x100, 0x300 },
    { 0x4001, 8, 8, 92, 191, 0x100, 0x300 },
    { 0x4001, 8, 8, 84, 191, 0x100, 0x300 },
    { 0x4001, 8, 8, 76, 191, 0x100, 0x300 },
    { 0x4001, 8, 8, 68, 191, 0x100, 0x300 },
    { 0xC001, 8, 8, 60, 191, 0x100, 0x300 },
};

ObjSpritePart s_hud_full_hearts[20] = {
    { 0x4001, 8, 8, 132, 199, 0x0, 0x300 },
    { 0x4001, 8, 8, 124, 199, 0x0, 0x300 },
    { 0x4001, 8, 8, 116, 199, 0x0, 0x300 },
    { 0x4001, 8, 8, 108, 199, 0x0, 0x300 },
    { 0x4001, 8, 8, 100, 199, 0x0, 0x300 },
    { 0x4001, 8, 8, 92, 199, 0x0, 0x300 },
    { 0x4001, 8, 8, 84, 199, 0x0, 0x300 },
    { 0x4001, 8, 8, 76, 199, 0x0, 0x300 },
    { 0x4001, 8, 8, 68, 199, 0x0, 0x300 },
    { 0x4001, 8, 8, 60, 199, 0x0, 0x300 },
    { 0x4001, 8, 8, 132, 191, 0x0, 0x300 },
    { 0x4001, 8, 8, 124, 191, 0x0, 0x300 },
    { 0x4001, 8, 8, 116, 191, 0x0, 0x300 },
    { 0x4001, 8, 8, 108, 191, 0x0, 0x300 },
    { 0x4001, 8, 8, 100, 191, 0x0, 0x300 },
    { 0x4001, 8, 8, 92, 191, 0x0, 0x300 },
    { 0x4001, 8, 8, 84, 191, 0x0, 0x300 },
    { 0x4001, 8, 8, 76, 191, 0x0, 0x300 },
    { 0x4001, 8, 8, 68, 191, 0x0, 0x300 },
    { 0xC001, 8, 8, 60, 191, 0x0, 0x300 },
};

ObjSpritePart s_hud_half_heart[1] = { { 0xC001, 8, 8, 0, 0, 0x0, 0x300 } };

ObjSpritePart s_hud_unused_icon_1[1] = { { 0xC019, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart s_hud_unused_icon_2[1] = { { 0xC019, 24, 24, 0, 0, 0x300, 0x400 } };

HudSpriteEntry s_hud_sprites[19] = {
    { 143, 198, NULL, HUD_ENTRY_SCALE_95, 2 },
    { 177, 204, NULL, 0, 2 },
    { 75, 207, NULL, 0, 2 },
    { 87, 207, NULL, 0, 2 },
    { 99, 207, NULL, 0, 2 },
    { 111, 207, NULL, 0, 2 },
    { 29, 195, NULL, 0, 3 },
    { 201, 195, NULL, HUD_ENTRY_SCALE_95, 3 },
    { 241, 203, NULL, HUD_ENTRY_SCALE_95, 4 },
    { 233, 195, NULL, HUD_ENTRY_SCALE_95, 3 },
    { 272, 203, NULL, HUD_ENTRY_SCALE_95, 4 },
    { 264, 195, NULL, HUD_ENTRY_SCALE_95, 3 },
    { 0, 0, s_hud_half_heart, HUD_ENTRY_SCALE_50, 4 },
    { 0, 0, s_hud_full_hearts, 0, 4 },
    { 0, 0, s_hud_empty_hearts, 0, 3 },
    { 0, 0, s_hud_locked_hearts, HUD_ENTRY_ALPHA, 2 },
    { 0, 0, s_hud_panel, 0, 2 },
    { 0, 0, s_hud_backdrop, HUD_ENTRY_ALPHA, 1 },
    { HUD_ENTRY_END, 0, NULL, 0, 0 },
};
// clang-format on

void hud_create(Task *task, ObjSolid *obj)
{
    HudSpriteEntry *entry;
    ObjSprite *sprite;
    unsigned short i;

    if (g_sys_real.demo_mode != 0) {
        return;
    }
    HUD_WORK(task)->pool_swaps = 0;
    HUD_WORK(task)->last_pool = 0;
    g_sys->sprite_tex_table = D_8005B730;
    func_80007E5C();
    for (i = 0;; i++) {
        entry = &s_hud_sprites[i];
        if (entry->x == HUD_ENTRY_END) {
            break;
        }
        if (func_80035EEC((Task *)&task->next, 1, 1) == NULL) {
            func_80035044((Task *)&task->next);
            return;
        }
        sprite = (ObjSprite *)task->obj_tail;
        func_800086C4(sprite, entry->parts, D_8005B730);
        sprite->header.kind = 1;
        sprite->flags.scaled = 0;
        sprite->flags.mode = 1;
        sprite->scale_x = 1.0f;
        sprite->scale_y = 1.0f;
        sprite->header.pri = 10;
        sprite->header.s_pri = entry->s_pri;
        sprite->palette_slot = 0;
        sprite->x = entry->x;
        sprite->y = entry->y;
        sprite->flags.tex_width_shift = 6;
        sprite->textures = D_8005B730;
        if (entry->flags & HUD_ENTRY_SCALE_95) {
            sprite->scale_x = 0.95f;
            sprite->scale_y = 0.95f;
            sprite->flags.scaled = 1;
        }
        if (entry->flags & HUD_ENTRY_SCALE_50) {
            sprite->scale_x = 0.5f;
            sprite->scale_y = 0.5f;
            sprite->flags.scaled = 1;
        }
        if (entry->flags & HUD_ENTRY_ALPHA) {
            sprite->flags.mode = 2;
            sprite->a = 0x40;
        }
    }
    func_8003521C(hud_update);
}

void hud_update(Task *task, ObjSolid *obj)
{
    ObjSprite *sprite;
    unsigned short index;
    unsigned short health;
    ObjSpritePart *faces[4] = {
        s_hud_face_goemon,
        s_hud_face_ebisumaru,
        s_hud_face_sasuke,
        s_hud_face_yae,
    };
    ObjSpritePart *digits[11] = {
        s_hud_digit_0, s_hud_digit_1, s_hud_digit_2, s_hud_digit_3, s_hud_digit_4, s_hud_digit_5,
        s_hud_digit_6, s_hud_digit_7, s_hud_digit_8, s_hud_digit_9, NULL,
    };
    ObjSpritePart *modes[4 * 8] = {
        NULL,
        s_hud_kiseru_1,
        s_hud_kiseru_2,
        s_hud_kiseru_3,
        s_hud_chain_kiseru,
        s_hud_koban,
        s_hud_honoo_no_koban,
        s_hud_koban,
        NULL,
        s_hud_kozuchi_1,
        s_hud_kozuchi_2,
        s_hud_kozuchi_3,
        s_hud_miito_no_kozuchi,
        s_hud_karakuri_camera,
        s_hud_karakuri_camera,
        NULL,
        NULL,
        s_hud_kunai_1,
        s_hud_kunai_2,
        s_hud_kunai_3,
        s_hud_hanabi_bakudan,
        s_hud_gokkan_no_kunai,
        s_hud_gokkan_no_kunai,
        NULL,
        NULL,
        s_hud_katana_1,
        s_hud_katana_2,
        s_hud_katana_3,
        s_hud_koryuuta_no_fue,
        s_hud_bazooka,
        s_hud_bazooka,
        NULL,
    };
    ObjSpritePart *heals[4] = { NULL, s_hud_heal_item_1, s_hud_heal_item_2, s_hud_heal_item_3 };
    ObjSpritePart *armors[4] = { NULL, s_hud_armor_a_1, s_hud_armor_a_2, s_hud_armor_a_3 };
    ObjSpritePart *armors2[4] = { NULL, s_hud_armor_b_1, s_hud_armor_b_2, s_hud_armor_b_3 };
    ObjSpritePart *hits[9] = {
        NULL,
        s_hud_armor_hits_1,
        s_hud_armor_hits_2,
        s_hud_armor_hits_3,
        s_hud_armor_hits_4,
        s_hud_armor_hits_5,
        s_hud_armor_hits_6,
        s_hud_armor_hits_7,
        s_hud_armor_hits_8,
    };

    if (HUD_WORK(task)->last_pool != g_sys->current_graphics_pool) {
        HUD_WORK(task)->pool_swaps++;
        HUD_WORK(task)->last_pool = g_sys->current_graphics_pool;
    }
    sprite = (ObjSprite *)task->obj_head;
    sprite->parts = faces[D_8015C5D8.character];

    sprite = (ObjSprite *)sprite->header.next;
    index = (D_8015C5D8.lives < 11) ? D_8015C5D8.lives : 9;
    if (index == 0) {
        index = 1;
    }
    sprite->parts = digits[index - 1];

    if (D_8015C5D8.money >= 10000) {
        sprite = (ObjSprite *)sprite->header.next;
        sprite->parts = digits[9];
        sprite = (ObjSprite *)sprite->header.next;
        sprite->parts = digits[9];
        sprite = (ObjSprite *)sprite->header.next;
        sprite->parts = digits[9];
        sprite = (ObjSprite *)sprite->header.next;
        sprite->parts = digits[9];
    } else {
        sprite = (ObjSprite *)sprite->header.next;
        index = D_8015C5D8.money / 1000 % 10;
        sprite->parts = digits[index = (index != 0) ? index : HUD_DIGIT_BLANK];
        sprite = (ObjSprite *)sprite->header.next;
        if (index == HUD_DIGIT_BLANK) {
            index = D_8015C5D8.money / 100 % 10;
            sprite->parts = digits[index = (index != 0) ? index : HUD_DIGIT_BLANK];
        } else {
            sprite->parts = digits[index = D_8015C5D8.money / 100 % 10];
        }
        sprite = (ObjSprite *)sprite->header.next;
        if (index == HUD_DIGIT_BLANK) {
            index = D_8015C5D8.money / 10 % 10;
            sprite->parts = digits[index = (index != 0) ? index : HUD_DIGIT_BLANK];
        } else {
            sprite->parts = digits[index = D_8015C5D8.money / 10 % 10];
        }
        sprite = (ObjSprite *)sprite->header.next;
        sprite->parts = digits[D_8015C5D8.money % 10];
    }

    switch (D_8015C5D8.weapon) {
        case 0:
            break;
        case 1:
            index = D_8015C608.weapon_level[D_8015C5D8.character] + 1;
            break;
        case 2:
            index = D_8015C5D8.weapon + 2;
            break;
        case 3:
            index = D_8015C5D8.weapon + 2;
            if (g_pl_init_player->Pcontrol->charge_level == 2) {
                index = D_8015C5D8.weapon + 3;
            } else if (g_pl_init_player->Pcontrol->charge_level == 1) {
                index = 1;
                if (g_pl_init_player->Pcontrol->charge_frames < 30) {
                    index = 2;
                }
                if (g_sys_real.frames_elapsed & index) {
                    index = D_8015C5D8.weapon + 4;
                } else {
                    index = D_8015C5D8.weapon + 3;
                }
            }
            break;
    }
    index += D_8015C5D8.character * 8;

    // clang-format off
    sprite = (ObjSprite *) sprite->header.next; sprite->parts = modes[index];
    // clang-format on

    sprite = (ObjSprite *)sprite->header.next;
    sprite->parts = heals[D_8015C5D8.healing_item];
    sprite = (ObjSprite *)sprite->header.next;
    sprite->parts = hits[D_8015C5D8.armor_hits];
    sprite = (ObjSprite *)sprite->header.next;
    sprite->parts = armors[D_8015C5D8.armor];
    sprite = (ObjSprite *)sprite->header.next;
    sprite->parts = hits[D_8015C5D8.armor_2_hits];
    sprite = (ObjSprite *)sprite->header.next;
    sprite->parts = armors2[D_8015C5D8.armor_2];

    sprite = (ObjSprite *)sprite->header.next;
    health = D_8015C5D8.health;
    if (health >= 40) {
        health = 40;
    }
    index = health % 2;
    if (index != 0) {
        sprite->parts = s_hud_half_heart;
        index = health;
        if (health > 20) {
            index = health - 20;
            sprite->y = 201;
        } else {
            sprite->y = 193;
        }
        index = index / 2 * 8;
        sprite->x = index + 62;
    } else {
        sprite->parts = NULL;
    }

    sprite = (ObjSprite *)sprite->header.next;
    index = 20 - health / 2;
    if (index < 20) {
        sprite->parts = HUD_RECT_AT(s_hud_full_hearts, index);
    } else {
        sprite->parts = NULL;
    }

    sprite = (ObjSprite *)sprite->header.next;
    health = D_8015C5D8.max_health;
    if (health >= 40) {
        health = 40;
    }
    index = 20 - (health + 1) / 2;
    if (index < 20) {
        sprite->parts = HUD_RECT_AT(s_hud_empty_hearts, index);
    } else {
        sprite->parts = NULL;
    }
    sprite = (ObjSprite *)sprite->header.next;
    index = (health + 1) / 2;
    if (index < 20) {
        sprite->parts = HUD_RECT_AT(s_hud_locked_hearts, index);
    } else {
        sprite->parts = NULL;
    }
}

void hud_nop_1(Task *task, ObjSolid *obj) {}

void hud_nop_2(Task *task, ObjSolid *obj) {}

void hud_show_flame(void)
{
    Task *task = g_sys->hud_graphics_task;

    if (task != NULL) {
        PRINTF(("FLAM_ON \n"));
        task->status &= ~(TASK_STATUS_SUSPEND_UPDATE | TASK_STATUS_SUSPEND_DRAW);
    }
}

void hud_hide_flame(void)
{
    Task *task = g_sys->hud_graphics_task;

    if (task != NULL) {
        PRINTF(("FLAM_OFF \n"));
        task->status |= TASK_STATUS_SUSPEND_UPDATE | TASK_STATUS_SUSPEND_DRAW;
    }
}
