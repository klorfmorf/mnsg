#ifndef ANIME_H
#define ANIME_H

#include "common.h"
#include "structs.h"

typedef struct NodeSolidWork {
    /* 0x00 */ unsigned char unk_00[20];
    /* 0x14 */ ObjSolid *parent;
} NodeSolidWork;  // size = 0x18

#define NODE_SOLID_WORK(obj) ((NodeSolidWork *)(obj)->work)

typedef struct ProxySolidWork {
    /* 0x00 */ unsigned char unk_00[19];
    /* 0x13 */ unsigned char dlist_index;
} ProxySolidWork;  // size = 0x14

#define PROXY_SOLID_WORK(obj) ((ProxySolidWork *)(obj)->work)

void anime_init_frame(void);
int anime_draw(ObjSolid *solid);
float anime_frame_count(ObjSolid *solid);
void anime_set_default_ambient(unsigned char r, unsigned char g, unsigned char b);
int anime_spawn_parts(void *arg0, ObjSolid *src);
int anime_locate_joint(ObjSolid *out, ObjSolid *solid, int target);
int anime_swap_models(ObjSolid *target_solid, unsigned int model, unsigned int *table);

extern Vp g_anime_default_vp;
extern ObjSolid *g_anime_solid;
extern unsigned int s_anime_ref;
extern unsigned char *s_anime_keys;

#endif  // ANIME_H
