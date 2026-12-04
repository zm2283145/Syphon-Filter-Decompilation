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