/* Japanese release, PARK overlay: texts and tables that differ from the US build.
 * Transcribed from the original: texts as strings, pointers by the name of their target.
 * regional/data/objects lists the addresses and regional/data/prove_data.py compares the compiled bytes. */
extern char D_PARK_80146838[];
extern const char SfJp_PARK_80146F24[];
extern const char SfJp_PARK_80146F30[];
extern const char SfJp_PARK_80146F48[];
extern const long SfJp_PARK_80146F54;
extern const char SfJp_PARK_80146FEC[];
extern const char SfJp_PARK_80147000[];
extern const char SfJp_PARK_8014701C[];
extern const char SfJp_PARK_80147038[];
extern const char SfJp_PARK_8014704C[];
extern const char SfJp_PARK_80147060[];

const long SfJp_PARK_80146D0C[4] = {
    1, 1, 1, 0,
};
const char SfJp_PARK_80146F24[] = "Kill Marcos";
const char SfJp_PARK_80146F30[] = "Check terrorist comm.";
const char SfJp_PARK_80146F48[] = "Rescue CBDC";
const long SfJp_PARK_80146F54 = 0;
const char SfJp_PARK_80146FEC[] = "Discover %d bombs";
const char SfJp_PARK_80147000[] = "Discover %d remaining bombs";
const char SfJp_PARK_8014701C[] = "Discover %d remaining bomb";
const char SfJp_PARK_80147038[] = "%d Bombs Remaining";
const char SfJp_PARK_8014704C[] = "%d Bomb Remaining";
const char SfJp_PARK_80147060[] = "Communications damaged";
long SfJp_PARK_80149264[5] = {
    (long)&SfJp_PARK_80146F54, (long)SfJp_PARK_80146F48, (long)SfJp_PARK_80146F30, (long)SfJp_PARK_80146F24, (long)D_PARK_80146838,
};
long ParkCountTexts[3] = {
    (long)SfJp_PARK_80146FEC, (long)SfJp_PARK_80147000, (long)SfJp_PARK_8014701C,
};
long ParkDefuseFormats[2] = {
    (long)SfJp_PARK_80147038, (long)SfJp_PARK_8014704C,
};
long sf_park_msg_80148BD8 = (long)SfJp_PARK_80147060;
