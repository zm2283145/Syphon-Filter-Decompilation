/* main-a: shared inline helper needed by the PS1 matching unit of MovementGobjUpdateVelocity.
 * Partial authored views; SfVelocityResetTemplate is an AUTHORED name for an anonymous .rdata constant. */
#ifndef SF_MAIN_A_INLINE_H
#define SF_MAIN_A_INLINE_H

typedef struct SfVelocityChannel {
    uint8_t opaque_00[32];
    SfOffset4 previous_value_20;
    SfOffset4 previous_delta_30;
    uint8_t opaque_40[32];
    SfOffset4 current_value_60;
    SfOffset4 pending_delta_70;
} SfVelocityChannel;

typedef struct SfVelocityState {
    SfVelocityChannel channel[2];
} SfVelocityState;

typedef struct SfVelocityGobj {
    uint8_t opaque_00[12];
    SfVelocityState *state;
} SfVelocityGobj;

#ifdef SF_PS1_MATCHING
extern SfOffset4 SfVelocityResetTemplate; /* AUTHORED name: anonymous .rdata constant */
#define SF_VELOCITY_RESET_TEMPLATE SfVelocityResetTemplate
#else
void *sf_draft_guest_ptr(uint32_t address);
#define SF_VELOCITY_RESET_TEMPLATE (*(SfOffset4 *)sf_draft_guest_ptr(0x80011F30u))
#endif

static __inline int32_t SfVelocityStateUpdate(SfVelocityState *state, uint32_t first, uint32_t second)
{
    SfOffset4 value;
    SfOffset4 delta;
    SfOffset4 reset = SF_VELOCITY_RESET_TEMPLATE;

    if ((uint8_t)first != 0) {
        value = state->channel[0].current_value_60;
        delta = state->channel[0].pending_delta_70;
        if (delta.word[0] != 0 || delta.word[1] != 0 || delta.word[2] != 0) {
            value.word[0] += delta.word[0];
            value.word[1] += delta.word[1];
            value.word[2] += delta.word[2];
            state->channel[0].current_value_60 = value;
        }
        state->channel[0].previous_value_20 = value;
        state->channel[0].previous_delta_30 = delta;
        state->channel[0].pending_delta_70 = reset;
    }
    if ((uint8_t)second != 0) {
        value = state->channel[1].current_value_60;
        delta = state->channel[1].pending_delta_70;
        if (delta.word[0] != 0 || delta.word[1] != 0 || delta.word[2] != 0) {
            value.word[0] += delta.word[0];
            value.word[1] += delta.word[1];
            value.word[2] += delta.word[2];
            state->channel[1].current_value_60 = value;
        }
        state->channel[1].previous_value_20 = value;
        state->channel[1].previous_delta_30 = delta;
        state->channel[1].pending_delta_70 = reset;
    }
    return 1;
}

#endif
