/* Claude match-main round 6 (2026-12-13): FORCED MAIN matches (owner decision 2026-12-13: compiler-steering constructs
   allowed as a last resort, declared with forced_match on the row and a FORCED: comment in the body).
   Kept apart from the clean C units so they can be counted and cleaned up separately. */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x8001D924: sub_8001D924 (prototype counterpart func_8001D89C, unnamed in SIPHON.MAP; UnfilteredSyphon gamecam.c). Leftover of a removed computation: copies the incoming vector, reads the game camera's A90 value (one word in mode 0, the whole vector otherwise) and writes back only its x. FORCED (shaping_local): see the comment in the body. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void sub_8001D924(void *posPtr)
{
    typedef struct SfCdVec {
        int32_t vx, vy, vz, pad;
    } SfCdVec;
    typedef struct SfCdCamera {
        uint8_t pad000[2704];
        int32_t mode;
        int32_t pad2708;
        SfCdVec value;
    } SfCdCamera;
#define pos ((SfCdVec *)posPtr)
    /* FORCED: args and unused are never referenced; they only give the 120-byte frame retail reserves (the
       vector copies at sp+16 and sp+32, 72 dead bytes above them), as in the upstream draft of the prototype
       func_8001D89C. Without them the body is identical but the frame is 48 bytes (20/32 words). */
    uint8_t args[0x10];
    SfCdVec in;
    SfCdVec out;
    uint8_t unused[0x48];

    in = *pos;
    if (((SfCdCamera *)gCamera)->mode == 0) {
        out.vx = ((SfCdCamera *)gCamera)->value.vx;
    } else {
        out = ((SfCdCamera *)gCamera)->value;
    }
    pos->vx = out.vx;
#undef pos
}
#endif

/* 0x800DDB94: EGSDebugPrinter (prototype MAP name; UnfilteredSyphon egsdebug.c). printf's its format only on a dev kit (stack pointer in the high half, tested with bgez $29) when gEGSDebugFlag is 1; returns 0. FORCED (register_hint, asm_barrier): see the comment in the body. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t EGSDebugPrinter(char *fmt, ...)
{
    extern int printf(const char *fmt, ...);
    /* FORCED: sp is read through a $29 register variable (the dev-kit test: retail branches on bgez $29) and an
       empty asm statement before the test keeps the bgez after the ra save with a nop delay slot as in retail.
       Without the barrier gcc hoists the branch above the save (68 bytes, 5/18 words). */
    register int32_t sp __asm__("$29");

    __asm__("");
    if (sp < 0 && gEGSDebugFlag == 1) {
        printf(fmt);
    }
    return 0;
}
#endif

/* 0x8002AAEC: sub_8002AAEC (no prototype MAP name). Freezes an object's animation: saves its rate (low half) and id (high half) as the argument of SfObjectRestoreAnimRateCB, queued with EGSDisplayQueueInterrupt after delay ticks, and sets the rate to 0x7FFF. Retail leaves the runtime pointer in a3, which the 3-argument callee ignores. FORCED (register_hint): see the comment in the body. */
#ifdef SF_PS1_MATCHING
void sub_8002AAEC(uint8_t *objPtr, int32_t delay)
{
    typedef struct SfArRuntime {
        uint8_t pad00[8];
        uint16_t rate;
    } SfArRuntime;
    typedef struct SfArObj {
        uint8_t pad00[2];
        int16_t id;
        uint8_t pad04[20];
        SfArRuntime *runtime;
    } SfArObj;
    extern void SfObjectRestoreAnimRateCB(int32_t data);
#define obj ((SfArObj *)objPtr)
    /* FORCED: id is pinned to $3 so that the halfword id and the rate take $3/$6 as in retail; 15 natural forms
       (operand orders, separate locals, a 4-argument binding) reach 12-15/16 words with the two registers swapped. */
    SfArRuntime *runtime = obj->runtime;
    register int32_t id __asm__("$3") = obj->id;
    uint32_t arg = runtime->rate | (id << 16);

    runtime->rate = 0x7FFF;
    EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)SfObjectRestoreAnimRateCB, delay, arg);
#undef obj
}
#endif

/* 0x800BF2A0: sub_800BF2A0 (prototype MAP name SetupAllLoaded, shape 1.000; kept under its existing binding name because the host forwarding layer and two matched callers use it; UnfilteredSyphon snddrv.c). Resolves every registered sound bank once: SEQ sounds look up their MIDI descriptor (99 when none, where the prototype used 0xFF), then each unresolved bank's sounds are linked to the bank they reference by ID or number (types 7/8 and 9/10), copying the voice parameters, and bit 31 marks the bank resolved; finally ReverbSet. FORCED match (dead declaration initialisers, see the comment in the body). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in. */
#ifdef SF_PS1_MATCHING
void sub_800BF2A0(int16_t revType, int16_t revDepth)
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

/* 0x800C12E4: SetSoundVol (prototype MAP name, shape 0.988; UnfilteredSyphon snddrv.c). Sets the volume of a bank sound: groups recurse over their idle members, one-shot/voiced sounds store it, looping sounds either apply it at once (GetVolumesFromPan = sub_800C34C0, SetLoopingVolume) or schedule a SoundEvent fade (mode 3 rescales a fade in progress), and SEQ/SEP sounds set a libsnd crescendo scaled by the master volume table, unless the sequence slot is 99 (retail-only test). -3 fades out and stops. Parameters are signed halfwords (main_b.h corrected in a separate commit). --expand-div for the checked divisions. FORCED (block_barrier): see the comment in the body. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in. */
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
                sub_800C34C0(sounds[snd].vol, sounds[snd].pan, &left, &right, sounds[snd].unk12);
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
                            sub_800C34C0(sounds[snd].vol, sounds[snd].pan, &left, &right, sounds[snd].unk12);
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
