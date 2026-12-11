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
                        sub_800C6264();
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
            sub_800C6264();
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
    sub_800C34C0(gPlayingMIDIUnderscore[gUnderscoreID].volume, gPlayingMIDIUnderscore[gUnderscoreID].pan, &left, &right, gPlayingMIDIUnderscore[gUnderscoreID].mode);
    midi = FindMIDIByID(gPlayingMIDIUnderscore[gUnderscoreID].seq);
    if (midi != -1)
    {
        for (i = 0; i < ((SfMidiDescView *)SF_SOUND_PTR(gMIDIDesc[midi]))->sep_count; i++)
            sub_800F7AFC(gPlayingMIDIUnderscore[gUnderscoreID].seq, (int16_t)i, left, right);
    }
    if (left == 0 && right == 0)
        sub_800C0A78(1);
    else
        sub_800C0A78(0);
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