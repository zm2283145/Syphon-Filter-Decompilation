/* SF1 unit: main_a_retail part 183 of 278 */
/* WhereIsThisFilePlease: retail 0x8006AF74, 92 bytes; prototype 0x80069EAC (SIPHON.MAP). */
int32_t WhereIsThisFilePlease(char *name)
{
    typedef struct { uint8_t pos[4]; uint32_t size; char name[16]; } SfCdFile;
    extern int32_t EGSFileSearchCD(void *entry, const char *name);
    extern int32_t CDPosToLong(const uint8_t *position);
#ifdef SF_PS1_MATCHING
    extern int printf(const char *format, ...);
#define SF_WHERE_PRINTF printf
#else
#define SF_WHERE_PRINTF sf_host_printf_s
#endif
    SfCdFile file;
    int32_t position;
    if (EGSFileSearchCD(&file, name) != 0) {
        position = CDPosToLong(file.pos);
    } else {
        SF_WHERE_PRINTF("WhereIsThisFilePlease: Error finding file ->%s\n", name);
        position = 0;
    }
    return position;
#undef SF_WHERE_PRINTF
}


/* SF1 unit: main_a_retail part 144 of 278 */
/* CanIHaveTheCDPlease: retail 0x8006AFD0, 8 bytes; prototype 0x80069F08 (SIPHON.MAP). */
int32_t CanIHaveTheCDPlease(void)
{
    return 1;
}


/* SF1 unit: demo_map_matches part 54 of 270 */
/* 0x8006AFD8: SoundSetupFootsteps (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Sets up the per-surface footstep sound table for the current level: a jump table on the level number fills all 26 surface entries with the level's default sample and then overrides selected surfaces. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SoundSetupFootsteps(void)
{
    extern int16_t sfSsfLevel __asm__("gSysInfo");
    extern uint8_t sfSsfStep[] __asm__("gSoundFootstep");
    int32_t i;

#define SF_SSF_FILL(v) { uint8_t c = (v); uint8_t *a = sfSsfStep; for (i = 25; i >= 0; i--) a[i] = c; }
    switch (sfSsfLevel) {
    case 0:
    case 1:
    case 2:
    case 20:
        SF_SSF_FILL(43);
        sfSsfStep[14] = 40;
        sfSsfStep[2] = 46;
        sfSsfStep[15] = 46;
        break;
    case 3:
        SF_SSF_FILL(52);
        sfSsfStep[12] = 52;
        sfSsfStep[11] = 43;
        sfSsfStep[14] = 43;
        break;
    case 4:
        SF_SSF_FILL(43);
        break;
    case 5:
    case 6:
        SF_SSF_FILL(43);
        sfSsfStep[3] = 40;
        sfSsfStep[20] = 58;
        sfSsfStep[13] = 58;
        sfSsfStep[2] = 61;
        sfSsfStep[19] = 40;
        sfSsfStep[14] = 40;
        sfSsfStep[15] = 46;
        break;
    case 7:
    case 9:
    case 10:
        SF_SSF_FILL(55);
        sfSsfStep[11] = 43;
        sfSsfStep[15] = 61;
        break;
    case 8:
        SF_SSF_FILL(43);
        break;
    case 11:
    case 12:
    case 13:
        SF_SSF_FILL(43);
        sfSsfStep[20] = 58;
        sfSsfStep[13] = 58;
        sfSsfStep[12] = 40;
        break;
    case 14:
    case 15:
        SF_SSF_FILL(40);
        sfSsfStep[20] = 58;
        sfSsfStep[13] = 58;
        sfSsfStep[2] = 61;
        break;
    case 16:
        SF_SSF_FILL(43);
        sfSsfStep[20] = 58;
        sfSsfStep[13] = 58;
        sfSsfStep[2] = 61;
        sfSsfStep[15] = 46;
        break;
    case 17:
    case 18:
        SF_SSF_FILL(40);
        sfSsfStep[2] = 46;
        sfSsfStep[15] = 46;
        sfSsfStep[20] = 58;
        sfSsfStep[13] = 58;
        break;
    case 19:
        SF_SSF_FILL(43);
        sfSsfStep[15] = 46;
        break;
    }
#undef SF_SSF_FILL
}
#endif


/* SF1 unit: demo_map_matches part 57 of 270 */
/* 0x8006B2D4: SysInitSound (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Initialises the sound system: opens the sound hog until it succeeds, clears the song handles, waits for the SPU with a retry, loads the player, ambient, radio and music banks, registers the XA and MIDI blocks and restores the master volumes and stereo flag. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SysInitSound(int32_t name, int32_t arg1)
{
    struct sfSisSlot { int32_t type, song, source; };
    extern int32_t *D_801167E8;
    extern void *D_8011601C;
    extern int32_t *SfWord_801167F0;
    extern void *SfWord_801167F4;
    extern uint8_t SfByte_80116024;
    extern uint8_t SfSoundExciteShootByte;
    extern int32_t SfSoundExciteChaseLevel;
    extern int32_t SfWord_80116804;
    extern int32_t SfWord_80116808;
    extern int32_t SfWord_8011680C;
    extern int8_t SfSoundMasterVolume;
    extern int8_t SfByte_80116021;
    extern int8_t SfByte_80116022;
    extern uint8_t SfSoundStereoFlag;
    extern char D_80116028[];
    extern char D_80116030[];
    extern char D_80116038[];
    extern char D_80116040[];
    extern char D_80012174[];
    extern char D_80012180[];
    extern int32_t SfSongHandles[];
    extern struct sfSisSlot sfSisSlots[] __asm__("SfData_8011E8C8");
    extern int32_t sfSisOpen(int32_t name, int32_t arg, void ***hog) __asm__("EGSHogOpen");
    extern int32_t sfSisCount(void **hog) __asm__("EGSHogGetBlockCount");
    extern int32_t sfSisBlock(void **hog, int32_t i, void **out) __asm__("EGSHogGetBlock");
    extern int32_t sfSisBlockName(void **hog, int32_t i, char **out) __asm__("EGSHogGetBlockName");
    extern int32_t sfSisByName(void *hog, char *name, void **out) __asm__("EGSHogGetBlockByName");
    extern void sfSisAssert(int32_t a, int32_t b, char *file, int32_t line) __asm__("EGSDebugAssert");
    extern char *sfSisStrcpy(char *d, char *s) __asm__("strcpy");
    extern int32_t sfSisStrlen(char *s) __asm__("strlen");
    extern int32_t sfSisStrcmp(char *a, char *b) __asm__("strcmp");
    extern int32_t sfSisVab(void *vh, void *vb) __asm__("SoundRegisterVABWhole");
    extern int16_t sfSisVabDone(void) __asm__("SoundRegisterVABComplete");
    extern void sfSisFree(void *p) __asm__("EGSMemFree");
    extern void sfSisMidi(void *p) __asm__("SoundRegisterMIDI");
    extern void sfSisLoaded(int32_t a, int32_t b) __asm__("SetupAllLoaded");
    extern void sfSisReverbOn(void) __asm__("ReverbOn");
    extern void sfSisFootsteps(void) __asm__("SoundSetupFootsteps");
    extern void sfSisMaster(int32_t ch, int32_t vol) __asm__("SetMasterVolume");
    extern void sfSisStereo(int32_t mode) __asm__("SetStereoMode");
    extern void sfSisExcite(int32_t level) __asm__("SysSetMusicExciteLevel");
    extern void sfSisFinish(void) __asm__("SysSoundResetXARequests");
    char buf[32];
    void **hog;
    void *vb;
    char *blockName;
    void *vh;
    int32_t count;
    int32_t i;
    int32_t bank = 0;
    uint32_t j;

    if (name == 0) {
        return;
    }
retry:
    while (sfSisOpen(name, arg1, &hog) != 0) {
    }
    D_801167E8 = (int32_t *)*hog + *(int32_t *)*hog;
    for (i = 3; i >= 0; i--) {
        SfSongHandles[i] = 0;
    }
    count = sfSisCount(hog);
    if (count >= 10) {
        sfSisAssert(1, 0, D_80012174, 449);
    }
    for (i = 0; i < count; i++) {
        sfSisBlock(hog, i, &vb);
        sfSisBlockName(hog, i, &blockName);
        sfSisStrcpy(buf, blockName);
        buf[(uint8_t)sfSisStrlen(buf) - 1] = 'H';
        sfSisByName(D_8011601C, buf, &vh);
        if (sfSisStrcmp(blockName, D_80116028) == 0) {
            bank = 1;
        } else if (sfSisStrcmp(blockName, D_80116030) == 0) {
            bank = 0;
        } else if (sfSisStrcmp(blockName, D_80116038) == 0) {
            bank = 2;
        } else if (sfSisStrcmp(blockName, D_80012180) == 0) {
            bank = 3;
        }
        SfSongHandles[bank] = sfSisVab(vh, vb);
        j = 0;
        while (!sfSisVabDone() && j++ < 25000) {
        }
        if (j >= 25000) {
            goto retry;
        }
    }
    sfSisFree(D_801167E8);
    if (sfSisByName(D_8011601C, D_80116040, &SfWord_801167F4) == 0) {
        sfSisMidi(SfWord_801167F4);
    }
    if (*D_801167E8 != 0) {
        sfSisMidi(SfWord_801167F0 = D_801167E8 + *D_801167E8);
    } else {
        SfWord_801167F0 = 0;
    }
    sfSisLoaded(3, 5);
    sfSisReverbOn();
    SfByte_80116024 = 1;
    SfSoundExciteShootByte = 0;
    SfSoundExciteChaseLevel = 0;
    SfWord_80116804 = 0;
    SfWord_80116808 = 0;
    SfWord_8011680C = -1;
    for (i = 0; i < 10; i++) {
        sfSisSlots[i].type = -1;
        sfSisSlots[i].song = -1;
        sfSisSlots[i].source = 0;
    }
    sfSisFootsteps();
    sfSisMaster(0, SfSoundMasterVolume);
    sfSisMaster(1, SfByte_80116021);
    sfSisMaster(2, SfByte_80116022);
    sfSisStereo(SfSoundStereoFlag);
    sfSisExcite(1);
    sfSisFinish();
}
#endif


/* SF1 unit: demo_map_matches part 44 of 270 */
/* 0x8006B618: SysInitMenuSoundBank (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Loads the in-game XA header and the BEEPSX VAB header/body through the shared sound file-name buffer, registers them and waits for the VAB transfer, then restores the heap. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SysInitMenuSoundBank(void)
{
    typedef struct SfImsName { char text[20]; } SfImsName;
    extern SfImsName SfSoundFileName;
    extern SfImsName SfSoundFileIngameXH;
    extern SfImsName SfSoundFileBeepVH;
    extern SfImsName SfSoundFileBeepVB;
    extern int32_t SfVabHandleMenu;
    extern int32_t sfImsXA __asm__("SfWord_801167F8");
    extern int32_t sfImsLoad(void *name, void **out, int32_t flags) __asm__("SysLoadData");
    extern int32_t sfImsRegisterXA(void *xh) __asm__("SoundRegisterXA");
    extern int32_t sfImsRegisterVAB(void *vh, void *vb) __asm__("SoundRegisterVABWhole");
    extern int16_t sfImsVABComplete(void) __asm__("SoundRegisterVABComplete");
    extern void sfImsSetupAllLoaded(int32_t a, int32_t b) __asm__("SetupAllLoaded");
    extern void *sfImsGetHeap(void) __asm__("EGSMemGetHeap");
    extern void sfImsSetHeap(void *heap) __asm__("EGSMemSetHeap");
    void *xh;
    void *vh;
    void *vb;
    void *heap;

    SfSoundFileName = SfSoundFileIngameXH;
    sfImsLoad(&SfSoundFileName, &xh, 0);
    sfImsXA = sfImsRegisterXA(xh);
    SfSoundFileName = SfSoundFileBeepVH;
    sfImsLoad(&SfSoundFileName, &vh, 0);
    heap = sfImsGetHeap();
    SfSoundFileName = SfSoundFileBeepVB;
    sfImsLoad(&SfSoundFileName, &vb, 0);
    if (vb != 0 && vh != 0) {
        SfVabHandleMenu = sfImsRegisterVAB(vh, vb);
        while (!sfImsVABComplete()) {
        }
    }
    sfImsSetupAllLoaded(3, 5);
    sfImsSetHeap(heap);
}
#endif


/* SF1 unit: main_a_retail part 107 of 278 */
/* SysSoundSetStereoFlag: retail 0x8006B7EC, 44 bytes; prototype 0x8006A498 (SIPHON.MAP). */
void SysSoundSetStereoFlag(int32_t flag)
{
    extern uint8_t SfSoundStereoFlag;
    extern void SetStereoMode(int32_t mode);
    SetStereoMode(flag);
    SfSoundStereoFlag = (uint8_t)flag;
}

/* SysSoundGetStereoFlag: retail 0x8006B818, 12 bytes; prototype 0x8006A4C4 (SIPHON.MAP). */
uint8_t SysSoundGetStereoFlag(void)
{
    extern uint8_t SfSoundStereoFlag;
    return SfSoundStereoFlag;
}


/* SF1 unit: main_a_retail part 42 of 278 */
/* SysSoundSetMasterVolume: retail 0x8006B824, 48 bytes; prototype 0x8006A4D0 (SIPHON.MAP). */
void SysSoundSetMasterVolume(int32_t index, int32_t volume)
{
    extern int8_t SfSoundMasterVolume[];
    extern void SetMasterVolume(int32_t index, int32_t volume);
    SfSoundMasterVolume[index] = (int8_t)volume;
    SetMasterVolume(index, (int16_t)volume);
}

/* CollisionInit: retail 0x8006E064, 32 bytes; prototype 0x8006E37C (SIPHON.MAP). */
int32_t CollisionInit(void)
{
    extern void FriendlyInit(void);
    FriendlyInit();
    return 1;
}


/* SF1 unit: main_a_retail part 19 of 278 */
/* SysSoundGetMasterVolume: retail 0x8006B854, 20 bytes; prototype 0x8006A500 (SIPHON.MAP). */
int32_t SysSoundGetMasterVolume(int32_t index)
{
    extern int8_t SfSoundMasterVolume[];
    return SfSoundMasterVolume[index];
}


/* SF1 unit: claude_main_r3 part 21 of 35 */
/* 0x8006B868: SysStopSound (prototype MAP name). When sound is loaded, stops all songs, switches reverb off, releases the two MIDI blocks and the XA block and the four song sound blocks, then clears the loaded flag. Match-main round 3, reconstructed from the US retail executable. */
void SysStopSound(void)
{
    extern uint8_t SfByte_80116024;
    extern int32_t SfWord_801167F4;
    extern int32_t SfWord_801167F0;
    extern int32_t SfWord_801167F8;
    extern int32_t SfSongHandles[];
    extern void ReleaseMIDI(int32_t midi);
    int32_t i;

    if (SfByte_80116024 != 0) {
        SysStopAllSongs();
        ReverbOff();
        if (SfWord_801167F4 != 0)
            ReleaseMIDI(SfWord_801167F4);
        if (SfWord_801167F0 != 0)
            ReleaseMIDI(SfWord_801167F0);
        ReleaseXA((SfXABlock *)(uintptr_t)SfWord_801167F8);
        for (i = 0; i < 4; i++)
            ReleaseOneSoundBlock((SfSoundBlock *)(uintptr_t)SfSongHandles[i]);
        SfByte_80116024 = 0;
    }
}


/* SF1 unit: main_a_retail_state part 6 of 15 */
/* US 0x8006B90C: attenuates positional sound and computes camera-relative pan. */
#ifdef SF_PS1_MATCHING
void sub_8006B90C(int32_t type, int32_t song, int32_t source, int32_t position,
                  int16_t *outVolume, int16_t *outPan)
{
    typedef struct { int32_t x, y, z, pad; } Vec;
    typedef struct {
        uint8_t reserved00[20];
        Vec position;
    } Frame;
    typedef struct {
        uint8_t reserved00[12];
        Frame *frame;
    } Anim;
    typedef struct {
        uint8_t reserved00[2];
        int16_t id;
        uint32_t reserved04;
        Anim *anim;
    } Object;
    typedef struct {
        uint8_t reserved00[24];
        Vec position;
        uint8_t reserved28[36];
    } ObjectRecord;
    typedef struct { Frame *frame; } DisplayCamera;
    typedef struct { DisplayCamera *view; } Camera;
    extern Camera *soundCamera __asm__("gCamera");
    extern ObjectRecord *soundRecords __asm__("gameObjectsInfo");
    extern int16_t currentLevel __asm__("gSysInfo");
    extern int32_t soundHandles[] __asm__("SfSongHandles");
    extern int8_t SfByte_80116022;
    extern int32_t soundVolume(int32_t, int16_t, int32_t) __asm__("GetSoundVol");
    extern void soundTransform(Vec *, void *, Frame *, Vec *) __asm__("EGSFrameTransformPoint");
    extern int32_t ratan2(int32_t, int32_t);
    Object *object = (Object *)(uintptr_t)source;
    Vec *fallback = (Vec *)(uintptr_t)position;
    int16_t volume, pan;

    if ((object && object->id != gPlayerOffset) || fallback) {
        Vec listener, point, relative;
        int32_t distance, baseVolume, attenuation, angle;

        if (object) {
            if (!object->anim) {
                ObjectRecord *record = (ObjectRecord *)((uint32_t)object->id * sizeof(ObjectRecord)
                                                        + (uintptr_t)soundRecords);
                point.x = record->position.x;
                point.y = record->position.y;
                point.z = record->position.z;
            } else {
                point.x = object->anim->frame->position.x;
                point.y = object->anim->frame->position.y;
                point.z = object->anim->frame->position.z;
                point.y = -point.y;
            }
        } else {
            point.x = fallback->x;
            point.y = fallback->y;
            point.z = fallback->z;
        }
        listener.x = soundCamera->view->frame->position.x;
        listener.y = soundCamera->view->frame->position.y;
        listener.z = soundCamera->view->frame->position.z;
        listener.y = -listener.y;
        EGSGeometryINT_GetDistancePointToPoint(&listener.x, &point.x, &distance);
        if (type == 4)
            baseVolume = 127;
        else
            baseVolume = soundVolume(soundHandles[type], (int16_t)song, -1);
        distance -= 640;
        if (distance < 0)
            distance = 0;
        if ((type == 2 && (uint32_t)(song - 29) < 4 && currentLevel != 18)
            || (type == 1 && (uint32_t)(song - 38) < 4 && currentLevel == 0)
            || (type == 0 && song == 11))
            attenuation = 1600;
        else if (type == 4)
            attenuation = 1920;
        else
            attenuation = 3840;
        volume = baseVolume - (int16_t)baseVolume * distance / attenuation;
        if (volume <= 0) {
            if (type == 0 && (uint32_t)song < 2)
                volume = 30;
            else
                volume = 0;
        }
        soundTransform(&point, 0, soundCamera->view->frame, &relative);
        angle = ratan2(relative.x, relative.z) * 360;
        pan = (uint32_t)angle >> 12;
        if (angle < 0)
            pan = -(-angle >> 12);
        if (pan < 0)
            pan += 360;
    } else {
        if (type == 4) {
            uint8_t rawVolume = SfByte_80116022;
            pan = -1;
            volume = (int8_t)rawVolume;
        } else {
            volume = -1;
            pan = -1;
        }
    }
    *outVolume = volume;
    *outPan = pan;
}
#else
void iSndCalcVolPan(int32_t a0, int32_t a1, int32_t a2, int32_t a3, int16_t * a4, int16_t * a5)
{
    uint32_t args[6];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    args[2] = (uint32_t)(uintptr_t)a2;
    args[3] = (uint32_t)(uintptr_t)a3;
    args[4] = (uint32_t)(uintptr_t)a4;
    args[5] = (uint32_t)(uintptr_t)a5;
    (void)sf_draft_call(0x8006B90Cu, 6u, args);
}
#endif

/* SF1 unit: demo_map_matches part 5 of 270 */
/* 0x8006BC98: SysPlaySong (prototype MAP name; counterpart 0x8006A7F8). Plays a song: type 3 starts the music underscore at default volume/pan; otherwise computes volume and pan from the source (iSndCalcVolPan), starts the sound through PlaySoundVolPan (falling back to the song id as handle) and, for looping songs with a source, records {type, handle, source} in the first free looping-song table entry. Returns the handle (-1 for the underscore). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int16_t SysPlaySong(int32_t type, int32_t song, int32_t source, int32_t position)
{
    typedef struct { int32_t type; int32_t song; int32_t source; } SfLoopingSong;
    extern int32_t SfSongHandles[];
    extern SfLoopingSong SfData_8011E8C8[];
    extern int32_t SfWord_80116804;
    extern void iSndCalcVolPan(int32_t type, int32_t song, int32_t source, int32_t position, int16_t *vol, int16_t *pan);
    extern int32_t PlaySoundVolPan(void *block, int16_t id, int16_t volume, int16_t pan);
    int32_t handle;
    int16_t vol;
    int16_t pan;
    int32_t i;

    handle = -1;
    if (type == 3) {
        PlayMusicUnderscoreVolPan((void *)SfSongHandles[3], song, -2, -2);
    } else {
        iSndCalcVolPan(type, song, source, position, &vol, &pan);
        handle = PlaySoundVolPan((void *)SfSongHandles[type], song, vol, pan);
        if ((int16_t)handle == -1)
            handle = song;
        if (source != 0 && SoundIsLooping((void *)SfSongHandles[type], handle)) {
            for (i = 0; i < 10; i++) {
                if (SfData_8011E8C8[i].type == -1) {
                    SfData_8011E8C8[i].type = type;
                    SfData_8011E8C8[i].song = (int16_t)handle;
                    SfData_8011E8C8[i].source = source;
                    SfWord_80116804++;
                    break;
                }
            }
        }
    }
    return handle;
}
#endif


/* SF1 unit: demo_map_matches part 3 of 270 */
/* 0x8006BE10: SysStopSong (prototype MAP name; counterpart 0x8006A8D0). Stops a song: type 3 is the music underscore (StopMusicUnderscore); otherwise StopSound on the type's song handle and, for looping songs, frees the first matching entry of the 10-entry looping-song table and decrements its count. The existing caller boundary sf_lower_stop_song_request is kept as an alias of this address. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SysStopSong(int32_t type, int32_t song)
{
    typedef struct { int32_t type; int32_t song; int32_t extra; } SfLoopingSong;
    extern int32_t SfSongHandles[];
    extern SfLoopingSong SfData_8011E8C8[];
    extern int32_t SfWord_80116804;
    int32_t i;

    if (type == 3) {
        StopMusicUnderscore();
        return;
    }
    StopSound((void *)SfSongHandles[type], song);
    if (SoundIsLooping((void *)SfSongHandles[type], song)) {
        for (i = 0; i < 10; i++) {
            if (SfData_8011E8C8[i].type == type && SfData_8011E8C8[i].song == song) {
                SfData_8011E8C8[i].type = -1;
                SfData_8011E8C8[i].song = -1;
                SfData_8011E8C8[i].extra = 0;
                SfWord_80116804--;
                return;
            }
        }
    }
}

#endif


/* SF1 unit: claude_main_r3 part 27 of 35 */
/* 0x8006BF1C: SysStopAllSongs (prototype MAP name). When sound is loaded, stops the music underscore (slot 3) and all sounds of the other song blocks except slot 4, resets the ten song volume/pan slots and clears SfWord_80116804. Match-main round 3, reconstructed from the US retail executable. */
void SysStopAllSongs(void)
{
    typedef struct SfSgSlot {
        int32_t a;
        int32_t b;
        int32_t c;
    } SfSgSlot;
    extern uint8_t SfByte_80116024;
    extern int32_t SfWord_80116804;
    extern int32_t SfSongHandles[];
#ifdef SF_PS1_MATCHING
    extern SfSgSlot sfSgSlots[] __asm__("SfData_8011E8C8");
#define SF_SG_SLOTS sfSgSlots
#else
    extern int32_t SfData_8011E8C8[];
#define SF_SG_SLOTS ((SfSgSlot *)(void *)SfData_8011E8C8)
#endif
    int32_t i;

    if (SfByte_80116024 != 0) {
        for (i = 0; i < 6; i++) {
            if (i == 3)
                StopMusicUnderscore();
            else if (i != 4)
                StopAllSoundsInBlock((SfSoundBlock *)(uintptr_t)SfSongHandles[i]);
        }
        for (i = 0; i < 10; i++) {
            SF_SG_SLOTS[i].a = -1;
            SF_SG_SLOTS[i].b = -1;
            SF_SG_SLOTS[i].c = 0;
        }
        SfWord_80116804 = 0;
    }
#undef SF_SG_SLOTS
}


/* SF1 unit: main_a_retail part 118 of 278 */
/* SysSetSongVolPan: retail 0x8006BFF0, 204 bytes; prototype 0x8006A9C0 (SIPHON.MAP). */
void SysSetSongVolPan(int32_t bank, int32_t sound, int32_t a2, int32_t vol_override, int32_t pan_override)
{
    extern int32_t SfSongHandles[];
    extern void iSndCalcVolPan(int32_t bank, int32_t sound, int32_t a2, int32_t a3, int16_t *vol, int16_t *pan);
    extern void SetSoundVol(uint32_t handle, int16_t sound, int16_t vol, int16_t a3, int16_t a4);
    int16_t vol, pan;
    iSndCalcVolPan(bank, sound, a2, 0, &vol, &pan);
    if (vol_override != -1)
        vol = (int16_t)vol_override;
    if (pan != -1)
        pan = (int16_t)pan_override;
    SetSoundPan(SfSongHandles[bank], (int16_t)sound, pan, 0, 0);
    SetSoundVol(SfSongHandles[bank], (int16_t)sound, vol, 0, 0);
}


/* SF1 unit: game_shape_ports part 11 of 14 */
/* 0x8006C0BC: same instruction shape as Syphon Filter 2 (SCUS-94451) SysSoundGetSongVolPan at 0x8008D738. Name aligned by demo SIPHON.MAP sha256 a53e94af (order). */
void SysSoundGetSongVolPan(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    extern void iSndCalcVolPan(uint32_t a, uint32_t b, uint32_t c, uint32_t kind, uint32_t d, uint32_t e);
    iSndCalcVolPan(a, b, c, 0, d, e);
}

/* 0x8006CB54: same instruction shape as Syphon Filter 2 (SCUS-94451) CobjForceExitFromHotboxesInActiveSectors at 0x800983E8. Name aligned by prototype SIPHON.MAP (order) only; the demo MAP count disagrees, so it stays uncertain. */
void SysSoundPlayRandXA(uint8_t *table)
{
    extern void SoundPlayRandomXAFromTable(void *table, uint8_t *source);
    SoundPlayRandomXAFromTable(table, 0);
}


/* SF1 unit: claude_main_r1 part 11 of 29 */
/* 0x8006C0E8: SysPlaySongVolPanPitch (retail inventory name). Plays song handle SfSongHandles[song] with PlaySoundVolPan and halfword volume, pan and pitch. Reconstructed from the US retail executable. */
void SysPlaySongVolPanPitch(int32_t song, int16_t vol, int16_t pan, int16_t pitch)
{
    extern int32_t SfSongHandles[];
    extern void PlaySoundVolPan(int32_t handle, int32_t vol, int32_t pan, int32_t pitch);

    PlaySoundVolPan(SfSongHandles[song], vol, pan, pitch);
}


/* SF1 unit: claude_main_r2 part 6 of 8 */
/* 0x8006C12C: sub_8006C12C (retail inventory name). Stops the excite song when one is set, then calls PauseMusicUnderscore and sub_800C1B54 with the low byte of channel. The callee 0x8006BE10 is the existing MAIN binding sf_lower_stop_song_request (prototype SysStopSong). Match-main round 2, reconstructed from the US retail executable. */
void sub_8006C12C(int32_t channel)
{
    extern int32_t SfWord_8011680C;
    extern int32_t SfSoundExciteSongChannel;
    extern int32_t SfSoundExciteSongId;
    extern uint32_t sf_lower_stop_song_request(uint32_t kind, uint32_t channel);
    extern void PauseMusicUnderscore(int32_t channel);
    extern void sub_800C1B54(int32_t channel);

    if (SfWord_8011680C != -1)
        sf_lower_stop_song_request(SfSoundExciteSongChannel, SfSoundExciteSongId);
    PauseMusicUnderscore(channel & 0xFF);
    sub_800C1B54(channel & 0xFF);
}


/* SF1 unit: upstream_named_reuse part 19 of 30 */
sint32 SysSoundIsXAPlaying(void)
{
    FUNCTION_MARKER(0x8006C180u, "SCUS_942.40");
    return (uint8)SF_UPSTREAM_PLAYING_XA();
}


/* SF1 unit: demo_map_matches part 129 of 270 */
/* 0x8006C1A0: SndSysCheckXADoneCallback (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position (demo 0x8006CCE4)). While an XA stream is playing, re-queues itself for the next tick through SysExeTickQueueTimer. Once it stops, calls the player's callback with the player. Retail passes a player record where the prototype passes a bare callback. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SndSysCheckXADoneCallback(void *player)
{
    typedef struct SfXaSequence {
        uint8_t (*ready)(void);
        int32_t *tracks;
        int32_t count;
        int32_t index;
    } SfXaSequence;
    typedef struct SfXaPlayer {
        void (*callback)(void *player);
        SfXaSequence *sequence;
    } SfXaPlayer;

    if ((uint8_t)SysSoundIsXAPlaying()) {
        SysExeTickQueueTimer(SndSysCheckXADoneCallback, 1, (int32_t)player);
    } else if (player != NULL) {
        ((SfXaPlayer *)player)->callback(player);
    }
}
#endif

/* 0x8006C204: SysSoundPlayNextXAInString (authored name; unnamed static inside the demo SIPHON.MAP SndSysCheckXADoneCallback span). Plays the next XA track of a player's sequence through SysPlayXA, advances the sequence index and, while tracks remain, queues SndSysCheckXADoneCallback after 20 ticks. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void SysSoundPlayNextXAInString(void *player)
{
    typedef struct SfXaSequence {
        uint8_t (*ready)(void);
        int32_t *tracks;
        int32_t count;
        int32_t index;
    } SfXaSequence;
    typedef struct SfXaPlayer {
        void (*callback)(void *player);
        SfXaSequence *sequence;
    } SfXaPlayer;
    extern void SndSysCheckXADoneCallback(void *player);
    extern void SysPlayXA(int32_t track, void *entity, int32_t force);
    SfXaSequence *sequence = ((SfXaPlayer *)player)->sequence;

    SysPlayXA(sequence->tracks[sequence->index], 0, 1);
    if (++sequence->index < sequence->count) {
        SysExeTickQueueTimer(SndSysCheckXADoneCallback, 20, (int32_t)player);
    }
}
#endif

/* 0x8006C280: SysSoundContinueXAString (authored name; unnamed static inside the demo SIPHON.MAP SndSysCheckXADoneCallback span). Waits for an XA sequence's optional ready callback and then queues SysSoundPlayNextXAInString for the next tick. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void SysSoundContinueXAString(void *player)
{
    typedef struct SfXaSequence {
        uint8_t (*ready)(void);
        int32_t *tracks;
        int32_t count;
        int32_t index;
    } SfXaSequence;
    typedef struct SfXaPlayer {
        void (*callback)(void *player);
        SfXaSequence *sequence;
    } SfXaPlayer;
    extern void SysSoundPlayNextXAInString(void *player);
    uint8_t (*ready)(void) = ((SfXaPlayer *)player)->sequence->ready;

    if (ready == NULL || ready()) {
        SysExeTickQueueTimer(SysSoundPlayNextXAInString, 1, (int32_t)player);
    }
}
#endif

/* 0x8006C2E4: sub_8006C2E4 (authored name kept because overlay bindings already call it; the demo SIPHON.MAP names the aligned routine SysSoundStartXAString (demo 0x8006CE28), uncertain). Starts an XA sequence: stops current XA, sets the player's callback to SysSoundContinueXAString, rewinds the sequence index and runs SysSoundContinueXAString. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void sub_8006C2E4(void *player)
{
    typedef struct SfXaSequence {
        uint8_t (*ready)(void);
        int32_t *tracks;
        int32_t count;
        int32_t index;
    } SfXaSequence;
    typedef struct SfXaPlayer {
        void (*callback)(void *player);
        SfXaSequence *sequence;
    } SfXaPlayer;
    extern void SysStopXA(void);
    extern void SysSoundContinueXAString(void *player);

    SysStopXA();
    ((SfXaPlayer *)player)->callback = SysSoundContinueXAString;
    ((SfXaPlayer *)player)->sequence->index = 0;
    SysSoundContinueXAString(player);
}
#endif


/* SF1 unit: demo_map_matches part 105 of 270 */
/* 0x8006C328: SysSoundStopXAInRange (authored name; already bound under this name for its callers). Selects a sector window for one of twelve XA stream states and, when an XA stream is playing (PlayingXA) with its current sector inside that window, stops it through SysStopXA. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void SysSoundStopXAInRange(uint32_t index)
{
    typedef struct SfXaState { int32_t request; int32_t word4; int16_t sector; } SfXaState;
    extern int32_t SfWord_80128DA0;
    extern int32_t PlayingXA(void);
    extern void SysStopXA(void);
    int32_t lo = 0;
    int32_t hi = 0;
    SfXaState *xa = (SfXaState *)&SfWord_80128DA0;

    switch (index) {
    case 0:
    case 1:
        lo = 386;
        hi = 475;
        break;
    case 2:
        lo = 316;
        hi = 381;
        break;
    case 3:
        lo = 206;
        hi = 217;
        break;
    case 4:
        lo = 277;
        hi = 296;
        break;
    case 5:
        lo = 244;
        hi = 276;
        break;
    case 6:
        lo = 137;
        hi = 149;
        break;
    case 7:
        lo = 234;
        hi = 243;
        break;
    case 8:
        lo = 218;
        hi = 233;
        break;
    case 9:
        lo = 297;
        hi = 315;
        break;
    case 10:
        lo = 482;
        hi = 495;
        break;
    case 11:
        lo = 476;
        hi = 481;
        break;
    }
    if (PlayingXA() && xa->sector >= lo && xa->sector <= hi)
        SysStopXA();
}
#endif


/* SF1 unit: demo_map_matches part 192 of 270 */
/* 0x8006C440: iSndXACB (prototype SIPHON.MAP name; static, so absent from the demo SIPHON.MAP). XA playback tick callback. While the current XA request is active (-1): when playback has finished, posts the completion message, unprepares XA, resumes the terrain stream and clears the request; while still playing, refreshes the XA volume and pan for the source object and re-arms itself every tick. A pending request (-2) is started through SysPlayXA. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void iSndXACB(void)
{
    typedef struct SfXaRequest {
        int32_t state;
        int16_t msg;
        int16_t id;
        int16_t track;
    } SfXaRequest;
    typedef struct SfXqObj {
        uint8_t pad[52];
        void *runtime;
        uint8_t pad2[20];
    } SfXqObj;
    extern SfXaRequest SfXaRequest_80128DA0;
    extern SfXqObj *sfXqObjs __asm__("gameObjectsInfo");
    extern int32_t SfWord_801167F8;
    extern void UnprepareXA(void);
    extern void UnpauseTerrainStream(void);
    extern void iSndCalcVolPan(int32_t type, int32_t song, void *source, void *position, int16_t *vol, int16_t *pan);
    extern void SetXAVolumePan(int32_t handle, int32_t track, int32_t vol, int32_t pan);
    extern void SysPlayXA(int32_t track, void *source, int32_t queue);
    SfXaRequest *req = &SfXaRequest_80128DA0;
    void *src;
    int16_t vol;
    int16_t pan;

    if (req->state == -1) {
        if (!PlayingXA()) {
            if (SfXaRequest_80128DA0.msg != -1 && SfXaRequest_80128DA0.id != -1) {
                SysPostMessage((uint8_t)SfXaRequest_80128DA0.msg, 4, 0xFFFF, SfXaRequest_80128DA0.id, 0, 0, 0, 0);
            }
            UnprepareXA();
            UnpauseTerrainStream();
            req->msg = -1;
            req->id = -1;
            req->track = -1;
        } else {
            if (SfXaRequest_80128DA0.id != -1 && SfXaRequest_80128DA0.track != -1) {
                iSndCalcVolPan(4, -1, sfXqObjs[SfXaRequest_80128DA0.id].runtime, 0, &vol, &pan);
                SetXAVolumePan(SfWord_801167F8, SfXaRequest_80128DA0.track, vol, pan);
            }
            req->state = -1;
            EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)iSndXACB, 1, 0xE0C00000);
        }
    } else if (req->state == -2) {
        src = 0;
        if (SfXaRequest_80128DA0.id != -1) {
            src = sfXqObjs[SfXaRequest_80128DA0.id].runtime;
        }
        SysPlayXA(SfXaRequest_80128DA0.track, src, 1);
    }
}
#endif

/* 0x8006C620: SysPlayXA (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Starts an XA track for an optional source object. When the stream is locked, or XA is already playing and queueing is allowed, plays it directly with the computed volume and pan (marking the player as the source when appropriate), records the current request and promotes a waiting queued request (-4); otherwise, if queueing is allowed, records a pending request (-2). Schedules iSndXACB after 5 ticks. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SysPlayXA(int32_t track, void *source, int32_t queue)
{
    typedef struct SfXaRequest {
        int32_t state;
        int16_t msg;
        int16_t id;
        int16_t track;
    } SfXaRequest;
    typedef struct SfXaSource {
        int16_t kind;
        int16_t id;
    } SfXaSource;
    extern SfXaRequest SfXaRequest_80128DA0;
    extern int32_t gPlayerOffset;
    extern int32_t SfWord_801167F8;
    extern int16_t SfQueuedXaFieldB0;
    extern int16_t SfQueuedXaFieldB2;
    extern int16_t SfQueuedXaFieldB4;
    extern int32_t sfXaQueueState[] __asm__("sf_engine_xa_queue_word");
    extern uint8_t sfStreamLock(void) __asm__("StreamLock");
    extern void iSndCalcVolPan(int32_t type, int32_t song, void *source, void *position, int16_t *vol, int16_t *pan);
    extern int32_t sfPlayXADirect(int32_t handle, int16_t track, int32_t vol, int32_t pan, int32_t a4, int32_t a5, int32_t player) __asm__("PlayXADirect");
    extern void iSndXACB(void);
    SfXaRequest *req = &SfXaRequest_80128DA0;
    int32_t *pending;
    int16_t msg;
    int16_t id;
    int16_t vol;
    int16_t pan;
    int32_t player;

    if (sfStreamLock() || (PlayingXA() && queue)) {
        iSndCalcVolPan(4, -1, source, 0, &vol, &pan);
        if (source == 0 || ((SfXaSource *)source)->id == gPlayerOffset) {
            player = 1;
        } else {
            player = 0;
        }
        if (!sfPlayXADirect(SfWord_801167F8, track, vol, pan, 1, 1, player)) {
            return;
        }
        req->state = -1;
        req->track = track;
        req->msg = -1;
        req->id = (source != 0) ? ((SfXaSource *)source)->id : -1;
        pending = sfXaQueueState;
        if (*pending == -4) {
            *pending = -1;
            msg = SfQueuedXaFieldB0;
            id = SfQueuedXaFieldB2;
            SfQueuedXaFieldB4 = -1;
            SfQueuedXaFieldB0 = -1;
            SfQueuedXaFieldB2 = -1;
            req->msg = msg;
            req->id = id;
        }
    } else {
        if (!queue) {
            return;
        }
        req->state = -2;
        SfXaRequest_80128DA0.track = track;
        SfXaRequest_80128DA0.msg = -1;
        SfXaRequest_80128DA0.id = -1;
        if (source != 0) {
            SfXaRequest_80128DA0.id = ((SfXaSource *)source)->id;
        }
    }
    EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)iSndXACB, 5, 0xE0C00000);
}
#endif


/* SF1 unit: main_a_retail part 273 of 278 */
/* iSndQueueXACB: retail 0x8006C5F0, 48 bytes. SF2 disc 8.1 SYPHON.MAP name at 0x8008C150. */
void iSndQueueXACB(void)
{
    extern int16_t SfQueuedXaFieldB4;
    extern int16_t SfQueuedXaFieldB0;
    extern int16_t SfQueuedXaFieldB2;
    SF_ENGINE_XA_QUEUE_WORD = 0xffffffffu;
    SfQueuedXaFieldB4 = -1;
    SfQueuedXaFieldB0 = -1;
    SfQueuedXaFieldB2 = -1;
}


/* SF1 unit: claude_main_r1 part 14 of 29 */
/* 0x8006C824: SysSoundResetXARequests (retail inventory name). Resets the current XA request (word 0x80128DA0, halfwords 0x80128DA4..A8) and the queued XA request (sf_engine_xa_queue_word, SfQueuedXaFieldB0..B4) to -1. Match-main round 2, reconstructed from the US retail executable. */
void SysSoundResetXARequests(void)
{
    extern int32_t SfWord_80128DA0;
    extern int16_t SfHalf_80128DA4;
    extern int16_t SfHalf_80128DA6;
    extern int16_t SfHalf_80128DA8;
    extern int16_t SfQueuedXaFieldB0;
    extern int16_t SfQueuedXaFieldB2;
    extern int16_t SfQueuedXaFieldB4;

    SfWord_80128DA0 = -1;
    SfHalf_80128DA8 = -1;
    SfHalf_80128DA4 = -1;
    SfHalf_80128DA6 = -1;
    SF_ENGINE_XA_QUEUE_WORD = (uint32_t)-1;
    SfQueuedXaFieldB4 = -1;
    SfQueuedXaFieldB0 = -1;
    SfQueuedXaFieldB2 = -1;
}

/* 0x8006C7CC: SysStopXA (SIPHON.MAP name, already bound here). Stops and unprepares XA streaming, resumes the terrain stream and clears the current XA request to -1. Match-main round 2, reconstructed from the US retail executable. */
void SysStopXA(void)
{
    extern int32_t SfWord_80128DA0;
    extern int16_t SfHalf_80128DA4;
    extern int16_t SfHalf_80128DA6;
    extern int16_t SfHalf_80128DA8;

    StopXA();
    UnprepareXA();
    UnpauseTerrainStream();
    SfWord_80128DA0 = -1;
    SfHalf_80128DA8 = -1;
    SfHalf_80128DA4 = -1;
    SfHalf_80128DA6 = -1;
}


/* SF1 unit: demo_map_matches part 107 of 270 */
/* 0x8006C874: iSndGetLevelQuip (demo SIPHON.MAP name iSndGetLevelQuip at the aligned position (not in the prototype MAP); kept as iSndGetLevelQuip because existing callers bind it under this name). Returns the XA quip track for a level-relative track number: picks one of ten per-level-group int16 track tables by gSysInfo and returns entry track-1, or 177 when the level has no table. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
int32_t iSndGetLevelQuip(int32_t song, int32_t track)
{
    extern int16_t gSysInfo;
    extern int16_t SfQuipTrack_8010CE90[];
    extern int16_t SfQuipTrack_8010CEDC[];
    extern int16_t SfQuipTrack_8010CF10[];
    extern int16_t SfQuipTrack_8010CF3C[];
    extern int16_t SfQuipTrack_8010CF60[];
    extern int16_t SfQuipTrack_8010CF6C[];
    extern int16_t SfQuipTrack_8010CF7C[];
    extern int16_t SfQuipTrack_8010CF90[];
    extern int16_t SfQuipTrack_8010CF98[];
    extern int16_t SfQuipTrack_8010CFB0[];

    switch (gSysInfo) {
    case 0: case 1: case 2:
        return SfQuipTrack_8010CE90[track - 1];
    case 3: case 4:
        return SfQuipTrack_8010CEDC[track - 1];
    case 5: case 6:
        return SfQuipTrack_8010CF10[track - 1];
    case 7: case 8: case 9: case 10:
        return SfQuipTrack_8010CF3C[track - 1];
    case 11: case 12:
        return SfQuipTrack_8010CF60[track - 1];
    case 13:
        return SfQuipTrack_8010CF6C[track - 1];
    case 14: case 15:
        return SfQuipTrack_8010CF7C[track - 1];
    case 16:
        return SfQuipTrack_8010CF90[track - 1];
    case 17: case 18:
        return SfQuipTrack_8010CF98[track - 1];
    case 19:
        return SfQuipTrack_8010CFB0[track - 1];
    }
    return 177;
}
#endif


/* SF1 unit: counterpart_matches part 63 of 127 */
/* 0x8006C9A0: SysSoundIsThisRightQuip (demo MAP name only; same 52-byte size and slot after iSndGetLevelQuip). Tests whether the level quip lookup returns the expected id. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t SysSoundIsThisRightQuip(int32_t a, int32_t expected, int32_t b)
{
    extern int32_t iSndGetLevelQuip(int32_t a, int32_t b);

    return iSndGetLevelQuip(a, b) == expected;
}


/* SF1 unit: demo_map_matches part 68 of 270 */
/* 0x8006C9D4: SysSoundQueueXA (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Queues an XA track: resolves the track through iSndGetLevelQuip unless the song is -1, resets the queued XA state words and schedules iSndQueueXACB through EGSDisplayQueueInterrupt after 100 ticks. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void SysSoundQueueXA(int32_t song, int32_t track)
{
    extern int16_t SfQueuedXaFieldB0;
    extern int16_t SfQueuedXaFieldB2;
    extern int16_t SfQueuedXaFieldB4;
    extern int32_t iSndGetLevelQuip(int32_t song, int32_t track);
    extern void iSndQueueXACB(void);

    if (song == -1) {
        SfQueuedXaFieldB4 = track;
    } else {
        SfQueuedXaFieldB4 = iSndGetLevelQuip(song, track);
    }
    SF_ENGINE_XA_QUEUE_WORD = 0xfffffffdu;
    SfQueuedXaFieldB0 = -1;
    SfQueuedXaFieldB2 = -1;
    EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)iSndQueueXACB, 100, 0);
}
#endif


/* SF1 unit: main_a_retail part 269 of 278 */
/* SysSoundClearQueuedInterrupt: retail 0x8006CA48, 44 bytes. Name from SF2 disc 8.1 SYPHON.MAP
 * at 0x8008C730. The SF1 routine schedules the matching queued XA callback with delay and argument zero. */
void SysSoundClearQueuedInterrupt(void)
{
    extern void iSndQueueXACB(void);
    EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)iSndQueueXACB, 0, 0);
}


/* SF1 unit: demo_map_matches part 34 of 270 */
/* 0x8006CA74: SysSoundPlayQueuedXA (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Plays the queued XA track for a gobj when the queue is ready (marking it busy and recording the message and id); otherwise re-posts the message and clears the queued message and id. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t SysSoundPlayQueuedXA(int32_t msg, int32_t id)
{
    typedef struct SfQxaInfo { uint8_t pad00[52]; void *runtime; uint8_t pad38[20]; } SfQxaInfo;
    extern SfQxaInfo *sfQxaInfos __asm__("gameObjectsInfo");
    extern int32_t sfXaState[] __asm__("sf_engine_xa_queue_word");
    extern int16_t sfXaMsg[] __asm__("SfQueuedXaFieldB0");
    extern int16_t sfXaId[] __asm__("SfQueuedXaFieldB2");
    extern int16_t sfXaTrack[] __asm__("SfQueuedXaFieldB4");
    extern void SysPlayXA(int32_t track, void *gobj, int32_t force);

    if (sfXaState[0] != -3) {
        if (msg != -1) {
            SysPostMessage((uint8_t)msg, 4, 0xFFFF, id, 0, 0, 0, 0);
        }
        sfXaMsg[0] = -1;
        sfXaId[0] = -1;
        return 0;
    }
    sfXaState[0] = -4;
    sfXaMsg[0] = msg;
    sfXaId[0] = id;
    SysPlayXA(sfXaTrack[0], sfQxaInfos[id].runtime, 1);
    return 1;
}
#endif


/* SF1 unit: sound_xa_queued */
#include "sf/recovered.h"

uint32_t SysSoundIsXAQueued(void)
{
    return SF_ENGINE_XA_QUEUE_WORD == 0xFFFFFFFDu;
}

/* SF1 unit: demo_map_matches part 26 of 270 */
/* 0x8006CD10: SysSoundPlayRandTimeLimitedNoRepeatGobjXA (demo SIPHON.MAP name; not in the prototype MAP, so the name rests on demo address-order alignment only). Plays a random XA line for a gobj through SysSoundPlayRandTimeLimitedGobjXA unless the table's last pick would repeat. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SysSoundPlayRandTimeLimitedNoRepeatGobjXA(void *table, void *gobj)
{
    typedef struct { uint32_t used; int16_t ids[32]; uint32_t next; uint32_t interval; } SfRandGobjXA;
    SfRandGobjXA *p = table;
    extern void SysSoundPlayRandTimeLimitedGobjXA(void *table, void *gobj);
    uint32_t used = p->used;

    if (used != -1) {
        SysSoundPlayRandTimeLimitedGobjXA(p, gobj);
        if (p->used == 0 && used != 0) {
            p->used = -1;
        }
    }
}
#endif

/* US 0x8006CB74: game_batch66.c and MrSapps/UnfilteredSyphon 8950f27 sound.c
   (used with permission). Retail considers only the first four IDs. */
#ifdef SF_PS1_MATCHING
void SoundPlayRandomXAFromTable(void *input, uint8_t *source)
{
    typedef struct {
        uint32_t used;
        const int16_t tracks[32];
    } XaSelection;
    extern int32_t rand(void);
    extern void SysPlayXA(int32_t track, void *source, int32_t queue);
    int32_t options[32];
    int32_t count = 0;
    uint32_t track = 0;
    int32_t pick;
    int16_t id = ((XaSelection *)input)->tracks[track];

    while (id != -1) {
        if (track >= 4)
            break;
        if (!(((XaSelection *)input)->used & (1u << track)))
            options[count++] = track;
        id = ((XaSelection *)input)->tracks[++track];
    }
    /* Each nonempty table resets as its last available entry is played. */
    pick = rand() % count;
    ((XaSelection *)input)->used |= 1u << options[pick];
    SysPlayXA(((XaSelection *)input)->tracks[options[pick]], source, 0);
    if (count == 1)
        ((XaSelection *)input)->used = 0;
}
#endif

/* 0x8006CC94: SysSoundPlayRandTimeLimitedGobjXA (demo SIPHON.MAP name; not in the prototype MAP, so the name rests on demo address-order alignment only). When no XA is playing and the table's interval has elapsed since its last play tick, plays a random line through SoundPlayRandomXAFromTable and records the next allowed tick. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SysSoundPlayRandTimeLimitedGobjXA(void *table, void *gobj)
{
    typedef struct { uint32_t used; int16_t ids[32]; uint32_t next; uint32_t interval; } SfRandGobjXA;
    SfRandGobjXA *p = table;
    extern void SoundPlayRandomXAFromTable(void *table, uint8_t *gobj);
    extern uint32_t gExeTick;

    if ((uint8_t)SysSoundIsXAPlaying() == 0 && gExeTick > p->next) {
        SoundPlayRandomXAFromTable(p, gobj);
        p->next = gExeTick + p->interval;
    }
}
#endif


/* SF1 unit: demo_map_matches part 23 of 270 */
/* 0x8006CD78: SoundPlayXACASAnimCB (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). CAS animation callback: on event 86 for an NPC of type 11 in sniper mode, plays a random XA line through SoundPlayRandomXAFromTable at most once every 61 ticks. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SoundPlayXACASAnimCB(int16_t id, int32_t event)
{
    typedef struct SfXaObjRecord {
        int32_t opaque00[13];
        uint8_t *runtime;
        int32_t opaque38[5];
    } SfXaObjRecord;
    extern SfXaObjRecord *sfXaObjInfo __asm__("gameObjectsInfo");    extern int32_t sfXaSniperMode __asm__("gSniperMode");
    extern int32_t sfXaExeTick __asm__("gExeTick");
    extern int32_t SfWord_80116048;
    extern uint8_t SfData_8010CFD4[];
    extern void SoundPlayRandomXAFromTable(void *table, uint8_t *gobj);
    uint8_t *gobj;
    uint8_t *npc;

    if (event == 86) {
        gobj = sfXaObjInfo[id].runtime;
        npc = *(uint8_t **)(gobj + 28);
        if (npc != NULL && npc[82] == 11 && sfXaSniperMode != 0
            && abs(SfWord_80116048 - sfXaExeTick) > 60) {
            SoundPlayRandomXAFromTable(SfData_8010CFD4, gobj);
            SfWord_80116048 = sfXaExeTick;
        }
    }
}
#endif


/* SF1 unit: claude_main_r4 part 3 of 19 */
/* 0x8006CE48: SysPlayWpnSnd (prototype MAP name; UnfilteredSyphon sound.c). Plays song+variant of a song block with its note detuned by rand()%3-1 (GetSoundNote/SetSoundNote around SysPlaySong) and then resets the note. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail object layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void SysPlayWpnSnd(int32_t type, int32_t song, void *source, int32_t variant)
{
    extern int32_t SfSongHandles[];
    extern int32_t SysPlaySong(int32_t channel, int32_t song, void *gobj, int32_t flags);
    int32_t id = song + variant;
    int16_t note;
    int32_t n;
    int32_t m;

    note = GetSoundNote((void *)SfSongHandles[type], id, -1);
    n = rand();
    m = note;
    {
        int32_t d = n % 3 - 1;

        SetSoundNote((void *)SfSongHandles[type], id, m + d, 0, 0);
    }
    SysPlaySong(type, id, source, 0);
    SetSoundNote((void *)SfSongHandles[type], id, -1, 0, 0);
}
#endif


/* SF1 unit: upstream_named_reuse part 21 of 30 */
sint32 SysSetMusicExciteLevel(uint8 a1)
{
    FUNCTION_MARKER(0x8006CF48u, "SCUS_942.40");
    return SetGlobalExcite(a1);
}

sint32 SysUpdateMusicExciteLevel(sint32 a1)
{
    FUNCTION_MARKER(0x8006CF68u, "SCUS_942.40");
    int v2;
    v2 = (uint8)GetGlobalExcite();
    if (a1 < v2)
        v2 -= 5;
    if (v2 < a1)
        v2 = a1;
    return SetGlobalExcite((uint8)v2);
}


/* SF1 unit: counterpart_matches part 106 of 127 */
/* 0x8006CFBC: SoundProcessThreat (prototype MAP name). Scans the active NPC list for the highest threat and the nearest threatening NPCs, then derives the music excite level from mExciteLevelModTable (threat tier base, per-rank distance weights over the divisor byte, chase level and the shooting bonus), clamped to 1..100. Retail masks the threat word with 0xFFFF3FFF, forces 2744 for NPCs with state flag 2, and adds SfSoundExciteChaseLevel. The table is read bytewise through an access alias; getNPCIndex is reached absolutely through an unsized alias, as retail does. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void SoundProcessThreat(uint8_t *player)
{
#ifdef SF_PS1_MATCHING
    extern uint8_t sfThreatObjs[] __asm__("gameObjectsInfo");
#define SF_THREAT_OBJS (*(uint8_t **)sfThreatObjs)
    extern int8_t sfExciteMod[] __asm__("mExciteLevelModTable");
    extern int16_t sfThreatNpcIndex[] __asm__("getNPCIndex");
#define SF_THREAT_NPC_INDEX (sfThreatNpcIndex[0])
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
#define SF_THREAT_OBJS ((uint8_t *)gameObjectsInfo)
    extern int8_t mExciteLevelModTable[];
#define sfExciteMod mExciteLevelModTable
    extern int16_t getNPCIndex;
#define SF_THREAT_NPC_INDEX getNPCIndex
#endif
    extern int32_t npcList[];
    extern uint8_t SfSoundExciteShootByte;
    extern int32_t SfSoundExciteChaseLevel;
    extern int32_t EGSGeometry_GetFuzzyDistancePoint2Point(uint32_t a1, uint32_t a2, uint32_t a3);
    extern int32_t SysUpdateMusicExciteLevel(int32_t a1);
    int32_t me[3];
    int32_t them[3];
    int32_t dists[4];
    int32_t dist;
    int32_t count;
    int32_t minDist;
    int32_t maxThreat;
    int32_t idx;
    int32_t m;
    int32_t n;
    int32_t i;
    int32_t threat;
    int32_t total;
    int32_t v;
    int32_t level;
    int32_t *t;
    int32_t *f;
    uint8_t *gobj;

    count = 0;
    minDist = 21312;
    maxThreat = 0;
    t = *(int32_t **)(*(uint8_t **)(player + 8) + 12);
    me[0] = t[5];
    SF_THREAT_NPC_INDEX = 0;
    me[1] = t[6];
    me[2] = t[7];
    me[1] = -me[1];
    dist = -1;
    idx = -1;
    for (m = SF_THREAT_NPC_INDEX; m < 6; m++) {
        idx = npcList[m];
        if (idx >= 0) {
            SF_THREAT_NPC_INDEX = m + 1;
            break;
        }
    }
    while (idx >= 0) {
        gobj = *(uint8_t **)(SF_THREAT_OBJS + idx * 76 + 52);
        f = *(int32_t **)(*(uint8_t **)(gobj + 8) + 12);
        them[0] = f[5];
        them[1] = f[6];
        them[2] = f[7];
        them[1] = -them[1];
        threat = *(int32_t *)(*(uint8_t **)(gobj + 20) + 212) & 0xFFFF3FFF;
        if (*(int32_t *)(*(uint8_t **)(gobj + 28) + 32) & 2) {
            threat = 2744;
        }
        if (maxThreat < threat) {
            maxThreat = threat;
        }
        if (threat > 0 && *(int16_t *)(*(uint8_t **)(gobj + 24) + 8) > 0) {
            EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)me, (uint32_t)(uintptr_t)them, (uint32_t)(uintptr_t)&dist);
            if (dist < minDist) {
                minDist = dist;
                dists[count] = dists[0];
                dists[0] = minDist;
            } else {
                dists[count] = dist;
            }
            if (count < 5) {
                count++;
            }
        }
        idx = -1;
        for (n = SF_THREAT_NPC_INDEX; n < 6; n++) {
            idx = npcList[n];
            if (idx >= 0) {
                SF_THREAT_NPC_INDEX = n + 1;
                break;
            }
        }
    }
    threat = 0;
    if (maxThreat == 0) {
        threat = sfExciteMod[5];
    } else if (maxThreat == 1) {
        threat = sfExciteMod[6];
    } else if (maxThreat >= 1351 && maxThreat < 2744) {
        threat = sfExciteMod[7];
    } else if (maxThreat >= 2744 && maxThreat < 4096) {
        threat = sfExciteMod[8];
    } else if (maxThreat == 4096) {
        threat = sfExciteMod[9];
    }
    total = 0;
    for (i = 0; i < count; i++) {
        v = ((3200 - dists[i]) >> 5) / sfExciteMod[4];
        if (v < 0) {
            v = 0;
        }
        total += sfExciteMod[i] * v / sfExciteMod[4];
    }
    level = threat + total + SfSoundExciteChaseLevel;
    if (SfSoundExciteShootByte) {
        level += sfExciteMod[10];
    }
    if (level > 100) {
        level = 100;
    } else if (level < 1) {
        level = 1;
    }
    SysUpdateMusicExciteLevel(level);
#undef SF_THREAT_OBJS
#undef SF_THREAT_NPC_INDEX
#ifndef SF_PS1_MATCHING
#undef sfExciteMod
#endif
}


/* SF1 unit: main_a_retail part 6 of 278 */
/* iSndExciteShootCB: retail 0x8006D37C, 12 bytes; prototype 0x8006B630 (SIPHON.MAP). */
void iSndExciteShootCB(void)
{
    extern uint8_t SfSoundExciteShootByte;
    SfSoundExciteShootByte = 0;
}


/* SF1 unit: main_a_retail part 101 of 278 */
/* SysSoundSetShootingExciteLevel: retail 0x8006D388, 52 bytes; prototype 0x8006B63C (SIPHON.MAP). */
void SysSoundSetShootingExciteLevel(void)
{
    extern uint8_t SfSoundExciteShootByte;
    extern void iSndExciteShootCB(void);
    SfSoundExciteShootByte = 1;
    EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)iSndExciteShootCB, 10, 0);
}

/* SysSoundSetChaseExciteLevel: retail 0x8006D3BC, 12 bytes; prototype 0x8006B670 (SIPHON.MAP). */
void SysSoundSetChaseExciteLevel(int32_t level)
{
    extern int32_t SfSoundExciteChaseLevel;
    SfSoundExciteChaseLevel = level;
}

/* SfSoundPlayExciteSong: retail 0x8006D3C8, 44 bytes; no prototype map counterpart (authored name). */
void SfSoundPlayExciteSong(void)
{
    extern int32_t SfSoundExciteSongChannel;
    extern int32_t SfSoundExciteSongId;
    extern int32_t SysPlaySong(int32_t channel, int32_t song, void *gobj, int32_t flags);
    SysPlaySong(SfSoundExciteSongChannel, SfSoundExciteSongId, 0, 0);
}

/* SfSoundRequestExcite: retail 0x8006D3F4, 20 bytes; no prototype map counterpart (authored name). */
void SfSoundRequestExcite(void)
{
    extern uint8_t SfSoundExciteRequest;
    SfSoundExciteRequest = 1;
}


/* SF1 unit: demo_map_matches part 199 of 270 */
/* 0x8006D408: SysSoundScheduleExciteSong (authored name; retail-only routine with no counterpart in either MAP). Retail-only excite-song random scheduler: stops or plays the excite song, may queue SfSoundPlayExciteSong in the title state after tick 150, then picks the next random delay and toggles the scheduler state byte. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void SysSoundScheduleExciteSong(void)
{
    extern uint8_t SfByte_80116818;
    extern int32_t SfSoundExciteSongChannel;
    extern int32_t SfSoundExciteSongId;
    extern int32_t SfWord_8011680C;
    extern int32_t SfWord_80116808;
    extern uint8_t SfSoundExciteRequest;
    extern int16_t gSysInfo;
    extern uint32_t gExeTick;
    extern int32_t gSystemTick;
    extern int rand(void);
    extern uint32_t sf_lower_stop_song_request(uint32_t kind, uint32_t channel);
    extern int32_t SysPlaySong(int32_t channel, int32_t song, void *gobj, int32_t flags);
    extern void EGSDisplayQueueInterrupt(uint32_t callback, int32_t delay, uint32_t argument);
    extern void SfSoundPlayExciteSong(void);
    int32_t delay;
    int32_t extra;

    if (SfByte_80116818) {
        extra = rand() % 360;
    } else {
        extra = rand() % 40;
    }
    if (SfByte_80116818) {
        delay = extra + 180;
    } else {
        delay = extra + 60;
    }
    if (SfByte_80116818 == 1) {
        sf_lower_stop_song_request(SfSoundExciteSongChannel, SfSoundExciteSongId);
    } else {
        if (gSysInfo == 3 && gExeTick > 150) {
            SfSoundExciteRequest = 1;
            rand();
            EGSDisplayQueueInterrupt((uint32_t)SfSoundPlayExciteSong, rand() % 40 + 2, 0);
        } else {
            SysPlaySong(SfSoundExciteSongChannel, SfSoundExciteSongId, 0, 0);
        }
        if (rand() % 10 >= 6) {
            delay = rand() % 20 + 5;
            SfByte_80116818 = 1;
        }
    }
    SfWord_8011680C = delay;
    SfWord_80116808 = gSystemTick;
    SfByte_80116818 ^= 1;
}
#endif


/* SF1 unit: claude_main_r3 part 33 of 35 */
/* 0x8006D610: SysSoundUpdate (retail inventory name). Per-frame sound update: processes the threat music, reapplies the volume/pan of the active song slots and calls SysSoundScheduleExciteSong when its timer has elapsed. Match-main round 3, reconstructed from the US retail executable. */
void SysSoundUpdate(void)
{
    typedef struct SfSgSlot {
        int32_t bank;
        int32_t sound;
        int32_t arg;
    } SfSgSlot;
    extern int32_t SfWord_80116804;
    extern uint32_t SfWord_80116808;
    extern uint32_t SfWord_8011680C;
    extern uint32_t gSystemTick[];
#ifdef SF_PS1_MATCHING
    extern SfSgSlot sfSgSlots[] __asm__("SfData_8011E8C8");
#define SF_SG_SLOTS sfSgSlots
#else
    extern int32_t SfData_8011E8C8[];
#define SF_SG_SLOTS ((SfSgSlot *)(void *)SfData_8011E8C8)
#endif
    extern void SoundProcessThreat(void);
    extern void SysSoundScheduleExciteSong(void);
    int32_t i;

    SoundProcessThreat();
    if (SfWord_80116804 != 0) {
        for (i = 0; i < 10; i++) {
            if (SF_SG_SLOTS[i].bank != -1)
                SysSetSongVolPan(SF_SG_SLOTS[i].bank, SF_SG_SLOTS[i].sound, SF_SG_SLOTS[i].arg, -1, -1);
        }
    }
    if (SfWord_8011680C != (uint32_t)-1 && SfWord_8011680C < gSystemTick[0] - SfWord_80116808)
        SysSoundScheduleExciteSong();
#undef SF_SG_SLOTS
}


/* SF1 unit: claude_main_r1 part 5 of 29 */
/* 0x8006D6E0: SysSoundQueueExciteSong (retail inventory name; no MAP name applied). Queues an excite song: stores the channel and song id, clears the played flag, sets a 60-tick delay and records gSystemTick (called by WHOUSE with 0, 0x18). Reconstructed from the US retail executable. */
void SysSoundQueueExciteSong(int32_t channel, int32_t song)
{
    extern int32_t SfSoundExciteSongChannel;
    extern int32_t SfSoundExciteSongId;
    extern uint8_t SfByte_80116818;
    extern int32_t SfWord_8011680C;
    extern int32_t SfWord_80116808;
    extern int32_t gSystemTick;

    SfSoundExciteSongChannel = channel;
    SfSoundExciteSongId = song;
    SfByte_80116818 = 0;
    SfWord_8011680C = 60;
    SfWord_80116808 = gSystemTick;
}


/* SF1 unit: claude_main_r12 part 5 of 7 */
/* 0x8006D708: CollisionGobjUpdatePushMotion (prototype collision.c func_8006D9F4, a static with no MAP entry). Per-frame update of a pushing/held collision object: refreshes the collision state (CollisionGobjUpdateDetectorFollow, CollisionGobjSetHandDetector), runs the detector motion of the current (in mode 3) and secondary detectors, updates velocity and (retail: only when the anim flag 2 is set) movement, re-selects the push detector in mode 3, then offsets the active detector (SfCdActiveDetector: the grab detector, else the current one) by the object position/delta and, for the grab detector, collects contacts with CollisionDetectorCollideFaces and applies the push correction. Retail differs from the prototype in the callee split, the movement-update condition and the contact routine. Clean C (the prototype's never-set blocked flag stays). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/collision.c, used with the author's permission) as orientation. PS1-only: host builds keep their stub. */
#ifdef SF_PS1_MATCHING
int32_t CollisionGobjUpdatePushMotion(SfCdGobj *obj)
{
    extern void CollisionGobjUpdateDetectorFollow(SfCdGobj *);
    extern void CollisionGobjSetHandDetector(SfCdGobj *, int32_t);
    extern void sfDetMotion_(SfCdGobj *, int32_t, SfCdDet *, void *, int32_t, SfCdVec *) __asm__("CollisionPhysicsGobj_DetectorMotion");
    extern void sfUpdVel_(SfCdGobj *, int32_t, int32_t) __asm__("MovementGobjUpdateVelocity");
    extern void sfUpdMove_(SfCdGobj *, int32_t, int32_t) __asm__("MovementGobjUpdateMovement");
    extern void sfSetPush_(SfCdGobj *, int32_t) __asm__("SfSelectLinkedEntry");
    extern void CollisionDetectorCollideFaces(SfCdGobj *, SfCdDet *, int32_t, void *, int32_t *);
    SfCdVec pos;
    SfCdVec delta;
    SfCdInfo *info;
    SfCdDet *det;
    SfCdDet *cur;
    uint8_t blocked = 0;

    info = obj->move->coll;
    CollisionGobjUpdateDetectorFollow(obj);
    CollisionGobjSetHandDetector(obj, 1);
    det = info->unk20;
    if (det != NULL && obj->move->coll->mode == 3) {
        sfDetMotion_(obj, 0, det, det->records, det->unk16C, &info->unk3C);
    }
    det = info->unk30;
    if (det != NULL) {
        sfDetMotion_(obj, 0, det, det->records, det->unk16C, &info->unk3C);
    }
    sfUpdVel_(obj, 1, 0);
    if (obj->anim->flags0A & 2) {
        sfUpdMove_(obj, 1, 0);
    }
    if (obj->move->coll->mode == 3) {
        if (info->push == NULL) {
            sfSetPush_(obj, -1);
        }
        info->unk20 = info->push;
        sfSetPush_(obj, 0);
    }
    CollisionGobjSetHandDetector(obj, 0);
    pos = obj->move->curPos;
    delta = obj->move->nextDelta;
    det = SfCdActiveDetector(info);
    cur = info->unk20;
    if (det != NULL) {
        det->unk13C.vx = pos.vx + det->curPos.vx;
        det->unk13C.vy = pos.vy + det->curPos.vy;
        det->unk13C.vz = pos.vz + det->curPos.vz;
        det->unk14C.vx = delta.vx + det->nextDelta.vx;
        det->unk14C.vy = delta.vy + det->nextDelta.vy;
        det->unk14C.vz = delta.vz + det->nextDelta.vz;
        det->unk15C.vx = 0;
        det->unk15C.vy = 0;
        det->unk15C.vz = 0;
        if (det != info->hold) {
            det->unk16C = 0;
            cur->unk16C = 0;
        } else {
            CollisionDetectorCollideFaces(obj, det, 0x7FFFFFFF, cur->records, &cur->unk16C);
        }
        if (cur->unk16C != 0 && !blocked) {
            delta.vx += det->unk15C.vx;
            delta.vy += det->unk15C.vy;
            delta.vz += det->unk15C.vz;
            obj->move->nextDelta = delta;
        }
    }
    return 1;
}
#endif


/* SF1 unit: main_a_retail part 8 of 278 */
/* SfSelectLinkedEntry: retail 0x8006DA20, 192 bytes; no prototype map counterpart (authored name). */
void SfSelectLinkedEntry(const void * actor_view, int32_t mode)
{
    typedef struct Entry {
        uint8_t opaque_00[20];
        uint32_t previous_14;
        uint8_t opaque_18[40];
        uint32_t current_40;
        uint8_t opaque_44[304];
        struct Entry *next;
    } Entry;
    typedef struct State {
        uint8_t opaque_00[40];
        Entry *selected;
        uint8_t opaque_2c[12];
        Entry *head;
    } State;
    typedef struct Control {
        uint8_t opaque_00[416];
        State *selection;
    } Control;
    typedef struct Actor {
        uint8_t opaque_00[12];
        Control *control;
    } Actor;
    const Actor *actor = (const Actor *)actor_view;
    Control *control;
    State *state;
    Entry *cursor;
    if (actor == 0)
        return;
    control = actor->control;
    if (control == 0)
        return;
    state = control->selection;
    if (state == 0)
        return;
    if (mode < 0) {
        int32_t best = 0x7fffffff;
        cursor = state->head;
        while (cursor != 0) {
            int32_t score = (int32_t)(cursor->current_40 - cursor->previous_14);
            if (score < best) {
                best = score;
                state->selected = cursor;
            }
            cursor = cursor->next;
        }
    } else if (mode == 0) {
        state->selected = 0;
    } else {
        int32_t ordinal = 1;
        cursor = state->head;
        while (ordinal != mode && cursor != 0) {
            ++ordinal;
            cursor = cursor->next;
        }
        state->selected = cursor;
    }
}


/* SF1 unit: demo_map_matches part 144 of 270 */
/* 0x8006DAE0: CollisionGobjUpdateDetectorFollow (placeholder name kept because src/xport host drafts reference it; the prototype counterpart func_8006DDB4 (collision.c) is unnamed in the prototype SIPHON.MAP). Collision detector follow update: transforms each attached detector's offset through its frame (or the object's animation frame), stores the object-relative position in the detector's movement info, and in mode 3 limits the follow detector's step to 16 units. Returns 1. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t CollisionGobjUpdateDetectorFollow(void *arg)
{
    typedef struct SfCdVec { int32_t vx, vy, vz, pad; } SfCdVec;
    typedef struct SfCdDet {
        void *frame;
        SfCdVec offset;
        uint8_t pad20[40];
        SfCdVec cur;
        uint8_t pad76[48];
        SfCdVec next;
        SfCdVec delta;
        uint8_t pad156[216];
        struct SfCdDet *link;
    } SfCdDet;
    typedef struct SfCdInfo {
        int32_t mode;
        uint8_t pad4[32];
        SfCdDet *follow;
        uint8_t pad40[12];
        SfCdDet *anim;
        SfCdDet *push;
    } SfCdInfo;
    typedef struct SfCdRuntime { SfCdVec pos; uint8_t pad16[400]; SfCdInfo *info; } SfCdRuntime;
    typedef struct SfCdAnim { uint8_t pad0[12]; void *frame; } SfCdAnim;
    typedef struct SfCdObj { uint8_t pad0[8]; SfCdAnim *anim; SfCdRuntime *rt; } SfCdObj;
    extern const SfCdVec sfCdZero __asm__("SfCollisionZeroQuad");
    extern void sfCdTransform(SfCdVec *, void *, void *, SfCdVec *) __asm__("EGSFrameTransformPoint");
    extern void sfCdUpdateCurrent(SfCdVec *) __asm__("MovementBasicInfoUpdateCurrent");
    extern void sfCdUpdate(SfCdVec *, SfCdVec *) __asm__("MovementBasicInfoUpdate");
    extern void sfCdModulus(SfCdVec *, int32_t *) __asm__("EGSMath_VectorModulus");
    extern void sfCdScale(SfCdVec *, int32_t, SfCdVec *) __asm__("EGSMathINT_VectorScaleToLength");
    SfCdObj *obj = (SfCdObj *)arg;
    SfCdVec pos;
    SfCdVec off = sfCdZero;
    SfCdVec world;
    SfCdVec rel;
    SfCdVec d;
    int32_t len;
    SfCdInfo *info;
    SfCdDet *det;

    info = obj->rt->info;
    pos = obj->rt->pos;
    det = info->follow;
    if (det != NULL) {
        sfCdTransform(&det->offset, det->frame, NULL, &world);
        rel.vx = world.vx - pos.vx;
        rel.vy = world.vy - pos.vy;
        rel.vz = world.vz - pos.vz;
        rel.vx += off.vx;
        rel.vy += off.vy;
        rel.vz += off.vz;
        sfCdUpdateCurrent(&det->cur);
        sfCdUpdate(&det->cur, &rel);
        if (obj->rt->info->mode == 3) {
            d.vx = det->next.vx - det->cur.vx;
            d.vy = det->next.vy - det->cur.vy;
            d.vz = det->next.vz - det->cur.vz;
            sfCdModulus(&d, &len);
            if (len > 16) {
                sfCdScale(&det->delta, 16, &d);
            }
            rel.vx = det->cur.vx + d.vx;
            rel.vy = det->cur.vy + d.vy;
            rel.vz = det->cur.vz + d.vz;
            sfCdUpdate(&det->cur, &rel);
        }
    }
    det = info->anim;
    if (det != NULL) {
        sfCdTransform(&det->offset, obj->anim->frame, NULL, &world);
        rel.vx = world.vx - pos.vx;
        rel.vy = world.vy - pos.vy;
        rel.vz = world.vz - pos.vz;
        sfCdUpdateCurrent(&det->cur);
        sfCdUpdate(&det->cur, &rel);
    }
    for (det = info->push; det != NULL; det = det->link) {
        if (det != info->follow) {
            sfCdTransform(&det->offset, det->frame, NULL, &world);
            rel.vx = world.vx - pos.vx;
            rel.vy = world.vy - pos.vy;
            rel.vz = world.vz - pos.vz;
            rel.vx += off.vx;
            rel.vy += off.vy;
            rel.vz += off.vz;
            sfCdUpdateCurrent(&det->cur);
            sfCdUpdate(&det->cur, &rel);
        }
    }
    return 1;
}
#endif


/* SF1 unit: claude_main_r7_forced part 4 of 10 */
/* 0x8006DDEC: CollisionGobjSetHandDetector (counterpart of the prototype collision.c func_8006E0BC, unnamed in SIPHON.MAP). Attaches or detaches an object's hand-held collision detector at the CAS hip motion: attach (1) restores the saved detector, moves it to the hip height in the object frame, sets the carry velocity from the hip offsets (reversed or doubled while retreating), copies the floor detector's records, makes it the floor detector and sets its three flags; detach (0, no hip motion) saves it and re-bases it on the floor detector. Both paths store the object height above its lowest point. Retail drops the prototype's walk-key test and sets the flags to 1. FORCED (shaping_local): see the comment in the body. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t CollisionGobjSetHandDetector(uint8_t *gobjPtr, uint8_t attach)
{
    typedef struct SfHdVec {
        int32_t vx, vy, vz, pad;
    } SfHdVec;
    typedef struct SfHdDet {
        uint8_t pad00[20];
        int32_t height;
        int32_t base;
        uint8_t pad1C[32];
        uint32_t translation[17];
        int32_t nextY;
        uint8_t pad84[232];
        int32_t count;
        void **records;
    } SfHdDet;
    typedef struct SfHdInfo {
        uint8_t pad00[12];
        int32_t vx, vy, vz;
        uint8_t pad18[5];
        uint8_t flag1D, flag1E, flag1F;
        uint8_t pad20[4];
        SfHdDet *floor;
        uint8_t pad28[4];
        SfHdDet *hold;
        SfHdDet *holdSaved;
    } SfHdInfo;
    typedef struct SfHdMove {
        uint8_t pad00[272];
        int32_t lowest[4];
        int32_t top[4];
        uint8_t pad130[112];
        SfHdInfo *coll;
    } SfHdMove;
    typedef struct SfHdCas {
        uint32_t flags;
    } SfHdCas;
    typedef struct SfHdAnim {
        uint8_t pad00[12];
        uint32_t frame;
    } SfHdAnim;
    typedef struct SfHdGobj {
        uint8_t pad00[2];
        int16_t id;
        uint8_t pad04[4];
        SfHdAnim *anim;
        SfHdMove *move;
        SfHdCas *cas;
    } SfHdGobj;
    extern int8_t *CASGetHipMotion(int16_t id);
    extern uint8_t sfFullRetreat(uint8_t *gobj) __asm__("JoystickGobjIsInFullRetreat");
#define gobj ((SfHdGobj *)gobjPtr)
    SfHdVec v;
    /* FORCED: unused1 and unused2 are never referenced; they only give the 88-byte frame retail reserves (v at sp+16,
       the 32 bytes at sp+32..63 unreferenced), as the two unused locals of the prototype func_8006E0BC do. Without them the body is
       identical but the frame is 64 bytes (best natural result 144/158 words, only the frame offsets differ). */
    SfHdVec unused1;
    int16_t unused2[4];
    SfHdInfo *info;
    SfHdDet *det;
    int8_t *hip;
    int32_t i;

    info = gobj->move->coll;
    hip = CASGetHipMotion(gobj->id);
    if (hip != 0) {
        if (attach == 1) {
            if (info->hold == 0) {
                info->hold = info->holdSaved;
                info->holdSaved = 0;
            }
            det = info->hold;
            if (det != 0) {
                v.vx = 0;
                v.vy = det->height - hip[1];
                v.vz = 0;
                EGSFrameTransformVector((SfVector3 *)&v, gobj->anim->frame, 0, (SfVector3 *)&v);
                MovementBasicInfoUpdateCurrent((uint32_t)(uintptr_t)det->translation);
                MovementBasicInfoUpdate(det->translation, (SfOffset4 *)&v);
                info->vx = -(hip[0] << 12);
                info->vy = 0;
                info->vz = -(hip[2] << 12);
                if (sfFullRetreat(gobjPtr)) {
                    if (gobj->cas->flags & 0x100000) {
                        info->vz = -info->vz;
                    } else if (gobj->cas->flags & 4) {
                        info->vz = -(info->vz * 2);
                    }
                }
                if (info->floor != 0) {
                    det->count = info->floor->count;
                    for (i = 0; i < det->count; i++) {
                        det->records[i] = info->floor->records[i];
                    }
                } else {
                    det->count = 0;
                }
                info->floor = det;
                info->flag1D = 1;
                info->flag1E = 1;
                info->flag1F = 1;
                det->base = gobj->move->top[0] - gobj->move->lowest[0];
            }
        }
    } else if (attach == 0) {
        if (info->holdSaved == 0) {
            info->holdSaved = info->hold;
            info->hold = 0;
        }
        det = info->hold;
        if (det != 0 && info->floor != 0) {
            v.vx = 0;
            v.vy = 0;
            v.vz = 0;
            v.vy = info->floor->nextY - info->floor->height + det->height;
            MovementBasicInfoUpdateCurrent((uint32_t)(uintptr_t)det->translation);
            MovementBasicInfoUpdate(det->translation, (SfOffset4 *)&v);
            det->base = gobj->move->top[0] - gobj->move->lowest[0];
        }
    }
    return 1;
#undef gobj
}
#endif


/* SF1 unit: main_a_retail part 149 of 278 */
/* CollisionGobjGetInfo: retail 0x8006E084, 52 bytes; prototype 0x8006E39C (SIPHON.MAP). */
uint8_t CollisionGobjGetInfo(void *gobj, uint8_t **info)
{
    uint8_t *collision;
    if (gobj == 0)
        return 0;
    collision = *(uint8_t **)((uint8_t *)gobj + 12);
    if (collision != 0) {
        *info = *(uint8_t **)(collision + 416);
        return 1;
    }
    return 0;
}


/* SF1 unit: main_a_retail part 171 of 278 */
/* CollisionGobjSetMode: retail 0x8006E0B8, 32 bytes; prototype 0x8006E450 (SIPHON.MAP). */
int32_t CollisionGobjSetMode(uint8_t *gobj, int32_t *mode)
{
    **(int32_t **)(*(uint8_t **)(gobj + 12) + 416) = *mode;
    return 1;
}


/* SF1 unit: main_a_retail part 159 of 278 */
/* CollisionGobjBasicInit: retail 0x8006E0D8, 120 bytes; prototype 0x8006E470 (SIPHON.MAP). */
int32_t CollisionGobjBasicInit(uint8_t *gobj, int32_t mode, int32_t min_x, int32_t max_x, int32_t min_y, int32_t max_y)
{
    if (gobj == 0 || (gobj = *(uint8_t **)(gobj + 12)) == 0)
        return 0;
    gobj[265] = 2;
    *(int32_t *)(gobj + 300) = mode;
    if (min_x < 0)
        min_x = 0;
    if (max_x < 0)
        max_x = 4096;
    if (min_y < 0)
        min_y = 0;
    if (max_y < 0)
        max_y = 4096;
    *(int32_t *)(gobj + 304) = min_x;
    *(int32_t *)(gobj + 308) = max_x;
    *(int32_t *)(gobj + 312) = min_y;
    *(int32_t *)(gobj + 316) = max_y;
    *(int32_t *)(gobj + 404) = 0;
    return 1;
}


/* SF1 unit: counterpart_matches part 71 of 127 */
/* 0x8006E150: CollisionGobjInit (prototype and demo MAP name). Performs the basic collision setup, allocates and clears the 68-byte collision record and applies the requested mode; returns 0 on failure. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t CollisionGobjInit(uint8_t *gobj, int32_t mode)
{
    extern int32_t CollisionGobjBasicInit(uint8_t *gobj, int32_t mode, int32_t min_x, int32_t max_x, int32_t min_y, int32_t max_y);
    extern int32_t CollisionGobjSetMode(uint8_t *gobj, int32_t *mode);
    uint8_t *obj;
    uint8_t *col;

    if (gobj == 0 || *(uint8_t **)(gobj + 12) == 0) {
        return 0;
    }
    CollisionGobjBasicInit(gobj, (int32_t)0x80000001, -1, -1, -1, -1);
    obj = *(uint8_t **)(gobj + 12);
    col = EGSMemMalloc(68);
    *(uint8_t **)(obj + 416) = col;
    if (col == 0) {
        return 0;
    }
    *(int32_t *)(*(uint8_t **)(obj + 416) + 8) = 0;
    *(int32_t *)(*(uint8_t **)(obj + 416) + 12) = 0;
    *(int32_t *)(*(uint8_t **)(obj + 416) + 16) = 0;
    *(int32_t *)(*(uint8_t **)(obj + 416) + 20) = 0;
    (*(uint8_t **)(obj + 416))[28] = 1;
    (*(uint8_t **)(obj + 416))[29] = 0;
    (*(uint8_t **)(obj + 416))[30] = 0;
    (*(uint8_t **)(obj + 416))[31] = 0;
    *(int32_t *)(*(uint8_t **)(obj + 416) + 36) = 0;
    *(int32_t *)(*(uint8_t **)(obj + 416) + 40) = 0;
    *(int32_t *)(*(uint8_t **)(obj + 416) + 44) = 0;
    *(int32_t *)(*(uint8_t **)(obj + 416) + 52) = 0;
    *(int32_t *)(*(uint8_t **)(obj + 416) + 56) = 0;
    *(int32_t *)(*(uint8_t **)(obj + 416) + 60) = 0;
    (*(uint8_t **)(obj + 416))[64] = 0;
    CollisionGobjSetMode(gobj, (int32_t *)(uintptr_t)mode);
    return 1;
}


