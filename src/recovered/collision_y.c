#include "sf/collision_face_y.h"

void CollisionNegateYValues(SfYSource *source, uint8_t mode)
{
    SfYFaceList *node = source->model->first;
    int32_t i, j;

    if (mode == 1) {
        int32_t count = SfNegatedYCount;

        for (i = 0; i < count; ++i)
            SfNegatedYValues[i]->y = (uint16_t)-SfNegatedYValues[i]->y;
        SfNegatedYCount = 0;
        while (node) {
            node->value->y = (uint16_t)-node->value->y;
            node = node->next;
        }
        return;
    }

    while (node) {
        int32_t count = node->member_count;

        for (i = 0; i < count; ++i) {
            SfYValue *value = node->members[i];

            for (j = 0; j < SfNegatedYCount; ++j) {
                if (SfNegatedYValues[j] == value)
                    break;
            }
            if (j >= SfNegatedYCount) {
                int32_t slot = SfNegatedYCount;

                if (slot >= 400)
                    return;
                SfNegatedYCount = slot + 1;
                value->y = (uint16_t)-value->y;
                SfNegatedYValues[slot] = value;
            }
        }
        node->value->y = (uint16_t)-node->value->y;
        node = node->next;
    }
}
