/* PAL packs the two active flags at the start of the word immediately
 * before gVramHogCount. The published US initializer uses bytes 1 and 2. */
#if defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || \
    defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_S)
struct {
    unsigned char quick_length;
    unsigned char angle_tolerance;
    unsigned char reserved[2];
} D_80116060 = { 1, 1, { 0, 0 } };
#else
#error This line-of-sight flag layout belongs to PAL.
#endif
