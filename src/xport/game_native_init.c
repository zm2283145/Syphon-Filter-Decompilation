#include "symbol_addresses.h"
#include "game_draft.h"

void sub_80029E40(void)
{
    FUNCTION_MARKER(0x80029E40u, "SCUS_942.40");
}

sint32 sub_8014D270(uint32 path)
{
    uint32 descriptor[4];
    uint32 descriptor_address;
    uint8 output[48];
    uint32 output_address;
    sint32 count, index, result;
    FUNCTION_MARKER(0x8014D270u, "INIT.DEP.OVL");
    descriptor[0] = SF_DRAFT_PTR(uint8, path)[8] == 'I' ? 0x80160000u : 0x80187B00u;
    descriptor_address = sf_draft_guest_address(descriptor);
    output_address = sf_draft_guest_address(output);
    count = sf_EGSHogGetBlockCount(descriptor_address);
    for (index = 0; index < count; ++index)
    {
        if (sf_EGSHogGetBlock(descriptor_address, index, output_address))
            sf_EGSDebugAssert(1, 0, 0x8014C284u, 840);
        sf_EGSTextureCreate((sint32)output_address);
        sf_EGSTextureLoad((sint32)output_address);
    }
    result = sf_strcmp(path, 0x8014C290u);
    if (!result)
        return (sint32)sub_80039CF4((sint32)descriptor_address);
    result = sf_strcmp(path, 0x8014C2A4u);
    if (!result)
    {
        sf_SetupMultiTextures((sint32)descriptor_address, 5, 0x8010C240u);
        result = sf_SpriteCreateFootFx((sint32)descriptor_address);
        sub_80029E40();
        return result;
    }
    return result;
}

sint32 sub_801539A0(uint8 common)
{
    uint32 index;
    FUNCTION_MARKER(0x801539A0u, "INIT.DEP.OVL");
    if (common)
        return sf_LevelLoadHMD(0x8010AA64u, (sint32)0x80127DC0u, 0);
    for (index = 0u; index < 8u; ++index)
    {
        sint32 stage = r_s16(SF_ADDR_gSysInfo);
        w_u32(0x8013C6B0u + index * 4u, r_u32(0x8010ACC0u + (uint32)stage * 32u + index * 4u));
    }
    return sf_LevelLoadHMD(0x8013C6B0u, (sint32)0x80127DC0u, 150);
}
