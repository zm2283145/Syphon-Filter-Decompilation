/* Japanese release, MENU overlay: texts and tables that differ from the US build.
 * Transcribed from the original: texts as strings, pointers by the name of their target.
 * regional/data/objects lists the addresses and regional/data/prove_data.py compares the compiled bytes. */
extern char D_80146408[];
extern char D_8014640C[];
extern char D_80146410[];
extern char D_80146414[];
extern char D_80146418[];
extern char D_8014641C[];
extern char D_80146420[];
extern char D_80146424[];
extern char D_8014642C[];
extern char D_8014643E[];
extern char D_80146440[];
extern char D_80146490[];
extern char D_MENU_8013D648[];
extern char D_MENU_8013D654[];
extern char D_MENU_8013D660[];
extern char D_MENU_8013D66C[];
extern char D_MENU_8013D678[];
extern char D_MENU_8013D964[];
extern char D_MENU_80145BFC[];
extern char D_MENU_80145CA8[];
extern char D_MENU_80145CB0[];
extern char D_MENU_80145CB8[];
extern char D_MENU_80145CC0[];
extern char D_MENU_80145CC8[];
extern char D_MENU_80145CD0[];
extern char D_MENU_80145CD8[];
extern char D_MENU_80145CE0[];
extern char D_MENU_80145CF0[];
extern char D_MENU_80145D14[];
extern const char SfJp_MENU_8013E290[];
extern const char SfJp_MENU_8013E29C[];
extern const char SfJp_MENU_8013E2A4[];
extern const char SfJp_MENU_8013E2B4[];
extern long SfJp_MENU_80146354;
extern long SfJp_MENU_80146358[];
extern long SfJp_MENU_80146410;

const long SfJp_MENU_8013DD0C[4] = {
    1, 1, 1, 0,
};
const long sf_menu_text_8013D634 = 0;
const char SfJp_MENU_8013E290[] = "I am here";
const char SfJp_MENU_8013E29C[] = "Rules:";
const char SfJp_MENU_8013E2A4[] = "\nMiss Rules:";
const char SfJp_MENU_8013E2B4[] = "No information";
const long SfJp_MENU_8013E480 = 0;
const long SfJp_MENU_8013E4B0 = 0;
const long SfJp_MENU_8013E528 = 0;
const long SfJp_MENU_8013E560 = 0;
const char sf_mopen_format_8013DF44[16] = "\\%s\\MENU.HOG;1\000\145";  /* left-over bytes fill the end of the section */
long SfJp_MENU_8014634C[2] = {
    (long)D_MENU_8013D678, (long)D_MENU_8013D66C,
};
long SfJp_MENU_80146354 = (long)D_MENU_8013D660;
long SfJp_MENU_80146358[2] = {
    (long)D_MENU_8013D654, (long)D_MENU_8013D648,
};
long SfJp_MENU_80146410 = (long)D_MENU_8013D964;
long sf_mmap_title_80145D24 = (long)SfJp_MENU_8013E290;
long sf_menu_text_80145D78 = (long)SfJp_MENU_8013E29C;
long sf_menu_text_80145D7C = (long)SfJp_MENU_8013E2A4;
long sf_mmap_text_80145D84 = (long)SfJp_MENU_8013E2B4;
long sf_menu_main_items_80145E48[9] = {
    1, (long)D_MENU_80145BFC, (long)D_80146490, 1, (long)&SfJp_MENU_80146354, (long)(D_80146490 + 0x2),
    1, (long)SfJp_MENU_80146358, (long)(D_80146490 + 0x4),
};
long SfJp_MENU_8014655C[2] = {
    1, (long)&SfJp_MENU_80146410,
};
long SfJp_MENU_801468AC[31] = {
    (long)D_80146440, 1, (long)D_MENU_80145D14, (long)D_8014643E, 2, (long)D_MENU_80145CA8,
    (long)D_80146408, 2, (long)D_MENU_80145CB0, (long)D_8014640C, 2, (long)D_MENU_80145CB8,
    (long)D_80146410, 2, (long)D_MENU_80145CC0, (long)D_80146414, 2, (long)D_MENU_80145CC8,
    (long)D_80146418, 2, (long)D_MENU_80145CD0, (long)D_8014641C, 2, (long)D_MENU_80145CD8,
    (long)D_80146420, 2, (long)D_MENU_80145CE0, (long)D_80146424, 3, (long)D_MENU_80145CF0,
    (long)D_8014642C,
};
long sf_menu_wait_80146290 = 0xffffffff;
long sf_menu_ids_80146294 = 0x00030607;
char sf_menu_submenu_counts_801462A8[2] = { 3, 13 };
char SfJp_MENU_80146968[1] = { 13 };
long sf_mpad_codes_801463BC[4] = {
    0x00ef0203, 0x01670100, 0x206e0200, 0x01c30703,
};
