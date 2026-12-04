/* Confirmed original relative path: s/system.c.
 * Individual entries below have direct compiled assertion ownership.
 * Bodies are authored port drafts; original source text has not survived. */
#include "symbol_addresses.h"
#include "game_draft.h"

/* sub_80016020 (= SysStatePush, matched byte-exact in src/recovered/main_a_retail.c;
 * this host draft only serves the xport callers): direct original assertion filename/line ownership of
 * s/system.c; moved unchanged from game_batch32.c.
 * Original function/local/type names remain unknown; C behavior is unverified. */
void sub_80016020(uint32 a1)
{
    FUNCTION_MARKER(0x80016020u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    int v3;
    if (*SF_DRAFT_PTR(int, (SF_DRAFT_GP + 12)) >= 10)
        sf_EGSDebugAssert(1, 0, sf_draft_guest_address(SF_DRAFT_PTR(char, 0x8001009Cu)), 1530);
    v3 = *SF_DRAFT_PTR(_DWORD, (SF_DRAFT_GP + 12)) + 1;
    *SF_DRAFT_PTR(_DWORD, (SF_DRAFT_GP + 12)) = v3;
    SF_DRAFT_PTR(uint32, 0x80102AA4u)[v3] = a1;
    sub_80015E80(a1, 1);
}

/* sub_80016094 (= SysStatePop, matched byte-exact in src/recovered/main_a_retail.c;
 * this host draft only serves the xport callers): direct original assertion filename/line ownership of
 * s/system.c; moved unchanged from game_batch34.c.
 * Original function/local/type names remain unknown; C behavior is unverified. */
void sub_80016094(void)
{
    FUNCTION_MARKER(0x80016094u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */

    int v1;
    unsigned int v2;

    if (*SF_DRAFT_PTR(int, (SF_DRAFT_GP + 12)) <= 0)
        sf_EGSDebugAssert(1, 0, 0x8001009Cu, 1547);
    v1 = *SF_DRAFT_PTR(_DWORD, (SF_DRAFT_GP + 12)) - 1;
    v2 = SF_DRAFT_PTR(uint32, 0x80102AA4u)[v1];
    *SF_DRAFT_PTR(_DWORD, (SF_DRAFT_GP + 12)) = v1;
    sub_80015E80(v2, 0);
}

/* sub_80016834: direct original assertion filename/line ownership of
 * s/system.c; moved unchanged from game_batch45.c.
 * Original function/local/type names remain unknown; C behavior is unverified. */
void sub_80016834(sint32 a1, sint32 a2, sint32 a3)
{
    FUNCTION_MARKER(0x80016834u, "SCUS_942.40");
    int v3 = SF_DRAFT_GP;
    int v5;
    _DWORD *v8;
    int v9;
    int *v10;
    int *v11;
    BOOL v12;

    v5 = *SF_DRAFT_PTR(_DWORD, (v3 + 3368));
    if (v5)
    {
        while (1)
        {
            v8 = SF_DRAFT_PTR(_DWORD, r_u32(v5));
            if (*SF_DRAFT_PTR(_DWORD, r_u32(v5)) == a1 && v8[2] == a3)
                break;
            v5 = *SF_DRAFT_PTR(_DWORD, (v5 + 8));
            if (!v5)
                goto LABEL_8;
        }
        if (a2)
        {
            v8[1] = a2;
        }
        else
        {
            sf_EGSListRemove(0x80116990u, (uint32)v5);
            *v8 = 0;
        }
    }
    else
    {
    LABEL_8:
        v9 = 0;
        if (a2)
        {
            v10 = SF_DRAFT_PTR(uint32, 0x80116BA8u);
            while (1)
            {
                v11 = v10;
                v12 = v9 < 16;
                if (!*v10)
                    break;
                ++v9;
                v10 += 3;
                if (v9 >= 16)
                {
                    v12 = v9 < 16;
                    break;
                }
            }
            if (!v12)
                sf_EGSDebugAssert(1, 0, 0x8001009Cu, 1967);
            *v11 = a1;
            v11[1] = a2;
            v11[2] = a3;
            sf_EGSListAdd(0x80116990u, (sint32)sf_draft_guest_address(v11));
        }
    }
}
