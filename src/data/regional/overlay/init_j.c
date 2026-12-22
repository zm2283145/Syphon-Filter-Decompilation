/* Japanese release, INIT overlay: texts and tables that differ from the US build.
 * Transcribed from the original: texts as strings, pointers by the name of their target.
 * regional/data/objects lists the addresses and regional/data/prove_data.py compares the compiled bytes. */
extern char D_CATACOMB_80147AE0[];
extern char D_CAVE_80149C34[];
extern char D_CAVE_80149C50[];
extern char D_CAVE_80149C6C[];
extern char D_CHOPPER_8014AF38[];
extern char D_INIT_8014C0BC[];
extern char D_INIT_8014C0C4[];
extern char D_INIT_8014C0CC[];
extern char D_INIT_8014C0D8[];
extern char D_INIT_8014C0E0[];
extern char D_INIT_8014C0E8[];
extern char D_INIT_8014C0F0[];
extern char D_INIT_8014C0F8[];
extern char D_INIT_8014C100[];
extern char D_INIT_8014C108[];
extern char D_INIT_8014C110[];
extern char D_INIT_8014C118[];
extern char D_INIT_8014C120[];
extern char D_MUSEUM2_80147AF4[];
extern char D_MUSEUM_80147BFC[];
extern char D_PARK_80148B88[];
extern char D_SUBWAY2_80147844[];
extern char D_SUBWAY3_80148A54[];
extern char D_SUBWAY_801497CC[];
extern char D_WHOUSE_8014849C[];
extern char D_WHOUSE_801484B8[];
extern char D_WHOUSE_801484D4[];
extern char SfJp_BASEEXT_8014B5B4[];
extern char SfJp_BASEEXT_8014B5D0[];
extern char SfJp_BASEEXT_8014B5EC[];
extern char SfJp_LEVSPEC_80147CF8[];
extern char SfJp_LEVSPEC_80147D14[];
extern char SfJp_PARK2_80149404[];

const long SfJp_INIT_8014C750[4] = {
    1, 1, 1, 0,
};
const char sf_enter_hogtex_8014C290[] = "\\COMMON\\SF1\\INTRFACE";
const char sf_enter_hogtex_8014C2A4[] = "\\COMMON\\SF1\\SPFX";
const char SfJpLevelPictureFormat[] = "\\JAPNLOAD\\%s.TIM;1";
const long sf_istream_bank0_8014C0A8 = 0;
const long SfJp_INIT_8014CB54 = 0;
const char sf_iscrim_name_8014C4F4[12] = "SCRIM.EMD\000\030\030";  /* left-over bytes fill the end of the section */
long sf_enter_ovlnames_801545F4[21] = {
    (long)D_INIT_8014C120, (long)D_INIT_8014C118, (long)D_INIT_8014C110, (long)D_INIT_8014C108, (long)D_INIT_8014C100, (long)D_INIT_8014C0F8,
    (long)D_INIT_8014C0F0, (long)D_INIT_8014C0E8, (long)D_INIT_8014C0E8, (long)D_INIT_8014C0E0, (long)D_INIT_8014C0E8, (long)D_INIT_8014C0D8,
    (long)D_INIT_8014C0D8, (long)D_INIT_8014C0CC, (long)D_INIT_8014C0C4, (long)D_INIT_8014C0C4, (long)D_INIT_8014C0C4, (long)D_INIT_8014C0BC,
    (long)D_INIT_8014C0BC, (long)D_INIT_8014C0BC, (long)D_INIT_8014C120,
};
long sf_enter_briefings_80154648[21] = {
    (long)(D_SUBWAY_801497CC + 0x8), (long)(D_SUBWAY2_80147844 + 0x8), (long)(D_SUBWAY3_80148A54 + 0x8), (long)(D_PARK_80148B88 + 0x8), (long)(SfJp_PARK2_80149404 + 0x8), (long)(D_MUSEUM_80147BFC + 0x8),
    (long)(D_MUSEUM2_80147AF4 + 0x8), (long)(SfJp_BASEEXT_8014B5B4 + 0x8), (long)(SfJp_BASEEXT_8014B5D0 + 0x8), (long)(D_CHOPPER_8014AF38 + 0x8), (long)(SfJp_BASEEXT_8014B5EC + 0x8), (long)(SfJp_LEVSPEC_80147CF8 + 0x8),
    (long)(SfJp_LEVSPEC_80147D14 + 0x8), (long)(D_CATACOMB_80147AE0 + 0x8), (long)(D_WHOUSE_8014849C + 0x8), (long)(D_WHOUSE_801484B8 + 0x8), (long)(D_WHOUSE_801484D4 + 0x8), (long)(D_CAVE_80149C34 + 0x8),
    (long)(D_CAVE_80149C50 + 0x8), (long)(D_CAVE_80149C6C + 0x8), (long)(D_SUBWAY_801497CC + 0x8),
};
