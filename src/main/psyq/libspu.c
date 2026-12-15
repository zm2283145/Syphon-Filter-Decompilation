/* SF1 unit: upstream_named_reuse part 12 of 30 */
uint32 _spu_getInTransfer(void)
{
    FUNCTION_MARKER(0x800FB08Cu, "SCUS_942.40");

    return (*SF_DRAFT_PTR(uint32, SF_UPSTREAM_SPU_IN_TRANSFER_ADDR)) != 1;
}


