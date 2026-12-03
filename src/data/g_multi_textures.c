/* Retail .data 0x8010C240-0x8010C384 (324 bytes): gMultiTextures.
 * Name and extent from the prototype SIPHON.MAP, located in retail by content
 * anchors (the object runs to the next mapped symbol and may include unnamed
 * static data). Element types are not recovered yet: values are 32-bit words;
 * pointers name their original targets (address-based names where unknown). */
extern char D_8010C158[];
extern char D_8010C198[];
extern char D_8010C1B8[];
extern char D_8010C1E8[];
extern char D_8010C228[];
extern char D_8011A0D8[];
extern char D_8011A398[];
extern char D_8011A4F8[];
extern char D_8011A708[];
extern char sf_bullet_textures[];

long gMultiTextures[81] = {
    0x00000006, (long)D_8010C228, (long)sf_bullet_textures, 0x00000010, (long)D_8010C1E8, (long)D_8011A708,
    0x0000000c, (long)D_8010C1B8, (long)D_8011A4F8, 0x00000010, (long)D_8010C158, (long)D_8011A0D8,
    0x00000008, (long)D_8010C198, (long)D_8011A398, 0x00000000, 0x00000000, 0x00000001,
    0x00000000, 0x00000000, 0x00000005, 0x00000005, 0x00000000, 0x00000000,
    0x00000000, 0x00000005, 0x00000002, 0x00000003, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000002, 0x00000000, 0x00000004,
    0x00000005, 0x00000005, 0x00000000, 0x00000000, 0x00000000, 0x0048ff7f,
    0x00100003, 0x00000000, 0x00000000, 0x003cff75, 0xfffe000d, 0x003cff7f,
    0x00080003, 0x003cff5d, 0xfffe0014, 0x00000000, 0x00000000, 0x003cff4c,
    0xfffe000d, 0x003cff4f, 0x0008fffd, 0x0048ff4f, 0x0010fffd, 0x00000000,
    0x00000000, 0x0064ff4c, 0x0002000d, 0x0064ff4f, 0xfff8fffd, 0x0064ff5d,
    0x00020014, 0x00000000, 0x00000000, 0x0064ff75, 0x0002000d, 0x0064ff7f,
    0xfff80003, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff,
    0xffffffff, 0xffffffff, 0xffffffff
};
