/* Retail .sdata 0x80115D84-0x80115D90 (12 bytes): gCamera.
 * Name and extent from the prototype SIPHON.MAP, located in retail by content
 * anchors (the object runs to the next mapped symbol and may include unnamed
 * static data). Element types are not recovered yet: values are 32-bit words;
 * pointers name their original targets (address-based names where unknown). */
extern char D_8011844C[];

long gCamera[3] = {
    (long)D_8011844C, 0x00000000, 0x00f00180
};
