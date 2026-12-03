#include "game_draft.h"

sint32 sf_SYSGameInit(void)
{
    (*SF_DRAFT_PTR(int16_t, 0x80115CB2u)) = 0;
    return 0;
}

sint32 sf_SYSCameraInit(void)
{
    (*SF_DRAFT_PTR(int16_t, 0x80115D7Eu)) = 0;
    return 0;
}

sint32 sf_LevelSetEOLCallback(uint32 callback_)
{
    uint32 callback = (uint32)callback_;
    uint32 previous = (*SF_DRAFT_PTR(uint32, 0x80115CBCu));
    (*SF_DRAFT_PTR(uint32, 0x80115CBCu)) = callback;
    return (sint32)(previous);
}

sint32 sf_LevelSetObjectiveInstructionsCallback(uint32 callback_)
{
    uint32 callback = (uint32)callback_;
    uint32 previous = (*SF_DRAFT_PTR(uint32, 0x80115CC0u));
    (*SF_DRAFT_PTR(uint32, 0x80115CC0u)) = callback;
    return (sint32)(previous);
}

sint32 sf_ObjectSetMovieDoneCallback(uint32 callback_)
{
    uint32 callback = (uint32)callback_;
    uint32 previous = (*SF_DRAFT_PTR(uint32, 0x80115E68u));
    (*SF_DRAFT_PTR(uint32, 0x80115E68u)) = callback;
    return (sint32)(previous);
}

sint32 sf_ObjectSetQuipObjectCallback(uint32 callback_)
{
    uint32 callback = (uint32)callback_;
    uint32 previous = (*SF_DRAFT_PTR(uint32, 0x80115E54u));
    (*SF_DRAFT_PTR(uint32, 0x80115E54u)) = callback;
    return (sint32)(previous);
}

sint32 sf_ObjectSetSpecialObjectCallback(uint32 callback_)
{
    uint32 callback = (uint32)callback_;
    uint32 previous = (*SF_DRAFT_PTR(uint32, 0x80115E58u));
    (*SF_DRAFT_PTR(uint32, 0x80115E58u)) = callback;
    return (sint32)(previous);
}

sint32 sf_ObjectSetSpecialAmbientCallback(uint32 callback_)
{
    uint32 callback = (uint32)callback_;
    uint32 previous = (*SF_DRAFT_PTR(uint32, 0x80115E5Cu));
    (*SF_DRAFT_PTR(uint32, 0x80115E5Cu)) = callback;
    return (sint32)(previous);
}

sint32 sf_SYSMovementInit(void)
{
    (*SF_DRAFT_PTR(int32_t, 0x80115FD4u)) = 0;
    return 0;
}

sint32 sf_NPCDebugGetNoDamageFlag(void)
{
    return (sint32)((*SF_DRAFT_PTR(int32_t, 0x80115FECu)) == 0);
}

sint32 sf_iSndExciteShootCB(void)
{
    (*SF_DRAFT_PTR(uint8_t, 0x801167FCu)) = 0;
    return 0;
}

sint32 sf_SfListPrependUnique(uint32 node_, uint32 head_)
{
    uint32 cursor = *SF_DRAFT_PTR(uint32, head_);
    while (cursor != 0u) {
        if (cursor == node_)
            break;
        cursor = *SF_DRAFT_PTR(uint32, cursor + 16u);
    }
    if (cursor == node_)
        return 0;
    *SF_DRAFT_PTR(uint32, node_ + 16u) = *SF_DRAFT_PTR(uint32, head_);
    *SF_DRAFT_PTR(uint32, head_) = node_;
    return 1;
}

sint32 sf_SfSelectLinkedEntry(uint32 actor_, uint32 mode_)
{
    uint32 state, cursor;
    sint32 mode = (sint32)mode_;
    if (actor_ == 0u)
        return 0;
    state = *SF_DRAFT_PTR(uint32, actor_ + 12u);
    if (state == 0u)
        return 0;
    state = *SF_DRAFT_PTR(uint32, state + 416u);
    if (state == 0u)
        return 0;
    if (mode < 0) {
        sint32 best = 0x7fffffff;
        cursor = *SF_DRAFT_PTR(uint32, state + 56u);
        while (cursor != 0u) {
            sint32 score = (sint32)(*SF_DRAFT_PTR(uint32, cursor + 64u) - *SF_DRAFT_PTR(uint32, cursor + 20u));
            if (score < best) {
                best = score;
                *SF_DRAFT_PTR(uint32, state + 40u) = cursor;
            }
            cursor = *SF_DRAFT_PTR(uint32, cursor + 372u);
        }
    } else if (mode == 0) {
        *SF_DRAFT_PTR(uint32, state + 40u) = 0u;
    } else {
        sint32 ordinal = 1;
        cursor = *SF_DRAFT_PTR(uint32, state + 56u);
        while (ordinal != mode && cursor != 0u) {
            ++ordinal;
            cursor = *SF_DRAFT_PTR(uint32, cursor + 372u);
        }
        *SF_DRAFT_PTR(uint32, state + 40u) = cursor;
    }
    return 0;
}

sint32 sf_MovementGobjUpdateVelocity(sint32 a1, sint8 a2, uint8 a3)
{
    uint32 state = *SF_DRAFT_PTR(uint32, (uint32)a1 + 12u);
    if ((((uint32)(uint8)a2 | (uint32)a3) & 255u) == 0u)
        return 1;
    return SfVelocityStateUpdate((SfVelocityState *)sf_draft_guest_ptr(state), (uint8)a2, a3);
}
