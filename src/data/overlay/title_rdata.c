/* TITLE.OVL .rdata: file offset 0x00000-0x007B8 (runtime 0x80146630-0x80146DE8, 1976 bytes), 39 object(s).
 * Transcribed from the retail overlay. Objects start at the addresses the overlay code references,
 * at pointer targets and at string literals; names are the prototype SIPHON.MAP / matched-code names
 * where known, otherwise D_<BANK>_<address> placeholders (authored). Element types are storage widths
 * (32-bit words, pointers name their targets); original declarations are not reconstructed. */

extern char L_TITLE_801480F4[];
extern char L_TITLE_801480FC[];
extern char L_TITLE_80148104[];
extern char L_TITLE_8014810C[];
extern char L_TITLE_80148114[];
extern char L_TITLE_8014811C[];
extern char L_TITLE_80148128[];
extern char L_TITLE_80148178[];
extern char L_TITLE_80148188[];
extern char L_TITLE_801481B8[];
extern char L_TITLE_801481E4[];
extern char L_TITLE_80148270[];
extern char L_TITLE_80148280[];
extern char L_TITLE_80148290[];
extern char L_TITLE_801482B4[];
extern char L_TITLE_801482F8[];
extern char L_TITLE_80148358[];
extern char L_TITLE_801483B0[];
extern char L_TITLE_801483C0[];
extern char L_TITLE_80148410[];
extern char L_TITLE_80148770[];
extern char L_TITLE_801489D8[];
extern char L_TITLE_80148A54[];
extern char L_TITLE_80148B1C[];
extern char L_TITLE_80148C00[];
extern char L_TITLE_80148CD4[];
extern char L_TITLE_80148D88[];
extern char L_TITLE_80148E70[];
extern char L_TITLE_80148F78[];
extern char L_TITLE_80149048[];
extern char L_TITLE_80149154[];
extern char L_TITLE_801491B8[];
extern char L_TITLE_80149328[];
extern char TitleLoadWindow[];
extern char TitlePopMode[];
extern char TitlePopModeUnlessBusy[];

extern const char D_TITLE_80146D8C[];
extern const char D_TITLE_80146D94[];
extern const char D_TITLE_80146DA0[];
extern const char D_TITLE_80146DAC[];

const unsigned int titleOverlayId = 0x00000015;
const unsigned int D_TITLE_80146634[5] = {
    0x00000000, 0x00000001, 0x00000001, 0x00000001,
    0x00000000
};
const char D_TITLE_80146648[16] = "Eidetic Logo";
const char D_TITLE_80146658[12] = "989 Logo";
const char D_TITLE_80146664[100] = "There is no room on MEMORY CARD to save a game.\nPlease insert a different MEMORY CARD and try again";
const char D_TITLE_801466C8[32] = "\n\nOverwrite existing save game?";
const char D_TITLE_801466E8[92] = "\n\nMEMORY CARD doesn't have a \nSyphon Filter slot on it yet.\nWould you like to create one?";
const char D_TITLE_80146744[44] = "\n\nMEMORY CARD isn't formatted.\nFormat now?";
const char D_TITLE_80146770[68] = "\n\nMEMORY CARD has been unexpectedly changed...\n\nPlease try again";
const char D_TITLE_801467B4[56] = "\n\nMEMORY CARD seems to be bad.\nPlease replace and retry";
const char D_TITLE_801467EC[24] = "\n\nMEMORY CARD not found";
const char D_TITLE_80146804[20] = "Reading save data";
const char D_TITLE_80146818[28] = "\n\n\nSearching MEMORY CARD";
const char D_TITLE_80146834[20] = "\n\nFormat complete";
const char TitleMenuTable[16] = "\n\nSave complete";
const char D_TITLE_80146858[4] = "Yes";
const char D_TITLE_8014685C[8] = "\nNo\t";
const char D_TITLE_80146864[24] = "\nPress %x to continue";
const char D_TITLE_8014687C[36] = "\n\nDo you wish to save your game?";
const char D_TITLE_801468A0[8] = "\nCancel";
const char D_TITLE_801468A8[20] = "Choose slot to use\n";
const char D_TITLE_801468BC[20] = "--- Empty Slot ---";
const char D_TITLE_801468D0[160] = "This MEMORY CARD is full.  Syphon Filter requires one block on the MEMORY CARD.  You will not be able to save your game to this MEMORY CARD.  Continue anyway?";
const char D_TITLE_80146970[40] = "\n\nDo you wish to overwrite this slot?";
const char D_TITLE_80146998[12] = "%x select";
const unsigned int mFileHeader[188] = {
    0x01134353, 0x99827282, 0x88829082, 0x8E828F82,
    0x65824081, 0x8C828982, 0x85829482, 0x00009282,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x56B56318, 0x46314E73, 0x35AD3DEF, 0x25292D6B,
    0x1CE72108, 0x14A518C6, 0x0C631084, 0x80000421,
    0xCA9ACCEC, 0xCEDCA9AB, 0xA7889CEE, 0xEED9698A,
    0x753B79DD, 0xDDA58757, 0x3316A6BC, 0xDC74E333,
    0xED45E58B, 0xBA54F25D, 0x358DF469, 0xA734F995,
    0x007FFE67, 0x954EFF50, 0x2EE76AE7, 0x75FA7BFB,
    0x0513A05B, 0x7940A235, 0x9107D229, 0x7721E503,
    0xF11F7467, 0x87626F02, 0xF4CB379A, 0xBA851AD4,
    0xFB4158CC, 0xDDA7304B, 0xFF7459CD, 0xDEB8426F,
    0x15CDAACE, 0xEEC78BD7, 0x111248CC, 0xCDB74111,
    0xECBCDEED, 0xDEEDCBCE, 0xEB9ACEFE, 0xEFEC8BCE,
    0xC95C9DEE, 0xEFD8999C, 0x6637CAEE, 0xEEB5E466,
    0xED56E8DD, 0xEE95F37E, 0x468CF6AD, 0xDD55F996,
    0x117FFE8B, 0xC86EFF52, 0x4EE77AE9, 0xA7FA7BFC,
    0x1724B16C, 0x8A51B347, 0xA418D54A, 0x8953E714,
    0xF42F8899, 0xB9A57E33, 0xF5DC6CDC, 0xDED93BD5,
    0xFB549DEE, 0xEEEC624B, 0xFF959DEE, 0xEFEC747F,
    0x26CDBCEE, 0xEFEAACD7, 0x43246ADC, 0xDED95323,
    0xEECEEEED, 0xDEEEECEE, 0xFECCEFFE, 0xEFFEBDEF,
    0xFE8DDFFE, 0xEFFCBCEF, 0xBC89DEFE, 0xEFE9E8DB,
    0xEE88EEFE, 0xEFE8F7AE, 0x78ADFBFE, 0xEFC7FBB8,
    0x749FFECE, 0xEE9EFF87, 0x9EE98BFC, 0xEAFB8CFD,
    0x5A56C58D, 0xBC84C57A, 0xD97AEB7C, 0xBBA8EA78,
    0xF96FBEDB, 0xCDEB9F86, 0xF7EDBFFE, 0xEFFE7CE7,
    0xFC79EFFE, 0xEFFFC57C, 0xFFBBEEFE, 0xEFFED98F,
    0x47DEDEFE, 0xEFEDCDE8, 0x86568CED, 0xDEEB8557,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    (unsigned int)L_TITLE_80148770, (unsigned int)L_TITLE_801489D8, (unsigned int)L_TITLE_80148A54, (unsigned int)L_TITLE_80148B1C,
    (unsigned int)L_TITLE_80148C00, 0x00000000, (unsigned int)TitlePopMode, (unsigned int)L_TITLE_80148CD4,
    (unsigned int)L_TITLE_80148D88, (unsigned int)L_TITLE_80148D88, 0x00000000, (unsigned int)L_TITLE_80148E70,
    0x00000000, 0x00000000, (unsigned int)L_TITLE_80148F78, (unsigned int)L_TITLE_80149048,
    (unsigned int)L_TITLE_80149048, (unsigned int)L_TITLE_80149154, (unsigned int)L_TITLE_801491B8, 0x00000000,
    (unsigned int)TitleLoadWindow, (unsigned int)L_TITLE_80149328, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, (unsigned int)TitlePopModeUnlessBusy
};
const unsigned int D_TITLE_80146C94[28] = {
    0xFFD1007B, 0xFFD60072, 0xFFD1FF85, 0xFFD6FF8A,
    0xFFDAFF7C, 0xFFDCFF84, 0x0026FF7C, 0x001CFF84,
    0x0030FF86, 0x0026FF8E, 0x0035FF8B, 0x0026FF98,
    0x0035FFF0, 0x0026FFEB, 0x002BFFFA, 0x0026FFF6,
    0x002B0078, 0x00260065, 0x001F0084, 0x001F006C,
    0x00050084, 0x0004006C, 0xFFFD0084, 0xFFF80078,
    0xFFDA0084, 0xFFDC0078, 0xFFD1007B, 0xFFD60072
};
const char D_TITLE_80146D04[12] = "bin/title.c";
const char D_TITLE_80146D10[16] = "BASCUS-94240";
const unsigned int D_TITLE_80146D20[26] = {
    0x00000000, (unsigned int)L_TITLE_801480FC, (unsigned int)L_TITLE_8014811C, (unsigned int)L_TITLE_801480F4,
    (unsigned int)L_TITLE_80148114, (unsigned int)L_TITLE_8014810C, (unsigned int)L_TITLE_80148128, (unsigned int)L_TITLE_80148104,
    0x00000000, (unsigned int)L_TITLE_80148188, (unsigned int)L_TITLE_80148188, (unsigned int)L_TITLE_80148178,
    (unsigned int)L_TITLE_801481E4, (unsigned int)L_TITLE_801481B8, (unsigned int)L_TITLE_80148188, (unsigned int)L_TITLE_80148188,
    0x00000000, (unsigned int)L_TITLE_80148270, (unsigned int)L_TITLE_80148280, (unsigned int)L_TITLE_80148290,
    (unsigned int)L_TITLE_801482B4, (unsigned int)L_TITLE_801482F8, (unsigned int)L_TITLE_80148358, (unsigned int)L_TITLE_80148410,
    (unsigned int)L_TITLE_801483B0, (unsigned int)L_TITLE_801483C0
};
const unsigned int D_TITLE_80146D88 = 0x00000000;
const char D_TITLE_80146D8C[8] = "NEW.TIM";
const char D_TITLE_80146D94[12] = "LOAD.TIM";
const char D_TITLE_80146DA0[12] = "VIDEO.TIM";
const char D_TITLE_80146DAC[12] = "SEARCH.TIM";
const unsigned int D_TITLE_80146DB8[4] = {
    (unsigned int)D_TITLE_80146D8C, (unsigned int)D_TITLE_80146D94, (unsigned int)D_TITLE_80146DA0, (unsigned int)D_TITLE_80146DAC
};
const char D_TITLE_80146DC8[20] = "\\COMMON\\TITLE.HOG;1";
const char D_TITLE_80146DDC[4] = "*";
const char D_TITLE_80146DE0[8] = "%d:%02d";
