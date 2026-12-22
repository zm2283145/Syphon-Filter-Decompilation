/* French PAL release, SUBWAY2 overlay: texts and tables that differ from the US build.
 * Transcribed from the original: texts as strings, pointers by the name of their target.
 * regional/data/objects lists the addresses and regional/data/prove_data.py compares the compiled bytes. */
extern char D_SUBWAY2_80146840[];
extern char D_SUBWAY2_80146850[];
extern const char SfPalF_SUBWAY2_80146D24[];
extern const char SfPalF_SUBWAY2_80146E04[];
extern const char SfPalF_SUBWAY2_80146EEC[];
extern const char SfPalF_SUBWAY2_80146EFC[];
extern const char SfPalF_SUBWAY2_80146F20[];
extern const char SfPalF_SUBWAY2_80146F64[];
extern const char SfPalF_SUBWAY2_80146F88[];
extern const char SfPalF_SUBWAY2_80146FA4[];
extern const char SfPalF_SUBWAY2_80146FC0[];
extern const char SfPalF_SUBWAY2_80146FC8[];
extern const char SfPalF_SUBWAY2_80146FDC[];
extern const char SfPalF_SUBWAY2_80146FEC[];
extern const char SfPalF_SUBWAY2_80147000[];
extern const char SfPalF_SUBWAY2_8014701C[];
extern long SfPalF_SUBWAY2_80147F44[];

const long SfPalF_SUBWAY2_80146D14[4] = {
    1, 1, 1, 0,
};
const char SfPalF_SUBWAY2_80146D24[] = "Tu as sans doute abr\351g\351 son emploi du temps ; il est certainement l\340-bas, avec toi. Aramov et Girdeux sont eux aussi introuvables. Ne laisse pas Rhoemer s'\351chapper du terminal et souviens-toi que tu n'as plus de renforts.";
const char SfPalF_SUBWAY2_80146E04[] = "MESSAGE DE BENTON :\n\nTu as de la chance d'\352tre en vie... Dix immeubles du centre de Washington DC se sont enfonc\351s de 600 m\350tres dans le sol. On dirait que l'explosion du m\351tro faisait partie du plan d'\351vasion pr\351vu par Rhoemer.\n";
const char SfPalF_SUBWAY2_80146EEC[] = "08/23 23h45\n";
const char SfPalF_SUBWAY2_80146EFC[] = "M\351tro d\351truit";
const char SfPalF_SUBWAY2_80146F20[] = "Fais sauter le passage jusqu'\340 la rue et prot\351ge l'agent du CBDC";
const char SfPalF_SUBWAY2_80146F64[] = "Localise la cachette des explosifs";
const char SfPalF_SUBWAY2_80146F88[] = "N'endommage pas les bombes";
const char SfPalF_SUBWAY2_80146FA4[] = "Ne tue pas l'agent du CBDC";
const char SfPalF_SUBWAY2_80146FC0[] = "C4 pris";
const char SfPalF_SUBWAY2_80146FC8[] = "Besoin d'explosifs";
const char SfPalF_SUBWAY2_80146FDC[] = "Passage bloqu\351";
const char SfPalF_SUBWAY2_80146FEC[] = "Conduites de gaz";
const char SfPalF_SUBWAY2_80147000[] = "Conduites de gaz ferm\351es";
const char SfPalF_SUBWAY2_8014701C[16] = "Bombe explos\351e\000\101";  /* left-over bytes fill the end of the section */
long SfPalF_SUBWAY2_80147F44[7] = {
    (long)SfPalF_SUBWAY2_80146E04, (long)SfPalF_SUBWAY2_80146D24, (long)D_SUBWAY2_80146840, (long)SfPalF_SUBWAY2_80146EFC, (long)SfPalF_SUBWAY2_80146EEC, 2,
    (long)SfPalF_SUBWAY2_80147F44,
};
long SfPalF_SUBWAY2_80147F60[3] = {
    (long)SfPalF_SUBWAY2_80146F64, (long)SfPalF_SUBWAY2_80146F20, (long)D_SUBWAY2_80146850,
};
long SfPalF_SUBWAY2_80147F6C[2] = {
    (long)SfPalF_SUBWAY2_80146FA4, (long)SfPalF_SUBWAY2_80146F88,
};
long sf_subway2_word_80147874 = (long)SfPalF_SUBWAY2_80146FC0;
long sf_subway2_word_80147878 = (long)SfPalF_SUBWAY2_80146FC8;
long sf_subway2_word_8014787C = (long)SfPalF_SUBWAY2_80146FDC;
long sf_subway2_word_80147880 = (long)SfPalF_SUBWAY2_80146FEC;
long sf_subway2_word_80147884 = (long)SfPalF_SUBWAY2_80147000;
long sf_subway2_msg_80147888 = (long)SfPalF_SUBWAY2_8014701C;
