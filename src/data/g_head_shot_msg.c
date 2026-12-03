/* Retail .sdata 0x8011628C-0x80116298 (12 bytes): gHeadShotMsg.
 * Name and extent from the prototype SIPHON.MAP, located in retail by content
 * anchors (the object runs to the next mapped symbol and may include unnamed
 * static data). Element types are not recovered yet: values are 32-bit words;
 * pointers name their original targets (address-based names where unknown). */
extern char D_80012B4C[];

long gHeadShotMsg[3] = {
    (long)D_80012B4C, 0x64616568, 0x00000000
};
