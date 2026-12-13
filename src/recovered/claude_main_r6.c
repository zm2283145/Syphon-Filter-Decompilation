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

/* 0x800BF2A0: sub_800BF2A0 (prototype MAP name SetupAllLoaded, shape 1.000; kept under its existing binding name because the host forwarding layer and two matched callers use it; UnfilteredSyphon snddrv.c). Resolves every registered sound bank once: SEQ sounds look up their MIDI descriptor (99 when none, where the prototype used 0xFF), then each unresolved bank's sounds are linked to the bank they reference by ID or number (types 7/8 and 9/10), copying the voice parameters, and bit 31 marks the bank resolved; finally ReverbSet. byID and t start at 0 at their declarations, as in the upstream draft. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in. */
#ifdef SF_PS1_MATCHING
void sub_800BF2A0(int16_t revType, int16_t revDepth)
{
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
