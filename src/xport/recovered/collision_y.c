#include "game_draft.h"

sint32 sf_CollisionNegateYValues(uint32 source, uint32 mode)
{
    return sub_80087FE4((sint32)source, (sint8)mode);
}
