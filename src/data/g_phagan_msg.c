/* Retail .sdata 0x80116330-0x8011633C (12 bytes): gPhaganMsg.
 * Name and extent from the prototype SIPHON.MAP, located in retail by content
 * anchors (the object runs to the next mapped symbol and may include unnamed
 * static data). Element types are not recovered yet: values are 32-bit words;
 * pointers name their original targets (address-based names where unknown). */
extern char D_80116328[];

long gPhaganMsg[3] = {
    (long)D_80116328, 0x6d617241, 0x0000766f
};
