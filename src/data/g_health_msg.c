/* Retail .sdata 0x8011625C-0x80116268 (12 bytes): gHealthMsg.
 * Name and extent from the prototype SIPHON.MAP, located in retail by content
 * anchors (the object runs to the next mapped symbol and may include unnamed
 * static data). Element types are not recovered yet: values are 32-bit words;
 * pointers name their original targets (address-based names where unknown). */
extern char D_80116254[];

long gHealthMsg[3] = {
    (long)D_80116254, 0x6f6d7261, 0x00000072
};
