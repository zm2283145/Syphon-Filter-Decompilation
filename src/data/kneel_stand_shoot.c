/* Retail .data 0x8010C9C0-0x8010CAD4 (276 bytes): kneelStandShoot, kneelRollShootRoll, strafeOutStrafeBack, look, openDoor, flipSwitch.
 * Names and extents from the prototype SIPHON.MAP (each object runs to the next
 * mapped symbol, so it may include unnamed static data). The original element
 * types are not recovered yet; the values are kept as 32-bit words. */
long kneelStandShoot[13] = {
    0x00140001, 0x00050000, 0x00080001, 0x003f001e, 0x00000005, 0x00140002,
    0x00050000, 0x00070001, 0x003f001e, 0x00000005, 0x00000000, 0x00050000,
    0x00000000
};
long kneelRollShootRoll[20] = {
    0x00140001, 0x00050000, 0x00080001, 0x00000002, 0x00000005, 0x7ffe0003,
    0x00060000, 0x00070001, 0x003f0028, 0x00000005, 0x7ffe0004, 0x00060000,
    0x000f0001, 0x00007ffe, 0x00000006, 0x001e0008, 0x0005003f, 0x00000000,
    0x00000000, 0x00000005
};
long strafeOutStrafeBack[13] = {
    0x7ffe0005, 0x00050000, 0x00070000, 0x003f0028, 0x00000005, 0x7ffe0006,
    0x00050000, 0x00080000, 0x003f001e, 0x00000005, 0x00000000, 0x00050000,
    0x00000000
};
long look[5] = {
    0x0078000a, 0x0005001f, 0x00000000, 0x00000000, 0x00000005
};
long openDoor[10] = {
    0x00140002, 0x00050000, 0x000c0001, 0x00000014, 0x00010005, 0x0001000d,
    0x00050000, 0x00000001, 0x00000000, 0x00000005
};
long flipSwitch[8] = {
    0x00140002, 0x00050000, 0x000b0001, 0x00000014, 0x00010005, 0x00000000,
    0x00050000, 0x00000000
};
