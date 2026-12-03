/* Retail .sdata 0x801162B0-0x801162BC (12 bytes): gHandMsg.
 * Name and extent from the prototype SIPHON.MAP, located in retail by content
 * anchors (the object runs to the next mapped symbol and may include unnamed
 * static data). Element types are not recovered yet: values are 32-bit words;
 * pointers name their original targets (address-based names where unknown). */
extern char D_801162A8[];

long gHandMsg[3] = {
    (long)D_801162A8, 0x79646f62, 0x00000000
};
