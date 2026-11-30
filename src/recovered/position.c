#include "sf/recovered.h"

void sub_80019A3C(SfPositionState *state, const SfOffset4 *input, uint8_t vector)
{
    SfOffset4 previous_value, previous_velocity;
    if (!vector) {
        previous_value.word[0] = state->value_00.word[0];
        previous_velocity.word[0] = state->velocity_10.word[0];
        state->value_00.word[0] = input->word[0];
        state->velocity_10.word[0] = (state->value_00.word[0] - previous_value.word[0]) << 12;
        state->acceleration_20.word[0] = state->velocity_10.word[0] - previous_velocity.word[0];
    } else {
#ifdef SF_PS1_MATCHING
        previous_value = state->value_00;
        previous_velocity = state->velocity_10;
        state->value_00 = *input;
#else
        previous_value.word[0] = state->value_00.word[0];
        previous_value.word[1] = state->value_00.word[1];
        previous_value.word[2] = state->value_00.word[2];
        previous_value.word[3] = state->value_00.word[3];
        previous_velocity.word[0] = state->velocity_10.word[0];
        previous_velocity.word[1] = state->velocity_10.word[1];
        previous_velocity.word[2] = state->velocity_10.word[2];
        previous_velocity.word[3] = state->velocity_10.word[3];
        {
            uint32_t x = input->word[0], y = input->word[1];
            uint32_t z = input->word[2], fourth = input->word[3];
            state->value_00.word[0] = x;
            state->value_00.word[1] = y;
            state->value_00.word[2] = z;
            state->value_00.word[3] = fourth;
        }
#endif
        state->velocity_10.word[0] = state->value_00.word[0] - previous_value.word[0];
        state->velocity_10.word[1] = state->value_00.word[1] - previous_value.word[1];
        state->velocity_10.word[2] = state->value_00.word[2] - previous_value.word[2];
        EGSMath_VectorINTtoFIX(state->velocity_10.word, state->velocity_10.word);
        state->acceleration_20.word[0] = state->velocity_10.word[0] - previous_velocity.word[0];
        state->acceleration_20.word[1] = state->velocity_10.word[1] - previous_velocity.word[1];
        state->acceleration_20.word[2] = state->velocity_10.word[2] - previous_velocity.word[2];
    }
}

uint32_t EGSMath_VectorINTtoFIX(const uint32_t *input, uint32_t *output)
{
    output[0] = input[0] << 12;
    output[1] = input[1] << 12;
    output[2] = input[2] << 12;
    return 0;
}
