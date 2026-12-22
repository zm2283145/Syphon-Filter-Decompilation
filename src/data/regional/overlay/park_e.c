/* English PAL release, PARK overlay: texts and tables that differ from the US build.
 * Transcribed from the original: texts as strings, pointers by the name of their target.
 * regional/data/objects lists the addresses and regional/data/prove_data.py compares the compiled bytes. */
extern char D_PARK_80146838[];
extern char D_PARK_80146850[];
extern char D_PARK_80146870[];
extern char D_PARK_80146890[];
extern const long SfPalE_PARK_8014742C;
extern const char SfPalE_PARK_801474C4[];
extern const char SfPalE_PARK_801474E8[];
extern const char SfPalE_PARK_80147514[];
extern const char SfPalE_PARK_80147540[];
extern const char SfPalE_PARK_80147554[];

const long SfPalE_PARK_801471BC[4] = {
    1, 1, 1, 0,
};
const long SfPalE_PARK_8014742C = 0;
const char SfPalE_PARK_801474C4[] = "Locate and disarm %d viral bombs";
const char SfPalE_PARK_801474E8[] = "Locate and disarm %d remaining viral bombs";
const char SfPalE_PARK_80147514[] = "Locate and disarm %d remaining viral bomb";
const char SfPalE_PARK_80147540[] = "%d Bombs Remaining";
const char SfPalE_PARK_80147554[] = "%d Bomb Remaining";
long SfPalE_PARK_80149774[5] = {
    (long)&SfPalE_PARK_8014742C, (long)D_PARK_80146890, (long)D_PARK_80146870, (long)D_PARK_80146850, (long)D_PARK_80146838,
};
long ParkCountTexts[3] = {
    (long)SfPalE_PARK_801474C4, (long)SfPalE_PARK_801474E8, (long)SfPalE_PARK_80147514,
};
long ParkDefuseFormats[2] = {
    (long)SfPalE_PARK_80147540, (long)SfPalE_PARK_80147554,
};
