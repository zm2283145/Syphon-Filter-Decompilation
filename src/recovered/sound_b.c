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
        sub_800C6264();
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
        sub_800C6264();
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

int32_t PlaySoundVolPanByID(int32_t id, int16_t sound, int16_t volume, int16_t pan)
{
    uint32_t block = FindSoundBlockByID(id);
    if (block == 0u)
        return -1;
    return (int16_t)PlaySoundVolPan(block, sound, volume, pan);
}

int32_t PlaySoundVolPanByNum(uint32_t bank, int16_t sound, int16_t volume, int16_t pan)
{
    if (bank < 16u && gVabBlock[bank] != 0u)
        return (int16_t)PlaySoundVolPan(gVabBlock[bank], sound, volume, pan);
    return -1;
}
