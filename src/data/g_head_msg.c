/* Retail .sdata 0x80116298-0x801162A4 (12 bytes): gHeadMsg.
 * Name and extent from the prototype SIPHON.MAP, located in retail by content
 * anchors (the object runs to the next mapped symbol and may include unnamed
 * static data). Element types are not recovered yet: values are 32-bit words;
 * pointers name their original targets (address-based names where unknown). */
extern char D_80116290[];

long gHeadMsg[3] = {
    (long)D_80116290, 0x70616577, 0x00006e6f
};
