/* Spanish PAL release, INIT overlay: texts and tables that differ from the US build.
 * Transcribed from the original: texts as strings, pointers by the name of their target.
 * regional/data/objects lists the addresses and regional/data/prove_data.py compares the compiled bytes. */
extern char SfPalS_BASEEXT_8014BCD4[];
extern char SfPalS_BASEEXT_8014BCF0[];
extern char SfPalS_BASEEXT_8014BD0C[];
extern char SfPalS_CATACOMB_801487F0[];
extern char SfPalS_CAVE_8014A9E8[];
extern char SfPalS_CAVE_8014AA04[];
extern char SfPalS_CAVE_8014AA20[];
extern char SfPalS_CHOPPER_8014BC28[];
extern char SfPalS_LEVSPEC_801483E8[];
extern char SfPalS_LEVSPEC_80148404[];
extern char SfPalS_MUSEUM2_80148804[];
extern char SfPalS_MUSEUM_80148924[];
extern char SfPalS_PARK2_80149A7C[];
extern char SfPalS_PARK_8014991C[];
extern char SfPalS_SUBWAY2_80148578[];
extern char SfPalS_SUBWAY3_80149794[];
extern char SfPalS_SUBWAY_8014A590[];
extern char SfPalS_WHOUSE_801492AC[];
extern char SfPalS_WHOUSE_801492C8[];
extern char SfPalS_WHOUSE_801492E4[];

const long SfPalS_INIT_8014CDC8[4] = {
    1, 1, 1, 0,
};
const long SfPalS_INIT_8014D1C4 = 0;
const char sf_iscrim_name_8014C4F4[] = "SCRIM.EMD";
long sf_enter_briefings_80154648[21] = {
    (long)(SfPalS_SUBWAY_8014A590 + 0x8), (long)(SfPalS_SUBWAY2_80148578 + 0x8), (long)(SfPalS_SUBWAY3_80149794 + 0x8), (long)(SfPalS_PARK_8014991C + 0x8), (long)(SfPalS_PARK2_80149A7C + 0x8), (long)(SfPalS_MUSEUM_80148924 + 0x8),
    (long)(SfPalS_MUSEUM2_80148804 + 0x8), (long)(SfPalS_BASEEXT_8014BCD4 + 0x8), (long)(SfPalS_BASEEXT_8014BCF0 + 0x8), (long)(SfPalS_CHOPPER_8014BC28 + 0x8), (long)(SfPalS_BASEEXT_8014BD0C + 0x8), (long)(SfPalS_LEVSPEC_801483E8 + 0x8),
    (long)(SfPalS_LEVSPEC_80148404 + 0x8), (long)(SfPalS_CATACOMB_801487F0 + 0x8), (long)(SfPalS_WHOUSE_801492AC + 0x8), (long)(SfPalS_WHOUSE_801492C8 + 0x8), (long)(SfPalS_WHOUSE_801492E4 + 0x8), (long)(SfPalS_CAVE_8014A9E8 + 0x8),
    (long)(SfPalS_CAVE_8014AA04 + 0x8), (long)(SfPalS_CAVE_8014AA20 + 0x8), (long)(SfPalS_SUBWAY_8014A590 + 0x8),
};
