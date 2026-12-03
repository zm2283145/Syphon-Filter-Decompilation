/* Retail .data 0x8010E1CC-0x8010E1EC (32 bytes): hmdMin, hmdMax.
 * Names and extents from the prototype SIPHON.MAP (each object runs to the next
 * mapped symbol, so it may include unnamed static data). The original element
 * types are not recovered yet; the values are kept as 32-bit words. */
long hmdMin[4] = {
    0xffffffd0, 0xffffff9c, 0xffffffe0, 0x00000000
};
long hmdMax[4] = {
    0x00000030, 0x00000064, 0x00000080, 0x00000000
};
