/* All five PAL releases: tables that differ from the US build and are the same in every PAL release.
 * Transcribed from the original: texts as strings, pointers by the name of their target.
 * regional/data/objects lists the addresses and regional/data/prove_data.py compares the compiled bytes. */
extern char D_8011844C[];

const long sf_ui_descriptions[12] = {
    0x020000ff, 0x02040202, 0x03090306, 0x030f030c, 0x02150312, 0x03190217,
    0x021f031c, 0x02230221, 0x022b0325, 0x012a0228, 0x013d023b, 0x0000023e,
};
const long SfInterfaceBoxColors[4] = {
    0x00ff9696, 0x006464ff, 0x0064ff64, 0x006464ff,
};
const long SfMeterOrigins = 0xff9aff52;
const long SfData_80011B7C[4] = {
    0xff9aff52, 0xffb8ff52, 0xffa9ff52, 0,
};
long sf_bullet_texture_ids[26] = {
    0, 0, 1, 0, 0, 5,
    5, 0, 0, 0, 5, 2,
    3, 0, 0, 0, 0, 0,
    2, 0, 4, 5, 5, 0,
    0, 0,
};
long SfCompassRects[32] = {
    0x0050ff7f, 0x00100003, 0, 0, 0x0044ff75, 0xfffe000d,
    0x0044ff7f, 0x00080003, 0x0044ff5d, 0xfffe0014, 0, 0,
    0x0044ff4c, 0xfffe000d, 0x0044ff4f, 0x0008fffd, 0x0050ff4f, 0x0010fffd,
    0, 0, 0x006cff4c, 0x0002000d, 0x006cff4f, 0xfff8fffd,
    0x006cff5d, 0x00020014, 0, 0, 0x006cff75, 0x0002000d,
    0x006cff7f, 0xfff80003,
};
long SfInterfaceModeSteps[8] = {
    0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff,
    0xffffffff, 0xffffffff,
};
long SfPalFrameSync = 0;
long gMoveRequestCount = 0x00010000;
long gDefaultDisplayPriority = 2;
long gCamera = (long)D_8011844C;
long SfGcData_80115D88[2] = {
    0, 0x01000180,
};
long SfCasHipTableDirty = 1;
long gObjectMovieDoneCallback = 0;
char SfMovieNameFormat[] = "\\CUT\\%s";
char SfMovieStallName[] = "MOVIE";
long gSniperView = 0x008000c0;
long SfSniperViewFlagA = 0;
long SfWord_80115EA4 = 0;
long SfHalf_80115EAA = 0x0000ffff;
long SfSpriteInterfaceColor = 0x00ffffff;
long SfInterfaceCameraView[2] = {
    0, 0x01000180,
};
long mWhichBoneIsHitInit = 1;
long SfSoundExciteShootByte = 0;
long SfSoundExciteChaseLevel = 0;
long SfWord_80116804 = 0;
long SfWord_80116808 = 0;
long SfWord_8011680C = 0xffffffff;
long SfLosQuickLength = 0x00000101;
long gVramHogCount = 0;
long SfTextCameraView[2] = {
    0, 0x01000180,
};
long SfTextRevealSoundTick = 0;
long gObjectInteractionCallback = 0;
long SfByte_801163B1 = 0;
long dTicks = 0;
long SfJpLastWaitCount = 0xfffef20f;
long SfPalVideoClear[2] = {
    0, 0x02000400,
};
