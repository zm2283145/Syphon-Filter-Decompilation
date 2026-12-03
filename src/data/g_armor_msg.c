/* Retail .sdata 0x80116268-0x80116274 (12 bytes): gArmorMsg.
 * Name and extent from the prototype SIPHON.MAP, located in retail by content
 * anchors (the object runs to the next mapped symbol and may include unnamed
 * static data). Element types are not recovered yet: values are 32-bit words;
 * pointers name their original targets (address-based names where unknown). */
extern char D_80116260[];

long gArmorMsg[3] = {
    (long)D_80116260, 0x67726174, 0x00007465
};
