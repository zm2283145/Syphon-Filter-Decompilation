/* Confirmed original relative path: s/sound.c.
 * Individual entries below have direct compiled assertion ownership.
 * Bodies are authored port drafts; original source text has not survived. */
#include "symbol_addresses.h"
#include "game_draft.h"

/* sub_8006B2D4: direct original assertion filename/line ownership of
 * s/sound.c; moved unchanged from game_batch19.c.
 * Original function/local/type names remain unknown; C behavior is unverified. */
void sub_8006B2D4(sint32 a1, sint32 a2)
{
    char name[32];
    uint32 bundle, data, header, record[3], part, part_name, length;
    uint32 index, spins, prior, bank = 0u, result, count;
    FUNCTION_MARKER(0x8006B2D4u, "SCUS_942.40");
    if (a1 == 0)
        return;
    for (;;)
    {
        while (sf_EGSHogOpen((uint32)a1, a2, sf_draft_guest_address(&bundle)) != 0)
        {
            /* Preserve the original file-open retry */
        }
        data = r_u32(bundle);
        w_u32(SF_DRAFT_GP + 2944u, data + 4u * r_u32(data));
        for (index = 0u; index < 4u; ++index)
            w_u32(0x8011E8ACu - 4u * index, 0u);
        count = (uint32)sf_EGSHogGetBlockCount(bundle);
        if ((sint32)count >= 10)
            sf_EGSDebugAssert(1, 0, 0x80012174u, 449);
        if ((sint32)count <= 0)
            break;
        for (index = 0u; (sint32)index < (sint32)count; ++index)
        {
            sf_EGSHogGetBlock(bundle, (sint32)index, sf_draft_guest_address(&part));
            sf_EGSHogGetBlockName(bundle, (sint32)index, sf_draft_guest_address(&part_name));
            sf_strcpy(sf_draft_guest_address(name), part_name);
            length = (uint8)sf_strlen(sf_draft_guest_address(name));
            name[(sint32)length - 1] = 'H';
            sf_EGSHogGetBlockByName((sint32)r_u32(SF_DRAFT_GP + 948u), (sint32)sf_draft_guest_address(name), sf_draft_guest_address(record));
            if (sf_strcmp(part_name, 0x80116028u) == 0)
                bank = 1u;
            else if (sf_strcmp(part_name, 0x80116030u) == 0)
                bank = 0u;
            else if (sf_strcmp(part_name, 0x80116038u) == 0)
                bank = 2u;
            else if (sf_strcmp(part_name, 0x80012180u) == 0)
                bank = 3u;
            result = (uint32)SoundRegisterVABWhole((sint32)record[0], (sint32)part);
            w_u32(0x8011E8A0u + 4u * bank, result);
            spins = 0u;
            for (;;)
            {
                if (((uint32)sub_800BF02C() << 16) != 0u)
                    break;
                prior = spins++;
                if (prior >= 0x61A8u)
                    break;
            }
            if (spins >= 0x61A8u)
                break;
        }
        if ((sint32)index >= (sint32)count)
            break;
    }
    sf_EGSMemFree((sint32)r_u32(SF_DRAFT_GP + 2944u));
    if (sf_EGSHogGetBlockByName((sint32)r_u32(SF_DRAFT_GP + 948u), 0x80116040u, 0x801167F4u) == 0)
        sf_SoundRegisterMIDI((sint32)r_u32(SF_DRAFT_GP + 2956u));
    header = r_u32(SF_DRAFT_GP + 2944u);
    data = r_u32(header);
    if (data != 0u)
    {
        data = header + 4u * data;
        w_u32(SF_DRAFT_GP + 2952u, data);
        sf_SoundRegisterMIDI((sint32)data);
    }
    else
        w_u32(SF_DRAFT_GP + 2952u, 0u);
    SetupAllLoaded(3u, 5u);
    sf_ReverbOn();
    w_u8(SF_DRAFT_GP + 956u, 1u);
    w_u8(SF_DRAFT_GP + 2964u, 0u);
    w_u32(SF_DRAFT_GP + 2968u, 0u);
    w_u32(SF_DRAFT_GP + 2972u, 0u);
    w_u32(SF_DRAFT_GP + 2976u, 0u);
    w_u32(SF_DRAFT_GP + 2980u, 0xFFFFFFFFu);
    for (index = 0u; index < 10u; ++index)
    {
        w_u32(0x8011E8C8u + 12u * index, 0xFFFFFFFFu);
        w_u32(0x8011E8CCu + 12u * index, 0xFFFFFFFFu);
        w_u32(0x8011E8D0u + 12u * index, 0u);
    }
    sub_8006AFD8();
    sub_800C3814(0, (sint8)r_u8(SF_DRAFT_GP + 952u));
    sub_800C3814(1, (sint8)r_u8(SF_DRAFT_GP + 953u));
    sub_800C3814(2, (sint8)r_u8(SF_DRAFT_GP + 954u));
    sf_SetStereoMode(r_u8(SF_DRAFT_GP + 955u));
    sf_SysSetMusicExciteLevel(1);
    SysSoundResetXARequests();
}
