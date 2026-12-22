/* Italian PAL release, INIT overlay: texts and tables that differ from the US build.
 * Transcribed from the original: texts as strings, pointers by the name of their target.
 * regional/data/objects lists the addresses and regional/data/prove_data.py compares the compiled bytes. */
extern char SfPalI_BASEEXT_8014BC54[];
extern char SfPalI_BASEEXT_8014BC70[];
extern char SfPalI_BASEEXT_8014BC8C[];
extern char SfPalI_CATACOMB_801487B0[];
extern char SfPalI_CAVE_8014A940[];
extern char SfPalI_CAVE_8014A95C[];
extern char SfPalI_CAVE_8014A978[];
extern char SfPalI_CHOPPER_8014BC00[];
extern char SfPalI_LEVSPEC_80148318[];
extern char SfPalI_LEVSPEC_80148334[];
extern char SfPalI_MUSEUM2_801487B4[];
extern char SfPalI_MUSEUM_801488D4[];
extern char SfPalI_PARK2_80149A24[];
extern char SfPalI_PARK_801498E4[];
extern char SfPalI_SUBWAY2_8014850C[];
extern char SfPalI_SUBWAY3_80149734[];
extern char SfPalI_SUBWAY_8014A4F8[];
extern char SfPalI_WHOUSE_801491DC[];
extern char SfPalI_WHOUSE_801491F8[];
extern char SfPalI_WHOUSE_80149214[];

const long SfPalI_INIT_8014CD70[4] = {
    1, 1, 1, 0,
};
const long SfPalI_INIT_8014D16C = 0;
const char sf_iscrim_name_8014C4F4[12] = "SCRIM.EMD\000\107\123";  /* left-over bytes fill the end of the section */
long sf_enter_briefings_80154648[21] = {
    (long)(SfPalI_SUBWAY_8014A4F8 + 0x8), (long)(SfPalI_SUBWAY2_8014850C + 0x8), (long)(SfPalI_SUBWAY3_80149734 + 0x8), (long)(SfPalI_PARK_801498E4 + 0x8), (long)(SfPalI_PARK2_80149A24 + 0x8), (long)(SfPalI_MUSEUM_801488D4 + 0x8),
    (long)(SfPalI_MUSEUM2_801487B4 + 0x8), (long)(SfPalI_BASEEXT_8014BC54 + 0x8), (long)(SfPalI_BASEEXT_8014BC70 + 0x8), (long)(SfPalI_CHOPPER_8014BC00 + 0x8), (long)(SfPalI_BASEEXT_8014BC8C + 0x8), (long)(SfPalI_LEVSPEC_80148318 + 0x8),
    (long)(SfPalI_LEVSPEC_80148334 + 0x8), (long)(SfPalI_CATACOMB_801487B0 + 0x8), (long)(SfPalI_WHOUSE_801491DC + 0x8), (long)(SfPalI_WHOUSE_801491F8 + 0x8), (long)(SfPalI_WHOUSE_80149214 + 0x8), (long)(SfPalI_CAVE_8014A940 + 0x8),
    (long)(SfPalI_CAVE_8014A95C + 0x8), (long)(SfPalI_CAVE_8014A978 + 0x8), (long)(SfPalI_SUBWAY_8014A4F8 + 0x8),
};
