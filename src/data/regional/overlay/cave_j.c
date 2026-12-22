/* Japanese release, CAVE overlay: texts and tables that differ from the US build.
 * Transcribed from the original: texts as strings, pointers by the name of their target.
 * regional/data/objects lists the addresses and regional/data/prove_data.py compares the compiled bytes. */
extern char D_CAVE_80146DA4[];
extern char D_CAVE_80146DB8[];
extern char D_CAVE_80146DEC[];
extern char D_CAVE_80146DF0[];
extern const char SfJp_CAVE_801474A4[];
extern const char SfJp_CAVE_801474DC[];
extern const char SfJp_CAVE_801475C4[];

const long SfJp_CAVE_80146D0C[4] = {
    1, 1, 1, 0,
};
const char SfJp_CAVE_801474A4[] = "Power-On elevator";
const char SfJp_CAVE_801474DC[] = "Get codes to stop missile";
const char SfJp_CAVE_801475C4[] = "Elevator On";
long SfJp_CAVE_8014A368[3] = {
    (long)SfJp_CAVE_801474A4, (long)D_CAVE_80146DB8, (long)D_CAVE_80146DA4,
};
long SfJp_CAVE_8014A374[3] = {
    (long)SfJp_CAVE_801474DC, (long)D_CAVE_80146DF0, (long)D_CAVE_80146DEC,
};
long sf_cave_word_80149CD4 = (long)SfJp_CAVE_801475C4;
