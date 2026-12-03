/* Retail .data 0x80107BE4-0x80107C5C (120 bytes): seq_ledge_drop.
 * Name and extent from the prototype SIPHON.MAP, located in retail by content
 * anchors (the object runs to the next mapped symbol and may include unnamed
 * static data). Element types are not recovered yet: values are 32-bit words;
 * pointers name their original targets (address-based names where unknown). */
extern char sub_8006F854[];

long seq_ledge_drop[30] = {
    0x00000019, 0xffff0000, 0x000000ff, 0x332d0dff, (long)sub_8006F854, 0x00000000,
    0x0000001a, 0xffff0000, 0x000000ff, 0x332e0dff, (long)sub_8006F854, 0x00000000,
    0x0000001b, 0xffff0000, 0x000000ff, 0x332f0dff, (long)sub_8006F854, 0x00000000,
    0x0000001c, 0xffff0000, 0x000000ff, 0x33300dff, (long)sub_8006F854, 0x00000000,
    0x0000ffff, 0xffff0000, 0x000000ff, 0x000000ff, 0x00000000, 0x00000000
};
