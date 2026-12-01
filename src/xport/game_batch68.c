#include "symbol_addresses.h"
#include "game_draft.h"

sint32 sf_FindMIDIByID(sint16 sequence_id)
{
    sint32 index;
    FUNCTION_MARKER(0x800C302Cu, "SCUS_942.40");
    for (index = 0; index < 6; ++index)
    {
        uint32 record = SF_UPSTREAM_R32(SF_UPSTREAM_MIDI_DESCRIPTORS_ADDR + 4u * (uint32)index);
        if (SF_UPSTREAM_RS16(record + 12u) == sequence_id)
            return index;
    }
    return -1;
}

uint32 sf_native_clear_sequence(uint32 initial_result)
{
    uint32 sequence = *SF_DRAFT_PTR(uint32, SF_ADDR_gPlayingMIDIUnderscore);
    uint32 result = initial_result;
    uint32 table_slot;
    sint32 index = 0;
    sint32 count, sequence_index;
    uint32 record;
    FUNCTION_MARKER(0x800C0C74u, "SCUS_942.40");
    if (!sequence)
        return result;
    record = sequence + 24u * (uint32)*SF_DRAFT_PTR(sint16, SF_ADDR_gUnderscoreID);
    if (*SF_DRAFT_PTR(sint8, record + 4) == -1)
        return 0xFFFFFFFFu;
    table_slot = SF_ADDR_gMIDIDesc + 4u * (uint32)sf_FindMIDIByID(*SF_DRAFT_PTR(uint8, record + 3));
    count = *SF_DRAFT_PTR(sint16, *SF_DRAFT_PTR(uint32, table_slot) + 6);
    result = (uint32)count;
    if (count > 0)
    {
        do
        {
            sequence_index = *SF_DRAFT_PTR(sint16, SF_ADDR_gUnderscoreID);
            sequence = *SF_DRAFT_PTR(uint32, SF_ADDR_gPlayingMIDIUnderscore);
            record = sequence + 24u * (uint32)sequence_index;
            sf_SsSepStop(*SF_DRAFT_PTR(uint8, record + 3), (sint16)index);
            count = *SF_DRAFT_PTR(sint16, *SF_DRAFT_PTR(uint32, table_slot) + 6);
            ++index;
            result = (uint32)(index < count);
        } while (result);
    }
    *SF_DRAFT_PTR(uint32, SF_ADDR_gPlayingMIDIUnderscore) = 0;
    return result;
}

void sf_StopMusicUnderscore(void)
{
    (void)sf_native_clear_sequence(0);
}

void sub_8005FCC8(void)
{
    FUNCTION_MARKER(0x8005FCC8u, "SCUS_942.40");
}
