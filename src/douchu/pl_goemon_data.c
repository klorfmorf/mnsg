#include "douchu/pl_goemon_data.h"
#include "common.h"
#include "data/goemon_anim.h"
#include "data/goemon_model.h"

// clang-format off

// <<<<< data >>>>>
PlayerFaceFrame s_pl_goemon_data_face_default[] = {
    { 0x823E, 1 }, { 0, 0 }, { 0x823E, 1 }, { 0, 0 },
    { 0, 0 },
};

PlayerFaceFrame s_pl_goemon_data_face_idle[] = {
    { 0x823F, 1 }, { 0x8240, 3 }, { 0x8241, 5 }, { 0x8240, 7 },
    { 0x823F, 9 }, { 0x8242, 11 }, { 0x8243, 13 }, { 0x8242, 15 },
    { 0x823F, 16 }, { 0xFF, 0 }, { 0x823F, 1 }, { 0x8240, 3 },
    { 0x8241, 5 }, { 0x8240, 7 }, { 0x823F, 9 }, { 0x8242, 11 },
    { 0x8243, 13 }, { 0x8242, 15 }, { 0x823F, 16 }, { 0xFF, 0 },
    { 0, 0 },
};

PlayerFaceFrame s_pl_goemon_data_face_low_health_idle[] = {
    { 0x8244, 2 }, { 0x8245, 5 }, { 0x8246, 8 }, { 0x8247, 11 },
    { 0x8248, 13 }, { 0x8247, 16 }, { 0x8246, 19 }, { 0x8245, 22 },
    { 0x8244, 23 }, { 0xFF, 0 }, { 0x8244, 2 }, { 0x8245, 5 },
    { 0x8246, 8 }, { 0x8247, 11 }, { 0x8248, 13 }, { 0x8247, 16 },
    { 0x8246, 19 }, { 0x8245, 22 }, { 0x8244, 23 }, { 0xFF, 0 },
    { 0, 0 },
};

PlayerFaceFrame s_pl_goemon_data_face_whack[] = {
    { 0x8249, 2 }, { 0xFF, 0 }, { 0x824C, 2 }, { 0xFF, 0 },
    { 0, 0 },
};

PlayerFaceFrame s_pl_goemon_data_face_impatient_idle_end[] = {
    { 0x823E, 26 }, { 0x824A, 34 }, { 0x823E, 43 }, { 0, 0 },
    { 0x823E, 26 }, { 0x824A, 34 }, { 0x823E, 43 }, { 0, 0 },
    { 0, 0 },
};

PlayerFaceFrame s_pl_goemon_data_face_jump[] = {
    { 0x8242, 2 }, { 0xFF, 0 }, { 0x8242, 2 }, { 0xFF, 0 },
    { 0, 0 },
};

PlayerFaceFrame s_pl_goemon_data_face_hurt[] = {
    { 0x824B, 2 }, { 0xFF, 0 }, { 0x824B, 2 }, { 0xFF, 0 },
    { 0, 0 },
};

PlayerFaceFrame s_pl_goemon_data_face_teeter[] = {
    { 0x824A, 2 }, { 0xFF, 0 }, { 0x824A, 2 }, { 0xFF, 0 },
    { 0, 0 },
};

PlayerFaceFrame s_pl_goemon_data_face_look_behind[] = {
    { 0x8240, 2 }, { 0xFF, 0 }, { 0x8240, 2 }, { 0xFF, 0 },
    { 0, 0 },
};

PlayerFaceFrame s_pl_goemon_data_face_call_impact[] = {
    { 0x8243, 2 }, { 0xFF, 0 }, { 0x8243, 2 }, { 0xFF, 0 },
    { 0, 0 },
};

PlayerFaceFrame s_pl_goemon_data_face_talk_slowly[] = {
    { 0x823E, 2 }, { 0xFF, 0 }, { 0x823E, 2 }, { 0xFF, 0 },
    { 0, 0 },
};

PlayerAction g_pl_goemon_data_actions[] = {
    PLAYER_ACTION(g_goemon_anim_idle, 40, 0, 0, g_goemon_anim_low_health_idle, 10, 20, s_pl_goemon_data_face_idle),                                                                      // 0
    PLAYER_ACTION(g_goemon_anim_low_health_idle, 80, 0, g_goemon_model_events_low_health_idle, g_goemon_anim_hot_idle, 10, 20, s_pl_goemon_data_face_low_health_idle),                   // 1
    PLAYER_ACTION(g_goemon_anim_hot_idle, 40, 0, 0, g_goemon_anim_cold_idle, 2, 4, s_pl_goemon_data_face_default),                                                                       // 2
    PLAYER_ACTION(g_goemon_anim_cold_idle, 60, 0, 0, g_goemon_anim_impatient_idle_start, 2, 4, s_pl_goemon_data_face_default),                                                           // 3
    PLAYER_ACTION(g_goemon_anim_impatient_idle_start, 40, 1, g_goemon_model_events_impatient_idle_start, g_goemon_anim_impatient_idle_loop, 2, 4, s_pl_goemon_data_face_whack),          // 4
    PLAYER_ACTION(g_goemon_anim_impatient_idle_loop, 40, 1, g_goemon_model_events_impatient_idle_loop, g_goemon_anim_impatient_idle_end, 2, 4, s_pl_goemon_data_face_whack),             // 5
    PLAYER_ACTION(g_goemon_anim_impatient_idle_end, 80, 1, g_goemon_model_events_impatient_idle_end, g_goemon_anim_tiptoe, 4, 8, s_pl_goemon_data_face_impatient_idle_end),              // 6
    PLAYER_ACTION(g_goemon_anim_impatient_idle_end, 100, 1, 0, g_goemon_anim_tiptoe, 2, 4, s_pl_goemon_data_face_default),                                                               // 7
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 8
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 9
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 10
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 11
    PLAYER_ACTION(g_goemon_anim_tiptoe, 20, 0, g_goemon_model_events_tiptoe, g_goemon_anim_stroll, 2, 4, s_pl_goemon_data_face_jump),                                                    // 12
    PLAYER_ACTION(g_goemon_anim_stroll, 40, 0, g_goemon_model_events_stroll, g_goemon_anim_walk, 2, 4, s_pl_goemon_data_face_default),                                                   // 13
    PLAYER_ACTION(g_goemon_anim_walk, 60, 0, g_goemon_model_events_walk, g_goemon_anim_run, 2, 4, s_pl_goemon_data_face_default),                                                        // 14
    PLAYER_ACTION(g_goemon_anim_run, 140, 0, g_goemon_model_events_run, g_goemon_anim_stop_start, 2, 4, s_pl_goemon_data_face_default),                                                  // 15
    PLAYER_ACTION(g_goemon_anim_stop_start, 100, 1, 0, g_goemon_anim_stop_end, 2, 4, s_pl_goemon_data_face_jump),                                                                        // 16
    PLAYER_ACTION(g_goemon_anim_stop_end, 50, 1, 0, g_goemon_anim_stop_turn_around, 2, 4, s_pl_goemon_data_face_jump),                                                                   // 17
    PLAYER_ACTION(g_goemon_anim_stop_turn_around, 80, 1, 0, g_goemon_anim_lie_down, 2, 4, s_pl_goemon_data_face_jump),                                                                   // 18
    PLAYER_ACTION(g_goemon_anim_lie_down, 80, 1, 0, g_goemon_anim_prone_idle, 2, 4, s_pl_goemon_data_face_default),                                                                      // 19
    PLAYER_ACTION(g_goemon_anim_prone_idle, 40, 0, 0, g_goemon_anim_crawl, 2, 4, s_pl_goemon_data_face_default),                                                                         // 20
    PLAYER_ACTION(g_goemon_anim_crawl, 100, 0, g_goemon_model_events_crawl, g_goemon_anim_prone_stand_up, 2, 4, s_pl_goemon_data_face_default),                                          // 21
    PLAYER_ACTION(g_goemon_anim_prone_stand_up, 100, 1, 0, g_goemon_anim_jump_start, 2, 4, s_pl_goemon_data_face_default),                                                               // 22
    PLAYER_ACTION(g_goemon_anim_jump_start, 400, 1, 0, g_goemon_anim_jump_apex, 2, 4, s_pl_goemon_data_face_jump),                                                                       // 23
    PLAYER_ACTION(g_goemon_anim_jump_start, 400, 1, 0, g_goemon_anim_jump_apex, 2, 4, s_pl_goemon_data_face_default),                                                                    // 24
    PLAYER_ACTION(g_goemon_anim_jump_apex, 100, 1, 0, g_goemon_anim_fall, 2, 4, s_pl_goemon_data_face_jump),                                                                             // 25
    PLAYER_ACTION(g_goemon_anim_fall, 144, 1, 0, g_goemon_anim_hard_landing, 2, 4, s_pl_goemon_data_face_jump),                                                                          // 26
    PLAYER_ACTION(g_goemon_anim_hard_landing, 100, 1, 0, g_goemon_anim_soft_landing, 2, 4, s_pl_goemon_data_face_default),                                                               // 27
    PLAYER_ACTION(g_goemon_anim_soft_landing, 200, 1, 0, g_goemon_anim_hurt_start, 2, 4, s_pl_goemon_data_face_default),                                                                 // 28
    PLAYER_ACTION(g_goemon_anim_hurt_start, 70, 1, 0, g_goemon_anim_hurt_loop, 2, 4, s_pl_goemon_data_face_hurt),                                                                        // 29
    PLAYER_ACTION(g_goemon_anim_hurt_loop, 80, 1, 0, g_goemon_anim_burnt, 2, 4, s_pl_goemon_data_face_hurt),                                                                             // 30
    PLAYER_ACTION(g_goemon_anim_hurt_start, 70, 1, 0, g_goemon_anim_hurt_loop, 2, 4, s_pl_goemon_data_face_hurt),                                                                        // 31
    PLAYER_ACTION(g_goemon_anim_burnt, 100, 1, 0, g_goemon_anim_hurt_swimming, 2, 4, s_pl_goemon_data_face_hurt),                                                                        // 32
    PLAYER_ACTION(g_goemon_anim_burnt, 100, 1, 0, g_goemon_anim_hurt_swimming, 2, 4, s_pl_goemon_data_face_hurt),                                                                        // 33
    PLAYER_ACTION(g_goemon_anim_burnt, 100, 1, 0, g_goemon_anim_hurt_swimming, 2, 4, s_pl_goemon_data_face_hurt),                                                                        // 34
    PLAYER_ACTION(g_goemon_anim_hurt_swimming, 60, 1, 0, g_goemon_anim_knockback_start, 2, 4, s_pl_goemon_data_face_hurt),                                                               // 35
    PLAYER_ACTION(g_goemon_anim_knockback_start, 60, 0, 0, g_goemon_anim_die, 2, 4, s_pl_goemon_data_face_hurt),                                                                         // 36
    PLAYER_ACTION(g_goemon_anim_die, 100, 1, 0, g_goemon_anim_knocked_forward, 2, 4, s_pl_goemon_data_face_hurt),                                                                        // 37
    PLAYER_ACTION(g_goemon_anim_knocked_forward, 140, 0, 0, g_goemon_anim_knocked_back, 2, 4, s_pl_goemon_data_face_hurt),                                                               // 38
    PLAYER_ACTION(g_goemon_anim_knocked_back, 100, 1, 0, g_goemon_anim_knocked_forward_stand_up, 2, 4, s_pl_goemon_data_face_hurt),                                                      // 39
    PLAYER_ACTION(g_goemon_anim_knocked_forward_stand_up, 108, 1, 0, g_goemon_anim_knocked_forward_jump_up, 2, 4, s_pl_goemon_data_face_default),                                        // 40
    PLAYER_ACTION(g_goemon_anim_knocked_forward_jump_up, 108, 1, 0, g_goemon_anim_knockback_stand_up, 2, 4, s_pl_goemon_data_face_default),                                              // 41
    PLAYER_ACTION(g_goemon_anim_knockback_stand_up, 60, 1, 0, g_goemon_anim_knockback_jump_up, 2, 4, s_pl_goemon_data_face_default),                                                     // 42
    PLAYER_ACTION(g_goemon_anim_knockback_jump_up, 60, 1, 0, g_goemon_anim_faint, 2, 4, s_pl_goemon_data_face_default),                                                                  // 43
    PLAYER_ACTION(g_goemon_anim_faint, 40, 1, g_goemon_model_events_faint, g_goemon_anim_faint_swimming, 2, 4, s_pl_goemon_data_face_hurt),                                              // 44
    PLAYER_ACTION(g_goemon_anim_faint, 100, 1, g_goemon_model_events_faint, g_goemon_anim_faint_swimming, 2, 4, s_pl_goemon_data_face_hurt),                                             // 45
    PLAYER_ACTION(g_goemon_anim_faint, 100, 1, g_goemon_model_events_faint, g_goemon_anim_faint_swimming, 2, 4, s_pl_goemon_data_face_hurt),                                             // 46
    PLAYER_ACTION(g_goemon_anim_hurt_swimming, 60, 1, 0, g_goemon_anim_knockback_start, 2, 4, s_pl_goemon_data_face_hurt),                                                               // 47
    PLAYER_ACTION(g_goemon_anim_faint_swimming, 40, 1, 0, g_goemon_anim_slide_kung_fu, 2, 4, s_pl_goemon_data_face_hurt),                                                                // 48
    PLAYER_ACTION(g_goemon_anim_slide_kung_fu, 100, 0, 0, g_goemon_anim_slide_kung_fu_stand_up, 2, 4, s_pl_goemon_data_face_teeter),                                                     // 49
    PLAYER_ACTION(g_goemon_anim_slide_kung_fu_stand_up, 60, 1, 0, g_goemon_anim_slide, 2, 4, s_pl_goemon_data_face_default),                                                             // 50
    PLAYER_ACTION(g_goemon_anim_slide, 100, 0, 0, g_goemon_anim_slide_stand_up, 2, 4, s_pl_goemon_data_face_teeter),                                                                     // 51
    PLAYER_ACTION(g_goemon_anim_slide_stand_up, 140, 1, 0, g_goemon_anim_ladder_climb_up, 2, 4, s_pl_goemon_data_face_default),                                                          // 52
    PLAYER_ACTION(g_goemon_anim_ladder_climb_up, 90, 0, g_goemon_model_events_ladder_climb_up, g_goemon_anim_ladder_climb_off_top, 2, 4, s_pl_goemon_data_face_default),                 // 53
    PLAYER_ACTION(g_goemon_anim_ladder_climb_off_top, 90, 1, g_goemon_model_events_ladder_climb_off_top, g_goemon_anim_ladder_climb_down, 2, 4, s_pl_goemon_data_face_default),          // 54
    PLAYER_ACTION(g_goemon_anim_ladder_climb_down, 90, 0, g_goemon_model_events_ladder_climb_down, g_goemon_anim_ladder_idle, 2, 4, s_pl_goemon_data_face_default),                      // 55
    PLAYER_ACTION(g_goemon_anim_ladder_idle, 40, 0, 0, g_goemon_anim_hang_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 56
    PLAYER_ACTION(g_goemon_anim_idle, 40, 0, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                     // 57
    PLAYER_ACTION(g_goemon_anim_ladder_climb_off_top, -100, 1, 0, g_goemon_anim_ladder_climb_down, 2, 4, s_pl_goemon_data_face_default),                                                 // 58
    PLAYER_ACTION(g_goemon_anim_hang_idle, 60, 0, 0, g_goemon_anim_hang_climb_up, 2, 4, s_pl_goemon_data_face_whack),                                                                    // 59
    PLAYER_ACTION(g_goemon_anim_hang_climb_up, 120, 1, 0, g_goemon_anim_hang_climb_down, 2, 4, s_pl_goemon_data_face_whack),                                                             // 60
    PLAYER_ACTION(g_goemon_anim_hang_climb_down, 120, 1, 0, g_goemon_anim_teeter_front, 2, 4, s_pl_goemon_data_face_default),                                                            // 61
    PLAYER_ACTION(g_goemon_anim_teeter_front, 60, 0, 0, g_goemon_anim_teeter_right, 2, 4, s_pl_goemon_data_face_teeter),                                                                 // 62
    PLAYER_ACTION(g_goemon_anim_teeter_right, 60, 0, 0, g_goemon_anim_teeter_back, 2, 4, s_pl_goemon_data_face_teeter),                                                                  // 63
    PLAYER_ACTION(g_goemon_anim_teeter_back, 60, 0, 0, g_goemon_anim_teeter_left, 2, 4, s_pl_goemon_data_face_teeter),                                                                   // 64
    PLAYER_ACTION(g_goemon_anim_teeter_left, 60, 0, 0, g_goemon_anim_swim_idle, 2, 4, s_pl_goemon_data_face_teeter),                                                                     // 65
    PLAYER_ACTION(g_goemon_anim_swim_idle, 40, 0, 0, g_goemon_anim_swim, 2, 4, s_pl_goemon_data_face_default),                                                                           // 66
    PLAYER_ACTION(g_goemon_anim_swim, 40, 0, g_goemon_model_events_swim, g_goemon_anim_swim_start, 2, 4, s_pl_goemon_data_face_default),                                                 // 67
    PLAYER_ACTION(g_goemon_anim_swim_start, 200, 1, 0, g_goemon_anim_push_start, 2, 4, s_pl_goemon_data_face_default),                                                                   // 68
    PLAYER_ACTION(g_goemon_anim_swim_start, -200, 1, 0, g_goemon_anim_push_start, 2, 4, s_pl_goemon_data_face_default),                                                                  // 69
    PLAYER_ACTION(g_goemon_anim_push_start, 200, 1, 0, g_goemon_anim_push, 2, 4, s_pl_goemon_data_face_default),                                                                         // 70
    PLAYER_ACTION(g_goemon_anim_push, 20, 0, 0, g_goemon_anim_pull_start, 2, 4, s_pl_goemon_data_face_whack),                                                                            // 71
    PLAYER_ACTION(g_goemon_anim_push_start, -200, 1, 0, g_goemon_anim_push, 2, 4, s_pl_goemon_data_face_default),                                                                        // 72
    PLAYER_ACTION(g_goemon_anim_pull_start, 200, 1, 0, g_goemon_anim_pull, 2, 4, s_pl_goemon_data_face_default),                                                                         // 73
    PLAYER_ACTION(g_goemon_anim_pull, 20, 0, 0, g_goemon_anim_push_to_pull, 2, 4, s_pl_goemon_data_face_whack),                                                                          // 74
    PLAYER_ACTION(g_goemon_anim_pull_start, -200, 1, 0, g_goemon_anim_pull, 2, 4, s_pl_goemon_data_face_default),                                                                        // 75
    PLAYER_ACTION(g_goemon_anim_push_to_pull, 200, 1, 0, g_goemon_anim_pick_up, 2, 4, s_pl_goemon_data_face_default),                                                                    // 76
    PLAYER_ACTION(g_goemon_anim_push_to_pull, -200, 1, 0, g_goemon_anim_pick_up, 2, 4, s_pl_goemon_data_face_default),                                                                   // 77
    PLAYER_ACTION(g_goemon_anim_pick_up, 80, 1, 0, g_goemon_anim_pick_up_idle, 2, 4, s_pl_goemon_data_face_whack),                                                                       // 78
    PLAYER_ACTION(g_goemon_anim_pick_up_idle, 40, 0, 0, g_goemon_anim_throw_start, 2, 4, s_pl_goemon_data_face_whack),                                                                   // 79
    PLAYER_ACTION(g_goemon_anim_throw_start, 60, 1, 0, g_goemon_anim_throw_end, 2, 4, s_pl_goemon_data_face_whack),                                                                      // 80
    PLAYER_ACTION(g_goemon_anim_throw_end, 100, 1, 0, g_goemon_anim_carry, 2, 4, s_pl_goemon_data_face_default),                                                                         // 81
    PLAYER_ACTION(g_goemon_anim_carry, 40, 0, g_goemon_model_events_carry, g_goemon_anim_look_up, 2, 4, s_pl_goemon_data_face_whack),                                                    // 82
    PLAYER_ACTION(g_goemon_anim_idle, 40, 0, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                     // 83
    PLAYER_ACTION(g_goemon_anim_idle, 40, 0, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                     // 84
    PLAYER_ACTION(g_goemon_anim_look_up, 40, 0, 0, g_goemon_anim_look_down, 2, 4, s_pl_goemon_data_face_default),                                                                        // 85
    PLAYER_ACTION(g_goemon_anim_idle, 40, 0, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                     // 86
    PLAYER_ACTION(g_goemon_anim_look_down, 40, 0, 0, g_goemon_anim_whack_1, 2, 4, s_pl_goemon_data_face_default),                                                                        // 87
    PLAYER_ACTION(g_goemon_anim_whack_1, 60, 1, g_goemon_model_events_whack_1, g_goemon_anim_whack_2, 2, 4, s_pl_goemon_data_face_whack),                                                // 88
    PLAYER_ACTION(g_goemon_anim_whack_2, 60, 1, g_goemon_model_events_whack_2, g_goemon_anim_whack_3, 2, 4, s_pl_goemon_data_face_whack),                                                // 89
    PLAYER_ACTION(g_goemon_anim_whack_3, 60, 1, g_goemon_model_events_whack_3, g_goemon_anim_whack_1_stop, 2, 4, s_pl_goemon_data_face_whack),                                           // 90
    PLAYER_ACTION(g_goemon_anim_whack_1_stop, 80, 1, 0, g_goemon_anim_whack_2_stop, 2, 4, s_pl_goemon_data_face_whack),                                                                  // 91
    PLAYER_ACTION(g_goemon_anim_whack_2_stop, 80, 1, 0, g_goemon_anim_whack_3_stop, 2, 4, s_pl_goemon_data_face_whack),                                                                  // 92
    PLAYER_ACTION(g_goemon_anim_whack_3_stop, 80, 1, 0, g_goemon_anim_whack_air, 2, 4, s_pl_goemon_data_face_whack),                                                                     // 93
    PLAYER_ACTION(g_goemon_anim_whack_air, 60, 1, g_goemon_model_events_whack_air, g_goemon_anim_whack_prone, 2, 4, s_pl_goemon_data_face_whack),                                        // 94
    PLAYER_ACTION(g_goemon_anim_whack_prone, 70, 1, g_goemon_model_events_whack_prone, g_goemon_anim_level_2_whack_1, 2, 4, s_pl_goemon_data_face_whack),                                // 95
    PLAYER_ACTION(g_goemon_anim_level_2_whack_1, 60, 1, g_goemon_model_events_level_2_whack_1, g_goemon_anim_level_2_whack_2, 2, 4, s_pl_goemon_data_face_whack),                        // 96
    PLAYER_ACTION(g_goemon_anim_level_2_whack_2, 60, 1, g_goemon_model_events_level_2_whack_2, g_goemon_anim_level_2_whack_3, 2, 4, s_pl_goemon_data_face_whack),                        // 97
    PLAYER_ACTION(g_goemon_anim_level_2_whack_3, 60, 1, g_goemon_model_events_level_2_whack_3, g_goemon_anim_level_2_whack_1_stop, 2, 4, s_pl_goemon_data_face_whack),                   // 98
    PLAYER_ACTION(g_goemon_anim_level_2_whack_1_stop, 80, 1, 0, g_goemon_anim_level_2_whack_2_stop, 2, 4, s_pl_goemon_data_face_whack),                                                  // 99
    PLAYER_ACTION(g_goemon_anim_level_2_whack_2_stop, 80, 1, 0, g_goemon_anim_level_2_whack_3_stop, 2, 4, s_pl_goemon_data_face_whack),                                                  // 100
    PLAYER_ACTION(g_goemon_anim_level_2_whack_3_stop, 80, 1, 0, g_goemon_anim_level_2_whack_air, 2, 4, s_pl_goemon_data_face_whack),                                                     // 101
    PLAYER_ACTION(g_goemon_anim_level_2_whack_air, 60, 1, g_goemon_model_events_level_2_whack_air, g_goemon_anim_level_2_whack_prone, 2, 4, s_pl_goemon_data_face_whack),                // 102
    PLAYER_ACTION(g_goemon_anim_level_2_whack_prone, 70, 1, g_goemon_model_events_level_2_whack_prone, g_goemon_anim_level_3_whack_1, 2, 4, s_pl_goemon_data_face_whack),                // 103
    PLAYER_ACTION(g_goemon_anim_level_3_whack_1, 60, 1, g_goemon_model_events_level_3_whack_1, g_goemon_anim_level_3_whack_2, 2, 4, s_pl_goemon_data_face_whack),                        // 104
    PLAYER_ACTION(g_goemon_anim_level_3_whack_2, 60, 1, g_goemon_model_events_level_3_whack_2, g_goemon_anim_level_3_whack_3, 2, 4, s_pl_goemon_data_face_whack),                        // 105
    PLAYER_ACTION(g_goemon_anim_level_3_whack_3, 60, 1, g_goemon_model_events_level_3_whack_3, g_goemon_anim_level_3_whack_1_stop, 2, 4, s_pl_goemon_data_face_whack),                   // 106
    PLAYER_ACTION(g_goemon_anim_level_3_whack_1_stop, 80, 1, 0, g_goemon_anim_level_3_whack_2_stop, 2, 4, s_pl_goemon_data_face_whack),                                                  // 107
    PLAYER_ACTION(g_goemon_anim_level_3_whack_2_stop, 80, 1, 0, g_goemon_anim_level_3_whack_3_stop, 2, 4, s_pl_goemon_data_face_whack),                                                  // 108
    PLAYER_ACTION(g_goemon_anim_level_3_whack_3_stop, 80, 1, 0, g_goemon_anim_level_3_whack_air, 2, 4, s_pl_goemon_data_face_whack),                                                     // 109
    PLAYER_ACTION(g_goemon_anim_level_3_whack_air, 60, 1, g_goemon_model_events_level_3_whack_air, g_goemon_anim_level_3_whack_prone, 2, 4, s_pl_goemon_data_face_whack),                // 110
    PLAYER_ACTION(g_goemon_anim_level_3_whack_prone, 70, 1, g_goemon_model_events_level_3_whack_prone, g_goemon_anim_chain_kiseru_start, 2, 4, s_pl_goemon_data_face_whack),             // 111
    PLAYER_ACTION(g_goemon_anim_chain_kiseru_start, 100, 1, 0, g_goemon_anim_chain_kiseru_reel_out, 2, 4, s_pl_goemon_data_face_whack),                                                  // 112
    PLAYER_ACTION(g_goemon_anim_chain_kiseru_reel_out, 100, 1, 0, g_goemon_anim_chain_kiseru_end, 2, 4, s_pl_goemon_data_face_whack),                                                    // 113
    PLAYER_ACTION(g_goemon_anim_chain_kiseru_end, 80, 1, 0, g_goemon_anim_chain_kiseru_pull_in, 2, 4, s_pl_goemon_data_face_whack),                                                      // 114
    PLAYER_ACTION(g_goemon_anim_chain_kiseru_pull_in, 400, 1, 0, g_goemon_anim_chain_kiseru_stand_up, 2, 4, s_pl_goemon_data_face_look_behind),                                          // 115
    PLAYER_ACTION(g_goemon_anim_chain_kiseru_stand_up, 200, 1, 0, g_goemon_anim_chain_kiseru_start_air, 2, 4, s_pl_goemon_data_face_default),                                            // 116
    PLAYER_ACTION(g_goemon_anim_chain_kiseru_start_air, 200, 1, 0, g_goemon_anim_chain_kiseru_start_prone, 2, 4, s_pl_goemon_data_face_whack),                                           // 117
    PLAYER_ACTION(g_goemon_anim_chain_kiseru_reel_out, 200, 1, 0, g_goemon_anim_chain_kiseru_end, 2, 4, s_pl_goemon_data_face_whack),                                                    // 118
    PLAYER_ACTION(g_goemon_anim_chain_kiseru_start_prone, 100, 1, 0, g_goemon_anim_chain_kiseru_reel_out_prone, 2, 4, s_pl_goemon_data_face_whack),                                      // 119
    PLAYER_ACTION(g_goemon_anim_chain_kiseru_reel_out_prone, 100, 1, 0, g_goemon_anim_chain_kiseru_end_prone, 2, 4, s_pl_goemon_data_face_whack),                                        // 120
    PLAYER_ACTION(g_goemon_anim_chain_kiseru_end_prone, 100, 1, 0, g_goemon_anim_chain_kiseru_pull_in_prone, 2, 4, s_pl_goemon_data_face_whack),                                         // 121
    PLAYER_ACTION(g_goemon_anim_chain_kiseru_pull_in_prone, 200, 1, 0, g_goemon_anim_chain_kiseru_stand_up_prone, 2, 4, s_pl_goemon_data_face_look_behind),                              // 122
    PLAYER_ACTION(g_goemon_anim_chain_kiseru_stand_up_prone, 100, 1, 0, g_goemon_anim_throw_koban, 2, 4, s_pl_goemon_data_face_default),                                                 // 123
    PLAYER_ACTION(g_goemon_anim_throw_koban, 140, 1, 0, g_goemon_anim_throw_koban_air, 2, 4, s_pl_goemon_data_face_whack),                                                               // 124
    PLAYER_ACTION(g_goemon_anim_throw_koban_air, 140, 1, 0, g_goemon_anim_throw_koban_prone, 2, 4, s_pl_goemon_data_face_whack),                                                         // 125
    PLAYER_ACTION(g_goemon_anim_throw_koban_prone, 140, 1, 0, g_goemon_anim_isshoku_sokuhatsu_start, 2, 4, s_pl_goemon_data_face_whack),                                                 // 126
    PLAYER_ACTION(g_goemon_anim_throw_koban, 140, 1, 0, g_goemon_anim_throw_koban_air, 2, 4, s_pl_goemon_data_face_whack),                                                               // 127
    PLAYER_ACTION(g_goemon_anim_throw_koban_air, 140, 1, 0, g_goemon_anim_throw_koban_prone, 2, 4, s_pl_goemon_data_face_whack),                                                         // 128
    PLAYER_ACTION(g_goemon_anim_throw_koban_prone, 140, 1, 0, g_goemon_anim_isshoku_sokuhatsu_start, 2, 4, s_pl_goemon_data_face_whack),                                                 // 129
    PLAYER_ACTION(g_goemon_anim_isshoku_sokuhatsu_start, 40, 1, g_goemon_model_events_isshoku_sokuhatsu_start, g_goemon_anim_isshoku_sokuhatsu_end, 2, 4, s_pl_goemon_data_face_whack),  // 130
    PLAYER_ACTION(g_goemon_anim_isshoku_sokuhatsu_end, 40, 1, 0, g_goemon_anim_look_left_slowly, 2, 4, s_pl_goemon_data_face_whack),                                                     // 131
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 132
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 133
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 134
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 135
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 136
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 137
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 138
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 139
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 140
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 141
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 142
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 143
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 144
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 145
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 146
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 147
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 148
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 149
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 150
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 151
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 152
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 153
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 154
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 155
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 156
    PLAYER_ACTION(g_goemon_anim_idle, 100, 0, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 157
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 158
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 159
    PLAYER_ACTION(g_goemon_anim_idle, 100, 0, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 160
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 161
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 162
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 163
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 164
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 165
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 166
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 167
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 168
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 169
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 170
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 171
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 172
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 173
    PLAYER_ACTION(g_goemon_anim_idle, 100, 0, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 174
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 175
    PLAYER_ACTION(g_goemon_anim_idle, 100, 0, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 176
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 177
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 178
    PLAYER_ACTION(g_goemon_anim_idle, 100, 0, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 179
    PLAYER_ACTION(g_goemon_anim_idle, 100, 0, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 180
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 181
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 182
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 183
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 184
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 185
    PLAYER_ACTION(g_goemon_anim_idle, 100, 0, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 186
    PLAYER_ACTION(g_goemon_anim_idle, 100, 0, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 187
    PLAYER_ACTION(g_goemon_anim_idle, 20, 0, 0, g_goemon_anim_low_health_idle, 10, 20, s_pl_goemon_data_face_idle),                                                                      // 188
    PLAYER_ACTION(g_goemon_anim_run, 70, 0, g_goemon_model_events_run, g_goemon_anim_stop_start, 2, 4, s_pl_goemon_data_face_teeter),                                                    // 189
    PLAYER_ACTION(g_goemon_anim_stop_start, 40, 1, 0, g_goemon_anim_stop_end, 2, 4, s_pl_goemon_data_face_teeter),                                                                       // 190
    PLAYER_ACTION(g_goemon_anim_low_health_idle, 40, 0, 0, g_goemon_anim_hot_idle, 10, 20, s_pl_goemon_data_face_low_health_idle),                                                       // 191
    PLAYER_ACTION(g_goemon_anim_look_left_slowly, 20, 1, 0, g_goemon_anim_talk_angrily, 2, 4, s_pl_goemon_data_face_look_behind),                                                        // 192
    PLAYER_ACTION(g_goemon_anim_look_up, 20, 1, 0, g_goemon_anim_look_down, 10, 20, s_pl_goemon_data_face_idle),                                                                         // 193
    PLAYER_ACTION(g_goemon_anim_talk_angrily, 40, 0, 0, g_goemon_anim_item_get, 2, 4, s_pl_goemon_data_face_whack),                                                                      // 194
    PLAYER_ACTION(g_goemon_anim_look_up, 20, 0, 0, g_goemon_anim_look_down, 2, 4, s_pl_goemon_data_face_look_behind),                                                                    // 195
    PLAYER_ACTION(g_goemon_anim_idle, 40, 0, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                     // 196
    PLAYER_ACTION(g_goemon_anim_pick_up, 80, 1, 0, g_goemon_anim_pick_up_idle, 2, 4, s_pl_goemon_data_face_default),                                                                     // 197
    PLAYER_ACTION(g_goemon_anim_pick_up_idle, 40, 0, 0, g_goemon_anim_throw_start, 2, 4, s_pl_goemon_data_face_default),                                                                 // 198
    PLAYER_ACTION(g_goemon_anim_throw_start, 60, 1, 0, g_goemon_anim_throw_end, 2, 4, s_pl_goemon_data_face_default),                                                                    // 199
    PLAYER_ACTION(g_goemon_anim_throw_end, 100, 1, 0, g_goemon_anim_carry, 2, 4, s_pl_goemon_data_face_default),                                                                         // 200
    PLAYER_ACTION(g_goemon_anim_idle, 100, 0, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 201
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 202
    PLAYER_ACTION(g_goemon_anim_idle, 100, 0, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 203
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 204
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 205
    PLAYER_ACTION(g_goemon_anim_item_get, 40, 1, g_goemon_model_events_item_get, g_goemon_anim_call_impact, 2, 4, s_pl_goemon_data_face_whack),                                          // 206
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 207
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 208
    PLAYER_ACTION(g_goemon_anim_idle, 100, 1, 0, g_goemon_anim_low_health_idle, 2, 4, s_pl_goemon_data_face_default),                                                                    // 209
    PLAYER_ACTION(g_goemon_anim_call_impact, 100, 1, 0, g_goemon_anim_weird_idle, 2, 4, s_pl_goemon_data_face_call_impact),                                                              // 210
    PLAYER_ACTION(g_goemon_anim_weird_idle, 100, 0, 0, g_goemon_anim_pump_muscles, 2, 4, s_pl_goemon_data_face_default),                                                                 // 211
    PLAYER_ACTION(g_goemon_anim_pump_muscles, 100, 0, 0, g_goemon_anim_gasp, 2, 4, s_pl_goemon_data_face_default),                                                                       // 212
    PLAYER_ACTION(g_goemon_anim_gasp, 100, 1, 0, g_goemon_anim_sad, 2, 4, s_pl_goemon_data_face_default),                                                                                // 213
    PLAYER_ACTION(g_goemon_anim_sad, 100, 1, 0, g_goemon_anim_sit, 2, 4, s_pl_goemon_data_face_default),                                                                                 // 214
    PLAYER_ACTION(g_goemon_anim_pick_up, 20, 1, 0, g_goemon_anim_pick_up_idle, 2, 4, s_pl_goemon_data_face_default),                                                                     // 215
    PLAYER_ACTION(g_goemon_anim_jump_start, 138, 1, 0, g_goemon_anim_jump_apex, 2, 4, s_pl_goemon_data_face_default),                                                                    // 216
    PLAYER_ACTION(g_goemon_anim_jump_start, 100, 1, 0, g_goemon_anim_jump_apex, 2, 4, s_pl_goemon_data_face_default),                                                                    // 217
    PLAYER_ACTION(g_goemon_anim_fall, 144, 1, 0, g_goemon_anim_hard_landing, 2, 4, s_pl_goemon_data_face_default),                                                                       // 218
    PLAYER_ACTION(g_goemon_anim_sit, 200, 1, 0, g_goemon_anim_talk_slowly, 2, 4, s_pl_goemon_data_face_default),                                                                         // 219
    PLAYER_ACTION(g_goemon_anim_faint, 40, 1, 0, g_goemon_anim_faint_swimming, 2, 4, s_pl_goemon_data_face_hurt),                                                                        // 220
    PLAYER_ACTION(g_goemon_anim_run, 140, 0, g_goemon_model_events_run, g_goemon_anim_stop_start, 2, 4, s_pl_goemon_data_face_default),                                                  // 221
    PLAYER_ACTION(g_goemon_anim_burnt, 100, 1, 0, g_goemon_anim_hurt_swimming, 2, 4, s_pl_goemon_data_face_hurt),                                                                        // 222
    PLAYER_ACTION(g_goemon_anim_talk_slowly, 20, 0, 0, g_goemon_anim_yes, 2, 4, s_pl_goemon_data_face_talk_slowly),                                                                      // 223
    PLAYER_ACTION(g_goemon_anim_yes, 10, 1, 0, g_goemon_anim_look_behind, 2, 4, s_pl_goemon_data_face_default),                                                                          // 224
    PLAYER_ACTION(g_goemon_anim_look_behind, 20, 1, 0, g_goemon_anim_talk_proudly, 2, 4, s_pl_goemon_data_face_look_behind),                                                             // 225
    PLAYER_ACTION(g_goemon_anim_run, 60, 0, 0, g_goemon_anim_stop_start, 2, 4, s_pl_goemon_data_face_talk_slowly),                                                                       // 226
    PLAYER_ACTION(g_goemon_anim_stop_start, 20, 1, 0, g_goemon_anim_stop_end, 2, 4, s_pl_goemon_data_face_default),                                                                      // 227
    PLAYER_ACTION(g_goemon_anim_talk_proudly, 20, 1, 0, g_goemon_anim_panic_run_start, 2, 4, s_pl_goemon_data_face_default),                                                             // 228
    PLAYER_ACTION(g_goemon_anim_panic_run_start, 10, 1, 0, g_goemon_anim_panic_run, 2, 4, s_pl_goemon_data_face_default),                                                                // 229
    PLAYER_ACTION_LAST(g_goemon_anim_panic_run, 20, 0, 0, 2, 4, s_pl_goemon_data_face_default),                                                                                          // 230
    PLAYER_ACTION(g_goemon_anim_gasp, 100, 1, 0, g_goemon_anim_sad, 2, 4, s_pl_goemon_data_face_teeter),                                                                                 // 231
};
// clang-format on
