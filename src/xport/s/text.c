#include "symbol_addresses.h"
/* Confirmed path s/text.c; this function's placement uses name-prefix inference.
 * Function identity and behavior are checked separately against game code. */
#include "game_draft.h"

sint32 sf_TextComputeChecksum(uint32 text)
{
    uint32 checksum = 0;
    uint32 character;
    FUNCTION_MARKER(0x800865BCu, "SCUS_942.40");
    character = *SF_DRAFT_PTR(uint8, text);
    while (character != 0u) {
        checksum = character + checksum;
        ++text;
        character = *SF_DRAFT_PTR(uint8, text);
    }
    return (uint8)checksum;
}

/* sub_80085EB0: direct original assertion filename/line ownership of
 * s/text.c; moved unchanged from game_native_untranslated.c.
 * Original function/local/type names remain unknown; C behavior is unverified. */
sint32 sub_80085EB0(uint16 a1, uint32 a2, sint32 a3, sint32 a4)
{
    uint32 node, object, flags;
    uint16 bounds[2] = {0u, 300u}, item;
    FUNCTION_MARKER(0x80085EB0u, "SCUS_942.40");
    node = r_u32(SF_DRAFT_GP + 1136u);
    while (node)
    {
        object = r_u32(node);
        if (r_u8(object + 20u) & 2u)
        {
            if (r_u16(object + 22u) == a1)
                return 65535;
            bounds[0] = (uint16)(bounds[0] + 1u);
        }
        node = r_u32(node + 8u);
    }
    if ((sint16)bounds[0] >= 5)
        sf_EGSDebugAssert(1, 0u, 0x800124ECu, 2087);
    bounds[0] = 0u;
    item = (uint16)sub_8008507C(0, a2, a3, a4, sf_draft_guest_address(bounds), sf_draft_guest_address(bounds + 1));
    if (item == 65535u)
        return item;
    object = sub_80083584(item);
    TextExpirePersistentStrings();
    sf_EGSListAdd(0x801160D8u, (sint32)object);
    flags = r_u8(object + 20u);
    w_u8(object + 20u, (flags & 127u) | 2u);
    TextAlignStringLines((sint32)object);
    w_u16(object + 22u, a1);
    w_u8(object + 16u, 224u);
    w_u8(object + 17u, 224u);
    w_u8(object + 18u, 224u);
    return item;
}

/* The US lookup helper has an authored name. SIPHON.MAP names TextStringMakeNoise. */
uint32 sf_SfTextLookupStringHandle(uint16 handle)
{
    uint32 slot = (uint8)handle;
    uint32 record = 0x80120a98u + 28u * slot;
    if ((uint32)(handle >> 8) != *SF_DRAFT_PTR(uint8, record + 21u))
        return 0;
    return slot < 40u ? record : 0;
}

uint32 sf_TextStringMakeNoise(uint16 handle, uint8 enabled)
{
#ifdef SF_PROTOTYPE_19981111
    uint32 slot = (uint8)handle;
    uint32 record = slot < 50u ? 0x80120be0u + 28u * slot : 0u;
#else
    uint32 record = sf_SfTextLookupStringHandle(handle);
#endif
    if (record) {
        uint8 flags = *SF_DRAFT_PTR(uint8, record + 20u);
        if (enabled)
            flags |= 4u;
        else
            flags &= 0xfbu;
        *SF_DRAFT_PTR(uint8, record + 20u) = flags;
        return flags;
    }
    return enabled;
}

uint32 sf_TextSetStringSpeed(uint16 handle, uint16 speed)
{
#ifdef SF_PROTOTYPE_19981111
    uint32 slot = (uint8)handle;
    uint32 record = slot < 50u ? 0x80120be0u + 28u * slot : 0u;
#else
    uint32 record = sf_SfTextLookupStringHandle(handle);
#endif
    uint32 previous = 0;
    if (record) {
        previous = *SF_DRAFT_PTR(uint16, record + 22u);
        *SF_DRAFT_PTR(uint16, record + 22u) = speed;
    }
    return previous;
}

uint32 sf_TextStringLength(uint16 handle, sint32 include_chain)
{
#ifdef SF_PROTOTYPE_19981111
    uint32 slot = (uint8)handle;
    uint32 record = slot < 50u ? 0x80120be0u + 28u * slot : 0u;
#else
    uint32 record = sf_SfTextLookupStringHandle(handle);
#endif
    uint32 length = 0;
    if (include_chain) {
        while (record) {
            length += *SF_DRAFT_PTR(uint16, record + 12u);
            record = *SF_DRAFT_PTR(uint32, record + 24u);
        }
    } else {
#ifdef SF_PROTOTYPE_19981111
        if (!record)
            record = 0x80000000u;
#endif
        if (record)
            length = *SF_DRAFT_PTR(uint16, record + 12u);
    }
    return length;
}
