#ifndef SF_COLLISION_FACE_Y_H
#define SF_COLLISION_FACE_Y_H

#include "sf/recovered.h"

/* Partial access views, not original declarations or allocation extents. */
typedef struct SfYValue {
    uint16_t unknown_00;
    uint16_t y;
} SfYValue;

#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable: 4200)
#endif
typedef struct SfYFaceList {
    struct SfYFaceList *previous;
    struct SfYFaceList *next;
    int32_t member_count;
    uint8_t *byte_data;
    SfYValue *value;
    uint16_t inline_xyz[3];
    uint16_t flags;
#if defined(SF_PS1_MATCHING)
    SfYValue *members[0];
#else
    SfYValue *members[];
#endif
} SfYFaceList;
#if defined(_MSC_VER)
#pragma warning(pop)
#endif

typedef struct SfYModel {
    uint32_t unknown_00[10];
    SfYFaceList *first;
} SfYModel;

typedef struct SfYSource {
    uint32_t unknown_00[2];
    SfYModel *model;
} SfYSource;

SF_API extern int32_t SfNegatedYCount;
SF_API extern SfYValue *SfNegatedYValues[400];
SF_API void CollisionNegateYValues(SfYSource *source, uint8_t mode);

#endif
