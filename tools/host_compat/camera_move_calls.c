/* Explicit movement dependency stubs for caller verification. These are never
 * production/PS1 implementations and do not contribute decompilation progress. */
#include "game_draft.h"
#include "sf/recovered.h"

#ifdef SF_MOVE_CONTRACT_TEST
static uint32 results[3], seed, mutation_enabled, event_count;
static uint32 events[4][5];

void sf_test_configure_move_callees(uint32 read_result, uint32 write_result, uint32 other_result, uint32 mutation_seed, uint32 mutate)
{
    results[0] = read_result;
    results[1] = write_result;
    results[2] = other_result;
    seed = mutation_seed;
    mutation_enabled = mutate;
    event_count = 0;
}

uint32 sf_test_move_event_count(void) { return event_count; }
uint32 sf_test_move_event_arg(uint32 index, uint32 field)
{
    return index < event_count && index < 4u && field < 5u ? events[index][field] : 0u;
}

static void record(uint32 kind, uint32 first, uint32 second, uint32 third, uint32 fourth)
{
    if (event_count < 4u) {
        events[event_count][0] = kind;
        events[event_count][1] = first;
        events[event_count][2] = second;
        events[event_count][3] = third;
        events[event_count][4] = fourth;
    }
    ++event_count;
}

static void mutate_words(uint32 value, uint32 auxiliary, uint32 scratch)
{
    if (mutation_enabled != 0u) {
        if (value != 0u)
            *(volatile uint32 *)(uintptr_t)value ^= seed;
        if (auxiliary != 0u)
            *(volatile uint32 *)(uintptr_t)(auxiliary + 4u) += seed;
        if (scratch != 0u) {
            *(volatile uint32 *)(uintptr_t)(scratch + 0x10u) ^= 0x13579bdfu ^ seed;
            *(volatile uint8 *)(uintptr_t)(scratch + 0x2cu) = (uint8)seed;
        }
    }
}

int32_t CameraMoveReadValue(SfOffset4 *value, SfOffset4 *auxiliary, uint32_t word, SfCameraMoveScratch *scratch)
{
    record(1, (uint32)(uintptr_t)value, (uint32)(uintptr_t)auxiliary, word, (uint32)(uintptr_t)scratch);
    mutate_words((uint32)(uintptr_t)value, (uint32)(uintptr_t)auxiliary, (uint32)(uintptr_t)scratch);
    return (int32_t)results[0];
}

int32_t CameraMoveWriteValue(SfOffset4 *value, SfOffset4 *auxiliary, uint32_t word, SfCameraMoveScratch *scratch)
{
    record(2, (uint32)(uintptr_t)value, (uint32)(uintptr_t)auxiliary, word, (uint32)(uintptr_t)scratch);
    mutate_words((uint32)(uintptr_t)value, (uint32)(uintptr_t)auxiliary, (uint32)(uintptr_t)scratch);
    return (int32_t)results[1];
}


int32_t sub_80018C6C(int32_t command, SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
    record(3, (uint32)command, (uint32)(uintptr_t)channel, (uint32)(uintptr_t)scratch, 0);
    mutate_words((uint32)(uintptr_t)channel + 0xcu, 0, (uint32)(uintptr_t)scratch);
    return (int32_t)results[2];
}

sint32 sf_CameraMoveReadValue(uint32 value, sint32 auxiliary, uint32 word, uint32 scratch)
{
    return CameraMoveReadValue((SfOffset4 *)(uintptr_t)value, (SfOffset4 *)(uintptr_t)(uint32)auxiliary, word,
                      (SfCameraMoveScratch *)(uintptr_t)scratch);
}

sint32 sf_CameraMoveWriteValue(uint32 value, uint32 auxiliary, uint32 word, sint32 scratch)
{
    return CameraMoveWriteValue((SfOffset4 *)(uintptr_t)value, (SfOffset4 *)(uintptr_t)auxiliary, word,
                      (SfCameraMoveScratch *)(uintptr_t)(uint32)scratch);
}


sint32 sf_sub_80018C6C(sint32 command, sint32 channel, sint32 scratch)
{
    return sub_80018C6C(command, (SfCameraMoveChannel *)(uintptr_t)(uint32)channel,
                      (SfCameraMoveScratch *)(uintptr_t)(uint32)scratch);
}

#endif
