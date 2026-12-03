/* Retail .sdata 0x80116354-0x80116374 (32 bytes): gStringNumFillers.
 * Name and extent from the prototype SIPHON.MAP, located in retail by content
 * anchors (the object runs to the next mapped symbol and may include unnamed
 * static data). Element types are not recovered yet: values are 32-bit words;
 * pointers name their original targets (address-based names where unknown). */
extern char D_80012D20[];

long gStringNumFillers[8] = {
    0x00000004, 0x2067614d, 0x00006e4f, 0x74696e49, 0x004b4f20, 0x2e312076,
    0x00006330, (long)D_80012D20
};
