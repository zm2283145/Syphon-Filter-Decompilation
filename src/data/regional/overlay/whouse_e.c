/* English PAL release, WHOUSE overlay: texts and tables that differ from the US build.
 * Transcribed from the original: texts as strings, pointers by the name of their target.
 * regional/data/objects lists the addresses and regional/data/prove_data.py compares the compiled bytes. */
extern char D_WHOUSE_80146E18[];
extern const char SfPalE_WHOUSE_8014797C[];
extern const char SfPalE_WHOUSE_801479A0[];
extern const char SfPalE_WHOUSE_801479CC[];

const long SfPalE_WHOUSE_801471BC[4] = {
    1, 1, 1, 0,
};
const char SfPalE_WHOUSE_8014797C[] = "Locate and tag %d viral carriers";
const char SfPalE_WHOUSE_801479A0[] = "Locate and tag %d remaining viral carriers";
const char SfPalE_WHOUSE_801479CC[] = "Locate and tag %d remaining viral carrier";
long WhouseCountTexts[3] = {
    (long)SfPalE_WHOUSE_8014797C, (long)SfPalE_WHOUSE_801479A0, (long)SfPalE_WHOUSE_801479CC,
};
long WhouseCrateFormats[2] = {
    (long)D_WHOUSE_80146E18, (long)D_WHOUSE_80146E18,
};
