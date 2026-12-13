#ifndef MACROS_H
#define MACROS_H

#include "common.h"

// ===== screen =====
#define SCREEN_WIDTH  320
#define SCREEN_HEIGHT 240

// ===== math =====
#define ABS(x)          ((x) < 0 ? -(x) : (x))
#define SQ(x)           ((x) * (x))
#define ANGLE_FULL      1024
#define ANGLE_HALF      512
#define ANGLE_QUARTER   256
#define ANGLE_MASK      0x3FF
#define ANGLE_BILLBOARD 0x8000
#define ANGLE_NONE      0x400
#define ANGLE_WITHIN    0x8000

// ===== wave_uty =====
#define WAVE_DECODE_MAX    48
#define WAVE_SEGMENT       8
#define WAVE_SEGMENT_ADDR  0x08000000
#define WAVE_SEGMENT_COUNT 6
#define WAVE_OFFSET_MASK   0x80FFFFFF
#define WAVE_DATA_TLB      0x40000000

// ===== anime =====
#define ANIME_KIND_MASK    0x70000000
#define ANIME_MODEL(list)  ((unsigned int)(list) + ANIME_KIND_MODEL)
#define ANIME_PROXY        0x00000001
#define ANIME_REF_MASK     0x8FFFFFFE
#define ANIME_ADDR_MASK    0x8FFFFFFF
#define ANIME_GLIST_LOOKAT 0x10000000
#define ANIME_GLIST_COPY \
    0x20000000
#define ANIME_GLIST_RELOAD \
    0x40000000
#define ANIME_NO_MODEL         0x0FFFFF00
#define ANIME_HDR_LOCAL(hdr)   (((hdr) / 0x80000000) & 1)
#define ANIME_HDR_CAMERAS(hdr) (((hdr) >> 28) & 7)
#define ANIME_HDR_LIGHTS(hdr)  (((hdr) >> 24) & 0xF)
#define ANIME_HDR_ROOTS(hdr)   (((hdr) >> 8) & 0x7FFF)
#define ANIME_HDR_FRAMES(hdr)  ((hdr) & 0xFF)
#define ANIME_ROT_BILLBOARD    0x4000
#define ANIME_TRACK_MASK       0xBFFF
#define ANIME_TRACK_CONST_MIN  0xA000
#define ANIME_TRACK_CONST_BIAS 0xB000
#define ANIME_TRACK_FIXED      0x8000
#define ANIME_TRACK_INDEX_MASK 0x7FFF
#define ANIME_TARGET_MASK      0xF0000000
#define ANIME_TARGET_NTH_JOINT 0xF0000000
#define ANIME_TARGET_NTH_ROOT  0xE0000000
#define ANIME_REF_SOLID(solid, v)                                                   \
    ((s_anime_ref = (v))                                                            \
         ? ((s_anime_ref & K0BASE) ? s_anime_ref                                    \
            : (s_anime_ref > WAVE_SEGMENT_ADDR)                                     \
                ? (solid)->SegWave[((s_anime_ref >> 24) & 0xF) - WAVE_SEGMENT].data \
                      + (s_anime_ref & WAVE_OFFSET_MASK)                            \
                : (solid)->SegWave[0].data + (s_anime_ref & WAVE_OFFSET_MASK))      \
         : 0)
#define ANIME_REF(v)   ANIME_REF_SOLID(g_anime_solid, v)
#define KEY(i)         (s_anime_keys[i])
#define JOINT_AT(j, i) ((AnimeJoint *)((int)(j) + (i) * 0x18))
#define NEG_IF_HALF_TURN(ra, rb, c) \
    ((ra) == ANGLE_BILLBOARD || (rb) == ANGLE_BILLBOARD ? -(c) : 0.0f)

// ===== is_debug =====
#define IS_DEBUG_BUFFER      ((IsDebug *)0xB1FF0000)
#define IS_DEBUG_MAGIC       0x49533634
#define IS_DEBUG_BUFFER_SIZE 0xFFE0
#define KMC_DEBUG_ADDR       ((int *)0xBFF00000)

// ===== sched =====
#define OS_SC_RETRACE_MSG 1
#define OS_SC_DONE_MSG    2
#define OS_SC_PRE_NMI_MSG 4
#define OS_SC_MAX_MESGS   8

#define OS_SC_NEEDS_RDP     0x0001
#define OS_SC_NEEDS_RSP     0x0002
#define OS_SC_DRAM_DLIST    0x0004
#define OS_SC_PARALLEL_TASK 0x0010
#define OS_SC_LAST_TASK     0x0020
#define OS_SC_SWAPBUFFER    0x0040
#define OS_SC_RCP_MASK      0x0003
#define OS_SC_TYPE_MASK     0x0007

// ===== pic =====
#define PIC_NO_COLOR ((int)0x80000000)

// ===== rom_trans =====
#define LOAD_FILE_MAX       0x520
#define LOAD_VRAM_START(id) D_80054ACC[(unsigned int)(((id) - 1) * 2) + 0]
#define LOAD_VRAM_END(id)   D_80054ACC[(unsigned int)(((id) - 1) * 2) + 1]
#define LOAD_ROM_START(id)  (D_800573C8.offsets[(id) - 1] & LOAD_ROM_MASK)
#define LOAD_ROM_END(id)    (D_800573C8.offsets[(id) - 1 + 1] & LOAD_ROM_MASK)
#define LOAD_ROM_COMPRESSED 0x80000000
#define LOAD_ROM_MASK       0x7FFFFFFF

// ===== obj =====
#define OBJ_KIND_NONE            0
#define OBJ_KIND_2D              1
#define OBJ_KIND_SOLID           2
#define OBJ_KIND_MOJI            3
#define OBJ_KIND_BG              4
#define OBJ_KIND_GBG             5
#define OBJ_HIDDEN               0x80
#define OBJ_KIND_MASK            0x7F
#define LAYER_SORT_ENABLE        0x01
#define LAYER_SORT_REVERSE       0x80
#define SPRITE_ATTR_SCROLL_LAYER 0x000F
#define SPRITE_ATTR_CLIP_LAYER   0x00F0
#define SPRITE_ATTR_SCROLL_X     0x0100
#define SPRITE_ATTR_SCROLL_Y     0x0200
#define SPRITE_ATTR_CLIP         0x0400
#define SPRITE_ATTR_KILL_OFF_X   0x2000
#define SPRITE_ATTR_KILL_OFF_Y   0x4000
#define SPRITE_ATTR_PALETTE      0x8000
#define SPRITE_PART_TEX_MASK     0x1FFF
#define SPRITE_PART_SKIP         0x2000
#define SPRITE_PART_TEXTURE \
    0x4000
#define SPRITE_PART_END      0x8000
#define SPRITE_FMT_TYPE_MASK 0x07
#define SPRITE_FMT_SIZE_MASK 0x18
#define SPRITE_FMT_4B        0x00
#define SPRITE_FMT_8B        0x08
#define SPRITE_FMT_16B       0x10
#define SPRITE_PALETTE_NONE  0xFF

// ===== pal =====
#define PAL_ENTRY_CLEAR 0xFE
#define PAL_ENTRY_KEEP  0xFF

// ===== gbg =====
#define GBG_CI       0x0001
#define GBG_IA       0x0002
#define GBG_4B       0x0004
#define GBG_8B       0x0008
#define GBG_XLU      0x0010
#define GBG_CUTOUT   0x0020
#define GBG_RAW_DATA 0x2000
#define GBG_CLIP     0x4000
#define GBG_PANORAMA 0x8000

// ===== string =====
#define TEXT_LABEL_NONE        0
#define TEXT_LABEL_STRING      1
#define TEXT_LABEL_HEXADECIMAL 2

// ===== task =====
#define TASK_STATUS_FIELD_UPDATE   0x01
#define TASK_STATUS_MENU_UPDATE    0x02
#define TASK_STATUS_SUSPEND_UPDATE 0x04
#define TASK_STATUS_SUSPEND_DRAW   0x10
#define TASK_STATUS_MENU_DRAW      0x40
#define TASK_STATUS_FIELD_DRAW     0x80
#define TASK_STATUS_UPDATE_MASK    0x07
#define TASK_STATUS_DRAW_MASK      0xD0

// ===== sys =====
#define GAME_STEP_KONAMI_LOGO      0x03
#define GAME_STEP_TITLE            0x05
#define GAME_STEP_OPENING          0x06
#define GAME_STEP_DEMO             0x07
#define GAME_STEP_DIARY            0x08
#define GAME_STEP_INTRO            0x09
#define GAME_STEP_WARP_SAVE        0x0B
#define GAME_STEP_WARP_NEXT        0x0C
#define GAME_STEP_PLAY             0x0D
#define GAME_STEP_GAME_OVER        0x0E
#define GAME_STEP_OPTIONS          0x0F
#define GAME_STEP_STAFF_ROLL_START 0x10
#define GAME_STEP_STAFF_ROLL       0x11

// ===== audiomgr =====
#define AUDIO_STACKSIZE 0x4000

// ===== yamamoto =====
#define LINK2D_WORK(task) ((Link2DWork *)(task)->work.words)
#define LINK3D_WORK(task) ((Link3DWork *)(task)->work.words)

// ===== ripple =====
#define RIPPLE_SMOOTH      0x000001
#define RIPPLE_TEXTURED    0x000002
#define RIPPLE_MIRROR_S    0x000004
#define RIPPLE_MIRROR_T    0x000010
#define RIPPLE_XLU         0x000040
#define RIPPLE_HILITE      0x000080
#define RIPPLE_LOOKAT      0x000100
#define RIPPLE_NO_SIMULATE 0x000200
#define RIPPLE_DOUBLE_BUFFER \
    0x000400
#define RIPPLE_COPY_GLIST     0x000800
#define RIPPLE_SCROLL         0x001000
#define RIPPLE_REBUILD        0x002000
#define RIPPLE_FOG            0x004000
#define RIPPLE_STATIC_BUFFERS 0x010000
#define RIPPLE_CI4            0x100000
#define GDP_LOAD_MULTI_BLOCK_AT(pkt, timg, tmem, rtile, width, height, uls, ult, masks, maskt)     \
    {                                                                                              \
        gDPSetTextureImage(pkt, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, timg);                             \
        gDPSetTile(pkt, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, tmem, G_TX_LOADTILE, 0,                    \
                   G_TX_WRAP | G_TX_NOMIRROR, maskt, G_TX_NOLOD, G_TX_WRAP | G_TX_NOMIRROR, masks, \
                   G_TX_NOLOD);                                                                    \
        gDPLoadSync(pkt);                                                                          \
        gDPLoadBlock(pkt, G_TX_LOADTILE, 0, 0, (width) * (height) - 1,                             \
                     CALC_DXT(width, G_IM_SIZ_16b_BYTES));                                         \
        gDPPipeSync(pkt);                                                                          \
        gDPSetTile(pkt, G_IM_FMT_RGBA, G_IM_SIZ_16b,                                               \
                   (((width) * G_IM_SIZ_16b_LINE_BYTES) + 7) >> 3, tmem, rtile, 0,                 \
                   G_TX_WRAP | G_TX_NOMIRROR, maskt, G_TX_NOLOD, G_TX_WRAP | G_TX_NOMIRROR, masks, \
                   G_TX_NOLOD);                                                                    \
        gDPSetTileSize(pkt, rtile, uls, ult, ((width) - 1) << G_TEXTURE_IMAGE_FRAC,                \
                       ((height) - 1) << G_TEXTURE_IMAGE_FRAC);                                    \
    }

// ===== fade =====
#define FADE_WORK(task) ((FadeWork *)(task)->work.words)

// ===== vram =====
#define COL_HIT      0x7FFF
#define COL_LIST_END 0xFFFF

// ===== controller_pak =====
#define PAK_COMPANY_CODE      0x4134
#define PAK_GAME_CODE         0x4E473545
#define PAK_HEADER_SIZE       256
#define PAK_SLOT_SIZE         1280
#define PAK_FILE_SIZE         (PAK_HEADER_SIZE + 3 * PAK_SLOT_SIZE)
#define PAK_ERR_NO_PAK        0x100
#define PAK_ERR_NO_CONTROLLER 0x101
#define PAK_ERR_CRC           0x102
#define PAK_ERR_VIBRATION_PAK 0x200

// ===== rom_queue =====
#define WAVE_REQ_WAIT_SWAP 0x20000000
#define WAVE_REQ_LAST      0x40000000
#define WAVE_REQ_ID_MASK   0x0FFFFFFF

// ===== scenario =====
#define SCRIPT_OP_EQ         0x8002
#define SCRIPT_OP_NE         0x8003
#define SCRIPT_OP_LET        0x8004
#define SCRIPT_OP_IF         0x8006
#define SCRIPT_OP_END        0x8008
#define SCRIPT_OP_SET        0x8009
#define SCRIPT_OP_JUMP       0x800A
#define SCRIPT_OP_CALL       0x800B
#define SCRIPT_OP_LT         0x800C
#define SCRIPT_OP_GT         0x800D
#define SCRIPT_OP_LE         0x800E
#define SCRIPT_OP_GE         0x800F
#define SCRIPT_OP_TEXT       0x8010
#define SCRIPT_OP_MENU       0x8011
#define SCRIPT_OP_MENU_END   0x8012
#define SCRIPT_OP_ADD        0x8013
#define SCRIPT_OP_SUB        0x8014
#define SCRIPT_OP_COPY       0x8015
#define SCRIPT_OP_SET_PRINT  0x8016
#define SCRIPT_OP_SET_PRINT2 0x8017
#define SCRIPT_OP_FLAG_SET   0x8020
#define SCRIPT_OP_FLAG_CLEAR 0x8021
#define SCRIPT_OP_FLAG_JUMP  0x8022
#define SCRIPT_OP_EQ_VAR     0x8030
#define SCRIPT_OP_NE_VAR     0x8031
#define SCRIPT_OP_LT_VAR     0x8032
#define SCRIPT_OP_GT_VAR     0x8033
#define SCRIPT_OP_LE_VAR     0x8034
#define SCRIPT_OP_GE_VAR     0x8035
#define SCRIPT_FACE_NONE     0x100

// ===== sd_location =====
#define SOUND_TASK_WORK(task) ((SoundTaskWork *)(task)->work.words)
#define GROUND_WORK(task) ((GroundWork *)(task)->work.words)

// ===== solid_atari =====
#define SOLID_SEG_ADDR(solid, v)                                                   \
    (((v) != 0) ? (((v) & K0BASE) ? (v)                                            \
                   : ((v) > WAVE_SEGMENT_ADDR)                                     \
                       ? (solid)->SegWave[(((v) >> 24) & 0xF) - WAVE_SEGMENT].data \
                             + ((v) & WAVE_OFFSET_MASK)                            \
                       : (solid)->SegWave[0].data + ((v) & WAVE_OFFSET_MASK))      \
                : 0)

// ===== dracam =====
#define DRACAM_WORK(task)   ((DracamWork *)(task)->work.words)
#define DRALIG_WORK(task)   ((DraligWork *)(task)->work.words)
#define DRACAM_MOVING_EYE_X 0x01
#define DRACAM_MOVING_EYE_Y 0x02
#define DRACAM_MOVING_EYE_Z 0x04
#define DRACAM_MOVING_AT_X  0x08
#define DRACAM_MOVING_AT_Y  0x10
#define DRACAM_MOVING_AT_Z  0x20
#define DRACAM_MOVING_FOVY  0x40
#define DRACAM_DIST(a, b)   (((a) < (b)) ? -((a) - (b)) : ((a) - (b)))
#define DRACAM_STEP(value, target, speed)               \
    if (1e-05 < (speed)) {                              \
        if (DRACAM_DIST((target), (value)) < (speed)) { \
            (value) = (target);                         \
            (speed) = 0.0f;                             \
        } else if ((target) < (value)) {                \
            (value) -= (speed);                         \
        } else {                                        \
            (value) += (speed);                         \
        }                                               \
    }

// ===== file_12 =====
#define ENEMY_FLAG_VISIBLE 0x00000020
#define ENEMY_FLAG_RIDEABLE \
    0x80000000

// ===== pl_main =====
#define PLAYER_GRAVITY                        0.6666666f
#define JYUTU_UNTIMED                         0xFFFF
#define PLAYER_STOP(task)                     ((task)->Pmax_speed = 0.0f, (task)->Pmove_accel = 1.0f)
#define PLAYER_SET_ACTION(task, action, func) ((task)->Pstate = (action), func_8003521C((func)))

// ===== effect_afterline =====
#define VTX_AT(vtx, i) ((Vtx *)((unsigned char *)(vtx) + (i) * sizeof(Vtx)))

// ===== stage_sub =====
#define STAGE_CHANGE_START          0x01
#define STAGE_CHANGE_SUSPEND_PLAYER 0x02
#define STAGE_CHANGE_HIDE_CAMERA    0x04
#define STAGE_CHANGE_SET_CAMERA     0x08
#define STAGE_CHANGE_WARP           0x80

// ===== hud =====
#define HUD_ENTRY_SCALE_95 0x80
#define HUD_ENTRY_SCALE_50 0x40
#define HUD_ENTRY_ALPHA    0x20
#define HUD_ENTRY_END      0xFF
#define HUD_DIGIT_BLANK    10
#define HUD_RECT_AT(rects, n) \
    ((ObjSpritePart *)((unsigned char *)(rects) + (n) * sizeof(ObjSpritePart)))

// ===== pl_action =====
#ifdef JAPAN_0
#define PLAYER_TAKE_HIT(task, hit) pl_action_damage_apply(task, hit)
#else
#define PLAYER_TAKE_HIT(task, hit) pl_action_damage_take_hit(task, hit)
#endif

// ===== task work fields =====
#define Pcontrol              work.P.control
#define Pcharacter            work.P.character
#define Pmermaid              work.P.mermaid
#define Ppushed               work.P.pushed
#define Pkill_request         work.P.kill_request
#define Pcamera               work.P.camera
#define Pvel_x                work.P.vel_x
#define Pvel_y                work.P.vel_y
#define Pvel_y_halves         work.P.vel_y_halves
#define Pvel_z                work.P.vel_z
#define Paccel_x              work.P.accel_x
#define Paccel_y              work.P.accel_y
#define Paccel_z              work.P.accel_z
#define Paction_timer         work.P.action_timer
#define Punk_26               work.P.unk_26
#define Pground_normal        work.P.ground_normal
#define Pjoypad               work.P.joypad
#define Pprobe_height         work.P.probe_height
#define Pbox_probe_height     work.P.box_probe_height
#define Pangle                work.P.angle
#define Pwall_group           work.P.wall_group
#define Pjimen                work.P.jimen
#define Pceiling_hit          work.P.ceiling_hit
#define Pwall_solid           work.P.wall_solid
#define Pfloor_solid          work.P.floor_solid
#define Pvertical_speed       work.P.vertical_speed
#define Pwall_normal_x        work.P.wall_normal_x
#define Pwall_normal_y        work.P.wall_normal_y
#define Pwall_normal_z        work.P.wall_normal_z
#define Pfloor_normal         work.P.floor_normal
#define Ppush_x               work.P.push_x
#define Ppush_y               work.P.push_y
#define Ppush_z               work.P.push_z
#define Pstate                work.P.state
#define Ptalk_D               hit_by
#define Ptalk_fg              work.P.talk_fg
#define Pfacing_override      work.P.facing_override
#define Ptm_inc               work.P.tm_inc
#define Pinvincible_frames    work.P.invincible_frames
#define Pface_anim            work.P.face_anim
#define Panime_mode           work.P.anime_mode
#define Pattack               work.P.attack
#define Pinteract_task        work.P.interact_task
#define Pmax_speed            work.P.max_speed
#define Pmove_accel           work.P.move_accel
#define Pweapon_switch_locked work.P.unk_90
#define Pjoy_cam_request      work.P.joy_cam_request
#define Pidle_frames          work.P.idle_frames
#define Cactive               work.C.active
#define Cflags                work.C.flags
#define Cunk_03               work.C.unk_03
#define Cfreeze_player        work.C.freeze_player
#define Clook_blend_frames    work.C.look_blend_frames
#define Cturn_frames          work.C.turn_frames
#define Clast_look_angle      work.C.last_look_angle
#define Clook_angle           work.C.look_angle
#define Csettled_look_angle   work.C.settled_look_angle
#define Cyaw                  work.C.yaw
#define Cpitch                work.C.pitch
#define Czoom_level           work.C.zoom_level
#define Czoom_changed         work.C.zoom_changed
#define Crequested_mode       work.C.requested_mode
#define Ctarget_distance      work.C.target_distance
#define Cunk_35               work.C.unk_35
#define Cunk_36               work.C.unk_36
#define Cunk_37               work.C.unk_37
#define Cunk_38               work.C.unk_38
#define Cunk_3a               work.C.unk_3a
#define Cmode                 work.C.mode
#define Cmode_h               work.C.mode_h
#define Cmode_bytes           work.C.mode_bytes
#define Cunk_3e               work.C.unk_3e
#define Cunk_3f               work.C.unk_3f
#define Cunk_40               work.C.unk_40
#define Cunk_42               work.C.unk_42
#define Cpitch_kept           work.C.pitch_kept
#define Cturn_dir             work.C.turn_dir
#define Cmode_flags           work.C.mode_flags
#define Cblocked_sides        work.C.blocked_sides
#define Cswing_away           work.C.swing_away
#define Cunk_50               work.C.unk_50
#define Clook_scale           work.C.look_scale
#define Clook_scale_target    work.C.look_scale_target
#define Czoom_speed           work.C.zoom_speed
#define Cdistance_speed       work.C.distance_speed
#define Cyaw_speed            work.C.yaw_speed
#define Cpitch_speed          work.C.pitch_speed
#define Centry_param          work.C.entry_param
#define Coccluded_sides       work.C.occluded_sides
#define Cpoint_x              work.C.point_x
#define Cpoint_y              work.C.point_y
#define Cpoint_z              work.C.point_z
#define Cyaw_shift            work.C.yaw_shift
#define Cturn_target_yaw      work.C.turn_target_yaw
#define Ctarget_blend_frames  work.C.target_blend_frames
#define Ccurrent_mode         work.C.current_mode
#define Cfocus_override       work.C.focus_override
#define Crail_index           work.C.rail_index
#define Crail_radius          work.C.rail_radius
#define Crail_max_radius      work.C.rail_max_radius
#define Crail_dist            work.C.rail_dist
#define Chead_swap_index      work.C.head_swap_index
#define Cjoy_step             work.C.joy_step
#define Cidle_face_angle      work.C.idle_face_angle
#define Cstill_frames         work.C.still_frames
#define Etype                 work.E.type
#define Etype2                work.E.type2
#define Eflags_04             work.E.flags_04
#define Eflags_08             work.E.flags_08
#define Eflags_0c             work.E.flags_0c
#define Ecol_entry            work.E.col_entry
#define Eatk_power            work.E.atk_power
#define Eid                   work.E.id
#define Evelocity_v           work.E.velocity_v
#define Ecol_height           work.E.col_height
#define Ecol_width            work.E.col_width
#define Enext_exec            work.E.next_exec
#define Ebuf00P               work.E.buf[0].p
#define Ebuf02I               work.E.buf[2].i
#define Ebuf02H               work.E.buf[2].hu
#define Ebuf03I               work.E.buf[3].i
#define BSvel_x               work.BS.vel_x
#define BSvel_y               work.BS.vel_y
#define BSvel_z               work.BS.vel_z
#define BSbuf00_fl            work.BS.buf00.fl
#define BSbuf08U              work.BS.buf08.u
#define BSbuf14U              work.BS.buf14.u
#define BSbuf16U              work.BS.buf16.u

// ===== player weapons =====
#define PAplayer       work.PA.player
#define PAstate        work.PA.state
#define PAindex        work.PA.index
#define PAcount        work.PA.count
#define PAkind         work.PA.kind
#define PAquit         work.PA.quit
#define PAquit_delay   work.PA.quit_delay
#define PAhoming_state work.PA.homing_state
#define PAspawn_timer  work.PA.spawn_timer
#define PAvel          work.PA.vel
#define PAaccel        work.PA.accel
#define PAholder       work.PA.holder

#define PAkoban_dir_x      work.PA.buf[5].fl
#define PAkoban_dir_y      work.PA.buf[6].fl
#define PAkoban_dir_z      work.PA.buf[7].fl
#define PAkoban_roll       work.PA.buf[8].hu[0]
#define PAkoban_puff_timer work.PA.buf[8].hu[1]
#define PAkoban_list       work.PA.buf[12]

#define PAshadow_thrown work.PA.buf[5].p
#define PAshadow_rot_x  work.PA.buf[6].hu[0]
#define PAshadow_rot_y  work.PA.buf[6].hu[1]
#define PAshadow_rot_z  work.PA.buf[7].hu[0]

#define PAfire_dir_x work.PA.buf[5].fl
#define PAfire_dir_y work.PA.buf[6].fl
#define PAfire_dir_z work.PA.buf[7].fl
#define PAfire_roll  work.PA.buf[8].hu[0]
#define PAfire_alpha work.PA.buf[12].b[0]
#define PAfire_list  work.PA.buf[13]

#define PAring_parent work.PA.buf[5].p
#define PAring_alpha  work.PA.buf[6].b

#define PAchain_start_x   work.PA.buf[5].fl
#define PAchain_start_y   work.PA.buf[6].fl
#define PAchain_start_z   work.PA.buf[7].fl
#define PAchain_launch_sq work.PA.buf[8].fl
#define PAchain_launch_x  work.PA.buf[9].fl
#define PAchain_launch_y  work.PA.buf[10].fl
#define PAchain_launch_z  work.PA.buf[11].fl
#define PAchain_unk_5c    work.PA.buf[12].b[0]
#define PAchain_model2    work.PA.buf[13].p
#define PAchain_offset_x  work.PA.buf[15].fl
#define PAchain_offset_y  work.PA.buf[16].fl
#define PAchain_offset_z  work.PA.buf[17].fl
#define PAchain_unk_74    work.PA.buf[18].hu[0]
#define PAchain_unk_76    work.PA.buf[18].b[2]

#define PAlink_pipe  work.PA.buf[5].p
#define PAlink_index work.PA.buf[6].b[0]
#define PAlink_sag_x work.PA.buf[7].fl
#define PAlink_sag_y work.PA.buf[8].fl
#define PAlink_sag_z work.PA.buf[9].fl

#define PAflash_alpha    work.PA.buf[5].b[0]
#define PAflash_shade    work.PA.buf[5].b[1]
#define PAflash_offset_x work.PA.buf[6].fl
#define PAflash_offset_y work.PA.buf[7].fl
#define PAflash_offset_z work.PA.buf[8].fl
#define PAflash_drift_x  work.PA.buf[9].fl
#define PAflash_drift_y  work.PA.buf[10].fl
#define PAflash_drift_z  work.PA.buf[11].fl
#define PAflash_list     work.PA.buf[12]

#define PAsixpart_color(i) work.PA.buf[5 + (i)].b

#define PAkcam_color work.PA.buf[5].b
#define PAkcam_list  work.PA.buf[7]

#define PAbomb_growth work.PA.buf[5].fl
#define PAbomb_color  work.PA.buf[6].b
#define PAbomb_list   work.PA.buf[8]

#define PAtamekira_color work.PA.buf[14].b
#define PAtamekira_list  work.PA.buf[16]

#define PAshield_list work.PA.buf[5]

#define PAbackpack_alpha   work.PA.buf[5].b
#define PAbackpack_anim(i) work.PA.buf[7].b[(i) * 8]

#define PAbazooka_target       work.PA.buf[0].p
#define PAbazooka_aim_rx       work.PA.buf[1].hu[0]
#define PAbazooka_aim_ry       work.PA.buf[1].hu[1]
#define PAbazooka_aim_rz       work.PA.buf[2].hu[0]
#define PAbazooka_player_rx    work.PA.buf[2].hu[1]
#define PAbazooka_player_ry    work.PA.buf[3].hu[0]
#define PAbazooka_player_rz    work.PA.buf[3].hu[1]
#define PAbazooka_puff_alpha   work.PA.buf[4].b
#define PAbazooka_puff_anim(i) work.PA.buf[6].b[(i) * 8]
#define PAbazooka_alpha        work.PA.buf[15].b[0]
#define PAbazooka_list         work.PA.buf[16]

#define PAblast_alpha   work.PA.buf[5].b
#define PAblast_anim(i) work.PA.buf[6].b[(i) * 8]

#define PAkunai_alpha work.PA.buf[5].b
#define PAkunai_list  work.PA.buf[6]
#define PAkunai_list2 work.PA.buf[15]

#define PAkira_parent work.PA.buf[5].p
#define PAkira_list   work.PA.buf[6]

#define PAlockon_color work.PA.buf[5].b
#define PAlockon_list  work.PA.buf[6]

#define PAjyutu_color work.PA.buf[5].b
#define PAjyutu_list  work.PA.buf[7]

#define PAaura_color work.PA.buf[5].b
#define PAaura_list  work.PA.buf[7]

#define PAcrown_list work.PA.buf[12]
#define PAcrown_anim work.PA.buf[21]

#define PAkemuri_step   work.PA.buf[0].fl
#define PAkemuri_life   work.PA.buf[1].fl
#define PAkemuri_growth work.PA.buf[2].fl
#define PAkemuri_frames work.PA.buf[3].p
#define PAkemuri_index  work.PA.buf[4].b[0]
#define PAkemuri_timer  work.PA.buf[4].h[1]

#define PArun_side   work.PA.buf[0].i
#define PArun_frames work.PA.buf[1].i

#define PAafterline_angle work.PA.buf[6].hu[0]
#define PAafterline_count work.PA.buf[7].b[2]
#define PAafterline_model work.PA.buf[8].u

// ===== pl_change =====
#define PLAYER_ACTION(anim, speed, mode, events, next, face_row_1, face_row_2, faces)                     \
    { (unsigned int)anim, speed, mode, 0, (unsigned int)events, (unsigned int)anim##_keys,                \
      (unsigned int)next##_keys, face_row_1, face_row_2, { 0, 0 }, faces }
#define PLAYER_ACTION_LAST(anim, speed, mode, events, face_row_1, face_row_2, faces)                      \
    { (unsigned int)anim, speed, mode, 0, (unsigned int)events, (unsigned int)anim##_keys, 0, face_row_1, \
      face_row_2, { 0, 0 }, faces }

#endif  // MACROS_H
