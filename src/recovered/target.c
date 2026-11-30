#include "sf/recovered.h"

void TargetClear(const SfTargetOwner *owner)
{
    SfTargetState *target = (SfTargetState *)(uintptr_t)owner->target_state;
    uint32_t flags, value;
    target->id_00 = -1;
    target->id_bc = -1;
    target->id_5e = -1;
    flags = target->flags;
    value = target->value_ac;
    target->counter_d4 = 0;
    target->counter_b8 = 0;
    target->counter_c0 = 0;
    target->flags = flags & ~2u;
    target->saved_value_b0 = value;
}
