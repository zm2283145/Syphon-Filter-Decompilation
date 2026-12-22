/* German PAL release, INIT overlay: texts and tables that differ from the US build.
 * Transcribed from the original: texts as strings, pointers by the name of their target.
 * regional/data/objects lists the addresses and regional/data/prove_data.py compares the compiled bytes. */
extern char SfPalG_BASEEXT_8014B7A4[];
extern char SfPalG_BASEEXT_8014B7C0[];
extern char SfPalG_BASEEXT_8014B7DC[];
extern char SfPalG_CATACOMB_801482BC[];
extern char SfPalG_CAVE_8014A480[];
extern char SfPalG_CAVE_8014A49C[];
extern char SfPalG_CAVE_8014A4B8[];
extern char SfPalG_CHOPPER_8014B738[];
extern char SfPalG_LEVSPEC_80147EA0[];
extern char SfPalG_LEVSPEC_80147EBC[];
extern char SfPalG_MUSEUM2_801482E4[];
extern char SfPalG_MUSEUM_801483DC[];
extern char SfPalG_PARK2_8014958C[];
extern char SfPalG_PARK_801493E8[];
extern char SfPalG_SUBWAY2_80148098[];
extern char SfPalG_SUBWAY3_80149264[];
extern char SfPalG_SUBWAY_8014A000[];
extern char SfPalG_WHOUSE_80148D24[];
extern char SfPalG_WHOUSE_80148D40[];
extern char SfPalG_WHOUSE_80148D5C[];

const long SfPalG_INIT_8014C8D8[4] = {
    1, 1, 1, 0,
};
const long SfPalG_INIT_8014CCD4 = 0;
const char sf_iscrim_name_8014C4F4[] = "SCRIM.EMD";
long sf_enter_briefings_80154648[21] = {
    (long)(SfPalG_SUBWAY_8014A000 + 0x8), (long)(SfPalG_SUBWAY2_80148098 + 0x8), (long)(SfPalG_SUBWAY3_80149264 + 0x8), (long)(SfPalG_PARK_801493E8 + 0x8), (long)(SfPalG_PARK2_8014958C + 0x8), (long)(SfPalG_MUSEUM_801483DC + 0x8),
    (long)(SfPalG_MUSEUM2_801482E4 + 0x8), (long)(SfPalG_BASEEXT_8014B7A4 + 0x8), (long)(SfPalG_BASEEXT_8014B7C0 + 0x8), (long)(SfPalG_CHOPPER_8014B738 + 0x8), (long)(SfPalG_BASEEXT_8014B7DC + 0x8), (long)(SfPalG_LEVSPEC_80147EA0 + 0x8),
    (long)(SfPalG_LEVSPEC_80147EBC + 0x8), (long)(SfPalG_CATACOMB_801482BC + 0x8), (long)(SfPalG_WHOUSE_80148D24 + 0x8), (long)(SfPalG_WHOUSE_80148D40 + 0x8), (long)(SfPalG_WHOUSE_80148D5C + 0x8), (long)(SfPalG_CAVE_8014A480 + 0x8),
    (long)(SfPalG_CAVE_8014A49C + 0x8), (long)(SfPalG_CAVE_8014A4B8 + 0x8), (long)(SfPalG_SUBWAY_8014A000 + 0x8),
};
