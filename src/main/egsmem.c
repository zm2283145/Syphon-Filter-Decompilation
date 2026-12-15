/* SF1 unit: upstream_named_reuse part 23 of 30 */
uint32 EGSMemInit(uint32 address)
{
    FUNCTION_MARKER(0x800DE388u, "SCUS_942.40");
    uint32 difference;
    uint32 end;
    SF_UPSTREAM_W32(SF_UPSTREAM_MEMORY_TOP_ADDR, address);
    difference = address - SF_UPSTREAM_HEAP_BOUNDARY_ADDR;
    SF_UPSTREAM_W32(SF_UPSTREAM_STATIC_BASE_ADDR, SF_UPSTREAM_HEAP_BOUNDARY_ADDR);
    end = difference + SF_UPSTREAM_HEAP_BOUNDARY_ADDR;
    SF_UPSTREAM_W32(SF_UPSTREAM_STATIC_CURRENT_ADDR, end);
    SF_UPSTREAM_W32(SF_UPSTREAM_STATIC_END_ADDR, end);
    return difference;
}


/* SF1 unit: egs_setters_b part 12 of 12 */
/* Both routines pass s/egsmem.c to EGSDebugAssert. Names and heap cursor symbols are in SIPHON.MAP. */
void EGSMemFree(uint32_t address)
{
    extern const char SfEgsmemSourceFile[];
    if (!gStaticChunkCurrent)
        EGSDebugAssert(1, 0, SfEgsmemSourceFile, 108);
    gStaticChunkCurrent = address;
}

void EGSMemRegisterVariableOverlayEnd(uint32_t address)
{
    extern uint32_t gStaticChunk;
    extern const char SfEgsmemSourceFile[];
    if (address & 3)
        EGSDebugAssert(1, 0, SfEgsmemSourceFile, 71);
    gStaticChunk = address;
}

/* SF1 unit: upstream_named_reuse part 16 of 30 */
uint32 EGSMemAvail(void)
{
    FUNCTION_MARKER(0x800DE3FCu, "SCUS_942.40");
    return SF_UPSTREAM_R32(SF_UPSTREAM_STATIC_CURRENT_ADDR) - SF_UPSTREAM_R32(SF_UPSTREAM_STATIC_BASE_ADDR);
}


/* SF1 unit: egs_setters_b part 10 of 12 */
void EGSMemDumpHeap(void)
{
}


/* SF1 unit: demo_map_matches part 73 of 270 */
/* 0x800DE414: EGSMemMalloc (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Static-chunk allocator: returns 0 for a zero size, asserts that the chunk is initialised (egsmem.c line 93), moves the gStaticChunkCurrent cursor down by the size rounded to a word, asserts it stays above gStaticChunk (line 100) and returns the new cursor. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void *EGSMemMalloc(int32_t size)
{
    extern uint32_t gStaticChunk;
    extern const char SfEgsmemSourceFile[];
    uint32_t cur = gStaticChunkCurrent;
    uint32_t ptr;

    if (size == 0)
        return 0;
    if (!cur)
        EGSDebugAssert(1, 0, SfEgsmemSourceFile, 93);
    ptr = cur - size;
    ptr -= ptr & 3;
    if (ptr < gStaticChunk)
        EGSDebugAssert(1, 0, SfEgsmemSourceFile, 100);
    gStaticChunkCurrent = ptr;
    return (void *)ptr;
}
#endif


/* SF1 unit: egs_setters_b part 5 of 12 */
void EGSMemSetHeap(uint32_t address)
{
    gStaticChunkCurrent = address;
}

uint32_t EGSMemGetHeap(void)
{
    return gStaticChunkCurrent;
}


/* SF1 unit: counterpart_matches part 6 of 127 */
/* 0x800DE504: links the 850-node pool into the free list. */
void EGSListInit(void)
{
    extern SfListAddNode32 SfData_80122A88[];
    int32_t i;

    sf_list_state.count = 0;
    for (i = 0; i < 850; i++) {
        if (i < 849) {
            SfData_80122A88[i].next = (uint32_t)(uintptr_t)&SfData_80122A88[i + 1];
        } else {
            SfData_80122A88[i].next = 0;
        }
        if (i != 0) {
            SfData_80122A88[i].previous = (uint32_t)(uintptr_t)&SfData_80122A88[i - 1];
        } else {
            SfData_80122A88[i].previous = 0;
        }
        SfData_80122A88[i].value = 0;
    }
    sf_list_state.free_head = (uint32_t)(uintptr_t)SfData_80122A88;
}


