/* All five PAL releases, TITLE overlay: tables that differ from the US build and are the same in every PAL release.
 * Transcribed from the original: texts as strings, pointers by the name of their target.
 * regional/data/objects lists the addresses and regional/data/prove_data.py compares the compiled bytes. */
extern char D_TITLE_80146D8C[];
extern char D_TITLE_80146D94[];
extern char D_TITLE_80146DAC[];
extern char TitleAdvanceAttractMovie[];
extern char TitleBuildSlotTimes[];
extern char TitleHighlightMenu[];
extern char TitleLoadWindow[];
extern char TitleMainMenuSelect[];
extern char TitleMessageDone[];
extern char TitleMoveMenuHighlight[];
extern char TitleMoveSaveSlot[];
extern char TitlePlayIntro[];
extern char TitlePopMode[];
extern char TitlePopModeUnlessBusy[];
extern char TitleSelectCardAction[];
extern char TitleSelectSaveSlot[];
extern char TitleSlotMenuSelect[];
extern char TitleStartAttractMovie[];
extern char TitleUpdateCardMenuSprites[];

const long sf_tcard_empty_80146634 = 0;
const long sf_title_file_header_801469A4[160] = {
    0x01114353, 0x99827282, 0x88829082, 0x8e828f82, 0x65824081, 0x8c828982,
    0x85829482, 0x00009282, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0x56b56318, 0x46314e73, 0x35ad3def, 0x25292d6b, 0x1ce72108, 0x14a518c6,
    0x0c631084, 0x80000421, 0xca9accec, 0xcedca9ab, 0xa7889cee, 0xeed9698a,
    0x753b79dd, 0xdda58757, 0x3316a6bc, 0xdc74e333, 0xed45e58b, 0xba54f25d,
    0x358df469, 0xa734f995, 0x007ffe67, 0x954eff50, 0x2ee76ae7, 0x75fa7bfb,
    0x0513a05b, 0x7940a235, 0x9107d229, 0x7721e503, 0xf11f7467, 0x87626f02,
    0xf4cb379a, 0xba851ad4, 0xfb4158cc, 0xdda7304b, 0xff7459cd, 0xdeb8426f,
    0x15cdaace, 0xeec78bd7, 0x111248cc, 0xcdb74111, 0xecbcdeed, 0xdeedcbce,
    0xeb9acefe, 0xefec8bce, 0xc95c9dee, 0xefd8999c, 0x6637caee, 0xeeb5e466,
    0xed56e8dd, 0xee95f37e, 0x468cf6ad, 0xdd55f996, 0x117ffe8b, 0xc86eff52,
    0x4ee77ae9, 0xa7fa7bfc, 0x1724b16c, 0x8a51b347, 0xa418d54a, 0x8953e714,
    0xf42f8899, 0xb9a57e33, 0xf5dc6cdc, 0xded93bd5, 0xfb549dee, 0xeeec624b,
    0xff959dee, 0xefec747f, 0x26cdbcee, 0xefeaacd7, 0x43246adc, 0xded95323,
    0xeeceeeed, 0xdeeeecee, 0xfecceffe, 0xeffebdef, 0xfe8ddffe, 0xeffcbcef,
    0xbc89defe, 0xefe9e8db, 0xee88eefe, 0xefe8f7ae, 0x78adfbfe, 0xefc7fbb8,
    0x749ffece, 0xee9eff87, 0x9ee98bfc, 0xeafb8cfd, 0x5a56c58d, 0xbc84c57a,
    0xd97aeb7c, 0xbba8ea78, 0xf96fbedb, 0xcdeb9f86, 0xf7edbffe, 0xeffe7ce7,
    0xfc79effe, 0xefffc57c, 0xffbbeefe, 0xeffed98f, 0x47dedefe, 0xefedcde8,
    0x86568ced, 0xdeeb8557, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0,
};
const long sf_tpad_select_80146C24[7] = {
    (long)TitleMainMenuSelect, (long)TitleMessageDone, (long)TitleSelectCardAction, (long)TitleAdvanceAttractMovie, (long)TitleSelectSaveSlot, 0,
    (long)TitlePopMode,
};
const long sf_title_cursor_handlers_80146C40[7] = {
    (long)TitleMoveSaveSlot, (long)TitleMoveMenuHighlight, (long)TitleMoveMenuHighlight, 0, (long)TitleSlotMenuSelect, 0,
    0,
};
const long sf_title_enter_handlers_80146C5C[7] = {
    (long)TitlePlayIntro, (long)TitleHighlightMenu, (long)TitleHighlightMenu, (long)TitleStartAttractMovie, (long)TitleBuildSlotTimes, 0,
    (long)TitleLoadWindow,
};
const long sf_texec_handlers_80146C78[7] = {
    (long)TitleUpdateCardMenuSprites, 0, 0, 0, 0, 0,
    (long)TitlePopModeUnlessBusy,
};
const long sf_tlspr_names_80146DB8[3] = {
    (long)D_TITLE_80146D8C, (long)D_TITLE_80146D94, (long)D_TITLE_80146DAC,
};
long SfTitleVibrationWasOn = 0;
long TitleShortB = 0;
long mTitleMode = 7;
long sf_title_menu_items_8014A8B4[4] = {
    2, 2, 2, 0,
};
long sf_tpad_songs_8014A8FC = 0x00e70000;
