/* Retail .sdata 0x801162A4-0x801162B0 (12 bytes): gWeaponMsg.
 * Name and extent from the prototype SIPHON.MAP, located in retail by content
 * anchors (the object runs to the next mapped symbol and may include unnamed
 * static data). Element types are not recovered yet: values are 32-bit words;
 * pointers name their original targets (address-based names where unknown). */
extern char D_8011629C[];

long gWeaponMsg[3] = {
    (long)D_8011629C, 0x646e6168, 0x00000000
};
