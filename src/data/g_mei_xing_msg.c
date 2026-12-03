/* Retail .sdata 0x80116324-0x80116330 (12 bytes): gMeiXingMsg.
 * Name and extent from the prototype SIPHON.MAP, located in retail by content
 * anchors (the object runs to the next mapped symbol and may include unnamed
 * static data). Element types are not recovered yet: values are 32-bit words;
 * pointers name their original targets (address-based names where unknown). */
extern char D_80012C70[];

long gMeiXingMsg[3] = {
    (long)D_80012C70, 0x67616850, 0x00006e61
};
