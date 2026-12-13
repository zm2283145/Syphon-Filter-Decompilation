/* Claude match-main round 14 (2026-12-13): FORCED MAIN matches (see each comment and the row's forced_match). Reconstructed
   from US retail SCUS_942.40, each started from its MrSapps/UnfilteredSyphon prototype counterpart. */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#include "sf/main_a_inline.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x800C3ADC: DoSoundTick (prototype snddrv.c DoSoundTick (SIPHON.MAP); inventory entry was unidentified_code_800C3ADC). Per-tick sound event processor: walks gSEvent (pitch glide 0, pan 2/3, volume 4, stop 9, MIDI underscore volume 10, movie volume 11, retail master-volume fades 12/13 through SetMasterVolume with gDucking = 3 around the call), fires the VAB-transfer callback, then (retail) calls sub_800C60D8 and, while ducked (gDucking 1) with no XA playing, starts the two master-volume restore fades to gPreDuckSFXVol / gPreDuckMusicVol (step 1 every 40 / d ticks, or d / 40 per tick; on failure restores at once), then the user XA callback. Retail also skips to the next event (not to the end) while a delayed event counts down. The prototype body is otherwise taken as-is (gotos, FadeDownMovieSound's divisor-variable form for the fade setup). FORCED (duplicate_alias, 1 construct): the master volumes are read for kinds 12/13 through an unsized view of SfWord_80116840 indexed by ev->kind; the natural SfHalf_80116858[ev->kind - 12] compiles to exactly the retail words but tools/maspsx_adapter.py rejects its operand SfHalf_80116858-24($2) (small-extern minus form; see agents/_wip/claude-match-main/FOR-PUBLISHER.md - a probe with the adapter accepting it was exact). Overlap: the view starts at SfWord_80116840 and is read at +24/+26 = SfHalf_80116858[0..1]. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/snddrv.c, used with the author's permission) as orientation. PS1-only. */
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
    /* FORCED: duplicate_alias - unsized view of the master volumes 24 bytes low (SfWord_80116840), indexed by ev->kind: the natural
       sfStMasterVol_[ev->kind - 12] is exact but tools/maspsx_adapter.py rejects its operand SfHalf_80116858-24($2) */
    extern int16_t sfStMasterVolX_[] __asm__("SfWord_80116840");
    extern int32_t sfStVoice_(int32_t voices, int16_t i) __asm__("GetVoiceFromField");
    extern void sfStChangePitch_(int16_t voice, int16_t vab, int16_t prog, int16_t tone, int16_t a, int16_t b, int16_t c) __asm__("SsUtChangePitch");
    extern void sfStStopSound_(SfStBlock *block, int16_t id) __asm__("StopSound");
    extern int16_t sfStAddPan_(int16_t pan, int16_t step) __asm__("AddPan");
    extern void sfStVolumes_(int16_t vol, int16_t pan, int16_t *left, int16_t *right, uint8_t which) __asm__("sub_800C34C0");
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
    extern void sfStXATick_(void) __asm__("sub_800C60D8");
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
            v = sfStMasterVolX_[ev->kind] + ev->step; /* FORCED: duplicate_alias (natural: sfStMasterVol_[ev->kind - 12]) */
            if ((ev->step > 0 && v > ev->value) || (ev->step < 0 && v < ev->value)) {
                v = ev->value;
            }
            sfStDucking_ = 3;
            sfStSetMaster_(ev->kind - 12, v);
            sfStDucking_ = 2;
            if (sfStMasterVolX_[ev->kind] != ev->value) { /* FORCED: duplicate_alias */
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

/* 0x800869EC: sub_800869EC (prototype text.c func_800857B8, a static with no MAP entry; called by TextUpdate). String animator of a text window (or of the marker list): keeps flag-0x10 strings alive (endTick < 0xFFFFFFFF, retail sltu $at form), scrolls the window's strings by the accumulated shift (window 6 scrolls down), places pointer-text labels (flag 2, sub_80083DF8 / sub_80084620), fades out and deletes expired strings (6 or 8 fade steps, shift by line height, unlinks the node, removes an empty window), else reveals (sub_80087208) or recolours (sub_80087528) and returns the earliest end tick. Prototype constructs taken as-is: the reveal assignment inside the condition and the 24-bit colour compare through u32 views. FORCED (register_hint, 2 constructs): node and shift are pinned to s4/s5 with local register asm variables; the prototype reached the same allocation with a permuter FAKE dead use of node, which gives 259/278 on retail; natural best 262/278 (r13a02: node/shift registers swapped, every other word exact). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/text.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
uint32_t sub_800869EC(void *window)
{
    typedef struct SfTwNode { struct SfTwString *data; uint8_t pad04[4]; struct SfTwNode *next; } SfTwNode;
    typedef struct SfTwChar { uint8_t pad00[6]; uint16_t y; uint8_t pad08[12]; uint8_t r, g, b; uint8_t pad17[21]; } SfTwChar;
    typedef struct SfTwString {
        SfTwChar *chars;
        uint32_t startTick;
        uint32_t endTick;
        uint16_t length;
        uint8_t pad0E[2];
        uint8_t r, g, b, lineHeight;
        uint8_t flags;
        uint8_t pad15;
        uint16_t speed;
        struct SfTwString *next;
    } SfTwString;
    typedef struct SfTwWindow { uint8_t pad00[7]; int8_t yAdjust; uint8_t pad08[8]; SfTwNode *strings; } SfTwWindow;
    extern uint32_t gSystemTick;
    extern SfTwWindow sf_upstream_text_windows_[7] __asm__("sf_upstream_text_windows");
    extern SfTwNode *textStrings_ __asm__("SfTextMarkerListAddr");
    extern int32_t sub_80083DF8(SfTwString *s, int32_t count);
    extern void sub_80084620(int32_t count);
    extern void iTextDeleteString(void *string);
    extern int32_t iTextRemoveWindow(void *window);
    extern void sub_80087194(void *s);
    extern uint8_t sub_80087208(void *s);
    extern void sub_80087528(void *s);
    SfTwWindow *w = window;
    register SfTwNode *node __asm__("$20"); /* FORCED: register_hint (retail keeps node in s4; prototype text.c used a permuter FAKE dead use of node instead) */
    SfTwNode *dead;
    SfTwString *s;
    SfTwChar *ch;
    SfTwChar *last;
    SfAddress display;
    uint32_t next;
    register int32_t shift __asm__("$21"); /* FORCED: register_hint (retail keeps shift in s5) */
    int32_t count;
    int32_t scale;
    int32_t lines;
    int32_t dt;
    int32_t k;
    int32_t i;
    int32_t speed;
    int32_t reveal;

    next = -1;
    count = 0;
    node = (w != NULL) ? w->strings : textStrings_;
    shift = 0;
    while (node != NULL) {
        s = node->data;
        if (s->flags & 0x10) {
            if (s->endTick < 0xFFFFFFFF) {
                s->endTick++;
            }
        } else {
            if (w != NULL && shift != 0) {
                for (; s != NULL; s = s->next) {
                    ch = s->chars;
                    for (i = 0; i < s->length; i++, ch++) {
                        if (w != &sf_upstream_text_windows_[6]) {
                            ch->y -= shift;
                        } else {
                            ch->y += shift;
                        }
                    }
                }
                s = node->data;
            }
            if (s->flags & 2) {
                if (count == 0) {
                    CameraGetDisplay(gCamera, &display);
                    EGSDisplaySetupTransformWorldToScreen((SfWorldCamera2 *)display);
                }
                if (sub_80083DF8(s, count)) {
                    count++;
                } else {
                    sub_80084620(count);
                }
                next = 0;
            }
            if (s->endTick <= gSystemTick) {
                dt = gSystemTick - s->endTick;
                scale = 8;
                if (s->flags & 0x80) {
                    scale = 6;
                }
                lines = s->lineHeight;
                if (scale > 8) {
                    k = scale / 9 + 1;
                    if (8 - scale / k < dt) {
                        shift += k * lines;
                    }
                } else if (8 - scale < dt) {
                    shift += lines;
                }
                if (dt >= 8) {
                    iTextDeleteString(s);
                    dead = node;
                    node = node->next;
                    if (w != NULL) {
                        w->yAdjust -= scale * lines;
                        EGSListRemove((unsigned int *)&w->strings, (unsigned int)dead);
                        if (w->strings == NULL) {
                            iTextRemoveWindow(w);
                        }
                    } else {
                        EGSListRemove((unsigned int *)&textStrings_, (unsigned int)dead);
                    }
                    continue;
                }
                sub_80087194(s);
                next = 0;
            } else {
                for (; s != NULL; s = s->next) {
                    speed = (s->flags & 2) ? 1 : s->speed;
                    if (gSystemTick <= s->startTick + (reveal = (s->length << 12) / speed + 8)) {
                        if (sub_80087208(s)) {
                            next = 0;
                        }
                    } else {
                        last = &s->chars[s->length - 1];
                        if ((*(uint32_t *)&s->r & 0xFFFFFF) != (*(uint32_t *)&last->r & 0xFFFFFF)) {
                            sub_80087528(s);
                            next = 0;
                        } else if (s->endTick < next) {
                            next = s->endTick;
                        }
                    }
                }
            }
        }
        node = node->next;
    }
    if (w != NULL) {
        w->yAdjust += shift;
        if (w->yAdjust < 0) {
            w->yAdjust = 0;
        }
        if (w->strings == NULL && w->yAdjust != 0) {
            w->yAdjust = 0;
        }
    }
    return next;
}
#endif
