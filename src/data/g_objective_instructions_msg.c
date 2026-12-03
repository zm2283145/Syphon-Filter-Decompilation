/* Retail .sdata 0x80116250-0x8011625C (12 bytes): gObjectiveInstructionsMsg.
 * Name and extent from the prototype SIPHON.MAP, located in retail by content
 * anchors (the object runs to the next mapped symbol and may include unnamed
 * static data). Element types are not recovered yet: values are 32-bit words;
 * pointers name their original targets (address-based names where unknown). */
extern char D_80012B14[];

long gObjectiveInstructionsMsg[3] = {
    (long)D_80012B14, 0x6c616568, 0x00006874
};
