/* Retail .data 0x80107B0C-0x80107BE4 (216 bytes): seq_release_ledge.
 * Name and extent from the prototype SIPHON.MAP, located in retail by content
 * anchors (the object runs to the next mapped symbol and may include unnamed
 * static data). Element types are not recovered yet: values are 32-bit words;
 * pointers name their original targets (address-based names where unknown). */
extern char sub_8006F854[];

long seq_release_ledge[54] = {
    0x00000011, 0xffff0000, 0x000000ff, 0x000101ff, 0x00000000, 0x00000000,
    0x00000012, 0xffff0000, 0x000000ff, 0x000201ff, 0x00000000, 0x00000000,
    0x00000013, 0xffff0000, 0x000000ff, 0x000301ff, 0x00000000, 0x00000000,
    0x00000014, 0xffff0000, 0x000000ff, 0x000401ff, 0x00000000, 0x00000000,
    0x00000019, 0xffff0000, 0x000000ff, 0x000101ff, (long)sub_8006F854, 0x00000000,
    0x0000001a, 0xffff0000, 0x000000ff, 0x000201ff, (long)sub_8006F854, 0x00000000,
    0x0000001b, 0xffff0000, 0x000000ff, 0x000301ff, (long)sub_8006F854, 0x00000000,
    0x0000001c, 0xffff0000, 0x000000ff, 0x000401ff, (long)sub_8006F854, 0x00000000,
    0x0000ffff, 0xffff0000, 0x000000ff, 0x000000ff, 0x00000000, 0x00000000
};
