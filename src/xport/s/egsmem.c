/* Recovered source layout; see config/source_migration.json for evidence. */
#include "symbol_addresses.h"
#include "game_draft.h"
#include <stdio.h>
#include <stdlib.h>

#include "game_draft.h"
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);

void sf_draft_missing_gte_800D1910_1(sint32 input1, sint32 input2, sint32 input3);
/* TODO Resolve external dependency signatures */
uint32 sf_ResetCallback(void);
uint32 sf_CdControlF();
sint32 sf_SpuClearReverbWorkArea(sint32 mode);
uint32 sf__SsInit();
uint32 sub_800F6AC4(sint16 sequence, sint16 separation);
sint32 sf_SsUtSetReverbDepth(sint16 left, sint16 right);
sint32 sf_SpuSetReverb(sint32 enabled);
uint32 sf__padSioRW();

/* EGSMemMalloc: relocation_edge_corroborated_candidate; file: direct_compiled_path_reference.
 * Moved from game_batch32.c; upstream implementation remains unverified. */
uint32 sf_EGSMemMalloc(sint32 a1)
{
    FUNCTION_MARKER(0x800DE414u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    int v2;
    unsigned int v5;
    v2 = *SF_DRAFT_PTR(_DWORD, (SF_ADDR_gStaticChunkCurrent));
    if (!a1)
        return 0;
    if (!v2)
        sf_EGSDebugAssert(1, 0, sf_draft_guest_address(SF_DRAFT_PTR(char, 0x800139C8u)), 93);
    v5 = v2 - a1 - ((v2 - a1) & 3);
    if (v5 < *SF_DRAFT_PTR(_DWORD, (SF_ADDR_gStaticChunk)))
        sf_EGSDebugAssert(1, 0, sf_draft_guest_address(SF_DRAFT_PTR(char, 0x800139C8u)), 100);
    *SF_DRAFT_PTR(_DWORD, (SF_ADDR_gStaticChunkCurrent)) = v5;
    return v5;
}

/* EGSMemFree: relocation_unique_candidate; file: direct_compiled_path_reference.
 * Moved from game_batch34.c; upstream implementation remains unverified. */
void sf_EGSMemFree(sint32 a1)
{
    FUNCTION_MARKER(0x800DE4A4u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */

    if (!*SF_DRAFT_PTR(_DWORD, (SF_ADDR_gStaticChunkCurrent)))
        sf_EGSDebugAssert(1, 0, 0x800139C8u, 108);
    *SF_DRAFT_PTR(_DWORD, (SF_ADDR_gStaticChunkCurrent)) = a1;
}

/* EGSMemRegisterVariableOverlayEnd: relocation_unique_candidate; file: direct_compiled_path_reference.
 * Moved from game_batch34.c; upstream implementation remains unverified. */
void sf_EGSMemRegisterVariableOverlayEnd(sint32 a1)
{
    FUNCTION_MARKER(0x800DE3B4u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */

    if ((a1 & 3) != 0)
        sf_EGSDebugAssert(1, 0, 0x800139C8u, 71);
    *SF_DRAFT_PTR(_DWORD, (SF_ADDR_gStaticChunk)) = a1;
}
