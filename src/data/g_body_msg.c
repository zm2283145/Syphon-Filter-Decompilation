/* Retail .sdata 0x801162BC-0x801162C8 (12 bytes): gBodyMsg.
 * Name and extent from the prototype SIPHON.MAP, located in retail by content
 * anchors (the object runs to the next mapped symbol and may include unnamed
 * static data). Element types are not recovered yet: values are 32-bit words;
 * pointers name their original targets (address-based names where unknown). */
extern char D_801162B4[];

long gBodyMsg[3] = {
    (long)D_801162B4, 0x626d696c, 0x00000000
};
