#include "sf/main_a_retail.h"

/* SYSGameInit: retail 0x80016A58, 12 bytes; prototype 0x80016550 (SIPHON.MAP). */
void SYSGameInit(void)
{
    gMoveRequestCount = 0;
}

/* SYSCameraInit: retail 0x80018008, 12 bytes; prototype 0x80017C48 (SIPHON.MAP). */
void SYSCameraInit(void)
{
    SfCameraInitHalfword = 0;
}

/* LevelSetEOLCallback: retail 0x8001745C, 16 bytes; prototype 0x800171B8 (SIPHON.MAP). */
SfCallback LevelSetEOLCallback(SfCallback callback)
{
    SfCallback previous = SfLevelEOLCallback;
    SfLevelEOLCallback = callback;
    return previous;
}

/* LevelSetObjectiveInstructionsCallback: retail 0x8001746C, 16 bytes; prototype 0x800171C8 (SIPHON.MAP). */
SfCallback LevelSetObjectiveInstructionsCallback(SfCallback callback)
{
    SfCallback previous = SfLevelObjectiveInstructionsCallback;
    SfLevelObjectiveInstructionsCallback = callback;
    return previous;
}

/* ObjectSetMovieDoneCallback: retail 0x8002A3F4, 16 bytes; prototype 0x8002B428 (SIPHON.MAP). */
SfCallback ObjectSetMovieDoneCallback(SfCallback callback)
{
    SfCallback previous = gObjectMovieDoneCallback;
    gObjectMovieDoneCallback = callback;
    return previous;
}

/* ObjectSetQuipObjectCallback: retail 0x8002D2C8, 16 bytes; prototype 0x8002C7FC (SIPHON.MAP). */
SfCallback ObjectSetQuipObjectCallback(SfCallback callback)
{
    SfCallback previous = SfObjectQuipObjectCallback;
    SfObjectQuipObjectCallback = callback;
    return previous;
}

/* ObjectSetSpecialObjectCallback: retail 0x8002D2D8, 16 bytes; prototype 0x8002C80C (SIPHON.MAP). */
SfCallback ObjectSetSpecialObjectCallback(SfCallback callback)
{
    SfCallback previous = SfObjectSpecialObjectCallback;
    SfObjectSpecialObjectCallback = callback;
    return previous;
}

/* ObjectSetSpecialAmbientCallback: retail 0x8002D2E8, 16 bytes; prototype 0x8002C81C (SIPHON.MAP). */
SfCallback ObjectSetSpecialAmbientCallback(SfCallback callback)
{
    SfCallback previous = SfObjectSpecialAmbientCallback;
    SfObjectSpecialAmbientCallback = callback;
    return previous;
}

/* SYSMovementInit: retail 0x800489EC, 12 bytes; prototype 0x8004954C (SIPHON.MAP). */
void SYSMovementInit(void)
{
    SfMovementInitWord = 0;
}

/* NPCDebugGetNoDamageFlag: retail 0x8005A688, 12 bytes; prototype 0x8005B914 (SIPHON.MAP). */
int32_t NPCDebugGetNoDamageFlag(void)
{
    return SfNpcDebugNoDamageFlag == 0;
}

/* iSndExciteShootCB: retail 0x8006D37C, 12 bytes; prototype 0x8006B630 (SIPHON.MAP). */
void iSndExciteShootCB(void)
{
    SfSoundExciteShootByte = 0;
}

/* SfListPrependUnique: retail 0x80073B28, 80 bytes; no prototype map counterpart (authored name). */
int32_t SfListPrependUnique(SfListNode20 * node, SfListNode20 ** head)
{
    SfListNode20 *cursor = *head;
    while (cursor != 0) {
        if (cursor == node)
            break;
        cursor = cursor->next;
    }
    if (cursor == node)
        return 0;
    node->next = *head;
    *head = node;
    return 1;
}

/* SfSelectLinkedEntry: retail 0x8006DA20, 192 bytes; no prototype map counterpart (authored name). */
void SfSelectLinkedEntry(const SfSelectActor * actor, int32_t mode)
{
    SfSelectControl *control;
    SfSelectState *state;
    SfSelectEntry *cursor;
    if (actor == 0)
        return;
    control = actor->control;
    if (control == 0)
        return;
    state = control->selection;
    if (state == 0)
        return;
    if (mode < 0) {
        int32_t best = 0x7fffffff;
        cursor = state->head;
        while (cursor != 0) {
            int32_t score = (int32_t)(cursor->current_40 - cursor->previous_14);
            if (score < best) {
                best = score;
                state->selected = cursor;
            }
            cursor = cursor->next;
        }
    } else if (mode == 0) {
        state->selected = 0;
    } else {
        int32_t ordinal = 1;
        cursor = state->head;
        while (ordinal != mode && cursor != 0) {
            ++ordinal;
            cursor = cursor->next;
        }
        state->selected = cursor;
    }
}

/* MovementGobjUpdateVelocity: retail 0x800493F0, 672 bytes; prototype 0x80049F3C (SIPHON.MAP). */
int32_t MovementGobjUpdateVelocity(const SfVelocityGobj * gobj, uint32_t first, uint32_t second)
{
    return SfVelocityStateUpdate(gobj->state, first, second);
}
