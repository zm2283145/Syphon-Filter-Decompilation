/* SF1 unit: counterpart_matches part 13 of 127 */
/* 0x800BEB64 */
int32_t SetupSound(int32_t has_cd)
{
    extern void SsInit(void);
    extern void SsSetTableSize(uint8_t *table, int16_t s_max, int16_t t_max);
    extern void SsSetMVol(int16_t left, int16_t right);
    extern void SsSetTickMode(int32_t mode);
    extern void sub_800F6324(void);
    extern uint8_t SfData_80132BE0[];
    extern int16_t SfHalf_80116858[];
    int16_t i;

    SsInit();
    gHasCD = has_cd;
    SsSetTableSize(SfData_80132BE0, 2, 16);
    for (i = 0; i < 8; i++) {
        gEventQue[i].index = -1;
    }
    for (i = 0; i < 16; i++) {
        gVabBlock[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        gMIDIDesc[i] = 0;
    }
    for (i = 0; i < 3; i++) {
        SfHalf_80116858[i] = 127;
    }
    SsSetMVol(127, 127);
    SsSetSerialAttr(0, 0, 1);
    SsSetSerialVol(0, 127, 127);
    gReverbOn = 0;
    SsUtReverbOff();
    SsUtSetReverbType(0);
    SsUtSetReverbDepth(0, 0);
    ClearMIDIMuteStatus();
    SsSetTickMode(3);
    sub_800F6324();
    SetStereoMode(1);
    return 1;
}


/* SF1 unit: egs_misc_b part 17 of 28 */
int32_t SoundRegisterVABWhole(int32_t a0, int32_t a1)
{
    return SoundRegisterVABPartly(a0, a1, 0);
}


/* SF1 unit: claude_main_r5 part 2 of 17 */
/* 0x800BED24: SoundRegisterVABContinue (prototype MAP name SoundRegisterVABContinue, paired by opcode shape; UnfilteredSyphon snddrv.c). Continues a partial VAB body transfer with SsVabTransBodyPartly; on failure clears the transfer state (SfWord_801163E8 = -1, SfWord_801163EC = 0), otherwise records the block and its VAB id and returns the block once the transfer reports that id. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
uint8_t *SoundRegisterVABContinue(uint8_t *blockPtr, uint8_t *vb, uint32_t size)
{
    typedef struct SfVcBlock {
        uint8_t pad00[8];
        int32_t vabId;
    } SfVcBlock;
    extern int16_t SsVabTransBodyPartly(uint8_t *body, uint32_t size, int16_t vab);
    extern int32_t SfWord_801163E8;
    extern uint32_t SfWord_801163EC;
#define block ((SfVcBlock *)blockPtr)
    int16_t ret = SsVabTransBodyPartly(vb, size, block->vabId);

    if (ret == -1) {
        SfWord_801163E8 = ret;
        SfWord_801163EC = 0;
        return 0;
    }
    SfWord_801163EC = (uint32_t)blockPtr;
    SfWord_801163E8 = block->vabId;
    if (ret == block->vabId) {
        return blockPtr;
    }
    return 0;
#undef block
}
#endif


/* SF1 unit: counterpart_matches part 18 of 127 */
/* 0x800BFA30: ReleaseMIDI (demo MAP name). Stops and closes a loaded
   MIDI descriptor, then compacts the six-entry descriptor table. */
void ReleaseMIDI(void *midi)
{
    typedef struct SfMidiDescriptor {
        uint8_t unknown_00[4];
        int16_t is_sep;
        int16_t sep_count;
        uint8_t unknown_08[4];
        int16_t access;
    } SfMidiDescriptor;
    extern void SsSeqClose(int16_t access);
    extern void SsSepClose(int16_t access);
    extern void SsSetMarkCallback(int16_t access, int16_t sep, void *callback);
    int16_t i;
    int16_t j;

    for (i = 0; SF_SOUND_PTR(gMIDIDesc[i]) != midi && i < 6; i++) {
    }
    if (i == 6) {
        return;
    }
    if (((SfMidiDescriptor *)SF_SOUND_PTR(gMIDIDesc[i]))->is_sep == 0) {
        SsSeqStop(((SfMidiDescriptor *)SF_SOUND_PTR(gMIDIDesc[i]))->access);
        SsSeqClose(((SfMidiDescriptor *)SF_SOUND_PTR(gMIDIDesc[i]))->access);
    } else {
        for (j = 0; j < ((SfMidiDescriptor *)SF_SOUND_PTR(gMIDIDesc[i]))->sep_count; j++) {
            SsSepStop(((SfMidiDescriptor *)SF_SOUND_PTR(gMIDIDesc[i]))->access, j);
            SsSetMarkCallback(((SfMidiDescriptor *)SF_SOUND_PTR(gMIDIDesc[i]))->access, j, 0);
        }
        SsSepClose(((SfMidiDescriptor *)SF_SOUND_PTR(gMIDIDesc[i]))->access);
    }
    for (; i < 5; i++) {
        gMIDIDesc[i] = gMIDIDesc[i + 1];
    }
    gMIDIDesc[i] = 0;
}

/* 0x800C0A78: PauseMusicUnderscore (demo MAP name). Pauses the playing
   underscore separators, or replays the paused ones on resume. */
void PauseMusicUnderscore(int32_t muted)
{
    extern int16_t SsIsEos(int16_t access, int16_t sep);
    extern void SsSepPause(int16_t access, int16_t sep);
    extern void SsSepReplay(int16_t access, int16_t sep);
    extern void EnterCriticalSection(void);
    extern void ExitCriticalSection(void);
    extern uint8_t SfByte_80130D08[];
    int32_t n;
    int32_t i;

    if (gPlayingMIDIUnderscore == 0) {
        return;
    }
    if (gPlayingMIDIUnderscore[gUnderscoreID].state == -1) {
        return;
    }
    if (gMusicPaused == muted) {
        return;
    }
    if (muted) {
        gMusicNumPaused = 0;
        n = FindMIDIByID(gPlayingMIDIUnderscore[gUnderscoreID].seq);
        for (i = 0; i < ((SfMidiDescView *)SF_SOUND_PTR(gMIDIDesc[n]))->sep_count; i++) {
            if (SsIsEos(gPlayingMIDIUnderscore[gUnderscoreID].seq, i)) {
                gMusicPaused = 1;
                SfByte_80130D08[gMusicNumPaused] = i;
                gMusicNumPaused++;
                SsSepPause(gPlayingMIDIUnderscore[gUnderscoreID].seq, i);
            }
        }
    } else {
        gMusicPaused = 0;
        if (gMusicNumPaused != 0) {
            EnterCriticalSection();
            for (i = 0; i < gMusicNumPaused; i++) {
                SsSepReplay(gPlayingMIDIUnderscore[gUnderscoreID].seq, SfByte_80130D08[i]);
            }
            gMusicNumPaused = 0;
            ExitCriticalSection();
        } else if (sub_800BFC68(gPlayingMIDIUnderscoreBlock, gUnderscoreID,
                                gPlayingMIDIUnderscore[gUnderscoreID].volume,
                                gPlayingMIDIUnderscore[gUnderscoreID].pan) == -1) {
            gMusicPaused = 1;
        }
    }
}

/* 0x800C34C0: GetVolumesFromPan (demo MAP name). Splits a volume into
   left/right levels from a 0-359 degree pan, attenuating sounds behind. */
void GetVolumesFromPan(int32_t volume, int32_t pan, int16_t *left, int16_t *right, int32_t mode)
{
    extern int16_t SfHalf_80116858[];
    extern int16_t gStereoMode;
    int16_t level;
    int16_t angle;
    int16_t position;
    int32_t behind;

    level = (int16_t)volume * SfHalf_80116858[(int16_t)mode] / 127;
    if (level == 0) {
        *right = 0;
        *left = 0;
        return;
    }
    angle = pan;
    behind = 0;
    if (angle >= 91 && angle <= 269) {
        behind = 90 - abs(angle - 180);
        angle = 180 - angle;
        if (angle < 0) {
            angle += 360;
        }
    }
    if (angle > 90) {
        angle -= 360;
    }
    position = (angle + 91) * 127 / 180;
    if (gStereoMode == 0) {
        if (behind) {
            *left = *right = level * 95 / 100;
        } else {
            *left = *right = level;
        }
    } else {
        if (position == 64) {
            *left = level;
            *right = level;
        } else if (position < 64) {
            *left = level;
            *right = level * position / 64;
        } else {
            *left = level * (127 - position) / 64;
            *right = level;
        }
        if (behind) {
            *left = *left - *left / 4 * behind / 90;
            *right = *right - *right / 4 * behind / 90;
        }
    }
    if (*left == 0) {
        *left = 1;
    }
    if (*right == 0) {
        *right = 1;
    }
}

/* 0x800BED9C: SoundRegisterVABPartly (prototype MAP name). Opens a VAB header
   in the next free slot 8-15, transfers its body (whole or partly) and
   restores the game sound records the header carries. */
int32_t SoundRegisterVABPartly(int32_t a0, int32_t a1, int32_t a2)
{
    typedef struct SfVabRecordView {
        uint16_t kind;
        uint8_t vab;
        uint8_t seq;
        uint8_t unk4[3];
        uint8_t tone;
        uint32_t unk8[4];
    } SfVabRecordView;

    typedef struct SfVabHeaderView {
        uint32_t tag;
        uint32_t records;
        int32_t vab_id;
        uint8_t count;
    } SfVabHeaderView;

    extern int16_t SsVabOpenHeadSticky(uint8_t *header, int16_t vab, uint32_t spu_address);
    extern int16_t SsVabTransBody(uint8_t *body, int16_t vab);
    extern int16_t SsVabTransBodyPartly(uint8_t *body, uint32_t size, int16_t vab);
    extern uint32_t SfWord_8010DECC[];
    extern int32_t SfWord_801163E8;
    extern uint32_t SfWord_801163EC;
    SfVabRecordView saved[69];
    SfVabRecordView *records;
    uint32_t offset;
    uint32_t tag;
    int32_t count;
    int32_t vab;
    int32_t result;
    int32_t kind;
    int32_t i;

    if (((SfVabHeaderView *)SF_SOUND_PTR(a0))->vab_id == -1) {
        for (result = 8; result < 16; result++) {
            if (gVabBlock[result] == 0) {
                break;
            }
        }
        if (result == 16) {
            return 0;
        }
        ((SfVabHeaderView *)SF_SOUND_PTR(a0))->vab_id = result;
    }
    vab = ((SfVabHeaderView *)SF_SOUND_PTR(a0))->vab_id;
    if (SfWord_8010DECC[vab] == 0) {
        return 0;
    }
    offset = ((SfVabHeaderView *)SF_SOUND_PTR(a0))->records;
    count = ((SfVabHeaderView *)SF_SOUND_PTR(a0))->count;
    tag = ((SfVabHeaderView *)SF_SOUND_PTR(a0))->tag;
    records = (SfVabRecordView *)((uint8_t *)SF_SOUND_PTR(a0) + offset);
    for (i = 0; i < count; i++) {
        saved[i] = records[i];
    }
    ((SfVabHeaderView *)SF_SOUND_PTR(a0))->tag = 0x56414270;
    ((SfVabHeaderView *)SF_SOUND_PTR(a0))->records = 7;
    result = SsVabOpenHeadSticky((uint8_t *)SF_SOUND_PTR(a0), ((SfVabHeaderView *)SF_SOUND_PTR(a0))->vab_id, SfWord_8010DECC[((SfVabHeaderView *)SF_SOUND_PTR(a0))->vab_id]);
    if (result == -1) {
        return 0;
    }
    ((SfVabHeaderView *)SF_SOUND_PTR(a0))->vab_id = result;
    if (a2 == 0) {
        result = SsVabTransBody((uint8_t *)SF_SOUND_PTR(a1), ((SfVabHeaderView *)SF_SOUND_PTR(a0))->vab_id);
    } else {
        result = SsVabTransBodyPartly((uint8_t *)SF_SOUND_PTR(a1), a2, ((SfVabHeaderView *)SF_SOUND_PTR(a0))->vab_id);
    }
    SfWord_801163EC = a0;
    ((SfVabHeaderView *)SF_SOUND_PTR(a0))->tag = tag;
    ((SfVabHeaderView *)SF_SOUND_PTR(a0))->records = (uint32_t)(uintptr_t)records;
    SfWord_801163E8 = ((SfVabHeaderView *)SF_SOUND_PTR(a0))->vab_id;
    for (i = 0; i < count; i++) {
        records[i] = saved[i];
        kind = records[i].kind & 0x1F;
        if (!(kind == 7 || kind == 8) && !(kind == 9 || kind == 10)) {
            records[i].vab = vab;
            if (kind != 2) {
                records[i].seq = records[i].tone;
            }
        }
    }
    if (result == -1) {
        ((SfVabHeaderView *)SF_SOUND_PTR(a0))->records = offset;
        SfWord_801163E8 = result;
        SfWord_801163EC = 0;
        return 0;
    }
    if (a2 == 0 || result >= 0) {
        return a0;
    }
    return 0;
}


/* SF1 unit: counterpart_matches part 2 of 127 */
/* 0x800BF02C */
int16_t SoundRegisterVABComplete(void)
{
    extern int16_t SsVabTransCompleted(int16_t immediate);
    extern int32_t SfWord_801163E8;
    extern uint32_t SfWord_801163EC;
    int16_t result;

    result = SsVabTransCompleted(0);
    if (result != 0 && SfWord_801163E8 != -1) {
        gVabBlock[SfWord_801163E8] = SfWord_801163EC;
        SfWord_801163E8 = -1;
    }
    return result;
}

/* 0x800C5D90 */
void GetGroupMember(int32_t group, int32_t member, int32_t *a, int32_t *b, int32_t *c)
{
    typedef struct SfGroupMembers {
        uint8_t a[0x10];
        uint8_t b[0x10];
        uint8_t c[0x10];
        uint8_t unknown_30[4];
    } SfGroupMembers;
    extern SfGroupMembers SfByte_80121FEA[];

    *a = SfByte_80121FEA[group].a[member];
    *b = SfByte_80121FEA[group].b[member];
    *c = SfByte_80121FEA[group].c[member];
}


/* SF1 unit: egs_setters_b part 8 of 12 */
/* SoundRegisterVABCompleteCallback / SetXACallbackFunction (SIPHON.MAP): store a callback and its two data words
 * (prototype globals gVABDoneCallback/Data_1/Data_2 and gUserXACallback/Frame/Data). */
void SoundRegisterVABCompleteCallback(void *callback, int32_t data_1, int32_t data_2)
{
    gVABDoneCallback = callback;
    gVABDoneCallbackData_1 = data_1;
    gVABDoneCallbackData_2 = data_2;
}

void SetXACallbackFunction(void *callback, int32_t frame, int32_t data)
{
    gUserXACallback = callback;
    gUserXACallbackFrame = frame;
    gUserXACallbackData = data;
}


/* SF1 unit: sound_b */
#include "sf/recovered.h"

/* Retail MAIN sound wrappers (main-b). Names from prototype SIPHON.MAP. */

void ResetMIDICallback(void)
{
    SoundSeqCallback(-1, 0, 0);
}

void ReverbOff(void)
{
    gReverbOn = 0;
    gReverbWaiting = 0;
    SsUtSetReverbDepth(0, 0);
}

void ReverbOn(void)
{
    gReverbOn = 1;
    gReverbWaiting = 0;
    SsUtSetReverbDepth(gRevDepth, gRevDepth);
}

int32_t NextFreeVAB(void)
{
    int32_t i;

    for (i = 0; i < 16; i++)
        if (gVabBlock[i] == 0u)
            return i;
    return -1;
}

int32_t NextFreeMIDI(void)
{
    int32_t i;

    for (i = 0; i < 6; i++)
        if (gMIDIDesc[i] == 0u)
            return i;
    return -1;
}

int32_t NextFreeXA(void)
{
    int32_t i;

    for (i = 0; i < 6; i++)
        if (gXABlock[i] == 0)
            return i;
    return -1;
}

SfXABlock *FindXAByID(int32_t id)
{
    int32_t i;

    for (i = 0; i < 6; i++)
        if (gXABlock[i]->id == id)
            return gXABlock[i];
    return 0;
}

void ReleaseOneSoundBlock(SfSoundBlock *block)
{
    StopAllSoundsInBlock(block);
    SsVabClose((int16_t)block->vab_08);
    gVabBlock[block->vab_08] = 0;
}

void PlayMusicUnderscoreVolPanByID(int32_t id, int32_t a, int32_t b, int32_t c)
{
    void *block = (void *)(uintptr_t)FindSoundBlockByID(id);

    if (block != 0)
        PlayMusicUnderscoreVolPan(block, (int16_t)a, (int16_t)b, (int16_t)c);
}

void PrepareMovieSound(void)
{
    RemoveSoundEvent(FindSoundEvent(11, 0, 100));
    SsSetSerialAttr(0, 0, 1);
    SsSetSerialVol(0, 127, 127);
    SsSetSerialAttr(0, 1, 0);
    gCurrentMovieVol = 127;
}

void ShutdownSound(void)
{
    gReverbOn = 0;
    gRevType = 0;
    gRevDepth = 0;
    SsUtReverbOff();
    SsUtSetReverbType(0);
    SsUtSetReverbDepth(0, 0);
    SpuClearReverbWorkArea(gRevType);
    ReleaseAllSoundBlocks();
    UnprepareXA();
    SsEnd();
    SsQuit();
}

SfXARegister *SoundRegisterXA(SfXARegister *xa)
{
    int16_t slot;

    if (gHasCD != 0) {
        slot = (int16_t)NextFreeXA();
        if (slot != -1) {
            gXABlock[slot] = (SfXABlock *)xa;
            xa->file_84 = WhereIsThisFilePlease(xa->name_04);
            return xa;
        }
    }
    return 0;
}

void StopAllSoundsInBlock(SfSoundBlock *block)
{
    int16_t i;
    int32_t count = block->count_0c;

    for (i = 0; i < count; i++)
        StopSound(block, i);
}

void SetSoundNoteByNum(uint32_t num, int16_t a, int16_t b, int16_t c, int16_t d)
{
    if (num < 16 && gVabBlock[num] != 0)
        SetSoundNote((void *)(uintptr_t)gVabBlock[num], a, b, c, d);
}

/* XA state getters (SIPHON.MAP PlayingXA / GetXAStatus / GetXAPos). */
int32_t PlayingXA(void)
{
    return gXAPlaying;
}

int32_t GetXAStatus(void)
{
    return gXAStatus;
}

int32_t GetXAPos(void)
{
    return gXAPos;
}

/* SetSoundNoteByID (SIPHON.MAP): SetSoundNote on the VAB block found by id, if any. */
void SetSoundNoteByID(int32_t id, int16_t a, int16_t b, int16_t c, int16_t d)
{
    void *block = (void *)(uintptr_t)FindSoundBlockByID(id);

    if (block != 0)
        SetSoundNote(block, a, b, c, d);
}

/* StopAllSoundsInBlockByID / StopAllSoundsInBlockByNum (SIPHON.MAP): StopAllSoundsInBlock on the VAB block
 * found by id, or held in gVabBlock[num] (no range check in SF1). */
void StopAllSoundsInBlockByID(int32_t id)
{
    SfSoundBlock *block = (SfSoundBlock *)(uintptr_t)FindSoundBlockByID(id);

    if (block != 0)
        StopAllSoundsInBlock(block);
}

void StopAllSoundsInBlockByNum(uint32_t num)
{
    SfSoundBlock *block = (SfSoundBlock *)(uintptr_t)gVabBlock[num];

    if (block != 0)
        StopAllSoundsInBlock(block);
}

/* StopSoundByID / StopSoundByNum / GetSoundNoteByID / GetSoundNoteByNum (SIPHON.MAP): StopSound / GetSoundNote on
 * the VAB block found by id or held in gVabBlock[num] (num < 16); a missing block reads as 0 (by id) or -1 (by num). */
void StopSoundByID(int32_t id, int16_t sound)
{
    SfSoundBlock *block = (SfSoundBlock *)(uintptr_t)FindSoundBlockByID(id);

    if (block != 0)
        StopSound(block, sound);
}

void StopSoundByNum(uint32_t num, int16_t sound)
{
    if (num < 16 && gVabBlock[num] != 0)
        StopSound((SfSoundBlock *)(uintptr_t)gVabBlock[num], sound);
}

int16_t GetSoundNoteByID(int32_t id, int16_t a, int16_t b)
{
    void *block = (void *)(uintptr_t)FindSoundBlockByID(id);

    if (block == 0)
        return 0;
    return GetSoundNote(block, a, b);
}

int16_t GetSoundNoteByNum(uint32_t num, int16_t a, int16_t b)
{
    if (num < 16 && gVabBlock[num] != 0)
        return GetSoundNote((void *)(uintptr_t)gVabBlock[num], a, b);
    return -1;
}

/* GetSoundNote (SIPHON.MAP): note byte of a VAB block tone; a type-11 tone redirects to the next entry as which = -1.
 * which -2 reads byte 7, -1 reads byte 3 (switch with case -1 first gives the retail block order). */
int16_t GetSoundNote(void *block, int16_t index, int16_t which)
{
    typedef struct { uint16_t flags; uint8_t unknown_02; uint8_t note_03; uint8_t unknown_04[3]; uint8_t note_07; uint8_t unknown_08[16]; } SfToneAttr;
    SfToneAttr *tones;

    if (index == -1)
        return -1;
    if (((SfSoundBlock *)block)->count_0c - 1 < index)
        return 0;
    tones = *(SfToneAttr **)((uint8_t *)block + 4);
    if ((tones[index].flags & 0x1F) == 11) {
        index++;
        which = -1;
    }
    switch (which) {
    case -1:
        return tones[index].note_03;
    case -2:
        return tones[index].note_07;
    }
    return 0;
}

/* StopSound (SIPHON.MAP): type-1 tones key their voice off and kill pending events; type-2 tones stop their
 * sequence (SsSeqStop) or SEP track (SsSepStop) unless the sequence slot is 99 (none). */
void StopSound(void *block, int16_t index)
{
    typedef struct { uint16_t flags; uint8_t prog_02; uint8_t seq_03; int8_t sep_04; uint8_t tone_05; uint8_t unknown_06[2]; uint8_t note_08; uint8_t unknown_09[7]; int8_t voice_10; uint8_t voice_hi_11; uint8_t unknown_12[6]; } SfToneAttr;
    SfToneAttr *tone;

    if (index == -1)
        return;
    if (((SfSoundBlock *)block)->count_0c - 1 < index)
        return;
    tone = (SfToneAttr *)(index * 24 + *(uintptr_t *)((uint8_t *)block + 4));
    switch (tone->flags & 0x1F) {
    case 0:
        break;
    case 1:
        if (tone->voice_10 != -1) {
            SsVoKeyOff((tone->prog_02 << 8) | tone->tone_05, (tone->voice_hi_11 << 8) | tone->note_08);
            tone->voice_10 = -1;
            KillAllEventsForSound(block, index);
        }
        break;
    case 2:
        if (tone->seq_03 != 99) {
            if (tone->sep_04 == -1)
                SsSeqStop(tone->seq_03);
            else
                SsSepStop(tone->seq_03, tone->sep_04);
        }
        break;
    }
}

/* SoundIsLooping (authored name; retail-only, not in the prototype map; called by SysPlaySong): -1 for index -1,
 * otherwise 1 for a type-1 tone or a type-2 tone whose byte 5 (loop count) is 0, else 0. */
int32_t SoundIsLooping(void *block, int16_t index)
{
    typedef struct { uint16_t flags; uint8_t unknown_02[3]; uint8_t loop_05; uint8_t unknown_06[18]; } SfToneAttr;
    SfToneAttr *tones;
    int32_t looping;

    if (index == -1)
        return -1;
    if (((SfSoundBlock *)block)->count_0c - 1 < index)
        return 0;
    tones = *(SfToneAttr **)((uint8_t *)block + 4);
    if ((tones[index].flags & 0x1F) == 11)
        index++;
    looping = 0;
    switch (tones[index].flags & 0x1F) {
    case 2:
        if (tones[index].loop_05 != 0)
            break;
        /* fall through */
    case 1:
        looping = 1;
    }
    return looping;
}

/* iXAPlayAt (AUTHORED name; prototype static 0x800C1590, no map entry): start XA playback at sector 'pos' with CD
 * command 'mode' (CdControlF), resetting the play position and the paused flag. */
void iXAPlayAt(int32_t mode, int32_t pos)
{
    uint8_t position[4];

    CDLongToPos(pos, position);
    gXAPos = 0;
    gXAStopFrame = 0;
    sfXAControlWithPosition((uint8_t)mode, position);
    gXAPaused = 0;
    gXAPlaying = 1;
}

/* ContinueXA (SIPHON.MAP): resume a paused XA stream (CdlReadS from the saved position). */
void ContinueXA(void)
{
    if (gXAPaused)
        iXAPlayAt(6, gXAPos);
}

#ifdef SF_PS1_MATCHING
/* US retail 0x800C6298: the XA CD-ready callback installed by PrepareXA. */
void SfXAReadyCallback(int32_t status)
{
    extern uint32_t gEndOfMemory;
    extern int32_t SfWord_80116434;
    extern int32_t SfWord_8011643C;
    extern int32_t SfWord_8011687C;
    extern int32_t SfXAStartPosition;
    extern int32_t SfXAChannel;
    extern int16_t SfXASectorHeader_80122388[];
    extern const char SfXAQueueWarning_8001388C[];
    extern int32_t sfXACanStartRequest(int32_t position, int16_t channel, int32_t argument)
        __asm__("CanIHaveTheCDPlease");
    extern int32_t CdGetSector(void *out, int32_t words);
    extern int32_t printf(const char *fmt, ...);
    uint8_t params[2];

    if (status == 1) {
        if (gXAPlaying) {
            gXAPos += 32;
            if ((uint32_t)gXAPos > (uint32_t)SfWord_8011687C) {
                uint32_t limit = gEndOfMemory & 0xffffff;
                uint32_t address = (uint32_t)(uintptr_t)SfWord_80116870 & 0xffffff;
                if (address <= 0xffff || address > limit || ((uintptr_t)SfWord_80116870 & 3)) {
                    printf(SfXAQueueWarning_8001388C);
                    SfWord_80116870 = SfRecords_80122328;
                }
                if (SfWord_80116870->word0) {
                    if (!sfXACanStartRequest(SfWord_80116870->word0,
                                             (int16_t)SfWord_80116870->word4,
                                             SfWord_80116870->word8)) {
                        sf_stream_cd_control(9, 0);
                        gXAPlaying = 0;
                        ResetXARequestQueue();
                    } else {
                        SfRecord12 *request = SfWord_80116870;
                        SfWord_8011687C = 64;
                        SfXAStartPosition = request->word0;
                        gXAPos = 0;
                        SfWord_80116434 = 0;
                        params[0] = 1;
                        SfXAChannel = params[1] = (uint8_t)request->word4;
                        sf_stream_cd_control(13, (uint32_t)(uintptr_t)params);
                        iXAPlayAt(6, SfXAStartPosition);
                        SfWord_80116870->word0 = 0;
                        SfWord_80116870++;
                        if (SfWord_80116870 > &SfRecords_80122328[7])
                            SfWord_80116870 = SfRecords_80122328;
                    }
                } else {
                    sf_stream_cd_control(9, 0);
                    gXAPlaying = 0;
                    SfWord_8011643C = 1;
                }
            } else if (!SfWord_80116434) {
                SfWord_80116434 = status;
                CdGetSector(SfXASectorHeader_80122388, 16);
                SfWord_8011687C = SfXASectorHeader_80122388[SfXAChannel];
            }
        }
    } else if (status == 5) {
        if (++gXAStopFrame >= 6) {
            sf_stream_cd_control(9, 0);
            gXAPlaying = 0;
            ResetXARequestQueue();
            gXAStopFrame = 0;
        }
    }
}
#endif

/* PrepareXA / UnprepareXA / PauseXA / StopXA (SIPHON.MAP): XA streaming control. PrepareXA installs the XA CD
 * ready callback (keeping the previous one in oldreadycallback), sets CD mode 0xC8 and resets the XA state;
 * UnprepareXA stops a playing stream and clears the ready callback; PauseXA/StopXA pause the CD (CdlPause) and
 * update gXAPlaying/gXAPaused, StopXA also mutes the serial (CD) volume. */
void PrepareXA(void)
{
    uint8_t param[8];
    void *old;

    if (gXAStatus == 0) {
        old = CdReadyCallback((void *)sub_800C6298);
        if (old != (void *)sub_800C6298)
            oldreadycallback = old;
        param[0] = 200;
        CdControlB(14, param, 0);
        ResetXARequestQueue();
        gXAPlaying = 0;
        gXAPaused = 0;
        gXAStatus = 1;
    }
}

void UnprepareXA(void)
{
    uint8_t param[8]; /* unused; keeps the retail 32-byte frame */

    (void)param;
    if (gXAStatus) {
        if (gXAPlaying)
            StopXA();
        CdReadyCallback(0);
        gXAStatus = 0;
    }
}

void PauseXA(void)
{
    if (gXAPlaying) {
        sf_stream_cd_control(9, 0);
        gXAPaused = 1;
        gXAPlaying = 0;
    }
}

void StopXA(void)
{
    if (gXAPlaying || gXAPaused) {
        gXAPaused = 0;
        gXAPlaying = 0;
        sf_stream_cd_control(9, 0);
        SsSetSerialVol(0, 0, 0);
        ResetXARequestQueue();
    }
}

/* SIPHON.MAP ReleaseXA and gXABlock. Release the first slot holding this block. */
void ReleaseXA(SfXABlock *block)
{
    int32_t index;
    for (index = 0; index < 6; index++) {
        if (gXABlock[index] == block) {
            gXABlock[index] = 0;
            break;
        }
    }
}

void SetStereoMode(int32_t value)
{
    int16_t mode = (int16_t)value;
    gStereoMode = mode;
    if (mode == 1)
        SsSetStereo();
    else
        SsSetMono();
}

int32_t GetStereoMode(void)
{
    return gStereoMode;
}

int16_t GetSoundVol(void *block, int16_t index, int16_t which)
{
    typedef struct { uint16_t flags; uint8_t reserved_02[7]; uint8_t volume_09; uint8_t reserved_0a[2]; uint8_t volume_0c; uint8_t reserved_0d[11]; } SfToneVolume;
    SfToneVolume *tones;

    if (index == -1)
        return -1;
    if (((SfSoundBlock *)block)->count_0c - 1 < index)
        return 0;
    tones = (SfToneVolume *)SF_SOUND_PTR(((SfSoundBlock *)block)->tones_address_04);
    if ((tones[index].flags & 0x1F) == 11) {
        index++;
        which = -1;
    }
    switch (which) {
    case -1:
        return tones[index].volume_0c;
    case -2:
        return tones[index].volume_09;
    }
    return 0;
}

int16_t GetSoundVolByID(int32_t id, int16_t a, int16_t b)
{
    uint32_t block = FindSoundBlockByID(id);

    if (block == 0)
        return 0;
    return GetSoundVol(SF_SOUND_PTR(block), a, b);
}

int16_t GetSoundVolByNum(uint32_t num, int16_t a, int16_t b)
{
    if (num < 16 && gVabBlock[num] != 0)
        return GetSoundVol(SF_SOUND_PTR(gVabBlock[num]), a, b);
    return -1;
}


void SetSoundPanByID(int32_t id, int16_t sound, int16_t value, int16_t duration, int16_t mode)
{
    uint32_t block = FindSoundBlockByID(id);
    if (block)
        SetSoundPan(block, sound, value, duration, mode);
}
void SetSoundPanByNum(uint32_t bank, int16_t sound, int16_t value, int16_t duration, int16_t mode)
{
    if (bank < 16 && gVabBlock[bank] != 0)
        SetSoundPan(gVabBlock[bank], sound, value, duration, mode);
}

void SetSoundVolByID(int32_t id, int16_t sound, int16_t value, int16_t duration, int16_t mode)
{
    uint32_t block = FindSoundBlockByID(id);
    if (block)
        SetSoundVol(block, sound, value, duration, mode);
}
void SetSoundVolByNum(uint32_t bank, int16_t sound, int16_t value, int16_t duration, int16_t mode)
{
    if (bank < 16 && gVabBlock[bank] != 0)
        SetSoundVol(gVabBlock[bank], sound, value, duration, mode);
}

/* 0x800C03CC / 0x800C0440: PlaySoundVolPanByID and PlaySoundVolPanByNum (prototype MAP names). Start a sound at an
 * explicit volume and pan in the VAB block found by id or held in gVabBlock[bank] (bank < 16); a missing block yields -1.
 * Retail sign-extends PlaySoundVolPan's result again, as if called through a 32-bit return declaration. */
extern int32_t PlaySoundVolPan(void *block, int16_t sound, int16_t vol, int16_t pan);

int32_t PlaySoundVolPanByID(int32_t id, int16_t sound, int16_t volume, int16_t pan)
{
    extern int32_t PlaySoundVolPan(void *block, int16_t sound, int16_t vol, int16_t pan);
    uint32_t block = FindSoundBlockByID(id);
    if (block == 0u)
        return -1;
    return (int16_t)PlaySoundVolPan(SF_SOUND_PTR(block), sound, volume, pan);
}

int32_t PlaySoundVolPanByNum(uint32_t bank, int16_t sound, int16_t volume, int16_t pan)
{
    extern int32_t PlaySoundVolPan(void *block, int16_t sound, int16_t vol, int16_t pan);
    if (bank < 16u && gVabBlock[bank] != 0u)
        return (int16_t)PlaySoundVolPan(SF_SOUND_PTR(gVabBlock[bank]), sound, volume, pan);
    return -1;
}

/* Retail MAIN 0x800C087C-0x800C4AC4 underscore/event routines. Names from prototype SIPHON.MAP. */

/* PlayMusicUnderscoreVolPan: -2 keeps the stored level, -1 restores the record default. */
void PlayMusicUnderscoreVolPan(void *block, int16_t id, int16_t volume, int16_t pan)
{
    SfUnderscoreRecord *records;

    if (gPlayingMIDIUnderscore != 0)
        StopMusicUnderscore();
    records = ((SfUnderscoreBlock *)block)->records;
    if (volume != -2)
    {
        if (volume == -1)
            records[id].volume = records[id].default_volume;
        else
            records[id].volume = (uint8_t)volume;
    }
    if (pan != -2)
    {
        if (pan == -1)
            records[id].pan = records[id].default_pan;
        else
            records[id].pan = pan;
    }
    ResetMIDICallback();
    SetMIDIVolPan(records[id].volume, records[id].pan);
    gPlayingMIDIUnderscore = records;
    gPlayingMIDIUnderscoreBlock = block;
    gUnderscoreID = id;
    gMusicPaused = 0;
    gMusicNumPaused = 0;
    if (sub_800BFC68(block, id, records[id].volume, records[id].pan) == -1)
        gMusicPaused = 1;
}

void StopMusicUnderscore(void)
{
    int32_t midi;
    int32_t i;

    if (gPlayingMIDIUnderscore == 0)
        return;
    if (gPlayingMIDIUnderscore[gUnderscoreID].state == -1)
        return;
    midi = FindMIDIByID(gPlayingMIDIUnderscore[gUnderscoreID].seq);
    for (i = 0; i < ((SfMidiDescView *)SF_SOUND_PTR(gMIDIDesc[midi]))->sep_count; i++)
        SsSepStop(gPlayingMIDIUnderscore[gUnderscoreID].seq, (int16_t)i);
    gPlayingMIDIUnderscore = 0;
}

/* AdjustRunningMusicVol: the if/else call form (not a computed flag) gives the retail cross-jump. */
void AdjustRunningMusicVol(void)
{
    int32_t midi;
    int32_t i;
    int16_t left;
    int16_t right;

    if (gPlayingMIDIUnderscore == 0)
        return;
    SetMIDIVolPan(gPlayingMIDIUnderscore[gUnderscoreID].volume, gPlayingMIDIUnderscore[gUnderscoreID].pan);
    GetVolumesFromPan(gPlayingMIDIUnderscore[gUnderscoreID].volume, gPlayingMIDIUnderscore[gUnderscoreID].pan, &left, &right, gPlayingMIDIUnderscore[gUnderscoreID].mode);
    midi = FindMIDIByID(gPlayingMIDIUnderscore[gUnderscoreID].seq);
    if (midi != -1)
    {
        for (i = 0; i < ((SfMidiDescView *)SF_SOUND_PTR(gMIDIDesc[midi]))->sep_count; i++)
            sub_800F7AFC(gPlayingMIDIUnderscore[gUnderscoreID].seq, (int16_t)i, left, right);
    }
    if (left == 0 && right == 0)
        PauseMusicUnderscore(1);
    else
        PauseMusicUnderscore(0);
}

void SetLoopingVolume(SfLoopSound *sound, int16_t volume, int16_t pan)
{
    int16_t i;
    int16_t voice;
    int16_t left;
    int16_t right;

    for (i = 0; i < sound->voice_count; i++)
    {
        voice = (int16_t)GetVoiceFromField(sound->voice_field, i);
        GetVoiceVolume(gVabBlock[sound->vab], sound->program, sound->tone + i, volume, pan, &left, &right);
        SsUtSetDetVVol(voice, left, right);
    }
}

/* NewSoundEvent: reuse a queued event with the same index/type/sound, else append one from the pool. */
SfSoundEvent *NewSoundEvent(int16_t type, int32_t sound, int16_t index)
{
    SfSoundEvent *event;

    if (gSEvent == 0)
    {
        gSEvent = &gEventQue[0];
        gEventQue[0].next = 0;
        gEventQue[0].type = type;
        gEventQue[0].index = index;
        gEventQue[0].sound = sound;
        return gSEvent;
    }
    event = gSEvent;
    if (event->index == index && event->type == type && event->sound == sound)
        return event;
    while (event->next != 0)
    {
        event = event->next;
        if (event != 0 && event->index == index && event->type == type && event->sound == sound)
            return event;
    }
    event->next = GetUnusedEvent();
    if (event->next != 0)
    {
        event->next->next = 0;
        event->next->type = type;
        event->next->index = index;
        event->next->sound = sound;
    }
    return event->next;
}

/* KillAllEventsForSound: settle pending volume (4), pan (3) and pitch (0) events of a type-1 tone. */
void KillAllEventsForSound(void *block, int16_t index)
{
    SfSoundRecord *record;
    SfSoundEvent *event;

    record = SF_SOUND_PTR(index * 24 + ((SfSoundBlock *)block)->tones_address_04);
    if ((record->flags & 0x1F) != 1)
        return;
    event = FindSoundEvent(4, (int32_t)(uintptr_t)block, index);
    if (event != 0)
    {
        record->volume = (uint8_t)event->value;
        RemoveSoundEvent(event);
    }
    event = FindSoundEvent(3, (int32_t)(uintptr_t)block, index);
    if (event != 0)
    {
        record->pan = event->value;
        RemoveSoundEvent(event);
    }
    event = FindSoundEvent(0, (int32_t)(uintptr_t)block, index);
    if (event != 0)
    {
        record->pitch_hi = event->value >> 8;
        record->pitch_lo = (uint8_t)event->value;
        RemoveSoundEvent(event);
    }
}
/* SF1 unit: claude_main_r4 part 13 of 19 */
/* 0x800BF158: SoundRegisterMIDI (prototype MAP name; UnfilteredSyphon snddrv.c). Registers a MIDI description in the next free gMIDIDesc slot of its sound block's VAB: opens it with SsSeqOpen (type 0) or SsSepOpen (numSeqs sequences) and installs SoundSeqCallback as mark callback; returns 0 without block or slot. Retail ends at 0x800BF288 (jr ra); the 328-byte inventory span also held ClearVABsResolvedFlag. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail object layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t SoundRegisterMIDI(uint8_t *desc)
{
    typedef struct SfRmBlock {
        uint8_t pad00[8];
        int32_t vabId;
    } SfRmBlock;
    typedef struct SfRmDesc {
        uint8_t pad00[4];
        int16_t type;
        int16_t numSeqs;
        int32_t blockId;
        int16_t seq;
        int16_t pad0E;
        uint8_t data[4];
    } SfRmDesc;
    extern SfRmDesc *sfRmDescs[] __asm__("gMIDIDesc");
    extern int16_t SsSeqOpen(void *data, int16_t vab);
    extern int16_t SsSepOpen(void *data, int16_t vab, int16_t numSeqs);
    extern void SsSetMarkCallback(int16_t seq, int16_t sep, int32_t (*func)(int16_t, int16_t, int16_t));
#define midi ((SfRmDesc *)desc)
    SfRmBlock *block = (SfRmBlock *)FindSoundBlockByID(midi->blockId);
    int32_t vab;
    int16_t slot;
    int32_t i;

    if (block == 0) {
        return 0;
    }
    vab = block->vabId;
    slot = NextFreeMIDI();
    if (slot == -1) {
        return 0;
    }
    sfRmDescs[slot] = midi;
    if (midi->type == 0) {
        sfRmDescs[slot]->seq = SsSeqOpen(midi->data, vab);
        SsSetMarkCallback(sfRmDescs[slot]->seq, 0, SoundSeqCallback);
        return 1;
    }
    sfRmDescs[slot]->seq = SsSepOpen(midi->data, vab, midi->numSeqs);
    for (i = 0; i < midi->numSeqs; i++) {
        SsSetMarkCallback(sfRmDescs[slot]->seq, i, SoundSeqCallback);
    }
    return 1;
#undef midi
}
#endif

/* 0x800BF288: ClearVABsResolvedFlag (prototype MAP name, which follows SoundRegisterMIDI there too; UnfilteredSyphon snddrv.c). Clears bit 31 of a sound block's word at +12 (24 bytes, ending at SetupAllLoaded's entry 0x800BF2A0). New inventory entry: SoundRegisterMIDI returns at 0x800BF280 and this leaf starts at 0x800BF288. */
#ifdef SF_PS1_MATCHING
void ClearVABsResolvedFlag(uint8_t *blockPtr)
{
    typedef struct SfCvBlock {
        int32_t id;
        void *sounds;
        int32_t vabId;
        uint32_t numSounds;
    } SfCvBlock;

    ((SfCvBlock *)blockPtr)->numSounds &= 0x7FFFFFFF;
}
#endif


/* SF1 unit: claude_main_r6_forced part 4 of 4 */
/* 0x800BF2A0: SetupAllLoaded (prototype MAP name SetupAllLoaded, shape 1.000; kept under its existing binding name because the host forwarding layer and two matched callers use it; UnfilteredSyphon snddrv.c). Resolves every registered sound bank once: SEQ sounds look up their MIDI descriptor (99 when none, where the prototype used 0xFF), then each unresolved bank's sounds are linked to the bank they reference by ID or number (types 7/8 and 9/10), copying the voice parameters, and bit 31 marks the bank resolved; finally ReverbSet. FORCED match (dead declaration initialisers, see the comment in the body). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in. */
#ifdef SF_PS1_MATCHING
void SetupAllLoaded(int16_t revType, int16_t revDepth)
{
    /* FORCED: byID and t are initialised to 0 at their declarations although retail never stores those zeros
       (its only zero moves are the two loop-counter inits at 0x800BF310 and 0x800BF3EC); the dead initialisers
       steer CSE so that the jump tests byID itself and the copy t of type survives in $7. The natural form
       (no initialisers, and 12 other variants: inline expression, block-scoped t, byte byID, ...) reaches
       316/349 words, size exact, differing only in those two registers. */
    typedef struct SfSalEntry {
        uint16_t flags;
        uint8_t vab;
        uint8_t seq;
        int8_t sepNum;
        uint8_t prog;
        uint8_t firstTone;
        uint8_t tone;
        uint8_t note;
        uint8_t vol;
        int16_t pan;
        uint8_t defVol;
        uint8_t unk0D;
        int16_t defPan;
        int8_t numVoices;
        uint8_t playTone;
        uint8_t unk12;
        uint8_t unk13;
        int32_t voices;
    } SfSalEntry;
    typedef struct SfSalBlock {
        int32_t id;
        SfSalEntry *sounds;
        int32_t vabId;
        uint32_t numSounds;
    } SfSalBlock;
    typedef struct SfSalMidi {
        int32_t id;
        int16_t type;
        int16_t numSeqs;
        int32_t blockId;
        int16_t seq;
    } SfSalMidi;
    extern SfSalMidi *sfSalFindMidi(int32_t id) __asm__("FindMIDIDesc");
    extern SfSalBlock *sfSalFindById(int32_t id) __asm__("FindSoundBlockByID");
    extern SfSalBlock *sfSalFindByNum(int32_t num) __asm__("FindSoundBlockByNum");
    extern void ReverbSet(int16_t type, int16_t depth);
#define gVab ((SfSalBlock **)gVabBlock)
    auto inline int32_t SndTypeByID(int32_t type);
    auto inline int32_t SndTypeByID(int32_t type)
    {
        return type == 7 || type == 8;
    }
    int32_t n;
    int32_t i;
    int16_t j;
    SfSalMidi *m;
    SfSalBlock *other;
    int32_t type;
    uint8_t idx;
    int32_t byID = 0;
    int32_t t = 0;

    for (i = 0; i < 16; i++) {
        if (gVab[i] != NULL && !(gVab[i]->numSounds & 0x80000000)) {
            n = gVab[i]->numSounds & 0xFF;
            for (j = 0; j < n; j++) {
                if ((gVab[i]->sounds[j].flags & 0x1F) == 2) {
                    m = sfSalFindMidi(gVab[i]->sounds[j].voices);
                    if (m != NULL) {
                        gVab[i]->sounds[j].seq = m->seq;
                    } else {
                        gVab[i]->sounds[j].seq = 99;
                    }
                }
            }
        }
    }
    for (i = 0; i < 16; i++) {
        if (gVab[i] != NULL) {
            n = (uint8_t)gVab[i]->numSounds;
            for (j = 0; j < n; j++) {
                type = gVab[i]->sounds[j].flags & 0x1F;
                if ((int32_t)gVab[i]->numSounds < 0 && ((int16_t)gVab[i]->sounds[j].flags >> 5) != 0) {
                    type = 9;
                    if ((int16_t)gVab[i]->sounds[j].flags & 0x8000) {
                        type = 10;
                    }
                    gVab[i]->sounds[j].voices = ((int16_t)gVab[i]->sounds[j].flags >> 11) & 0xF;
                    gVab[i]->sounds[j].vab = (gVab[i]->sounds[j].flags >> 5) & 0x3F;
                }
                if ((byID = SndTypeByID(type)) || type == 9 || type == 10) {
                    idx = gVab[i]->sounds[j].vab;
                    if (byID) {
                        other = sfSalFindById(gVab[i]->sounds[j].voices);
                    } else {
                        other = sfSalFindByNum(gVab[i]->sounds[j].voices);
                    }
                    if (other != NULL) {
                        t = type;
                        gVab[i]->sounds[j].vab = other->vabId;
                        gVab[i]->sounds[j].seq = other->sounds[idx].seq;
                        gVab[i]->sounds[j].sepNum = other->sounds[idx].sepNum;
                        gVab[i]->sounds[j].prog = other->sounds[idx].prog;
                        gVab[i]->sounds[j].firstTone = other->sounds[idx].firstTone;
                        if (t == 7 || t == 9) {
                            gVab[i]->sounds[j].tone = other->sounds[idx].tone;
                            gVab[i]->sounds[j].note = other->sounds[idx].note;
                            gVab[i]->sounds[j].vol = other->sounds[idx].vol;
                            gVab[i]->sounds[j].pan = other->sounds[idx].pan;
                            gVab[i]->sounds[j].defVol = other->sounds[idx].defVol;
                            gVab[i]->sounds[j].defPan = other->sounds[idx].defPan;
                            gVab[i]->sounds[j].unk12 = other->sounds[idx].unk12;
                            if (t == 9) {
                                gVab[i]->sounds[j].flags = (other->sounds[idx].flags & 0x1F) | (idx << 5) |
                                                           (gVab[i]->sounds[j].voices << 11);
                            } else {
                                gVab[i]->sounds[j].flags = other->sounds[idx].flags;
                            }
                        } else if (t == 10) {
                            gVab[i]->sounds[j].flags = (other->sounds[idx].flags & 0x1F) | (idx << 5) |
                                                       (gVab[i]->sounds[j].voices << 11) | 0x8000;
                        } else {
                            gVab[i]->sounds[j].flags = other->sounds[idx].flags;
                        }
                    }
                } else {
                    gVab[i]->sounds[j].vab = gVab[i]->vabId;
                }
                if ((gVab[i]->sounds[j].flags & 0x1F) != 2 && (int32_t)gVab[i]->numSounds >= 0) {
                    gVab[i]->sounds[j].seq = gVab[i]->sounds[j].tone;
                }
            }
            gVab[i]->numSounds |= 0x80000000;
        }
    }
    ReverbSet(revType, revDepth);
#undef gVab
}
#endif

/* 0x800C12E4: SetSoundVol (prototype MAP name, shape 0.988; UnfilteredSyphon snddrv.c). Sets the volume of a bank sound: groups recurse over their idle members, one-shot/voiced sounds store it, looping sounds either apply it at once (GetVolumesFromPan = GetVolumesFromPan, SetLoopingVolume) or schedule a SoundEvent fade (mode 3 rescales a fade in progress), and SEQ/SEP sounds set a libsnd crescendo scaled by the master volume table, unless the sequence slot is 99 (retail-only test). -3 fades out and stops. Parameters are signed halfwords (main_b.h corrected in a separate commit). --expand-div for the checked divisions. FORCED (block_barrier): see the comment in the body. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in. */
#ifdef SF_PS1_MATCHING
void SetSoundVol(uint32_t blockPtr, int16_t snd, int16_t vol, int16_t time, int16_t mode)
{
    /* FORCED: the two stop-event stores in the SEQ arm sit in a do { } while (0) block (upstream draft form). Its loop
       notes raise the weight of ev's references so that ev, i and the entry pointer take s0/s1/s2 as in retail. The
       natural form (and 20 natural variants: declaration orders, store order, NULL/0, comparison forms) reaches
       330/385 words, size exact, differing only in that register assignment. */
    typedef struct SfSvEntry {
        uint16_t flags;
        uint8_t vab;
        uint8_t seq;
        int8_t sepNum;
        uint8_t prog;
        uint8_t firstTone;
        uint8_t tone;
        uint8_t note;
        uint8_t vol;
        int16_t pan;
        uint8_t defVol;
        uint8_t unk0D;
        int16_t defPan;
        int8_t numVoices;
        uint8_t playTone;
        uint8_t unk12;
        uint8_t unk13;
        int32_t voices;
    } SfSvEntry;
    typedef struct SfSvBlock {
        int32_t id;
        SfSvEntry *sounds;
        int32_t vabId;
        uint32_t numSounds;
    } SfSvBlock;
    typedef struct SfSvEvent {
        int16_t kind;
        int16_t id;
        void *block;
        uint16_t unk08;
        int16_t step;
        uint16_t unk0C;
        int16_t unk0E;
        int16_t value;
        int16_t unk12;
        int16_t unk14;
    } SfSvEvent;
    extern int16_t gLoopsPaused;
    extern int16_t SfHalf_80116858[];
    extern void SsSeqSetCrescendo(int16_t seq, int16_t vol, int32_t time);
    extern void SsSepSetCrescendo(int16_t seq, int16_t sep, int16_t vol, int32_t time);
#define block ((SfSvBlock *)(uintptr_t)blockPtr)
#define abs(x) __builtin_abs(x)
    SfSvEntry *sounds;
    SfSvEvent *ev = 0;
    int16_t left, right;
    int16_t diff;
    int16_t stop;
    int16_t d;
    int16_t i;
    int32_t type;
    int32_t master;
    int32_t newVol, oldVol;

    if (snd != -1 && (uint8_t)block->numSounds - 1 >= snd) {
        sounds = block->sounds;
        if (vol == -1) {
            vol = sounds[snd].defVol;
        }
        stop = (vol == -3);
        if (stop) {
            vol = 0;
        }
        type = sounds[snd].flags & 0x1F;
        if (type == 11) {
            for (i = 0; i < sounds[snd].prog; i++) {
                if (sounds[i + snd + 1].numVoices == -1) {
                    SetSoundVol(blockPtr, snd + (int16_t)(i + 1), vol, 0, 2);
                }
            }
            return;
        }
        switch (type) {
        case 0:
        case 14:
            sounds[snd].vol = vol;
            break;
        case 1:
            gLoopsPaused = 0;
            if (sounds[snd].numVoices == -1) {
                sounds[snd].vol = vol;
                return;
            }
            if (time == 0) {
                RemoveSoundEvent(FindSoundEvent(4, (int32_t)block, snd));
                sounds[snd].vol = vol;
                GetVolumesFromPan(sounds[snd].vol, sounds[snd].pan, &left, &right, sounds[snd].unk12);
                SetLoopingVolume((SfLoopSound *)&sounds[snd], left, right);
                if (stop) {
                    StopSound(block, snd);
                }
                return;
            } else {
                diff = vol - sounds[snd].vol;
                if (diff == 0) {
                    return;
                }
                ev = (SfSvEvent *)FindSoundEvent(4, (int32_t)block, snd);
                if (mode == 3) {
                    if (ev != 0) {
                        d = vol - ev->value;
                        if (d == 0) {
                            sounds[snd].vol = vol;
                            GetVolumesFromPan(sounds[snd].vol, sounds[snd].pan, &left, &right, sounds[snd].unk12);
                            SetLoopingVolume((SfLoopSound *)&sounds[snd], left, right);
                            RemoveSoundEvent(ev);
                            if (stop) {
                                StopSound(block, snd);
                            }
                            return;
                        }
                        time = abs(diff * time / d);
                        if (time <= 0) {
                            time = 1;
                        }
                    }
                }
                if (ev == 0) {
                    ev = (SfSvEvent *)NewSoundEvent(4, (int32_t)block, snd);
                }
                if (time > abs(diff)) {
                    ev->unk08 = abs(time / diff);
                    ev->unk0E = 1;
                    ev->unk0C = ev->unk08;
                    if (vol >= sounds[snd].vol) {
                        ev->step = 1;
                    } else {
                        ev->step = -1;
                    }
                } else {
                    ev->step = diff / time;
                    ev->unk0E = 0;
                }
                ev->value = vol;
                if (stop) {
                    ev->unk14 = 1;
                } else {
                    ev->unk14 = 0;
                }
                return;
            }
            break;
        case 2:
            if (sounds[snd].seq != 99) {
                master = SfHalf_80116858[sounds[snd].unk12];
                newVol = vol * master / 127;
                oldVol = sounds[snd].vol * master / 127;
                if (newVol != oldVol) {
                    if (sounds[snd].sepNum == -1) {
                        SsSeqSetCrescendo(sounds[snd].seq, newVol - oldVol, time);
                    } else {
                        SsSepSetCrescendo(sounds[snd].seq, sounds[snd].sepNum, newVol - oldVol, time);
                    }
                    sounds[snd].vol = vol;
                    if (stop) {
                        ev = (SfSvEvent *)NewSoundEvent(9, (int32_t)block, snd);
                        do {
                        ev->unk0E = 1;
                        ev->unk0C = time;
                        } while (0);
                    }
                }
            }
            break;
        }
    }
#undef block
#undef abs
}
#endif

/* SF1 unit: demo_map_matches part 260 of 270 */
/* US 0x800BF814: stop playback, clear the first MIDI descriptor, and release the VAB banks. */
#ifdef SF_PS1_MATCHING
void ReleaseAllSoundBlocks(void)
{
    typedef struct {
        uint8_t reserved_00[4];
        int16_t is_sep;
        int16_t sep_count;
        uint8_t reserved_08[4];
        int16_t access;
    } MidiDescriptor;
    extern void SsSeqStop(int16_t);
    extern void SsSetMarkCallback(int16_t, int16_t, void *);
    extern void SsSeqClose(int16_t);
    extern void SsSepStop(int16_t, int16_t);
    extern void SsSepClose(int16_t);
    extern void SsUtAllKeyOff(int32_t);
    extern void SsEnd(void);
    extern void sub_800F6324(void);
    uint32_t *bank;
    int16_t j;
    int32_t i;

    if (gPlayingMIDIUnderscore != 0)
        StopMusicUnderscore();

    for (i = 0, bank = gVabBlock; i < 16; ++i, ++bank) {
        if (*bank != 0)
            StopAllSoundsInBlock((SfSoundBlock *)(uintptr_t)*bank);
    }

    /* Clearing the current slot ends this loop; retail never advances its index. */
    for (i = 0; gMIDIDesc[i] != 0;) {
        if (((MidiDescriptor *)(uintptr_t)gMIDIDesc[i])->is_sep == 0) {
            SsSeqStop(((MidiDescriptor *)(uintptr_t)gMIDIDesc[i])->access);
            SsSetMarkCallback(((MidiDescriptor *)(uintptr_t)gMIDIDesc[i])->access, 0, 0);
            SsSeqClose(((MidiDescriptor *)(uintptr_t)gMIDIDesc[i])->access);
        } else {
            for (j = 0; j < ((MidiDescriptor *)(uintptr_t)gMIDIDesc[i])->sep_count; ++j) {
                SsSepStop(((MidiDescriptor *)(uintptr_t)gMIDIDesc[i])->access, j);
                SsSetMarkCallback(((MidiDescriptor *)(uintptr_t)gMIDIDesc[i])->access, j, 0);
            }
            SsSepClose(((MidiDescriptor *)(uintptr_t)gMIDIDesc[i])->access);
        }
        gMIDIDesc[i] = 0;
    }
    SsUtAllKeyOff(0);
    for (i = 0, bank = gVabBlock; i < 16; ++i, ++bank) {
        if (*bank != 0) {
            SsVabClose(((SfSoundBlock *)(uintptr_t)*bank)->vab_08);
            *bank = 0;
        }
    }
    SsEnd();
    sub_800F6324();
}
#endif


/* SF1 unit: counterpart_matches part 105 of 127 */
/* 0x800BFC68: PlaySoundVolPan (prototype MAP name). Starts a sound-table entry at an explicit volume and pan: keyed voices go through SsVoKeyOn with per-voice ADSR and looping-volume bookkeeping, sequence and SEP entries through SsSeqSetVol and SsSeqPlay/SsSepPlay. Retail adds the seq==99 guard and a StopSound before sequence/SEP playback. The mode switch jump table is the 64-byte rodata slot at 0x800135D4 (60-byte table plus retail zero padding). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int16_t PlaySoundVolPan(void *block, int16_t sound, int16_t vol, int16_t pan)
{
    typedef struct SfPvEntry {
        uint16_t flags;
        uint8_t vab;
        uint8_t seq;
        int8_t sep;
        uint8_t prog;
        uint8_t pad_06;
        uint8_t tone;
        uint8_t note;
        uint8_t vol;
        int16_t pan;
        uint8_t def_vol;
        uint8_t pad_0d;
        int16_t def_pan;
        int8_t voice_count;
        uint8_t play_tone;
        uint8_t mode;
        uint8_t pad_13;
        int32_t voices;
    } SfPvEntry;
    typedef struct SfPvBlock { uint8_t pad_00[4]; SfPvEntry *sounds; int32_t vab; uint8_t count; } SfPvBlock;
    extern int16_t gLoopsPaused;
    extern void EnterCriticalSection(void);
    extern void ExitCriticalSection(void);
    extern int32_t SsVoKeyOn(int32_t vab_prog, int32_t pitch, uint16_t left, uint16_t right);
    extern int16_t SsVoiceCheck(int32_t voice, int32_t vab_prog, int16_t note);
    extern void SsUtChangeADSR(int16_t voice, int16_t vab, int16_t prog, int16_t note, uint16_t adsr1, uint16_t adsr2);
    extern void SsUtKeyOffV(int16_t voice);
    extern void SsSeqSetVol(int16_t seq, int16_t left, int16_t right);
    extern void SsSeqPlay(int16_t seq, int8_t mode, int16_t count);
    extern void SsSepPlay(int16_t seq, int16_t sep, int8_t mode, int16_t count);
    SfPvEntry *sounds;
    int16_t left;
    int16_t right;
    int16_t i;
    int16_t ret;

    sounds = ((SfPvBlock *)block)->sounds;
    ret = sound;
    if (sound == -1) {
        return -1;
    }
    if (((SfPvBlock *)block)->count - 1 < sound) {
        return -1;
    }
    if (gVabBlock[((SfPvBlock *)block)->vab] == 0) {
        return -1;
    }
    if (gVabBlock[sounds[sound].vab] == 0) {
        return -1;
    }
    if ((sounds[sound].flags & 0x1F) == 11) {
        for (i = 0; i < sounds[sound].prog; i++) {
            if (sounds[i + sound + 1].voice_count == -1) {
                return PlaySoundVolPan(block, sound + (int16_t)(i + 1), vol, pan);
            }
            if ((sounds[i + sound + 1].flags & 0x1F) == 14
                && SsVoiceCheck((int16_t)GetVoiceFromField(sounds[sound].voices, i),
                                (sounds[sound].vab << 8) | sounds[sound].prog, sounds[sound].tone) != 0) {
                return PlaySoundVolPan(block, sound + (int16_t)(i + 1), vol, pan);
            }
        }
        return -1;
    }
    if (vol != -2) {
        if (vol == -1) {
            sounds[sound].vol = sounds[sound].def_vol;
        } else {
            sounds[sound].vol = vol;
        }
    }
    if (pan != -2) {
        if (pan == -1) {
            sounds[sound].pan = sounds[sound].def_pan;
        } else {
            sounds[sound].pan = pan;
        }
    }
    if (gReverbWaiting != 0) {
        ReverbOn();
    }
    switch (sounds[sound].flags & 0x1F) {
    case 0:
        GetVolumesFromPan(sounds[sound].vol, sounds[sound].pan, &left, &right, sounds[sound].mode);
        if (left != 0 || right != 0) {
            EnterCriticalSection();
            SsVoKeyOn((sounds[sound].vab << 8) | sounds[sound].prog, (sounds[sound].tone << 8) | sounds[sound].note, left, right);
            ExitCriticalSection();
        }
        break;
    case 14:
        GetVolumesFromPan(sounds[sound].vol, sounds[sound].pan, &left, &right, sounds[sound].mode);
        if (left != 0 || right != 0) {
            if (sounds[sound].voice_count != -1) {
                for (i = 0; i < sounds[sound].voice_count; i++) {
                    if (SsVoiceCheck((int16_t)GetVoiceFromField(sounds[sound].voices, i),
                                     (sounds[sound].vab << 8) | sounds[sound].prog, sounds[sound].tone) == 0) {
                        SsUtChangeADSR((int16_t)GetVoiceFromField(sounds[sound].voices, i), sounds[sound].vab,
                                       sounds[sound].prog, sounds[sound].tone, 0, 0);
                        SsUtKeyOffV((int16_t)GetVoiceFromField(sounds[sound].voices, i));
                    }
                }
            }
            EnterCriticalSection();
            sounds[sound].voices = SsVoKeyOn((sounds[sound].vab << 8) | sounds[sound].prog,
                                             (sounds[sound].tone << 8) | sounds[sound].note, left, right);
            ExitCriticalSection();
            sounds[sound].voice_count = 0;
            for (i = 0; i < 24; i++) {
                if ((sounds[sound].voices >> i) & 1) {
                    sounds[sound].voice_count++;
                }
            }
            if (sounds[sound].voice_count == 0) {
                sounds[sound].voice_count = -1;
            }
        }
        break;
    case 1:
        gLoopsPaused = 0;
        if (sounds[sound].voice_count != -1) {
            return -1;
        }
        GetVolumesFromPan(sounds[sound].vol, sounds[sound].pan, &left, &right, sounds[sound].mode);
        EnterCriticalSection();
        sounds[sound].voices = SsVoKeyOn((sounds[sound].vab << 8) | sounds[sound].prog,
                                         (sounds[sound].tone << 8) | sounds[sound].note, 1, 1);
        ExitCriticalSection();
        sounds[sound].voice_count = 0;
        sounds[sound].play_tone = sounds[sound].tone;
        for (i = 0; i < 24; i++) {
            if ((sounds[sound].voices >> i) & 1) {
                sounds[sound].voice_count++;
            }
        }
        if (sounds[sound].voice_count == 0) {
            sounds[sound].voice_count = -1;
        }
        SetLoopingVolume((SfLoopSound *)(void *)&sounds[sound], left, right);
        break;
    case 2:
        if (sounds[sound].seq != 99) {
            GetVolumesFromPan(sounds[sound].vol, sounds[sound].pan, &left, &right, sounds[sound].mode);
            if (left != 0 || right != 0) {
                StopSound(block, sound);
                if (sounds[sound].sep == -1) {
                    SsSeqSetVol(sounds[sound].seq, left, right);
                    SsSeqPlay(sounds[sound].seq, 1, sounds[sound].prog);
                } else {
                    sub_800F7AFC(sounds[sound].seq, sounds[sound].sep, left, right);
                    SsSepPlay(sounds[sound].seq, sounds[sound].sep, 1, sounds[sound].prog);
                }
                break;
            }
        }
        /* fall through */
    case 7:
    case 8:
    case 9:
    case 10:
        ret = -1;
        break;
    }
    return ret;
}


/* SF1 unit: demo_map_matches part 33 of 270 */
/* 0x800C04A4: PlayXADirect (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Starts an XA track: claims the CD, applies volume/pan, optionally ducks SFX and music volumes (saving the pre-duck levels), sets the serial attributes, prepares and plays the XA, and records the cue-after flag. Retail adds the duck parameter. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t PlayXADirect(uint8_t *xa, int16_t track, int16_t vol, int16_t pan, int16_t allowCue, int32_t arg5, int32_t duck)
{
    typedef struct SfXaDirectBlock { uint8_t pad00[132]; int32_t pos; int32_t offsets[1]; } SfXaDirectBlock;
    extern int16_t gLastXAVol;
    extern int16_t gLastXAPan;
    extern int32_t gAllowCueAfter;
    extern int32_t gDucking;
    extern int16_t gPreDuckSFXVol;
    extern int16_t gPreDuckMusicVol;
    extern int16_t SfHalf_80116858[3];
    extern int32_t sfXaCanHaveCd(int32_t pos, int32_t track, int32_t arg5) __asm__("CanIHaveTheCDPlease");
    extern void SetMasterVolume(int32_t which, int16_t volume);
    extern void PlayXA(int32_t pos, int16_t chan, int32_t allowCue, int32_t arg5);
    int16_t left;
    int16_t right;
    int16_t file = track / 15;
    int16_t chan = track - file * 15;
    int32_t *offsets;
    int32_t pos;
    int32_t v;

    if (file != 0) {
        offsets = ((SfXaDirectBlock *)xa)->offsets;
        pos = ((SfXaDirectBlock *)xa)->pos + offsets[file];
    } else {
        pos = ((SfXaDirectBlock *)xa)->pos;
    }
    if (gHasCD != 0 && sfXaCanHaveCd(pos, track, arg5) != 0) {
        gLastXAVol = vol;
        gLastXAPan = pan;
        v = vol * 60 / 100;
        if (v >= 0x80) {
            v = 0x7F;
        }
        GetVolumesFromPan((int16_t)v, pan, &left, &right, 2);
        if (duck != 0 && gDucking != 1) {
            if (gDucking != 2) {
                gPreDuckSFXVol = SfHalf_80116858[0];
                gPreDuckMusicVol = SfHalf_80116858[1];
            }
            SetMasterVolume(0, gPreDuckSFXVol - gPreDuckSFXVol / 4);
            SetMasterVolume(1, gPreDuckMusicVol - gPreDuckMusicVol / 4);
            gDucking = duck;
        }
        SsSetSerialAttr(0, 1, 1);
        SsSetSerialVol(0, left, right);
        PrepareXA();
        PlayXA(pos, chan, gAllowCueAfter, arg5);
        gAllowCueAfter = allowCue;
        if (gReverbWaiting != 0) {
            ReverbOn();
        }
        return 1;
    }
    return 0;
}
#endif


/* SF1 unit: demo_map_matches part 20 of 270 */
/* 0x800C06EC: PlayXADirectwCB (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). PlayXADirect with a user completion callback; on success records the callback and resets its frame to -1. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t PlayXADirectwCB(void *xa, int16_t vol, int16_t pan, int16_t a3, int16_t a4, int32_t a5, int32_t a6, void (*cb)(void))
{
    extern int32_t PlayXADirect(void *xa, int16_t vol, int16_t pan, int16_t a3, int16_t a4, int32_t a5, int32_t a6);
    if (PlayXADirect(xa, vol, pan, a3, a4, a5, a6) != 0) {
        gUserXACallback = (void *)cb;
        gUserXACallbackFrame = -1;
        return 1;
    }
    return 0;
}
#endif

/* 0x800C0760: PlayXADirectByID (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Looks up an XA block by id and plays it with PlayXADirect. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t PlayXADirectByID(int32_t id, int16_t vol, int16_t pan, int16_t a3, int16_t a4, int32_t a5, int32_t a6)
{
    extern int32_t PlayXADirect(void *xa, int16_t vol, int16_t pan, int16_t a3, int16_t a4, int32_t a5, int32_t a6);
    SfXABlock *xa = FindXAByID(id);

    if (xa == NULL) {
        return 0;
    }
    return PlayXADirect(xa, vol, pan, a3, a4, a5, a6);
}
#endif

/* 0x800C0808: PlayXADirectByIDwCB (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). PlayXADirectByID with a user completion callback; on success records the callback and resets its frame to -1. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t PlayXADirectByIDwCB(int32_t id, int16_t vol, int16_t pan, int16_t a3, int16_t a4, int32_t a5, int32_t a6, void (*cb)(void))
{
    extern int32_t PlayXADirectByID(int32_t id, int16_t vol, int16_t pan, int16_t a3, int16_t a4, int32_t a5, int32_t a6);
    if (PlayXADirectByID(id, vol, pan, a3, a4, a5, a6) != 0) {
        gUserXACallback = (void *)cb;
        gUserXACallbackFrame = -1;
        return 1;
    }
    return 0;
}
#endif


/* SF1 unit: claude_main_r5 part 5 of 17 */
/* 0x800C0EB0: SetMusicUnderscoreVol (prototype MAP name SetMusicUnderscoreVol, paired by opcode shape; UnfilteredSyphon snddrv.c). Sets the volume of a music underscore sound: -1 restores the default, -3 fades to zero and stops; without a playing underscore it only stores the value, with time 0 it applies at once (AdjustRunningMusicVol), otherwise it schedules or retimes a type-10 SoundEvent slide (mode 3 rescales by the slide in progress). --expand-div for the checked divisions. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void SetMusicUnderscoreVol(void *blockPtr, int16_t snd, int16_t vol, int16_t time, int16_t mode)
{
    typedef struct SfMuEntry {
        uint8_t pad00[9];
        uint8_t vol;
        uint8_t pad0a[2];
        uint8_t defVol;
        uint8_t pad0d[11];
    } SfMuEntry;
    typedef struct SfMuBlock {
        int32_t id;
        SfMuEntry *sounds;
    } SfMuBlock;
    typedef struct SfMuEvent {
        int16_t kind;
        int16_t id;
        void *block;
        uint16_t unk08;
        int16_t step;
        uint16_t unk0C;
        int16_t unk0E;
        int16_t value;
        int16_t pad12;
        int16_t unk14;
    } SfMuEvent;
#define block ((SfMuBlock *)blockPtr)
#define abs(x) __builtin_abs(x)
    SfMuEntry *sounds;
    int16_t diff;
    int16_t stop;
    int16_t d;
    SfMuEvent *ev;

    if (snd != -1 && block != 0) {
        sounds = block->sounds;
        if (vol == -1) {
            vol = sounds[snd].defVol;
        }
        stop = (vol == -3);
        if (stop) {
            vol = 0;
        }
        if (gPlayingMIDIUnderscore == 0) {
            sounds[snd].vol = vol;
            return;
        }
        if (time == 0) {
            RemoveSoundEvent(FindSoundEvent(10, (int32_t)block, snd));
            sounds[snd].vol = vol;
            AdjustRunningMusicVol();
            if (stop) {
                StopMusicUnderscore();
            }
            return;
        }
        diff = vol - sounds[snd].vol;
        if (diff != 0) {
            ev = (SfMuEvent *)FindSoundEvent(10, (int32_t)block, snd);
            if (mode == 3 && ev != 0) {
                d = vol - ev->value;
                if (d == 0) {
                    sounds[snd].vol = vol;
                    AdjustRunningMusicVol();
                    if (stop) {
                        StopMusicUnderscore();
                    }
                    RemoveSoundEvent(ev);
                    return;
                }
                time = abs(diff * time / d);
                if (time <= 0) {
                    time = 1;
                }
            }
            if (ev == 0) {
                ev = (SfMuEvent *)NewSoundEvent(10, (int32_t)block, snd);
            }
            if (time > abs(diff)) {
                ev->unk08 = abs(time / diff);
                ev->unk0E = 1;
                ev->unk0C = ev->unk08;
                if (vol >= sounds[snd].vol) {
                    ev->step = 1;
                } else {
                    ev->step = -1;
                }
            } else {
                ev->step = diff / time;
                ev->unk0E = 0;
            }
            ev->value = vol;
            if (stop) {
                ev->unk14 = 1;
            } else {
                ev->unk14 = 0;
            }
        }
    }
#undef block
#undef abs
}
#endif


/* SF1 unit: demo_map_matches part 77 of 270 */
/* 0x800C1234: SetXAVolumePan (authored name; counterpart unnamed in both MAPs). Records the XA volume and pan in gLastXAVol/gLastXAPan, scales the volume to 60 percent capped at 127, converts it to left/right levels through GetVolumesFromPan (mode 2) and applies them with SsSetSerialVol when either is non-zero. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void SetXAVolumePan(int32_t unused0, int32_t unused1, int16_t volume, int16_t pan)
{
    extern int16_t gLastXAVol;
    extern int16_t gLastXAPan;
    int16_t left;
    int16_t right;
    int32_t scaled;

    gLastXAVol = volume;
    gLastXAPan = pan;
    scaled = volume * 60 / 100;
    if (scaled > 127)
        scaled = 127;
    GetVolumesFromPan((int16_t)scaled, pan, &left, &right, 2);
    if (left || right)
        SsSetSerialVol(0, left, right);
}
#endif


/* SF1 unit: counterpart_matches part 85 of 127 */
#undef SF_NFM_POOL
#undef SF_NFM_OBJECTS

/* 0x800C1B54: PauseAllLoops (prototype and demo MAP name). Once per state change, walks the 16 VAB blocks and their voices and mutes (pause) or restores the volume of every active looping voice of loop kinds 1 and 3 and every kind-2 voice. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void PauseAllLoops(int32_t pause)
{
    typedef struct SfPalLoopSound {
        uint16_t flags;
        uint8_t pad_2[7];
        uint8_t vol;
        uint8_t pad_a[6];
        int8_t voices;
        uint8_t pad_11[7];
    } SfPalLoopSound;
    extern int16_t gLoopsPaused;
    extern int16_t SfHalf_80116858[];
#ifdef SF_PS1_MATCHING
#define SF_PAL_BLOCK(i) ((uint8_t *)gVabBlock[i])
#else
#define SF_PAL_BLOCK(i) ((uint8_t *)sf_draft_guest_ptr(gVabBlock[i]))
#endif
    uint16_t saved[3];
    SfPalLoopSound *sounds;
    int32_t i;
    int32_t j;
    int16_t type;
    uint8_t n;

    if (pause != gLoopsPaused) {
        if (pause) {
            for (i = 0; i < 3; i++) {
                saved[i] = SfHalf_80116858[i];
                SfHalf_80116858[i] = 0;
            }
        }
        for (i = 0; i < 16; i++) {
            if (gVabBlock[i] != 0) {
                n = SF_PAL_BLOCK(i)[12];
                sounds = *(SfPalLoopSound **)(SF_PAL_BLOCK(i) + 4);
                for (j = 0; j < n; j++) {
                    type = sounds[j].flags & 0x1F;
                    if (((type == 1 || type == 3) && sounds[j].voices != -1) || type == 2) {
                        SetSoundVol((int32_t)gVabBlock[i], (int16_t)j, sounds[j].vol, 0, 2);
                    }
                }
            }
        }
        if (pause) {
            for (i = 0; i < 3; i++) {
                SfHalf_80116858[i] = saved[i];
            }
        }
        gLoopsPaused = pause;
    }
}

/* SF1 unit: counterpart_matches part 125 of 127 */
/* 0x800C1CE0: SetSoundPan (prototype MAP name). Sets or ramps the pan of a sound-table entry: immediately for keyed voices through SsUtSetDetVVol, or as a timed sound event (GetPanChange/NewSoundEvent). Takes int16 sound/pan/duration/mode as retail does (shared header updated). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void SetSoundPan(int32_t block_arg, int16_t snd_arg, int16_t pan_arg, int16_t dir_arg, int16_t time_arg)
{
#ifdef SF_PS1_MATCHING
#define SF_SSP_ABS(x) __builtin_abs(x)
#else
#define SF_SSP_ABS(x) abs(x)
#endif
    typedef struct SfPanEntry {
        uint16_t flags;
        uint8_t vab;
        uint8_t kind;
        uint8_t pad_04;
        uint8_t prog;
        uint8_t pad_06[3];
        uint8_t vol;
        int16_t pan;
        uint8_t pad_0c[2];
        uint16_t def_pan;
        int8_t voices;
        uint8_t pad_11;
        uint8_t mode;
        uint8_t pad_13;
        int32_t voice_field;
    } SfPanEntry;
    typedef struct SfPanEvent {
        uint8_t pad_00[8];
        int16_t count;
        int16_t step;
        int16_t reload;
        int16_t counted;
        int16_t value;
        int16_t delta;
    } SfPanEvent;
    typedef struct SfPanBlock { uint8_t pad_00[4]; SfPanEntry *sounds; uint8_t pad_08[4]; uint8_t count; } SfPanBlock;
    extern int16_t GetPanChange(int16_t dir, int16_t from, int16_t to);
    SfPanEntry *sounds;
    SfPanEvent *ev;
    int16_t left, right;
    int16_t vl, vr;
    int16_t i;
    int16_t change;
    int16_t voice;
    int16_t snd = (int16_t)snd_arg;
    int32_t type;
    if (snd != -1 && ((SfPanBlock *)(uintptr_t)block_arg)->count - 1 >= snd) {
        sounds = ((SfPanBlock *)(uintptr_t)block_arg)->sounds;
        if ((int16_t)pan_arg == -1)
            pan_arg = sounds[snd].def_pan;
        type = sounds[snd].flags & 0x1F;
        if (type == 11) {
            for (i = 0; i < sounds[snd].prog; i++) {
                if (sounds[i + snd + 1].voices == -1)
                    SetSoundPan(block_arg, snd_arg + (int16_t)(i + 1), (int16_t)pan_arg, 1, 0);
            }
        } else {
            switch (type) {
            case 0:
            case 14:
                sounds[(int16_t)snd_arg].pan = pan_arg;
                break;
            case 1:
                if (sounds[snd].voices == -1) {
                    sounds[snd].pan = pan_arg;
                    return;
                }
                if ((int16_t)time_arg == 0) {
                    sounds[snd].pan = pan_arg;
                    GetVolumesFromPan(sounds[snd].vol, (int16_t)pan_arg, &left, &right, sounds[snd].mode);
                    for (i = 0; i < sounds[snd].voices; i++) {
                        voice = (int16_t)GetVoiceFromField(sounds[snd].voice_field, i);
                        GetVoiceVolume(gVabBlock[sounds[snd].vab], sounds[snd].prog, i, left, right, &vl, &vr);
                        SsUtSetDetVVol(voice, vl, vr);
                    }
                } else {
                    change = GetPanChange((int16_t)dir_arg, sounds[snd].pan, (int16_t)pan_arg);
                    if (change != 0) {
                        ev = (SfPanEvent *)(void *)NewSoundEvent(3, block_arg, snd);
                        if (SF_SSP_ABS(change) < (int16_t)time_arg) {
                            ev->step = dir_arg;
                            ev->count = SF_SSP_ABS((int16_t)time_arg / change);
                            ev->counted = 1;
                            ev->reload = ev->count;
                        } else {
                            ev->step = change / (int16_t)time_arg;
                            ev->counted = 0;
                        }
                        ev->value = pan_arg;
                        ev->delta = -change;
                    }
                }
                break;
            case 2:
                if (sounds[snd].kind != 99 && (int16_t)pan_arg != sounds[snd].pan) {
                    change = GetPanChange((int16_t)dir_arg, sounds[snd].pan, (int16_t)pan_arg);
                    ev = (SfPanEvent *)(void *)NewSoundEvent(2, block_arg, snd);
                    if ((int16_t)time_arg > SF_SSP_ABS(change)) {
                        ev->step = dir_arg;
                        ev->count = SF_SSP_ABS((int16_t)time_arg / change);
                        ev->counted = 1;
                        ev->reload = ev->count;
                    } else if ((int16_t)time_arg != 0) {
                        ev->step = change / (int16_t)time_arg;
                        ev->counted = 0;
                    }
                    ev->value = pan_arg;
                    ev->delta = -change;
                }
                break;
            }
        }
    }
#undef SF_SSP_ABS
}


/* SF1 unit: claude_main_r4 part 19 of 19 */
/* 0x800C2234: SetSoundNote (prototype MAP name; UnfilteredSyphon snddrv.c). Sets the note of a bank sound: groups recurse over their idle members; one-shot/voiced sounds store it; looping sounds either retune their voices at once (SsUtChangePitch per voice) or schedule a SoundEvent slide over the given time (mode 3 rescales by the slide in progress). GetVoiceFromField is called with a 16-bit voice index, as retail truncates it. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching; host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void SetSoundNote(void *blockPtr, int16_t snd, int16_t note, int16_t time, int16_t mode)
{
    typedef struct SfSnEntry {
        uint16_t flags;
        uint8_t vab;
        uint8_t seq;
        int8_t sepNum;
        uint8_t prog;
        uint8_t firstTone;
        uint8_t tone;
        uint8_t note;
        uint8_t vol;
        int16_t pan;
        uint8_t defVol;
        uint8_t unk0D;
        int16_t defPan;
        int8_t numVoices;
        uint8_t playTone;
        uint8_t unk12;
        uint8_t unk13;
        int32_t voices;
    } SfSnEntry;
    typedef struct SfSnBlock {
        int32_t id;
        SfSnEntry *sounds;
        int32_t vabId;
        uint32_t numSounds;
    } SfSnBlock;
    typedef struct SfSnEvent {
        int16_t kind;
        int16_t id;
        void *block;
        uint16_t unk08;
        int16_t step;
        uint16_t unk0C;
        int16_t unk0E;
        int16_t value;
    } SfSnEvent;
    extern int32_t sfSnVoice(int32_t mask, int16_t index) __asm__("GetVoiceFromField");
    extern void SsUtChangePitch(int16_t voice, int16_t vab, int16_t prog, int16_t oldNote, int16_t oldFine, int16_t newNote, int16_t newFine);
#define block ((SfSnBlock *)blockPtr)
#define abs(x) __builtin_abs(x)
    SfSnEntry *sounds;
    SfSnEvent *ev;
    int32_t i;
    int32_t diff;
    int32_t target;
    int32_t d;
    int32_t type;

    if (snd != -1 && (uint8_t)block->numSounds - 1 >= snd) {
        sounds = block->sounds;
        type = sounds[snd].flags & 0x1F;
        if (type == 11) {
            for (i = 0; i < sounds[snd].prog; i++) {
                if (sounds[i + snd + 1].numVoices == -1) {
                    SetSoundNote(block, snd + (int16_t)(i + 1), note, 0, 2);
                }
            }
            return;
        }
        if (note == -1) {
            note = sounds[snd].seq;
        }
        if (note >= 0x80) {
            note = 0x7F;
        }
        switch (type) {
        case 0:
        case 14:
            sounds[snd].tone = note;
            break;
        case 1:
            if (sounds[snd].numVoices == -1) {
                sounds[snd].tone = note;
                return;
            }
            ev = (SfSnEvent *)FindSoundEvent(0, (int32_t)block, snd);
            if (time == 0) {
                RemoveSoundEvent(ev);
                sounds[snd].tone = note;
                for (i = 0; i < sounds[snd].numVoices; i++) {
                    SsUtChangePitch(sfSnVoice(sounds[snd].voices, i), sounds[snd].vab, sounds[snd].prog,
                                    sounds[snd].playTone, 0, sounds[snd].tone, sounds[snd].note);
                }
            } else {
                target = note * 127;
                diff = target - (sounds[snd].tone * 127 + sounds[snd].note);
                if (diff == 0) {
                    RemoveSoundEvent(ev);
                    return;
                }
                if (mode == 3 && ev != 0) {
                    d = target - ((ev->value >> 8) * 127 + (ev->value & 0xFF));
                    if (d != 0) {
                        time = abs(diff * time / d);
                        if (time <= 0) {
                            time = 1;
                        }
                    } else {
                        time = 1;
                    }
                }
                if (ev == 0) {
                    ev = (SfSnEvent *)NewSoundEvent(0, (int32_t)block, snd);
                }
                if (time > abs(diff)) {
                    ev->unk08 = abs(time / diff);
                    ev->unk0E = 1;
                    ev->unk0C = ev->unk08;
                    if (note >= sounds[snd].tone) {
                        ev->step = 1;
                    } else {
                        ev->step = -1;
                    }
                } else {
                    ev->step = diff / time;
                    ev->unk0E = 0;
                }
                ev->value = sounds[snd].note | (note << 8);
            }
            break;
        case 2:
            break;
        }
    }
#undef block
#undef abs
}
#endif

/* SF1 unit: claude_main_r5 part 7 of 17 */
/* 0x800C2C94: ReverbSet (prototype MAP name; UnfilteredSyphon snddrv.c). Switches the SPU reverb type (off, depth 0, new type, clear work area, wait flag, on) when it changes, stores the depth and turns reverb on unless a work-area clear is pending; type -1 turns it off. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void ReverbSet(int16_t type, int16_t depth)
{
    extern int16_t gRevType;
    extern int16_t gRevDepth;
    extern int16_t gReverbWaiting;
    extern void SsUtReverbOn(void);

    if (type != -1) {
        if (type != gRevType) {
            SsUtReverbOff();
            SsUtSetReverbDepth(0, 0);
            SsUtSetReverbType(type);
            SpuClearReverbWorkArea(type);
            gReverbWaiting = 1;
            SsUtReverbOn();
            gRevType = type;
        }
        gRevDepth = depth;
        if (gReverbWaiting == 0)
            ReverbOn();
    } else {
        ReverbOff();
    }
}
#endif


/* SF1 unit: counterpart_matches part 39 of 127 */
/* 0x800C2DB4: FadeDownMovieSound (prototype MAP name). Starts (or cancels, for rate 0) the movie sound fade event. */
void FadeDownMovieSound(int32_t rate)
{
    typedef struct FadeEvent {
        uint8_t opaque00[8];
        uint16_t span;
        int16_t step;
        int16_t remaining;
        int16_t slow;
        uint16_t value;
    } FadeEvent;
    FadeEvent *event = (FadeEvent *)FindSoundEvent(11, 0, 100);
    int32_t limit;

    if (rate == 0) {
        RemoveSoundEvent(event);
        SsSetSerialVol(0, 0, 0);
        return;
    }
    limit = -127;
    if (event == 0)
        event = (FadeEvent *)NewSoundEvent(11, 0, 100);
    if (rate > -limit) {
        int32_t step = rate / limit;

        event->slow = 1;
        event->span = (uint16_t)abs(step);
        event->step = -1;
        event->remaining = (int16_t)event->span;
    } else {
        event->slow = 0;
        event->step = (int16_t)(limit / rate);
    }
    event->value = 0;
}

/* 0x800C5F18: PlayXA (prototype MAP name). Starts an XA track immediately when idle; otherwise queues the request
   in the 8-entry ring when forced. */
void PlayXA(int32_t position, int32_t channel, int32_t force, int32_t argument)
{
    extern int32_t SfWord_8011643C;
    extern int32_t SfWord_8011687C;
    extern int32_t SfXAStartPosition;
    extern int32_t SfXAChannel;
    extern int32_t SfWord_80116434;
    uint8_t param[2];

    if ((gXAPlaying == 0 && gXAPaused == 0) || force != 0) {
        SfWord_8011643C = 0;
        if (gXAPlaying == 0 && gXAPaused == 0) {
            SfWord_8011687C = 0x40;
            param[0] = 1;
            SfXAStartPosition = position;
            gXAPos = 0;
            SfXAChannel = param[1] = (uint8_t)channel;
            SfWord_80116434 = 0;
            sf_stream_cd_control(13, (uint32_t)(uintptr_t)param);
            iXAPlayAt(6, SfXAStartPosition);
        } else {
            SfWord_80116874->word0 = position;
            SfWord_80116874->word4 = channel;
            SfWord_80116874->word8 = argument;
            SfWord_80116874++;
            if (SfWord_80116874 > &SfRecords_80122328[7])
                SfWord_80116874 = SfRecords_80122328;
        }
    }
}

/* 0x800C794C: EGSDisplayInit (prototype MAP name). Initialises display lists, clears the ordering tables and allocates the
   two gamma ordering tables. */
int32_t EGSDisplayInit(void)
{
    typedef struct DisplayOt {
        uint32_t length;
        void *org;
        uint8_t opaque08[12];
    } DisplayOt;
    extern void EGSListInit(void);
    extern void GsSortClear(int32_t red, int32_t green, int32_t blue, void *ot);
    extern int16_t SfDisplayBufferIndex;
    extern DisplayOt SfDisplayGammaOts[];
    int32_t i;
    int32_t offset;

    EGSListInit();
    EGSHAnimationInit();
    GsSortClear(0, 0, 0, &gOtbl[SfDisplayBufferIndex]);
    EGSDeviceRender();
    EGSDeviceRender();
    gCameraID = 0;
    for (offset = 9 * (int32_t)sizeof(SfOrderingTable); offset >= 0; offset -= (int32_t)sizeof(SfOrderingTable))
        ((SfOrderingTable *)((uint8_t *)gOtbl + offset))->first = 0;
    for (i = 0; i < 2; i++) {
        SfDisplayGammaOts[i].length = 2;
        SfDisplayGammaOts[i].org = EGSMemMalloc(16);
        GsClearOt(0, 0, &SfDisplayGammaOts[i]);
    }
    gHMDVertTriplets = 0;
    *(int16_t *)&gCameraAnim.unknown_00[20] = 0;
    gCameraAnim.model_28 = 0;
    return 0;
}


/* SF1 unit: claude_main_r3 part 3 of 35 */
/* 0x800C2ED4: sub_800C2ED4 (inventory boundary unidentified_code_800C2ED4). Returns byte 12 of a record. Match-main round 3, reconstructed from the US retail executable. */
uint8_t sub_800C2ED4(uint8_t *record)
{
    return record[12];
}


/* SF1 unit: upstream_named_reuse part 24 of 30 */
uint32 FindSoundBlockByID(sint32 a1)
{
    sint32 index;
    uint32 bank;
    FUNCTION_MARKER(0x800C2EE0u, "SCUS_942.40");
    for (index = 0; index < 16; ++index)
    {
        bank = SF_UPSTREAM_R32(SF_UPSTREAM_SOUND_BLOCKS_ADDR + 4u * index);
        if (bank != 0u && SF_UPSTREAM_R32(bank) == (uint32)a1)
            return bank;
    }
    return 0u;
}

sint32 FindSoundBlockByNum(sint32 a1)
{
    FUNCTION_MARKER(0x800C2F28u, "SCUS_942.40");
    sint32 index;
    uint32 bank;
    for (index = 0; index < 16; ++index)
    {
        bank = SF_UPSTREAM_R32(SF_UPSTREAM_SOUND_BLOCKS_ADDR + 4u * index);
        if (bank != 0u && SF_UPSTREAM_R32(bank + 8u) == (uint32)a1)
            return bank;
    }
    return 0;
}

sint32 FindMIDIByID(sint16 sequence_id)
{
    sint32 index;
    FUNCTION_MARKER(0x800C302Cu, "SCUS_942.40");
    for (index = 0; index < 6; ++index)
    {
        uint32 record = SF_UPSTREAM_R32(SF_UPSTREAM_MIDI_DESCRIPTORS_ADDR + 4u * (uint32)index);
        if (SF_UPSTREAM_RS16(record + 12u) == sequence_id)
            return index;
    }
    return -1;
}

uint32 FindMIDIDesc(sint32 a1)
{
    FUNCTION_MARKER(0x800C2FA8u, "SCUS_942.40");
    uint32 slot = SF_UPSTREAM_MIDI_DESCRIPTORS_ADDR;
    while (SF_UPSTREAM_R32(slot))
    {
        uint32 record = SF_UPSTREAM_R32(slot);
        if (SF_UPSTREAM_R32(record) == (uint32)a1)
            return record;
        slot += 4u;
    }
    return 0u;
}


/* SF1 unit: claude_main_r6 part 1 of 2 */
/* Claude match-main round 6 (2026-12-13): MAIN routines reconstructed from US retail SCUS_942.40.
   Kept in its own translation unit so block-scope views do not collide with the earlier rounds. */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x800C31E8: GetVoiceVolume (prototype MAP name, shape 1.000; UnfilteredSyphon snddrv.c). Computes a tone's left/right SPU volume from the VAB header, program and tone attributes and a (volume, pan) pair: level and pan position from the larger of the two inputs, then 127-scaled products of the header, program, tone and level volumes and three successive 64-centred pan attenuations. The program index is a signed 16-bit parameter, as retail sign-extends it (sll/sra) before indexing; main_b.h is corrected accordingly in the same batch. --expand-div for the checked divisions. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in. */
#ifdef SF_PS1_MATCHING
void GetVoiceVolume(uint32_t vab, int16_t prog, int16_t tone, int16_t vol, int16_t pan, int16_t *left, int16_t *right)
{
    typedef struct SfGvHdr {
        uint8_t pad00[24];
        uint8_t mvol;
        uint8_t pan;
        uint8_t pad1A[6];
    } SfGvHdr;
    typedef struct SfGvProg {
        uint8_t tones;
        uint8_t mvol;
        uint8_t prior;
        uint8_t mode;
        uint8_t mpan;
        uint8_t reserved0;
        int16_t attr;
        uint32_t reserved1;
        uint32_t reserved2;
    } SfGvProg;
    typedef struct SfGvTone {
        uint8_t prior;
        uint8_t mode;
        uint8_t vol;
        uint8_t pan;
        uint8_t pad04[28];
    } SfGvTone;
#define hdr ((SfGvHdr *)(uintptr_t)vab)
    int16_t level;
    int16_t pos;
    SfGvProg *progs;
    SfGvTone *tones;
    uint32_t v, l, r;

    if (pan < vol) {
        level = vol;
        if (vol == 0) {
            vol = 1;
        }
        pos = (pan << 6) / vol;
    } else {
        level = pan;
        if (pan == 0) {
            pan = 1;
        }
        pos = 0x7F - vol * 63 / pan;
    }
    progs = (SfGvProg *)(hdr + 1);
    tones = (SfGvTone *)((uint8_t *)progs + (progs[prog].reserved1 * 0x200 + 0x800));
    v = (hdr->mvol << 7) + hdr->mvol;
    v = (uint32_t)(v * progs[prog].mvol) / 127;
    v = (uint32_t)(v * tones[tone].vol) / 127;
    v = (uint32_t)(v * level) / 127;
    if (hdr->pan <= 64) {
        l = v;
        r = v * hdr->pan >> 6;
    } else {
        l = v * (0x7F - hdr->pan) >> 6;
        r = v;
    }
    if (progs[prog].mpan <= 64) {
        r = r * progs[prog].mpan >> 6;
    } else {
        l = l * (0x7F - progs[prog].mpan) >> 6;
    }
    if (tones[tone].pan <= 64) {
        r = r * tones[tone].pan >> 6;
    } else {
        l = l * (0x7F - tones[tone].pan) >> 6;
    }
    if (pos <= 64) {
        r = r * pos >> 6;
    } else {
        l = l * (0x7F - pos) >> 6;
    }
    *left = l;
    *right = r;
#undef hdr
}
#endif


/* SF1 unit: upstream_named_reuse part 18 of 30 */
sint32 GetVoiceFromField(sint32 mask, uint32 selector)
{
    sint32 found;
    sint32 voice;
    sint32 bits;
    FUNCTION_MARKER(0x800C3470u, "SCUS_942.40");
    found = -1;
    voice = 0;
    do
    {
        bits = mask >> voice;
        if ((bits & 1) != 0 && ++found == (sint16)selector)
            return (sint16)voice;
    } while (++voice < 24);
    return -1;
}


/* SF1 unit: demo_map_matches part 234 of 270 */
#ifdef SF_PS1_MATCHING
/* Retail 0x800C3754, prototype MAP 0x800BEC50. */
int16_t GetPanChange(int16_t direction, int16_t from, int16_t to)
{
    int16_t change;

    if (direction < 0) {
        int32_t target = to;
        int32_t start = from;
        if (start < target) {
            int16_t wrapped = start + 360;
            return target - wrapped;
        }
        return target - start;
    }
    if (to < from) {
        int16_t wrapped = to + 360;
        change = wrapped - from;
    } else {
        change = to - from;
    }
    return change;
}
#endif

#ifdef SF_PS1_MATCHING
/* Retail 0x800C37C4, prototype MAP 0x800BECC0. */
int16_t AddPan(int16_t pan, int16_t step)
{
    int16_t sum = pan + step;

    if (sum < 0)
        sum += 360;
    else if (sum > 360)
        sum -= 360;
    return sum;
}
#endif

#ifdef SF_PS1_MATCHING
/* Retail 0x800C37FC, prototype MAP 0x800BECD4. */
int16_t GetMasterVolume(int32_t channel)
{
    extern int16_t SfHalf_80116858[];

    return SfHalf_80116858[channel];
}
#endif


/* SF1 unit: demo_map_matches part 216 of 270 */
/* Retail 0x800C3814, 632 bytes. SetMasterVolume (prototype SIPHON.MAP
 * at 0x800BECEC, snddrv.c). Retail restores pre-duck SFX/music levels for
 * direct volume changes, clamps the selected master level to 127, adjusts
 * running music and scales XA volume to sixty percent before panning.
 * Every loaded bank updates active type-1/type-3 entries and all type-2
 * entries. The signed 16-bit entry type preserves the observed comparisons.
 * Sound/underscore records and local names are authored minimum access views;
 * complete allocation extents are unknown and no Data credit is added.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SetMasterVolume(int32_t which, int16_t volume)
{
    typedef struct SfMasterSound { uint16_t flags; uint8_t pad02[7]; uint8_t volume; uint8_t pad0a[6]; int8_t voices; uint8_t pad11[7]; } SfMasterSound;
    typedef struct SfMasterBlock { uint32_t unknown00; SfMasterSound *sounds; uint8_t pad08[4]; uint8_t count; } SfMasterBlock;
    typedef struct SfMasterUnderscore { uint8_t pad00[18]; uint8_t channel; uint8_t pad13[5]; } SfMasterUnderscore;
    extern int32_t gDucking;
    extern int16_t gPreDuckSFXVol, gPreDuckMusicVol, gLastXAVol, gLastXAPan, gUnderscoreID;
    extern SfMasterUnderscore *sfMasterUnderscore __asm__("gPlayingMIDIUnderscore");
    extern SfMasterBlock *sfMasterBanks[16] __asm__("gVabBlock");
    extern int16_t sfMasterLevels[] __asm__("SfHalf_80116858");
    extern void RemoveMasterVolumeFades(void);
    extern void AdjustRunningMusicVol(void);
    extern void sfMasterSetSound(SfMasterBlock *, int16_t, int16_t, int16_t, int16_t) __asm__("SetSoundVol");
    int16_t left, right, xa_volume;
    int32_t i;
    int16_t j;

    if (gDucking != 0 && gDucking != 3 && which != 2) {
        if (gDucking == 2)
            RemoveMasterVolumeFades();
        gDucking = 0;
        SetMasterVolume(0, gPreDuckSFXVol);
        SetMasterVolume(1, gPreDuckMusicVol);
    }
    sfMasterLevels[which] = volume;
    if (volume >= 128)
        sfMasterLevels[which] = 127;
    if (sfMasterUnderscore != 0 && which == sfMasterUnderscore[gUnderscoreID].channel)
        AdjustRunningMusicVol();
    if (which == 2) {
        xa_volume = gLastXAVol * 60 / 100;
        if (xa_volume >= 128)
            xa_volume = 127;
        GetVolumesFromPan(xa_volume, gLastXAPan, &left, &right, which);
        SsSetSerialVol(0, left, right);
    }
    for (i = 0; i < 16; i++) {
        if (sfMasterBanks[i] != 0) {
            int16_t count = sfMasterBanks[i]->count;
            SfMasterSound *sounds = sfMasterBanks[i]->sounds;
            for (j = 0; j < count; j++) {
                int16_t type = sounds[j].flags & 31;
                if (((type == 1 || type == 3) && sounds[j].voices != -1) || type == 2)
                    sfMasterSetSound(sfMasterBanks[i], j, sounds[j].volume, 0, 2);
            }
        }
    }
}
#endif


/* SF1 unit: claude_main_r14_forced part 1 of 2 */
/* Claude match-main round 14 (2026-12-13): FORCED MAIN matches (see each comment and the row's forced_match). Reconstructed
   from US retail SCUS_942.40, each started from its MrSapps/UnfilteredSyphon prototype counterpart. */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#include "sf/main_a_inline.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x800C3ADC: DoSoundTick (prototype snddrv.c DoSoundTick (SIPHON.MAP); inventory entry was unidentified_code_800C3ADC). Per-tick sound event processor: walks gSEvent (pitch glide 0, pan 2/3, volume 4, stop 9, MIDI underscore volume 10, movie volume 11, retail master-volume fades 12/13 through SetMasterVolume with gDucking = 3 around the call), fires the VAB-transfer callback, then (retail) calls MuteSerialVolumeAfterXA and, while ducked (gDucking 1) with no XA playing, starts the two master-volume restore fades to gPreDuckSFXVol / gPreDuckMusicVol (step 1 every 40 / d ticks, or d / 40 per tick; on failure restores at once), then the user XA callback. Retail also skips to the next event (not to the end) while a delayed event counts down. The prototype body is otherwise taken as-is (gotos, FadeDownMovieSound's divisor-variable form for the fade setup). Clean C (publisher round 10: the natural SfHalf_80116858[ev->kind - 12] became assemblable when tools/maspsx_adapter.py accepted indexed small-extern operands; the duplicate_alias view used by the r14C delivery is gone). Overlap: the view starts at SfWord_80116840 and is read at +24/+26 = SfHalf_80116858[0..1]. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/snddrv.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
void DoSoundTick(void)
{
    typedef struct SfStEntry { uint16_t flags; uint8_t vab; uint8_t seq; int8_t sepNum; uint8_t prog; uint8_t firstTone; uint8_t tone; uint8_t note; uint8_t vol; int16_t pan; uint8_t defVol; uint8_t unk0D; int16_t defPan; int8_t numVoices; uint8_t playTone; uint8_t unk12; uint8_t unk13; int32_t voices; } SfStEntry;
    typedef struct SfStBlock { int32_t id; SfStEntry *sounds; int32_t vabId; uint32_t numSounds; } SfStBlock;
    typedef struct SfStEvent { int16_t kind; int16_t id; SfStBlock *block; uint16_t unk08; int16_t step; uint16_t unk0C; int16_t unk0E; int16_t value; int16_t unk12; int16_t unk14; int16_t unk16; struct SfStEvent *next; } SfStEvent;
    extern SfStEvent *sfStEvents_ __asm__("gSEvent");
    extern int32_t sfStXferingVAB_ __asm__("SfWord_801163E8");
    extern void (*sfStVABDone_)(int32_t a, int32_t b) __asm__("gVABDoneCallback");
    extern int32_t sfStVABDone1_ __asm__("gVABDoneCallbackData_1");
    extern int32_t sfStVABDone2_ __asm__("gVABDoneCallbackData_2");
    extern void (*sfStXACallback_)(int32_t frame, int32_t pos, int32_t data) __asm__("gUserXACallback");
    extern int32_t sfStXAFrame_ __asm__("gUserXACallbackFrame");
    extern int32_t sfStXAData_ __asm__("gUserXACallbackData");
    extern void *sfStUnderscore_ __asm__("gPlayingMIDIUnderscore");
    extern int16_t sfStMovieVol_ __asm__("gCurrentMovieVol");
    extern int32_t sfStDucking_ __asm__("gDucking");
    extern int16_t sfStPreDuckSFX_ __asm__("gPreDuckSFXVol");
    extern int16_t sfStPreDuckMusic_ __asm__("gPreDuckMusicVol");
    extern int16_t sfStMasterVol_[3] __asm__("SfHalf_80116858");
    extern int32_t sfStVoice_(int32_t voices, int16_t i) __asm__("GetVoiceFromField");
    extern void sfStChangePitch_(int16_t voice, int16_t vab, int16_t prog, int16_t tone, int16_t a, int16_t b, int16_t c) __asm__("SsUtChangePitch");
    extern void sfStStopSound_(SfStBlock *block, int16_t id) __asm__("StopSound");
    extern int16_t sfStAddPan_(int16_t pan, int16_t step) __asm__("AddPan");
    extern void sfStVolumes_(int16_t vol, int16_t pan, int16_t *left, int16_t *right, uint8_t which) __asm__("GetVolumesFromPan");
    extern void sfStSeqSetVol_(int16_t seq, int16_t l, int16_t r) __asm__("SsSeqSetVol");
    extern void sfStSepSetVol_(int16_t seq, int16_t sep, int16_t l, int16_t r) __asm__("sub_800F7AFC");
    extern void sfStLoopVol_(SfStEntry *s, int16_t l, int16_t r) __asm__("SetLoopingVolume");
    extern void sfStAdjustMusic_(void) __asm__("AdjustRunningMusicVol");
    extern void sfStStopMusic_(void) __asm__("StopMusicUnderscore");
    extern void sfStSerialVol_(int16_t a, int16_t l, int16_t r) __asm__("SsSetSerialVol");
    extern void sfStSetMaster_(int32_t which, int16_t vol) __asm__("SetMasterVolume");
    extern SfStEvent *sfStRemove_(SfStEvent *ev) __asm__("RemoveSoundEvent");
    extern SfStEvent *sfStNew_(int16_t kind, SfStBlock *block, int16_t id) __asm__("NewSoundEvent");
    extern int16_t sfStVABComplete_(void) __asm__("SoundRegisterVABComplete");
    extern int32_t sfStPlayingXA_(void) __asm__("PlayingXA");
    extern int32_t sfStXAPos_(void) __asm__("GetXAPos");
    extern void sfStXATick_(void) __asm__("MuteSerialVolumeAfterXA");
    SfStEvent *ev;
    SfStEntry *sounds;
    int16_t left, right;
    int32_t tone;
    int32_t note;
    int32_t target;
    int16_t v;
    int16_t i;
    void (*cb)();
    int32_t frame;
    int32_t pos;
#define abs(x) __builtin_abs(x)

    ev = sfStEvents_;
    if (ev == NULL) {
        goto done;
    }
loop:
    {
        if (ev->unk0E == 1) {
            ev->unk0C--;
            if ((int16_t)ev->unk0C != -1) {
                goto next;
            }
            if (ev->unk0E == 1) {
                ev->unk0C = ev->unk08;
            }
        }
        sounds = ev->block->sounds;
        switch (ev->kind) {
        case 0:
            if (sounds[ev->id].numVoices != -1) {
                tone = sounds[ev->id].tone;
                note = sounds[ev->id].note + ev->step;
                target = (int16_t)ev->value >> 8;
                if (tone == target) {
                    if ((ev->step < 0 && note < (ev->value & 0xFF)) || (ev->step > 0 && note > (ev->value & 0xFF))) {
                        note = (uint8_t)ev->value;
                    }
                } else {
                    if (note >= 0x80) {
                        tone++;
                        note = 0;
                    }
                    if (note < 0) {
                        tone--;
                        note = (tone != target) ? 0x7F : 0;
                    }
                }
                for (i = 0; i < sounds[ev->id].numVoices; i++) {
                    sfStChangePitch_(sfStVoice_(sounds[ev->id].voices, i), sounds[ev->id].vab, sounds[ev->id].prog,
                                     sounds[ev->id].playTone, 0, (int16_t)tone, (int16_t)note);
                }
                sounds[ev->id].tone = tone;
                sounds[ev->id].note = note;
            } else {
                sounds[ev->id].tone = (uint16_t)ev->value >> 8;
                sounds[ev->id].note = ev->value;
            }
            if (sounds[ev->id].tone == ((int16_t)ev->value >> 8) && sounds[ev->id].note == (ev->value & 0xFF)) {
                goto remove;
            }
            goto next;
        case 9:
            sfStStopSound_(ev->block, ev->id);
            goto remove;
        case 2:
            sounds[ev->id].pan = sfStAddPan_(sounds[ev->id].pan, ev->step);
            ev->unk12 += ev->step;
            if ((ev->step > 0 && ev->unk12 > 0) || (ev->step < 0 && ev->unk12 < 0)) {
                sounds[ev->id].pan = ev->value;
            }
            sfStVolumes_(sounds[ev->id].vol, sounds[ev->id].pan, &left, &right, sounds[ev->id].unk12);
            if (sounds[ev->id].sepNum == -1) {
                sfStSeqSetVol_(sounds[ev->id].seq, left, right);
            } else {
                sfStSepSetVol_(sounds[ev->id].seq, sounds[ev->id].sepNum, left, right);
            }
        pancheck:
            if (sounds[ev->id].pan == ev->value) {
                goto remove;
            }
            goto next;
        case 3:
            if (sounds[ev->id].numVoices != -1) {
                sounds[ev->id].pan = sfStAddPan_(sounds[ev->id].pan, ev->step);
                ev->unk12 += ev->step;
                if ((ev->step > 0 && ev->unk12 > 0) || (ev->step < 0 && ev->unk12 < 0)) {
                    sounds[ev->id].pan = ev->value;
                }
                sfStVolumes_(sounds[ev->id].vol, sounds[ev->id].pan, &left, &right, sounds[ev->id].unk12);
                sfStLoopVol_(sounds + ev->id, left, right);
            } else {
                sounds[ev->id].pan = ev->value;
            }
            goto pancheck;
        case 4:
            if (sounds[ev->id].numVoices != -1) {
                v = sounds[ev->id].vol + ev->step;
                if ((ev->step > 0 && v > ev->value) || (ev->step < 0 && v < ev->value)) {
                    v = ev->value;
                }
                sfStVolumes_(v, sounds[ev->id].pan, &left, &right, sounds[ev->id].unk12);
                sounds[ev->id].vol = v;
                sfStLoopVol_(sounds + ev->id, left, right);
            } else {
                sounds[ev->id].vol = ev->value;
            }
            if (sounds[ev->id].vol != ev->value) {
                goto next;
            }
            if (ev->unk14 == 1) {
                sfStStopSound_(ev->block, ev->id);
            }
            goto remove;
        case 10:
            if (sfStUnderscore_ != NULL) {
                v = sounds[ev->id].vol + ev->step;
                if ((ev->step > 0 && v > ev->value) || (ev->step < 0 && v < ev->value)) {
                    v = ev->value;
                }
                sounds[ev->id].vol = v;
                sfStAdjustMusic_();
            } else {
                sounds[ev->id].vol = ev->value;
            }
            if (sounds[ev->id].vol != ev->value) {
                goto next;
            }
            if (ev->unk14 == 1) {
                sfStStopMusic_();
            }
            goto remove;
        case 11:
            v = sfStMovieVol_ + ev->step;
            if ((ev->step > 0 && v > ev->value) || (ev->step < 0 && v < ev->value)) {
                v = ev->value;
            }
            sfStMovieVol_ = v;
            sfStSerialVol_(0, v, v);
            if (v != ev->value) {
                goto next;
            }
            goto remove;
        case 12:
        case 13:
            v = sfStMasterVol_[ev->kind - 12] + ev->step;
            if ((ev->step > 0 && v > ev->value) || (ev->step < 0 && v < ev->value)) {
                v = ev->value;
            }
            sfStDucking_ = 3;
            sfStSetMaster_(ev->kind - 12, v);
            sfStDucking_ = 2;
            if (sfStMasterVol_[ev->kind - 12] != ev->value) {
                goto next;
            }
        remove:
            ev = sfStRemove_(ev);
            break;
        case 1:
        next:
            ev = ev->next;
            break;
        }
        if (ev != NULL) {
            goto loop;
        }
    }
done:
    if (sfStXferingVAB_ != -1 && sfStVABComplete_() != 0 && sfStVABDone_ != NULL) {
        sfStVABDone_(sfStVABDone1_, sfStVABDone2_);
        sfStVABDone_ = NULL;
    }
    sfStXATick_();
    if (sfStDucking_ == 1 && !sfStPlayingXA_()) {
        SfStEvent *duck;
        SfStEvent *duck2;

        sfStDucking_ = 2;
        duck = sfStNew_(12, NULL, 0);
        if (duck != NULL) {
            int32_t min;
            int32_t d;

            min = 40;
            d = sfStPreDuckSFX_ - sfStMasterVol_[0];

            if (d < min) {
                duck->unk0E = 1;
                duck->unk08 = abs(min / d);
                duck->step = 1;
                duck->unk0C = duck->unk08;
            } else {
                duck->unk0E = 0;
                duck->step = d / min;
            }
            duck->value = sfStPreDuckSFX_;
            duck2 = sfStNew_(13, NULL, 0);
            if (duck2 != NULL) {
                min = 40;
                d = sfStPreDuckMusic_ - sfStMasterVol_[1];

                if (d < min) {
                    duck2->unk0E = 1;
                    duck2->unk08 = abs(min / d);
                    duck2->step = 1;
                    duck2->unk0C = duck2->unk08;
                } else {
                    duck2->unk0E = 0;
                    duck2->step = d / min;
                }
                duck2->value = sfStPreDuckMusic_;
            } else {
                sfStRemove_(duck);
                sfStDucking_ = 1;
                sfStSetMaster_(0, sfStPreDuckSFX_);
            }
        } else {
            sfStDucking_ = 1;
            sfStSetMaster_(0, sfStPreDuckSFX_);
        }
    }
    if (sfStXACallback_ != NULL) {
        cb = sfStXACallback_;
        frame = sfStXAFrame_;
        if (frame == -1) {
            if (!sfStPlayingXA_()) {
                goto fire;
            }
            if (sfStXAFrame_ == frame) {
                return;
            }
        }
        if (sfStPlayingXA_()) {
            pos = sfStXAPos_();
            if (pos >= sfStXAFrame_) {
                sfStXACallback_ = NULL;
                cb(sfStXAFrame_, pos, sfStXAData_);
            }
        } else {
        fire:
            sfStXACallback_ = NULL;
            cb(sfStXAFrame_, -1, sfStXAData_);
        }
    }
#undef abs
}
#endif


/* SF1 unit: demo_map_matches part 108 of 270 */
/* 0x800C484C: FindSoundEvent (prototype and demo SIPHON.MAP name). Walks the active sound event list from gSEvent and returns the first event whose index, type and sound match the request, or 0. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void *FindSoundEvent(int32_t a, int32_t b, int32_t c)
{
    extern SfSoundEvent *gSEvent;
    int16_t kind = a;
    int16_t id = c;
    SfSoundEvent *ev;

    if (gSEvent != 0) {
        ev = gSEvent;
        if (ev->index == id && ev->type == kind && ev->sound == b)
            return ev;
        while (ev->next != 0) {
            ev = ev->next;
            if (ev != 0 && ev->index == id && ev->type == kind && ev->sound == b)
                return ev;
        }
    }
    return 0;
}
#endif

/* 0x800C4910: GetUnusedEvent (prototype and demo SIPHON.MAP name). Returns the first of the eight gEventQue sound events whose index is -1 (free), or 0 when all are in use. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
SfSoundEvent *GetUnusedEvent(void)
{
    extern SfSoundEvent gEventQue[];
    int16_t i;

    for (i = 0; i < 8; i++) {
        if (gEventQue[i].index == -1)
            return &gEventQue[i];
    }
    return 0;
}
#endif


/* SF1 unit: claude_main_r1 part 21 of 29 */
/* 0x800C4978: RemoveSoundEvent (SIPHON.MAP name, already bound here). Unlinks a sound event from the gSEvent list, marks its index -1 and returns the event that followed it. Match-main round 2, reconstructed from the US retail executable. */
int32_t RemoveSoundEvent(void *event)
{
    SfSoundEvent *target = (SfSoundEvent *)event;
    SfSoundEvent *prev;
    SfSoundEvent *next;

    if (target == 0)
        return 0;
    if (gSEvent == target) {
        gSEvent = target->next;
        target->index = -1;
        return (int32_t)(uintptr_t)gSEvent;
    }
    prev = gSEvent;
    while ((next = prev->next) != target)
        prev = next;
    prev->next = target->next;
    target->index = -1;
    return (int32_t)(uintptr_t)prev->next;
}


/* SF1 unit: claude_main_r1 part 16 of 29 */
/* 0x800C4AC4: RemoveMasterVolumeFades (retail inventory name). Walks the gSEvent sound-event list and removes every event of kind 12 or 13 with RemoveSoundEvent. Match-main round 2, reconstructed from the US retail executable. */
void RemoveMasterVolumeFades(void)
{
    uint8_t *event = (uint8_t *)gSEvent;

    while (event != 0) {
        if ((uint16_t)(*(uint16_t *)event - 12) < 2)
            event = (uint8_t *)(uintptr_t)RemoveSoundEvent(event);
        else
            event = *(uint8_t **)(event + 24);
    }
}


/* SF1 unit: claude_publisher part 2 of 6 */
#ifndef SF_PS1_MATCHING
/* Host builds read the retail excite level word through the guest RAM view. */
void *sf_draft_guest_ptr(uint32_t address);
#define sf_upstream_global_excite_word (*(uint32_t *)sf_draft_guest_ptr(0x80116418u))
#endif

/* 0x800C4B1C: SoundSeqCallback (prototype MAP name). The SEQ/SEP marker callback: dispatches on the marker access type through a 144-entry jump table (576-byte rodata slot at 0x8001364C) to run sound-group events, mutes, volume/pan changes and SEP play/stop requests. Returns a 16-bit status; the shared header now declares the retail int16 signature. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t SoundSeqCallback(int16_t access, int16_t seq, int16_t data)
{
    typedef struct SfSeqGroup {
        uint8_t count;
        uint8_t reg;
        uint8_t chan[16];
        uint8_t lo[16];
        uint8_t hi[16];
        uint8_t spare[2];
    } SfSeqGroup;
    typedef struct SfSeqMacro {
        int32_t count;
        uint8_t data[16];
    } SfSeqMacro;
    extern uint8_t SfByte_8010DF8C[];
    extern uint8_t SfByte_8010DFAC[];
    extern uint8_t SfByte_8010DFCC[];
    extern uint8_t SfByte_8010DFEC[];
    extern uint32_t SfWord_8010DF0C[];
    extern SfSeqGroup SfData_80121FE8[];
    extern SfSeqMacro SfData_80134238[];
    extern uint8_t SfByte_80116860[];
    extern uint8_t SfByte_80116868[];
    extern int16_t SfHalf_80116420;
    extern uint8_t SfByte_80116422;
    extern uint8_t SfByte_80116423;
    extern void SsSepStop(int16_t access, int16_t sep);
    extern void SsSepPlay(int16_t access, int16_t sep, int8_t mode, int16_t repeats);
    extern void sub_800F7AFC(int16_t access, int16_t sep, int16_t left, int16_t right);
    extern void SsChannelMute(int16_t access, int16_t sep, int32_t mask);
    extern void GetVolumesFromPan(int32_t volume, int32_t pan, int16_t *left, int16_t *right, int32_t mode);
    int16_t left;
    int16_t right;
    int32_t i;
    int32_t j;
    int32_t level;
    uint8_t phase;
    uint8_t *q;

    if (access == -1) {
        for (i = 7, q = &SfByte_80116860[7]; i >= 0; i--) {
            *q-- = 0;
        }
        for (i = 0; i < 32; i++) {
            SfByte_8010DF8C[i] = 0;
            SfByte_8010DFAC[i] = 0;
            SfByte_8010DFCC[i] = 0;
            SfByte_8010DFEC[i] = 0;
            SfWord_8010DF0C[i] = 0;
        }
        for (i = 0; i < 16; i++) {
            SfData_80121FE8[i].count = 0;
            SfData_80121FE8[i].reg = 0;
            for (j = 0; j < 16; j++) {
                SfData_80121FE8[i].chan[j] = 0;
                SfData_80121FE8[i].lo[j] = 0;
                SfData_80121FE8[i].hi[j] = 0;
            }
            SfData_80121FE8[i].spare[0] = 0;
            SfData_80121FE8[i].spare[1] = 0;
        }
        SfByte_80116422 = 0;
        return 0;
    }
    if (SfByte_8010DFAC[seq] != 0) {
        switch (SfByte_8010DFCC[seq]) {
        case 3:
            if (SfByte_8010DF8C[seq] == 0) {
                SfData_80121FE8[SfByte_8010DFEC[seq]].count = data;
            } else {
                SfByte_8010DFEC[seq] = data;
            }
            SfByte_8010DFAC[seq] = 1;
            SfByte_8010DFCC[seq] = 11;
            break;
        case 11:
            if (SfByte_8010DF8C[seq] == 0) {
                SfData_80121FE8[SfByte_8010DFEC[seq]].reg = data;
                SfByte_8010DFAC[seq] = SfData_80121FE8[SfByte_8010DFEC[seq]].count * 3;
            } else {
                SfByte_8010DFAC[seq] = SfByte_8010DFEC[seq] * 3;
            }
            SfByte_8010DFCC[seq] = 4;
            break;
        case 4:
            if (SfByte_8010DF8C[seq] == 0) {
                i = (SfByte_8010DFAC[seq] - 1) / 3;
                phase = SfByte_8010DFAC[seq] % 3;
                if (phase == 0) {
                    SfData_80121FE8[SfByte_8010DFEC[seq]].chan[i] = data;
                } else if (phase == 2) {
                    SfData_80121FE8[SfByte_8010DFEC[seq]].lo[i] = data;
                } else if (phase == 1) {
                    SfData_80121FE8[SfByte_8010DFEC[seq]].hi[i] = data;
                }
            }
            if (--SfByte_8010DFAC[seq] != 0) {
                break;
            }
            if (SfByte_8010DF8C[seq] == 1) {
                SfByte_8010DF8C[seq] = 0;
            }
            break;
        case 1:
            if (SfByte_8010DF8C[seq] == 0) {
                SfByte_80116868[SfByte_8010DFEC[seq]] = data;
            } else if (SfByte_8010DF8C[seq] == 1) {
                SfByte_8010DF8C[seq] = 0;
            }
            SfByte_8010DFAC[seq]--;
            break;
        case 2:
            if (SfByte_8010DF8C[seq] == 0) {
                if (SfByte_80116868[SfByte_8010DFEC[seq]] != data) {
                    SfByte_8010DF8C[seq] = 1;
                }
            } else if (SfByte_8010DF8C[seq] == 1) {
                SfByte_8010DF8C[seq] = 0;
            }
            SfByte_8010DFAC[seq]--;
            break;
        case 8:
            if (SfByte_8010DF8C[seq] == 0) {
                if ((int32_t)sf_upstream_global_excite_word < data + 1) {
                    SfByte_8010DF8C[seq] = 1;
                }
            } else if (SfByte_8010DF8C[seq] == 1) {
                SfByte_8010DF8C[seq] = 0;
            }
            SfByte_8010DFAC[seq]--;
            break;
        case 9:
            if (SfByte_8010DF8C[seq] == 0) {
                if ((int32_t)sf_upstream_global_excite_word != data) {
                    SfByte_8010DF8C[seq] = 1;
                }
            } else if (SfByte_8010DF8C[seq] == 1) {
                SfByte_8010DF8C[seq] = 0;
            }
            SfByte_8010DFAC[seq]--;
            break;
        case 10:
            if (SfByte_8010DF8C[seq] == 0) {
                if (data - 1 < (int32_t)sf_upstream_global_excite_word) {
                    SfByte_8010DF8C[seq] = 1;
                }
            } else if (SfByte_8010DF8C[seq] == 1) {
                SfByte_8010DF8C[seq] = 0;
            }
            SfByte_8010DFAC[seq]--;
            break;
        case 12:
            if (SfByte_8010DF8C[seq] == 0) {
                if (SfByte_8010DFAC[seq] != 2) {
                    if (data - 1 < SfByte_80116868[SfByte_8010DFEC[seq]]) {
                        SfByte_8010DF8C[seq] = 1;
                    }
                } else {
                    SfByte_8010DFEC[seq] = data - 1;
                }
            } else if (SfByte_8010DFAC[seq] == 1 && SfByte_8010DF8C[seq] == 1) {
                SfByte_8010DF8C[seq] = 0;
            }
            SfByte_8010DFAC[seq]--;
            break;
        case 13:
            if (SfByte_8010DF8C[seq] == 0) {
                if (SfByte_8010DFAC[seq] == 2) {
                    SfByte_8010DFEC[seq] = data - 1;
                } else if (SfByte_80116868[SfByte_8010DFEC[seq]] < data + 1) {
                    SfByte_8010DF8C[seq] = 1;
                }
            } else if (SfByte_8010DFAC[seq] == 1 && SfByte_8010DF8C[seq] == 1) {
                SfByte_8010DF8C[seq] = 0;
            }
            SfByte_8010DFAC[seq]--;
            break;
        case 14:
            SfByte_8010DFEC[seq] = data - 1;
            SfByte_8010DFAC[seq] = 1;
            SfByte_8010DFCC[seq] = 15;
            break;
        case 15:
            SfByte_8010DFAC[seq] = 1;
            SfByte_8010DFCC[seq] = 16;
            SfData_80134238[SfByte_8010DFEC[seq]].count = data;
            break;
        case 16:
            SfData_80134238[SfByte_8010DFEC[seq]].data[SfByte_8010DFAC[seq] - 1] = data;
            if (SfData_80134238[SfByte_8010DFEC[seq]].count < ++SfByte_8010DFAC[seq]) {
                SfByte_8010DFAC[seq] = 0;
            }
            break;
        }
        return 0;
    }
    switch (data) {
    case 0: case 1: case 2:
        SfByte_8010DFAC[seq] = 1;
        SfByte_8010DFEC[seq] = 0;
        SfByte_8010DFCC[seq] = data + 8;
        break;
    case 3:
        if (SfByte_8010DF8C[seq] == 0) {
            SsSepStop(access, seq);
            break;
        }
        if (SfByte_8010DF8C[seq] == 1) {
            SfByte_8010DF8C[seq] = 0;
        }
        break;
    case 4:
        if (SfByte_8010DF8C[seq] == 1) {
            SfByte_8010DF8C[seq] = 2;
        }
        break;
    case 5:
        if (SfByte_8010DF8C[seq] == 2) {
            SfByte_8010DF8C[seq] = 0;
        }
        break;
    case 6:
        SfByte_8010DFAC[seq] = 2;
        SfByte_8010DFCC[seq] = 12;
        break;
    case 7:
        SfByte_8010DFAC[seq] = 2;
        SfByte_8010DFCC[seq] = 13;
        break;
    case 8:
        if (SfByte_8010DF8C[seq] == 0) {
            SfByte_80116423 = 1;
            break;
        }
        if (SfByte_8010DF8C[seq] == 1) {
            SfByte_8010DF8C[seq] = 0;
        }
        break;
    case 11:
        SfByte_8010DFAC[seq] = 1;
        SfByte_8010DFCC[seq] = 14;
        break;
    case 12: case 13: case 14: case 15:
        if (SfByte_8010DF8C[seq] == 0) {
            SfHalf_80116420 = 1;
            for (i = 0; i < SfData_80134238[data - 12].count; i++) {
                if (SfHalf_80116420 == 0) {
                    break;
                }
                SoundSeqCallback(access, seq, SfData_80134238[data - 12].data[i]);
            }
            SfHalf_80116420 = 0;
            break;
        }
        if (SfByte_8010DF8C[seq] == 1) {
            SfByte_8010DF8C[seq] = 0;
        }
        break;
    case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23:
        if (SfByte_8010DF8C[seq] == 0) {
            SfHalf_80116420 = 0;
            SsSepStop(access, seq);
            GetVolumesFromPan(((int16_t *)&sf_midi_volume_pan_view)[0], ((int16_t *)&sf_midi_volume_pan_view)[1], &left, &right, 1);
            sub_800F7AFC(access, SfByte_80116868[data - 16] - 1, left, right);
            SsSepPlay(access, SfByte_80116868[data - 16] - 1, 1, 0);
            if (SfByte_80116422 != 0) {
                for (i = 0; i < SfByte_80116422; i++) {
                    sub_800F7AFC(access, SfByte_80116860[i], left, right);
                    SsSepPlay(access, SfByte_80116860[i], 1, 0);
                }
                SfByte_80116422 = 0;
            }
            break;
        }
        if (SfByte_8010DF8C[seq] == 1) {
            SfByte_8010DF8C[seq] = 0;
        }
        break;
    case 24: case 25: case 26: case 27: case 28: case 29: case 30: case 31:
        if (SfByte_8010DF8C[seq] == 0) {
            SfByte_80116860[SfByte_80116422] = SfByte_80116868[data - 24] - 1;
            SfByte_80116422++;
            break;
        }
        if (SfByte_8010DF8C[seq] == 1) {
            SfByte_8010DF8C[seq] = 0;
        }
        break;
    case 32: case 33: case 34: case 35: case 36: case 37: case 38: case 39:
    case 40: case 41: case 42: case 43: case 44: case 45: case 46: case 47:
        SfByte_8010DFAC[seq] = 1;
        SfByte_8010DFEC[seq] = data - 32;
        SfByte_8010DFCC[seq] = 3;
        break;
    case 48: case 49: case 50: case 51: case 52: case 53: case 54: case 55:
    case 56: case 57: case 58: case 59: case 60: case 61: case 62: case 63:
        if (SfByte_8010DF8C[seq] == 0) {
            SfByte_8010DFEC[seq] = data - 48;
            if (SfData_80121FE8[SfByte_8010DFEC[seq]].reg == 0) {
                level = (int32_t)sf_upstream_global_excite_word;
            } else {
                level = SfByte_80116868[SfData_80121FE8[SfByte_8010DFEC[seq]].reg - 1];
            }
            for (i = 0; i < SfData_80121FE8[SfByte_8010DFEC[seq]].count; i++) {
                if (SfData_80121FE8[SfByte_8010DFEC[seq]].lo[i] - 1 < level &&
                    level < SfData_80121FE8[SfByte_8010DFEC[seq]].hi[i] + 1) {
                    SfWord_8010DF0C[seq] &= ~(1 << (SfData_80121FE8[SfByte_8010DFEC[seq]].chan[i] - 1));
                } else {
                    SfWord_8010DF0C[seq] |= 1 << (SfData_80121FE8[SfByte_8010DFEC[seq]].chan[i] - 1);
                }
            }
            SsChannelMute(access, seq, SfWord_8010DF0C[seq]);
            break;
        }
        if (SfByte_8010DF8C[seq] == 1) {
            SfByte_8010DF8C[seq] = 0;
        }
        break;
    case 64: case 65: case 66: case 67: case 68: case 69: case 70: case 71:
    case 72: case 73: case 74: case 75: case 76: case 77: case 78: case 79:
        if (SfByte_8010DF8C[seq] == 0) {
            SfHalf_80116420 = 0;
            SsSepStop(access, seq);
            GetVolumesFromPan(((int16_t *)&sf_midi_volume_pan_view)[0], ((int16_t *)&sf_midi_volume_pan_view)[1], &left, &right, 1);
            sub_800F7AFC(access, data + (int16_t)(SfByte_80116423 * 16 - 64), left, right);
            SsSepPlay(access, data + (int16_t)(SfByte_80116423 * 16 - 64), 1, 0);
            SfByte_80116423 = 0;
            if (SfByte_80116422 != 0) {
                for (i = 0; i < SfByte_80116422; i++) {
                    sub_800F7AFC(access, SfByte_80116860[i], left, right);
                    SsSepPlay(access, SfByte_80116860[i], 1, 0);
                }
                SfByte_80116422 = 0;
            }
            break;
        }
        if (SfByte_8010DF8C[seq] == 1) {
            SfByte_8010DF8C[seq] = 0;
        }
        break;
    case 80: case 81: case 82: case 83: case 84: case 85: case 86: case 87:
    case 88: case 89: case 90: case 91: case 92: case 93: case 94: case 95:
        if (SfByte_8010DF8C[seq] == 0) {
            SfByte_80116860[SfByte_80116422] = data - 80 + SfByte_80116423 * 16;
            SfByte_80116423 = 0;
            SfByte_80116422++;
            break;
        }
        if (SfByte_8010DF8C[seq] == 1) {
            SfByte_8010DF8C[seq] = 0;
        }
        break;
    case 96: case 97: case 98: case 99: case 100: case 101: case 102: case 103:
        SfByte_8010DFAC[seq] = 1;
        SfByte_8010DFEC[seq] = data - 96;
        SfByte_8010DFCC[seq] = 1;
        break;
    case 104: case 105: case 106: case 107: case 108: case 109: case 110: case 111:
        if (SfByte_8010DF8C[seq] == 0) {
            if (SfByte_80116868[data - 104] < 126) {
                SfByte_80116868[data - 104]++;
            }
            break;
        }
        if (SfByte_8010DF8C[seq] == 1) {
            SfByte_8010DF8C[seq] = 0;
        }
        break;
    case 112: case 113: case 114: case 115: case 116: case 117: case 118: case 119:
        if (SfByte_8010DF8C[seq] == 0) {
            if (SfByte_80116868[data - 112] != 0) {
                SfByte_80116868[data - 112]--;
            }
            break;
        }
        if (SfByte_8010DF8C[seq] == 1) {
            SfByte_8010DF8C[seq] = 0;
        }
        break;
    case 120: case 121: case 122: case 123: case 124: case 125: case 126: case 127:
        SfByte_8010DFAC[seq] = 1;
        SfByte_8010DFEC[seq] = data - 120;
        SfByte_8010DFCC[seq] = 2;
        break;
    }
    return 0;
}


/* SF1 unit: counterpart_matches part 100 of 127 */
/* 0x800C5CB0: SetMIDIRegister (prototype and demo MAP name). Stores a value clamped to 0..127 into the sequencer MIDI register table at 0x80116868. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void SetMIDIRegister(int32_t reg, int16_t value)
{
    extern uint8_t SfByte_80116868[];

    if (value >= 128) {
        value = 127;
    }
    if (value < 0) {
        value = 0;
    }
    SfByte_80116868[reg] = value;
}

/* 0x800C5CF0: GetMIDIRegister (prototype and demo MAP name). Reads a sequencer MIDI register from the table at 0x80116868. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
uint8_t GetMIDIRegister(int32_t reg)
{
    extern uint8_t SfByte_80116868[];

    return SfByte_80116868[reg];
}


/* SF1 unit: upstream_named_reuse part 20 of 30 */
uint32 ClearMIDIMuteStatus(void)
{
    FUNCTION_MARKER(0x800C5D34u, "SCUS_942.40");
    int v0;
    int *result;

    v0 = 15;
    result = SF_DRAFT_PTR(int, SF_UPSTREAM_MIDI_MUTE_LAST_ADDR);
    do
    {
        *result = 0;
        --v0;
        --result;
    } while (v0 >= 0);
    return SF_UPSTREAM_GUEST_ADDRESS(result);
}

sint32 SetGlobalExcite(uint8 a1)
{
    FUNCTION_MARKER(0x800C5D04u, "SCUS_942.40");
    if (a1 >= 0x80u)
        a1 = 127;
    SF_UPSTREAM_W32(SF_UPSTREAM_EXCITE_ADDR, a1);
    return a1;
}

sint32 GetGlobalExcite(void)
{
    FUNCTION_MARKER(0x800C5D28u, "SCUS_942.40");
    return *SF_DRAFT_PTR(uint8, SF_UPSTREAM_EXCITE_ADDR);
}


/* SF1 unit: audio_video_scalars part 1 of 2 */
#include "sf/recovered.h"

void SetMIDIVolPan(uint32_t volume_word,uint32_t pan_word)
{
    sf_midi_volume_pan_view.volume_word=(uint16_t)volume_word;
    sf_midi_volume_pan_view.pan_word=(uint16_t)pan_word;
}


/* SF1 unit: claude_main_r2 part 7 of 8 */
/* 0x800C5DEC: sub_800C5DEC (retail inventory name). Stores three bytes into entry index of the three 16-byte arrays of 52-byte record set at 0x80121FE8. Retail ends here; sub_800C5E3C follows. Match-main round 2, reconstructed from the US retail executable. */
void sub_800C5DEC(int32_t set, int32_t index, int32_t a, int32_t b, int32_t c)
{
    typedef struct SfMixSet {
        uint8_t head[2];
        uint8_t a[16];
        uint8_t b[16];
        uint8_t c[16];
        uint8_t pad32[2];
    } SfMixSet;
    extern SfMixSet SfData_80121FE8[];

    SfData_80121FE8[set].a[index] = a;
    SfData_80121FE8[set].b[index] = b;
    SfData_80121FE8[set].c[index] = c;
}


/* SF1 unit: claude_main_r1 part 28 of 29 */
/* 0x800C5E3C: sub_800C5E3C (new retail entry after sub_800C5DEC). Returns the header byte of record set at 0x80121FE8. Match-main round 2, reconstructed from the US retail executable. */
uint8_t sub_800C5E3C(int32_t set)
{
    typedef struct SfMixSet {
        uint8_t head[2];
        uint8_t a[16];
        uint8_t b[16];
        uint8_t c[16];
        uint8_t pad32[2];
    } SfMixSet;
    extern SfMixSet SfData_80121FE8[];

    return SfData_80121FE8[set].head[0];
}


/* SF1 unit: claude_main_r3 part 5 of 35 */
/* 0x800C60D8: MuteSerialVolumeAfterXA (inventory boundary unidentified_code_800C60D8). When the serial (CD audio) volume flag SfWord_8011643C is set, mutes it with SsSetSerialVol(0, 0, 0) and clears the flag. Match-main round 3, reconstructed from the US retail executable. */
void MuteSerialVolumeAfterXA(void)
{
    extern int32_t SfWord_8011643C;

    if (SfWord_8011643C != 0) {
        SsSetSerialVol(0, 0, 0);
        SfWord_8011643C = 0;
    }
}


/* SF1 unit: egs_ports_b2 part 1 of 10 */
#include "sf/recovered.h"
#ifdef _MSC_VER
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte/short writes */
#pragma warning(disable: 4210) /* block-scope callee declarations mirror the original units */
#endif

/* Retail MAIN routines above 0x80088000 shared with Syphon Filter 2 (main-b batch 11).
 * Found by compiling every matched SF2/SF3 source with the SF1 toolchain and searching
 * SF1 retail with relocation-masked bytes; each body is the SF2 reconstruction, re-verified
 * byte-exact against SF1. Names from the prototype SIPHON.MAP (SF2 snd_CDPosToLong /
 * snd_CDLongToPos are CDPosToLong / CDLongToPos there). SF_REG/SF_ASM are empty register
 * barriers (no instructions) from the SF2 matches; host builds compile them away. */

/* CDPosToLong (from SF2 core_round34.c snd_CDPosToLong) */
int32_t CDPosToLong(const uint8_t *position)
{
    return (((position[0] >> 4) * 10 + (position[0] & 15)) * 60
            + ((position[1] >> 4) * 10 + (position[1] & 15))) * 75
        + ((position[2] >> 4) * 10 + (position[2] & 15)) - 150;
}

/* CDLongToPos (from SF2 core_round34.c snd_CDLongToPos) */
uint8_t *CDLongToPos(uint32_t sector, uint8_t *position)
{
    uint32_t total = sector + 150u;
    uint32_t seconds = total / 75u;
    uint32_t minutes = seconds / 60u;
    uint32_t frames = total % 75u;
    seconds %= 60u;
    position[2] = (frames / 10u) * 16u + frames % 10u;
    position[1] = (seconds / 10u) * 16u + seconds % 10u;
    position[0] = (minutes / 10u) * 16u + minutes % 10u;
    return position;
}


/* SF1 unit: egs_misc_b part 26 of 28 */
void ResetXARequestQueue(void)
{
    int32_t offset;

    for (offset = 7 * 12; offset >= 0; offset -= 12)
        *(int32_t *)((uint8_t *)SfRecords_80122328 + offset) = 0;
    SfWord_80116870 = SfRecords_80122328;
    SfWord_80116874 = SfRecords_80122328;
}


/* SF1 unit: numeric_behavior part 1 of 2 */
/* Behavior-only portable numerics; not PS1 matching slots. */
#include "sf/recovered.h"

int32_t EGSMathFIXMul(int32_t first,int32_t second)
{
    SfNumericInt64 product=(SfNumericInt64)first*(SfNumericInt64)second;
    SfNumericUInt64 magnitude=product<0?(SfNumericUInt64)(-product):(SfNumericUInt64)product;
    uint32_t truncated=(uint32_t)(magnitude>>12);
    if(product<0){
        /* The original negative path ends in trapping SUB, not SUBU. */
        if(truncated==0x80000000u)sf_numeric_arithmetic_overflow();
        return (int32_t)(0u-truncated);
    }
    return (int32_t)truncated;
}


/* SF1 unit: main_a_retail_state part 5 of 15 */
int32_t EGSMathFIXDiv(int32_t a0, int32_t a1)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    return (int32_t)(uintptr_t)sf_draft_call(0x800C6D90u, 2u, args);
}

/* SF1 unit: main_a_retail_state part 3 of 15 */
void EGSMiscMemcpy(void * a0, void * a1, int32_t a2)
{
    uint32_t args[3];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    args[2] = (uint32_t)(uintptr_t)a2;
    (void)sf_draft_call(0x800C6E48u, 3u, args);
}

/* SF1 unit: main_a_retail_state part 12 of 15 */
void EGSFrameUpdateHierarchy(void * a0)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)a0;
    (void)sf_draft_call(0x800C777Cu, 1u, args);
}
void EGSDisplayTransformWorldToScreen(void *world, void *screen)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)world;
    args[1] = (uint32_t)(uintptr_t)screen;
    (void)sf_draft_call(0x800C6EACu, 2u, args);
}

/* SF1 unit: egs_shape_ports part 1 of 3 */
#include "sf/recovered.h"
#ifdef _MSC_VER
#pragma warning(disable: 4244) /* narrowing stores mirror the original halfword writes */
#endif
#ifndef SF_PS1_MATCHING
#define EGSMathFIXDiv(dividend, divisor) sf_EGSMathFIXDiv((dividend), (uint32_t)(divisor))
#endif

/* EGS engine routines whose retail bodies share an exact relocation-masked
   instruction shape with already matched routines of the same engine
   (see tools/sweep_clone.py). */

/* 0x800C7940: same instruction shape as this executable EGSMemSetHeap at 0x800DE4EC. Retail name unknown. */
void unidentified_code_800C7940(uint32_t address)
{
    extern uint32_t SfWord_80116474;
    SfWord_80116474 = address;
}


