/* French PAL release, INIT overlay: texts and tables that differ from the US build.
 * Transcribed from the original: texts as strings, pointers by the name of their target.
 * regional/data/objects lists the addresses and regional/data/prove_data.py compares the compiled bytes. */
extern char SfPalF_BASEEXT_8014B664[];
extern char SfPalF_BASEEXT_8014B680[];
extern char SfPalF_BASEEXT_8014B69C[];
extern char SfPalF_CATACOMB_801481CC[];
extern char SfPalF_CAVE_8014A398[];
extern char SfPalF_CAVE_8014A3B4[];
extern char SfPalF_CAVE_8014A3D0[];
extern char SfPalF_CHOPPER_8014B650[];
extern char SfPalF_LEVSPEC_80147DA4[];
extern char SfPalF_LEVSPEC_80147DC0[];
extern char SfPalF_MUSEUM2_801481CC[];
extern char SfPalF_MUSEUM_801482F4[];
extern char SfPalF_PARK2_8014945C[];
extern char SfPalF_PARK_801492E4[];
extern char SfPalF_SUBWAY2_80147F44[];
extern char SfPalF_SUBWAY3_8014915C[];
extern char SfPalF_SUBWAY_80149F10[];
extern char SfPalF_WHOUSE_80148C6C[];
extern char SfPalF_WHOUSE_80148C88[];
extern char SfPalF_WHOUSE_80148CA4[];

const long SfPalF_INIT_8014C7A8[4] = {
    1, 1, 1, 0,
};
const long SfPalF_INIT_8014CBA4 = 0;
const char sf_iscrim_name_8014C4F4[12] = "SCRIM.EMD\000\060\061";  /* left-over bytes fill the end of the section */
long sf_enter_briefings_80154648[21] = {
    (long)(SfPalF_SUBWAY_80149F10 + 0x8), (long)(SfPalF_SUBWAY2_80147F44 + 0x8), (long)(SfPalF_SUBWAY3_8014915C + 0x8), (long)(SfPalF_PARK_801492E4 + 0x8), (long)(SfPalF_PARK2_8014945C + 0x8), (long)(SfPalF_MUSEUM_801482F4 + 0x8),
    (long)(SfPalF_MUSEUM2_801481CC + 0x8), (long)(SfPalF_BASEEXT_8014B664 + 0x8), (long)(SfPalF_BASEEXT_8014B680 + 0x8), (long)(SfPalF_CHOPPER_8014B650 + 0x8), (long)(SfPalF_BASEEXT_8014B69C + 0x8), (long)(SfPalF_LEVSPEC_80147DA4 + 0x8),
    (long)(SfPalF_LEVSPEC_80147DC0 + 0x8), (long)(SfPalF_CATACOMB_801481CC + 0x8), (long)(SfPalF_WHOUSE_80148C6C + 0x8), (long)(SfPalF_WHOUSE_80148C88 + 0x8), (long)(SfPalF_WHOUSE_80148CA4 + 0x8), (long)(SfPalF_CAVE_8014A398 + 0x8),
    (long)(SfPalF_CAVE_8014A3B4 + 0x8), (long)(SfPalF_CAVE_8014A3D0 + 0x8), (long)(SfPalF_SUBWAY_80149F10 + 0x8),
};
