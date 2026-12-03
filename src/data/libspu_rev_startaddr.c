/* Sony PsyQ LIBSPU data: _spu_rev_startaddr, retail .data 0x801155E8, 48 bytes
 * (40 table bytes plus the section's 16-byte assembler padding).
 * Name from the prototype SIPHON.MAP: reverb work-area start address (in 8-byte
 * SPU RAM units) for each of the ten reverb modes, OFF through PIPE. */
long _spu_rev_startaddr[10] = {
    0xfffe, 0xfb28, 0xfc18, 0xf6f8, 0xf204, 0xea44, 0xe128, 0xcff8, 0xcff8, 0xf880
};