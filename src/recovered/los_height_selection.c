#include "sf/recovered.h"

#ifdef SF_PS1_MATCHING
/* US retail 0x80076380: select a sort adjustment from nearby LOS hit heights. */
int32_t sub_80076380(uint8_t *animation)
{
    typedef struct Collider {
        uint8_t fields[20];
        uint16_t key;
    } Collider;
    typedef struct Hit {
        int32_t unknown, height, kind, pad[2], distance;
        uint8_t extra[48];
        const Collider *collider;
    } Hit;
    typedef struct ObjectState {
        int16_t pending, id;
        uint8_t fields[30];
        uint8_t type;
    } ObjectState;
    typedef struct ObjectInfo {
        int32_t model;
        uint8_t fields[48];
        const ObjectState *state;
        uint8_t extra[20];
    } ObjectInfo;
    typedef struct ObjectModel {
        int16_t type;
        uint8_t fields[18];
    } ObjectModel;
    extern int16_t endpoint __asm__("losEndPointZ");
    extern uint32_t sortedCount __asm__("losSortedCount");
    extern const Hit *sorted[] __asm__("losHitsSorted");
    extern const ObjectInfo *objects __asm__("gameObjectsInfo");
    extern const ObjectModel *models __asm__("gameObjectsModelInfo");
    int32_t below = -1, above = -1;
    int16_t low = 0, high = 0;
    uint32_t i;
    int32_t center = endpoint - 16;

    (void)animation;
    for (i = 0; i < sortedCount; ++i) {
        const Hit *hit = sorted[i];
        int32_t height = hit->height;
        if (center < height) {
            if (hit->distance < 500) {
                above = height;
                break;
            }
        } else if (height < center) {
            uint8_t usable = 1;
            if (hit->kind == 1) {
                const ObjectState *state = objects[hit->collider->key & 1023].state;
                int32_t id = state->id;
                int32_t type = id == 666 ? 666 : models[objects[id].model].type;
                int32_t kind = state->type;
                usable = 0;
                if (type == 44 || type == 98 || type == 56 ||
                    type == 30 || type == 108 || type == 32 || kind == 9) {
                    usable = 1;
                }
            }
            if (usable) {
                below = hit->height;
            }
        }
    }
    if (below >= 0 && center - below < 500) {
        low = below;
    }
    if (above >= 0 && above - center < 500) {
        high = above;
    }
    if (high != 0 && low != 0) {
        int32_t gap = high - low;
        int32_t shift, top, bottom, difference;
        uint8_t ascending;
        int32_t step, result;
        if (gap < 90) {
            return 0;
        }
        if (gap >= 150) {
            shift = 2;
            if (gap >= 500) {
                shift = gap < 800;
            }
        } else {
            shift = 3;
        }
        top = high - center;
        bottom = center - low;
        ascending = bottom < top;
        step = 16 >> shift;
        difference = top - bottom;
        if (difference >= 0 ? difference < 10 : bottom - top < 10) {
            return 0;
        }
        if (shift == 3 && !ascending) {
            return -3;
        }
        result = step;
        if (!ascending) {
            result = -result;
        }
        return result;
    }
    if (low != 0 && center - low < 125) {
        return 16;
    }
    return -16;
}
#endif
