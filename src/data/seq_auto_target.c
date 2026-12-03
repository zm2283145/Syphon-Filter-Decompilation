/* Retail .data 0x80104254-0x8010438C (312 bytes): seq_auto_target.
 * Name and extent from the prototype SIPHON.MAP, located in retail by content
 * anchors (the object runs to the next mapped symbol and may include unnamed
 * static data). Element types are not recovered yet: values are 32-bit words;
 * pointers name their original targets (address-based names where unknown). */
extern char sub_80032A1C[];
extern char sub_80032BA8[];

long seq_auto_target[78] = {
    0x00180001, 0xffff0000, 0x000000ff, 0x00000001, (long)sub_80032A1C, 0x00000000,
    0x00000001, 0xffff0000, 0x000000ff, 0x00000002, (long)sub_80032BA8, 0x00000000,
    0x00000002, 0xffff0000, 0x000000ff, 0x2a0000ff, (long)sub_80032A1C, 0x00000000,
    0x00000003, 0xffff0000, 0x000000ff, 0x2a0000ff, (long)sub_80032A1C, 0x00000000,
    0x00000004, 0xffff0000, 0x000000ff, 0x2a0000ff, (long)sub_80032A1C, 0x00000000,
    0x00000005, 0xffff0000, 0x000000ff, 0x000000ff, (long)sub_80032BA8, 0x00000000,
    0x00000006, 0xffff0000, 0x000000ff, 0x2a0000ff, (long)sub_80032A1C, 0x00000000,
    0x00000007, 0xffff0000, 0x000000ff, 0x2a0000ff, (long)sub_80032A1C, 0x00000000,
    0x00000008, 0xffff0000, 0x000000ff, 0x2a0000ff, (long)sub_80032A1C, 0x00000000,
    0x0000001a, 0xffff0000, 0x000000ff, 0x2a0000ff, (long)sub_80032A1C, 0x00000000,
    0x0000001b, 0xffff0000, 0x000000ff, 0x2a0000ff, (long)sub_80032A1C, 0x00000000,
    0x0000001c, 0xffff0000, 0x000000ff, 0x2a0000ff, (long)sub_80032A1C, 0x00000000,
    0x0000ffff, 0xffff0000, 0x000000ff, 0x000000ff, 0x00000000, 0x00000000
};
