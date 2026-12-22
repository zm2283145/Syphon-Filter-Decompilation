/* Japanese release, SUBWAY2 overlay: texts and tables that differ from the US build.
 * Transcribed from the original: texts as strings, pointers by the name of their target.
 * regional/data/objects lists the addresses and regional/data/prove_data.py compares the compiled bytes. */
extern char D_SUBWAY2_80146850[];
extern const char SfJp_SUBWAY2_80146F28[];
extern const char SfJp_SUBWAY2_80146F48[];
extern const char SfJp_SUBWAY2_80146F8C[];
extern const char SfJp_SUBWAY2_80146F9C[];
extern const char SfJp_SUBWAY2_80146FD8[];

const long SfJp_SUBWAY2_80146D0C[4] = {
    1, 1, 1, 0,
};
const char SfJp_SUBWAY2_80146F28[] = "Destroy passage to protect CBDC";
const char SfJp_SUBWAY2_80146F48[] = "Discover bombs";
const char SfJp_SUBWAY2_80146F8C[] = "C4 Bomb taken";
const char SfJp_SUBWAY2_80146F9C[] = "Need Bomb";
const char SfJp_SUBWAY2_80146FD8[16] = "Bomb Detonated\000\126";  /* left-over bytes fill the end of the section */
long SfJp_SUBWAY2_80147F1C[3] = {
    (long)SfJp_SUBWAY2_80146F48, (long)SfJp_SUBWAY2_80146F28, (long)D_SUBWAY2_80146850,
};
long sf_subway2_word_80147874 = (long)SfJp_SUBWAY2_80146F8C;
long sf_subway2_word_80147878 = (long)SfJp_SUBWAY2_80146F9C;
long sf_subway2_msg_80147888 = (long)SfJp_SUBWAY2_80146FD8;
