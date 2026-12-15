#include "symbol_addresses.h"
/* Confirmed path s/target.c; function placement uses name-prefix inference.
 * Offset-based names retain uncertainty about the individual IDs/counters. */
#include "game_draft.h"

void sf_TargetClear(uint32 owner)
{
    uint32 target, flags, value;
    FUNCTION_MARKER(0x800334F0u, "SCUS_942.40");
    target = *SF_DRAFT_PTR(uint32, owner + 0x14u);
    *SF_DRAFT_PTR(uint16, target) = 0xffffu;
    *SF_DRAFT_PTR(uint16, target + 0xbcu) = 0xffffu;
    *SF_DRAFT_PTR(uint16, target + 0x5eu) = 0xffffu;
    flags = *SF_DRAFT_PTR(uint32, target + 4u);
    value = *SF_DRAFT_PTR(uint32, target + 0xacu);
    *SF_DRAFT_PTR(uint32, target + 0xd4u) = 0;
    *SF_DRAFT_PTR(uint32, target + 0xb8u) = 0;
    *SF_DRAFT_PTR(uint32, target + 0xc0u) = 0;
    *SF_DRAFT_PTR(uint32, target + 4u) = flags & ~2u;
    *SF_DRAFT_PTR(uint32, target + 0xb0u) = value;
}

/* TargetInitGobj: direct original assertion filename/line ownership of
 * s/target.c; moved unchanged from game_batch26.c.
 * Original function/local/type names remain unknown; C behavior is unverified. */
sint32 TargetInitGobj(sint32 a1, sint32 a2, sint32 a3, uint8 a4)
{
    FUNCTION_MARKER(0x80032784u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    int v5;
    int v8;
    int v9;
    int v10;
    int v11;
    int v12;
    int v13;
    int result;
    v5 = a2;
    if (!a2)
    {
        v5 = sf_EGSMemMalloc(216);
        if (!v5)
            sf_EGSDebugAssert(1, 0, sf_draft_guest_address(SF_DRAFT_PTR(char, 0x80011434u)), 1345);
    }
    *SF_DRAFT_PTR(_DWORD, (a1 + 20)) = v5;
    v8 = 14;
    v9 = v5 + 28;
    do
    {
        *SF_DRAFT_PTR(_WORD, (v9 + 52)) = 0;
        --v8;
        v9 -= 2;
    } while (v8 >= 0);
    *SF_DRAFT_PTR(_DWORD, (v5 + 48)) = sf_draft_guest_address(&SF_DRAFT_PTR(uint16, 0x8010BA1Au)[27 * a3]);
    switch (a3)
    {
        case 1:
            *SF_DRAFT_PTR(_DWORD, (v5 + 8)) = 0x80030DA8u;
            *SF_DRAFT_PTR(_DWORD, (v5 + 12)) = 0x80030EECu;
            *SF_DRAFT_PTR(_DWORD, (v5 + 16)) = 0x80030FA4u;
            *SF_DRAFT_PTR(_DWORD, (v5 + 20)) = 0x8003129Cu;
            *SF_DRAFT_PTR(_DWORD, (v5 + 24)) = 0x80031488u;
        LABEL_12:
            *SF_DRAFT_PTR(_DWORD, (v5 + 28)) = 0;
        LABEL_15:
            v10 = a4;
            goto LABEL_16;
        case 2:
            *SF_DRAFT_PTR(_DWORD, (v5 + 8)) = 0x80030DA8u;
            *SF_DRAFT_PTR(_DWORD, (v5 + 12)) = 0x80030EECu;
            *SF_DRAFT_PTR(_DWORD, (v5 + 16)) = 0x80030FA4u;
            *SF_DRAFT_PTR(_DWORD, (v5 + 20)) = 0x8003129Cu;
            *SF_DRAFT_PTR(_DWORD, (v5 + 24)) = 0x80031488u;
            goto LABEL_12;
        case 3:
            *SF_DRAFT_PTR(_DWORD, (v5 + 8)) = 0x80030DA8u;
            *SF_DRAFT_PTR(_DWORD, (v5 + 12)) = 0x80030FA4u;
            *SF_DRAFT_PTR(_DWORD, (v5 + 16)) = 0x8003129Cu;
            *SF_DRAFT_PTR(_DWORD, (v5 + 20)) = 0x80031488u;
            *SF_DRAFT_PTR(_DWORD, (v5 + 24)) = 0x80031858u;
            goto LABEL_12;
    }
    v10 = a4;
    if (!a3)
    {
        *SF_DRAFT_PTR(_DWORD, (v5 + 8)) = 0;
        goto LABEL_15;
    }
LABEL_16:
    *SF_DRAFT_PTR(_DWORD, (v5 + 172)) = v10;
    *SF_DRAFT_PTR(_DWORD, (v5 + 176)) = v10;
    *SF_DRAFT_PTR(_DWORD, (v5 + 168)) = 0x80000000;
    v11 = *SF_DRAFT_PTR(_DWORD, (v5 + 4));
    v12 = (*SF_DRAFT_PTR(uint32, SF_ADDR_gExeTick));
    *SF_DRAFT_PTR(_WORD, (v5 + 82)) = 0;
    *SF_DRAFT_PTR(_WORD, (v5 + 84)) = 0;
    *SF_DRAFT_PTR(_WORD, (v5 + 86)) = 0;
    *SF_DRAFT_PTR(_DWORD, (v5 + 164)) = 0;
    *SF_DRAFT_PTR(_WORD, (v5 + 96)) = 0;
    *SF_DRAFT_PTR(_WORD, (v5 + 2)) = 0;
    *SF_DRAFT_PTR(_DWORD, (v5 + 212)) = 0;
    *SF_DRAFT_PTR(_DWORD, (v5 + 192)) = 0;
    *SF_DRAFT_PTR(_DWORD, (v5 + 4)) = v11 & 0xFFFFFFF5;
    v13 = *SF_DRAFT_PTR(_DWORD, (v5 + 4));
    result = -1;
    *SF_DRAFT_PTR(_WORD, v5) = -1;
    *SF_DRAFT_PTR(_WORD, (v5 + 188)) = -1;
    *SF_DRAFT_PTR(_WORD, (v5 + 90)) = -1;
    *SF_DRAFT_PTR(_WORD, (v5 + 94)) = -1;
    *SF_DRAFT_PTR(_WORD, (v5 + 92)) = -1;
    *SF_DRAFT_PTR(_DWORD, (v5 + 204)) = v12;
    *SF_DRAFT_PTR(_DWORD, (v5 + 208)) = v12;
    *SF_DRAFT_PTR(_DWORD, (v5 + 4)) = v13 | 1;
    return result;
}
