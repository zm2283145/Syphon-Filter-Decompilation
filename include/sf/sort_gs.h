#ifndef SF_SORT_GS_H
#define SF_SORT_GS_H

/* Retail layouts read by the US object sorter sub_800CDE88 (SortGs, egsdisp.c). Only the fields the sorter
 * touches are named; the rest are padding. They are authored views, not the original declarations, and
 * live here because the sorter's parameters use them. PS1 matching builds only. */
#ifdef SF_PS1_MATCHING
typedef struct {
    int16_t m[3][3];
    int16_t pad;
    uint32_t t[3];
} SgMatrix;
typedef struct { SgMatrix matrix; SfAddress node; } SgFrame;

typedef struct {
    int32_t vx, vy, vz, pad;
} SgVector;

typedef struct {
    int16_t pad[2];
    uint16_t r, g, b;
} SgLightColour;

typedef struct SgModel {
    uint8_t pad[32];
    void *tmd;
    void *altTmd;
    uint32_t flags;
} SgModel;

typedef struct SgAnim {
    int32_t object;
    struct SgAnim *owner;
    uint8_t flags8;
    uint8_t attr;
    uint8_t flags10;
    uint8_t flags11;
    SgFrame *frame;
    SgModel *model;
    int16_t pad20;
    int16_t bias;
    union {
        struct SgAnim *attached;
        int32_t colour;
    } u;
    SgLightColour *light;
} SgAnim;

typedef struct SgNode {
    SgAnim *anim;
    int32_t pad;
    struct SgNode *next;
} SgNode;

typedef struct {
    SgMatrix *frame;
    uint16_t pad4;
    uint16_t flags;
    uint8_t pad8;
    uint8_t index;
    uint8_t pad10[130];
    SgNode *anims;
} SgCamera;

typedef struct {
    int32_t x, y, z;
    union {
        int16_t angle;
        uint32_t info;
    } u;
} SgFlatLight;

typedef struct {
    int32_t pad;
    int32_t org;
    int32_t pad8[3];
} SgOt;
#endif
#endif
