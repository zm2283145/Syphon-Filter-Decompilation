/* English PAL release, INIT overlay: texts and tables that differ from the US build.
 * Transcribed from the original: texts as strings, pointers by the name of their target.
 * regional/data/objects lists the addresses and regional/data/prove_data.py compares the compiled bytes. */
extern char D_CATACOMB_80147AE0[];
extern char D_CAVE_80149C34[];
extern char D_CAVE_80149C50[];
extern char D_CAVE_80149C6C[];
extern char D_CHOPPER_8014AF38[];
extern char D_MUSEUM2_80147AF4[];
extern char D_MUSEUM_80147BFC[];
extern char D_PARK2_80148D5C[];
extern char D_PARK_80148B88[];
extern char D_SUBWAY2_80147844[];
extern char D_SUBWAY3_80148A54[];
extern char D_SUBWAY_801497CC[];
extern char D_WHOUSE_8014849C[];
extern char D_WHOUSE_801484B8[];
extern char D_WHOUSE_801484D4[];
extern char SfPalE_BASEEXT_8014BA6C[];
extern char SfPalE_BASEEXT_8014BA88[];
extern char SfPalE_BASEEXT_8014BAA4[];
extern char SfPalE_LEVSPEC_80148240[];
extern char SfPalE_LEVSPEC_8014825C[];

const long SfPalE_INIT_8014CC28[4] = {
    1, 1, 1, 0,
};
const long SfPalE_INIT_8014D024 = 0;
const char sf_iscrim_name_8014C4F4[12] = "SCRIM.EMD\000\000\030";  /* left-over bytes fill the end of the section */
long sf_enter_briefings_80154648[21] = {
    (long)(D_SUBWAY_801497CC + 0x8), (long)(D_SUBWAY2_80147844 + 0x8), (long)(D_SUBWAY3_80148A54 + 0x8), (long)(D_PARK_80148B88 + 0x8), (long)(D_PARK2_80148D5C + 0x8), (long)(D_MUSEUM_80147BFC + 0x8),
    (long)(D_MUSEUM2_80147AF4 + 0x8), (long)(SfPalE_BASEEXT_8014BA6C + 0x8), (long)(SfPalE_BASEEXT_8014BA88 + 0x8), (long)(D_CHOPPER_8014AF38 + 0x8), (long)(SfPalE_BASEEXT_8014BAA4 + 0x8), (long)(SfPalE_LEVSPEC_80148240 + 0x8),
    (long)(SfPalE_LEVSPEC_8014825C + 0x8), (long)(D_CATACOMB_80147AE0 + 0x8), (long)(D_WHOUSE_8014849C + 0x8), (long)(D_WHOUSE_801484B8 + 0x8), (long)(D_WHOUSE_801484D4 + 0x8), (long)(D_CAVE_80149C34 + 0x8),
    (long)(D_CAVE_80149C50 + 0x8), (long)(D_CAVE_80149C6C + 0x8), (long)(D_SUBWAY_801497CC + 0x8),
};
