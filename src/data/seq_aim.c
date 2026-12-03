/* Retail .data 0x8010771C-0x8010780C (240 bytes): seq_aim.
 * Name and extent from the prototype SIPHON.MAP, located in retail by content
 * anchors (the object runs to the next mapped symbol and may include unnamed
 * static data). Element types are not recovered yet: values are 32-bit words;
 * pointers name their original targets (address-based names where unknown). */
extern char sub_80032C24[];

long seq_aim[60] = {
    0x00000002, 0xffff0000, 0x000000ff, 0x000000ff, (long)sub_80032C24, 0x00000000,
    0x00000003, 0xffff0000, 0x000000ff, 0x000000ff, (long)sub_80032C24, 0x00000000,
    0x00000004, 0xffff0000, 0x000000ff, 0x000000ff, (long)sub_80032C24, 0x00000000,
    0x00000006, 0xffff0000, 0x000000ff, 0x000000ff, (long)sub_80032C24, 0x00000000,
    0x00000007, 0xffff0000, 0x000000ff, 0x000000ff, (long)sub_80032C24, 0x00000000,
    0x00000008, 0xffff0000, 0x000000ff, 0x000000ff, (long)sub_80032C24, 0x00000000,
    0x0000001a, 0xffff0000, 0x000000ff, 0x000000ff, (long)sub_80032C24, 0x00000000,
    0x0000001b, 0xffff0000, 0x000000ff, 0x000000ff, (long)sub_80032C24, 0x00000000,
    0x0000001c, 0xffff0000, 0x000000ff, 0x000000ff, (long)sub_80032C24, 0x00000000,
    0x0000ffff, 0xffff0000, 0x000000ff, 0x000000ff, 0x00000000, 0x00000000
};
