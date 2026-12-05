#include "sf/main_a_retail.h"

/* StringTakeAmmoMsg: formats item name, ammo kind, plural suffix and the "taken" text (all retail data). */
int32_t StringTakeAmmoMsg(char *output, int16_t count, int16_t item, uint8_t named, uint8_t plural)
{
    extern char *gUseMsgs[];
#ifdef SF_PS1_MATCHING
    extern int sprintf(char *out, const char *format, ...);
#define SF_USE_SPRINTF6(out, format, a, b, c, d) sprintf(out, format, a, b, c, d)
#else
#define SF_USE_SPRINTF6(out, format, a, b, c, d) sf_host_sprintf6(out, format, (uint32_t)(uintptr_t)(a), (uint32_t)(uintptr_t)(b), (uint32_t)(uintptr_t)(c), (uint32_t)(uintptr_t)(d))
#endif
    char *kind = sub_8008B668(item, named, plural);

    return SF_USE_SPRINTF6(output, SfTakeAmmoFormat, gUseMsgs[item], kind,
                           count != 1 ? SfPluralSuffix : SfEmptyString, SfTakenText);
#undef SF_USE_SPRINTF6
}

int32_t StringObjectiveObjectsRemaining2(char *output, const char *format, const char *unit,
                                         int32_t detail, int32_t completed, int32_t total)
{
#ifdef SF_PS1_MATCHING
    extern int sprintf(char *out, const char *format, ...);
#define SF_USE_SPRINTF6(out, format, a, b, c, d) sprintf(out, format, a, b, c, d)
#else
#define SF_USE_SPRINTF6(out, format, a, b, c, d) sf_host_sprintf6(out, format, (uint32_t)(uintptr_t)(a), (uint32_t)(uintptr_t)(b), (uint32_t)(uintptr_t)(c), (uint32_t)(uintptr_t)(d))
#endif
    int32_t remaining = total;

    if (completed != total)
        remaining = total - completed;
    return SF_USE_SPRINTF6(output, format, remaining, remaining == total ? SfEmptyString : unit,
                           remaining != 1 ? SfPluralSuffix : SfEmptyString, detail);
#undef SF_USE_SPRINTF6
}

/* PickupGetData: object record byte +36, else 19/20 from flag bits 0x3000; bit 7 marks the player or flag 0x4000. */
uint8_t PickupGetData(int16_t *pickup)
{
    uint32_t value;
    uint32_t flags;

    value = *((uint8_t *)&gameObjectsInfo[pickup[1]] + 36);
    if (value == 0) {
        flags = *(uint32_t *)((uint8_t *)&gameObjectsInfo[pickup[1]] + 36) & 0x3000;
        if (flags != 0x1000)
            value = flags == 0x2000 ? 20 : 0;
        else
            value = 19;
    }
    if (pickup[1] == gPlayerOffset
            || (*(uint32_t *)((uint8_t *)&gameObjectsInfo[pickup[1]] + 36) & 0x4000))
        value |= 0x80;
    return (uint8_t)value;
}

uint32_t PickupSetDataIDs(uint32_t packed_id, uint16_t *category_id, uint16_t *item_id)
{
    uint8_t item_bits = (uint8_t)packed_id;
    if ((packed_id & 0x80u) != 0)
        *category_id = 1;
    else
        *category_id = 0;
    *item_id = (uint16_t)(item_bits & 0x3fu);
    return item_bits & 0x3fu;
}
