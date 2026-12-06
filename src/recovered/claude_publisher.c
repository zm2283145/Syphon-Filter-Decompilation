#include "sf/recovered.h"
#ifdef _MSC_VER
#pragma warning(disable: 4244 4210 4152 4389 4018 4245 4146) /* narrowing stores and block-scope externs as compiled */
#endif

/* Exact US retail MAIN routines integrated by the SF1 publisher whose retail signature conflicts with an older
 * block-scope declaration elsewhere, so they cannot share counterpart_matches.c. */

/* 0x800D85BC: EGSDeviceControllerVibrate (prototype MAP name). Controller vibration commands 0..4 (small/large motor with a timed stop through EGSDisplayQueueInterrupt, enable, disable, stop) returning 7 when the controller layer is active, else 6. Its 5-entry jump table at 0x800138EC is 20 bytes; gcc emits 24 with 4 bytes of unowned alignment zero-fill (accepted under the unowned-alignment-pad rule). Defined in its own file because older callers declare it void. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t EGSDeviceControllerVibrate(int32_t command, int32_t value, int32_t ticks)
{
#ifdef SF_PS1_MATCHING
    extern uint8_t SfByte_80116888;
    extern uint8_t SfByte_80116889;
#define SF_VIBRATE_0 SfByte_80116888
#define SF_VIBRATE_1 SfByte_80116889
#else
#define SF_VIBRATE_0 SfByteFlags[0]
#define SF_VIBRATE_1 SfByteFlags[1]
#endif

    switch (command) {
    case 0:
        if (sfControllerInitFlag) {
            if ((uint8_t)value) {
                SfByteFlags[command] = 1;
            } else {
                SfByteFlags[command] = 0;
            }
            EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)sub_800D85A8, (uint8_t)ticks, command);
        }
        break;
    case 1:
        if (sfControllerInitFlag) {
            SfByteFlags[command] = value;
            EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)sub_800D85A8, (uint8_t)ticks, command);
        }
        break;
    case 3:
        sfControllerInitFlag = 1;
        break;
    case 4:
        sfControllerInitFlag = 0;
        /* fall through */
    case 2:
        SF_VIBRATE_0 = 0;
        SF_VIBRATE_1 = 0;
        break;
    }
    return sfControllerInitFlag ? 7 : 6;
#undef SF_VIBRATE_0
#undef SF_VIBRATE_1
}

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
    extern void sub_800C34C0(int32_t volume, int32_t pan, int16_t *left, int16_t *right, int32_t mode);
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
            sub_800C34C0(((int16_t *)&sf_midi_volume_pan_view)[0], ((int16_t *)&sf_midi_volume_pan_view)[1], &left, &right, 1);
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
            sub_800C34C0(((int16_t *)&sf_midi_volume_pan_view)[0], ((int16_t *)&sf_midi_volume_pan_view)[1], &left, &right, 1);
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

/* 0x800CA7FC: EGSDisplayDraw (prototype MAP name). Ends a display frame: swaps the GS buffers, sets the draw area, draws the infrared/flash fill boxes, calls the MOVIE overlay hook (bound as SfOvlEntry_8013E578) and re-enables the display; returns a status word (shared header updated to int32_t). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t EGSDisplayDraw(void)
{
    typedef struct SfEddRect {
        int16_t x;
        int16_t y;
        int16_t w;
        int16_t h;
    } SfEddRect;
    typedef struct SfEddOt {
        uint32_t length;
        uint8_t *org;
        uint8_t pad08[12];
    } SfEddOt;
    typedef struct SfEddArea {
        uint32_t w[3];
    } SfEddArea;
    typedef struct SfEddCamera {
        uint8_t pad00[6];
        uint16_t flags;
        uint8_t priority;
        uint8_t index;
        uint8_t pad0a[2];
        SfEddRect *region;
        uint8_t bg[3];
        uint8_t pad13[225];
    } SfEddCamera;
    typedef struct SfEddDispEnv {
        int16_t x;
        int16_t y;
        uint8_t pad04[16];
    } SfEddDispEnv;
    typedef struct SfEddBox {
        uint32_t attribute;
        int16_t x;
        int16_t y;
        uint16_t w;
        uint16_t h;
        uint8_t r;
        uint8_t g;
        uint8_t b;
    } SfEddBox;
    extern int16_t SfDisplayBufferIndex;
    extern SfEddOt SfDisplayGammaOts[];
    extern SfEddArea SfData_80122400[];
    extern SfEddCamera SfData_8012D698[];
    extern uint8_t SfByte_801165BB;
    extern int32_t SfWord_80116448;
    extern uint32_t SfWord_80116540;
    extern void GsSwapDispBuff(void);
    extern int32_t EGSDeviceProtectedCall(void *fn, int32_t a, void *b, int32_t c);
    extern void PlayerRollSndCASAnimCB();
    extern void SetDispMask(int32_t mask);
    extern int32_t SfOvlEntry_8013E578(void);
    extern void sub_800E9C14(SfEddOt *ot);
    extern void GetDispEnv(SfEddDispEnv *env);
    extern void SetDrawArea(SfEddArea *area, SfEddRect *rect);
    extern void AddPrim(void *ot, void *prim);
    extern void GsSortBoxFill(SfEddBox *box, SfEddOt *ot, uint16_t pri);
#define SF_EDD_OTBL ((SfEddOt *)(void *)gOtbl)
    uint16_t res[2];
    SfEddDispEnv env;
    SfClearRect clear;
    SfEddBox box;
    SfEddOt *gamma;
    uint8_t cleared;
    uint8_t lace;
    int32_t pri;
    int32_t i;
    int32_t ret;
    SfEddCamera *camera;
    SfEddOt *ot;
    SfEddRect *r;
    SfEddRect *r2;
    SfEddArea *area;
    int16_t idx;

    gamma = &SfDisplayGammaOts[SfDisplayBufferIndex];
    ResetGraph(1);
    if (SfByte_801165BB == 0) {
        EGSDeviceProtectedCall(GsSwapDispBuff, 3, PlayerRollSndCASAnimCB, 0);
    } else {
        GsSwapDispBuff();
    }
    EGSDeviceGraphicsGetResolution(&res[0], &res[1]);
    SetDispMask(SfWord_80116448 >= 8);
    cleared = 0;
    if (SfData_8012D698[0].flags & 2) {
        ret = SfOvlEntry_8013E578();
        if (ret != 0) {
            return ret;
        }
        if (SfData_8012D698[1].flags & 4) {
            sub_800E9C14(&SF_EDD_OTBL[(int16_t)(SfDisplayBufferIndex + 2)]);
        }
    } else {
        GetDispEnv(&env);
        lace = env.y;
        for (pri = 0; pri < 5; pri++) {
            for (i = 0; i < gCameraID; i++) {
                camera = &SfData_8012D698[i];
                idx = SfDisplayBufferIndex + camera->index * 2;
                ot = &SF_EDD_OTBL[idx];
                if (ot->length == 0 || camera->priority != pri) {
                    continue;
                }
                r = camera->region;
                if (r->w == 0 || r->h == 0) {
                    continue;
                }
                if (lace == 0 && r->y < 240) {
                    r->y += 240;
                } else if (r->y >= 240) {
                    camera->region->y -= 240;
                }
                if (!(camera->flags & 1)) {
                    continue;
                }
                area = &SfData_80122400[idx];
                SetDrawArea(area, camera->region);
                AddPrim(ot->org + ((4 << ot->length) - 4), area);
                if (!cleared) {
                    clear = *(SfClearRect *)camera->region;
                    if (clear.h != 240) {
                        clear.h = 240;
                        clear.y = clear.y >= 240 ? 240 : 0;
                    }
                    if ((camera->flags & 0x10) && gInfraredColor == (int32_t)SfWord_80116540) {
                        ClearImage(&clear, (uint8_t)gInfraredColor, (uint8_t)((uint32_t)gInfraredColor >> 8), (uint8_t)((uint32_t)gInfraredColor >> 16));
                    } else {
                        ClearImage(&clear, camera->bg[0], camera->bg[1], camera->bg[2]);
                    }
                    cleared = 1;
                } else if (camera->flags & 8) {
                    box.attribute = 0;
                    box.x = camera->region->x - sf_multi_origin.x;
                    r2 = camera->region;
                    if (r2->y >= 240) {
                        r2->y -= 240;
                    }
                    box.y = camera->region->y - sf_multi_origin.y;
                    box.w = camera->region->w;
                    box.h = camera->region->h;
                    box.r = camera->bg[0];
                    box.g = camera->bg[1];
                    box.b = camera->bg[2];
                    GsSortBoxFill(&box, ot, (1 << ot->length) - 2);
                }
                sub_800E9C14(ot);
            }
        }
    }
    if (!(SfData_8012D698[0].flags & 2)) {
        if (SfHalf_801164DA != 0 || gFrameRate != 0) {
            sub_800E9C14(gamma);
        }
    }
    return 0;
#undef SF_EDD_OTBL
}

/* 0x8002EB38: TGTObjDispatch (prototype MAP name). Message dispatcher for TGT (target) objects: 41-case switch over messages 2..42 through the jump table at 0x80011370 (164 bytes; gcc emits 168 with 4 bytes of unowned alignment zero-fill, accepted under the unowned-alignment-pad rule), with the settled-motion test sfTgtHasSettled inlined as retail does (helper in main_b.h) and three overlay entries bound as SfOvlEntry_ symbols. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void TGTObjDispatch(uint8_t *message)
{
    typedef struct SfTgVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfTgVec;
    typedef struct SfTgFrame {
        uint8_t pad00[20];
        int32_t x;
        int32_t y;
        int32_t z;
    } SfTgFrame;
    typedef struct SfTgAnim {
        uint8_t pad00[10];
        uint8_t flags;
        uint8_t pad0b;
        SfTgFrame *frame;
    } SfTgAnim;
    typedef struct SfTgMove {
        SfTgVec pos;
        uint8_t pad010[16];
        SfTgVec vel;
        uint8_t pad030[112];
        int32_t spin[3];
        uint8_t pad0ac[85];
        uint8_t airborne;
        uint8_t pad102[6];
        uint8_t grounded;
        uint8_t pad109[139];
        uint32_t flags;
    } SfTgMove;
    typedef struct SfTgHealth {
        uint8_t pad00[8];
        int16_t health;
    } SfTgHealth;
    typedef struct SfTgObj {
        uint8_t flags;
        uint8_t pad01;
        int16_t id;
        int32_t level;
        SfTgAnim *anim;
        SfTgMove *move;
        uint8_t pad10[8];
        SfTgHealth *health;
        uint8_t pad1c[4];
        uint8_t mark;
        uint8_t pad21[2];
        uint8_t flags23;
    } SfTgObj;
    typedef struct SfTgInfo {
        int32_t type;
        uint8_t pad04[44];
        int16_t refId;
        uint8_t pad32[2];
        SfTgObj *runtime;
        uint8_t pad38[20];
    } SfTgInfo;
    typedef struct SfTgModel {
        int16_t kind;
        uint8_t pad02[18];
    } SfTgModel;
    typedef struct SfTgMsg {
        uint16_t id;
        uint16_t priority;
        int32_t from;
        int32_t to;
    } SfTgMsg;
#ifdef SF_PS1_MATCHING
    extern SfTgInfo *sfTgInfos __asm__("gameObjectsInfo");
    extern SfTgModel *sfTgModels __asm__("gameObjectsModelInfo");
    extern int32_t sfTgPlayer __asm__("gPlayerOffset");
    extern SfTgObj *sfTgPlayerObj __asm__("gObjPlayer");
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern SfLevelModelRecord20 *gameObjectsModelInfo;
#define sfTgInfos ((SfTgInfo *)(void *)gameObjectsInfo)
#define sfTgModels ((SfTgModel *)(void *)gameObjectsModelInfo)
#define sfTgPlayer gPlayerOffset
#define sfTgPlayerObj ((SfTgObj *)(void *)gObjPlayer)
#endif
    extern uint32_t gExeTick;
    extern uint8_t gPlayerOnFireFlag;
    extern uint8_t SfByte_80116B70;
    extern SfTgVec gExploDir;
    extern void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
    extern void ParticleExplosion(int32_t shooter, SfTgVec *pos, SfTgVec *dir, int32_t size, int32_t flags);
    extern int32_t MovementRemoveGobj(uint8_t *gobj);
    extern void SysSoundGetSongVolPan(int32_t a, int32_t b, void *gobj, int16_t *vol, int16_t *pan);
    extern void sub_8006C0E8(int32_t a, int32_t b, int16_t vol, int16_t pan);
    extern void EGSGeometry_GetFuzzyXZDistancePoint2Point(SfTgVec *a, SfTgVec *b, int32_t *dist);
    extern uint8_t *ObjectMatchToRefID(int16_t refID, int16_t type);
    extern void sub_8002E230(SfTgObj *obj);
    extern void sub_8002E344(SfTgObj *obj);
    extern void sub_8002EAF8(SfTgObj *obj);
    extern int32_t CobjAddBulletCollisionBoxGobj(void *gobj, uint8_t kind, int32_t box, uint8_t enabled);
    extern int32_t CobjRemoveBulletCollisionBoxGobj(void *gobj);
    extern void sub_8006A330(SfTgObj *player, SfTgObj *obj, int32_t kind);
    extern void sub_8002DE00(void *obj, int32_t from);
    extern void sub_8002DEB8(SfTgObj *obj, int32_t type, int32_t from, uint8_t *intact);
    extern void sub_8002E6F4(SfTgObj *obj, int32_t type, int32_t from);
    extern void sub_8002E55C(SfTgObj *obj, int32_t type);
    extern void SfOvlEntry_801468D8(SfTgObj *obj);
    extern void SfOvlEntry_80146958(SfTgObj *obj, int32_t from);
    extern void SfOvlEntry_80150C64(SfTgObj *obj, int32_t type);
    extern int32_t DamageGOBJHierarchy(int16_t id, int16_t from);
    extern int32_t ObjectRemoveAndIgnoreBulletHoles(void *obj);
#define SF_TG_MSG ((SfTgMsg *)(void *)message)
    SfTgVec pos;
    SfTgVec at;
    SfTgVec hit;
    int16_t vol;
    int16_t pan;
    int32_t dist;
    uint8_t intact;
    SfTgObj *obj = sfTgInfos[SF_TG_MSG->to].runtime;
    int16_t type = obj->id == 666 ? 666 : sfTgModels[sfTgInfos[obj->id].type].kind;
    uint8_t done;
    SfTgObj *ref;
    SfTgObj *other;
    SfTgMove *move;
    int32_t speed;
    int16_t rid;

    switch (SF_TG_MSG->id) {
    case 10:
        if (obj->move != 0 && (obj->flags & 8)) {
            done = 0;
            if (type == 61 || type == 102) {
                if ((gExeTick & 3) == (obj->id & 3)) {
                    at.x = obj->anim->frame->x;
                    at.y = obj->anim->frame->y;
                    at.z = obj->anim->frame->z;
                    at.y = -at.y;
                    ParticleExplosion(-1, &at, &gExploDir, 2048, 0);
                }
                pos = obj->move->vel;
                if (pos.y <= 0) {
                    hit.x = obj->anim->frame->x;
                    hit.y = obj->anim->frame->y;
                    hit.z = obj->anim->frame->z;
                    hit.y = -hit.y;
                    ParticleExplosion(-1, &hit, &gExploDir, 4096, 0);
                    done = 1;
                    MovementRemoveGobj((uint8_t *)obj);
                    obj->flags23 |= 2;
                    obj->flags &= ~8;
                }
            } else if (type == 44) {
                pos.x = obj->anim->frame->x;
                pos.y = obj->anim->frame->y;
                pos.z = obj->anim->frame->z;
                pos.y = -pos.y;
                if ((gExeTick & 3) == (obj->id & 3))
                    ParticleExplosion(-1, &pos, &gExploDir, 4096, 0);
                move = obj->move;
                if (move->flags & 4) {
                    speed = move->vel.y;
                    SysSoundGetSongVolPan(0, 1, obj, &vol, &pan);
                    vol = (vol * (speed >> 9)) >> 7;
                    sub_8006C0E8(0, 1, vol, pan);
                }
                if (SfByte_80116B70) {
                    at = sfTgPlayerObj->move->pos;
                    EGSGeometry_GetFuzzyXZDistancePoint2Point(&pos, &at, &dist);
                    if ((uint32_t)dist < 256 && sfTgPlayerObj->health->health > 0 && !gPlayerOnFireFlag)
                        SysPostMessage(13, 4, 666, sfTgPlayer, 0, 0, 0, 0);
                }
                if (sfTgtHasSettled((uint8_t *)obj->move)) {
                    ref = (SfTgObj *)ObjectMatchToRefID(obj->id, 56);
                    obj->flags &= ~8;
                    obj->mark |= 0x80;
                    ref->mark |= 0x80;
                    rid = sfTgInfos[obj->id].refId;
                    if (rid != -1) {
                        other = sfTgInfos[rid].runtime;
                        other->mark |= 0x80;
                    } else {
                        other = 0;
                    }
                    MovementRemoveGobj((uint8_t *)obj);
                    obj->flags &= ~8;
                    sub_8002E230(obj);
                    sub_8002EAF8(obj);
                    done = 1;
                    if (ref->id != obj->id)
                        sub_8002EAF8(ref);
                    if (other != 0)
                        sub_8002EAF8(other);
                }
            }
            if (!done)
                SysPostMessage(10, 4, obj->id, obj->id, 0, 0, 0, 0);
        }
        break;
    case 6:
        obj->flags |= 0x40;
        if ((*(uint32_t *)obj & 0x88) == 0x80 && type == 44) {
            sub_8002E230(obj);
            SysPostMessage(10, 4, obj->id, obj->id, 0, 0, 0, 0);
        }
        CobjAddBulletCollisionBoxGobj(obj, 1, 0, 0);
        CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)(void *)obj, 1, 0, 1, type == 44);
        break;
    case 5:
        obj->flags &= ~0x40;
        if ((*(uint32_t *)obj & 0x88) == 0x80 && type == 44)
            sub_8002E344(obj);
        CobjRemoveBulletCollisionBoxGobj(obj);
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)(void *)obj);
        break;
    case 26:
        if ((obj->flags & 8) && type == 44 && SfByte_80116B70) {
            SfByte_80116B70 = 0;
            if (gPlayerOnFireFlag)
                gPlayerOnFireFlag = 2;
            sub_8006A330(sfTgPlayerObj, obj, 17);
        }
        break;
    case 13:
        if (obj->health->health <= 0) {
            if (!(obj->flags & 0x80)) {
                intact = 1;
                obj->flags |= 0x80;
                if (type == 69) {
                    intact = 0;
                    sub_8002DE00(obj, SF_TG_MSG->from);
                } else if (type == 33 || type == 102 || type == 103 || type == 61) {
                    sub_8002DEB8(obj, type, SF_TG_MSG->from, &intact);
                } else if (type == 44 || type == 56) {
                    intact = 0;
                    sub_8002E6F4(obj, type, SF_TG_MSG->from);
                } else {
                    if (type == 66) {
                        rid = sfTgInfos[obj->id].refId;
                        sfTgInfos[rid].runtime->health->health = 1;
                        SysPostMessage(13, 4, obj->id, rid, 0, 0, 0, 0);
                        SfOvlEntry_801468D8(obj);
                    }
                    DamageGOBJHierarchy(obj->id, SF_TG_MSG->from);
                }
                if (intact) {
                    if (!(obj->anim->flags & 8)) {
                        obj->flags23 |= 2;
                        ObjectRemoveAndIgnoreBulletHoles(obj);
                    } else {
                        EGSAnimShowDetailDef((SfAnimDetail *)(void *)obj->anim);
                    }
                }
            }
        } else {
            if (type == 44 || type == 56)
                sub_8002E55C(obj, type);
            else if (type != 33 && !(type == 102 || type == 103))
                DamageGOBJHierarchy(obj->id, SF_TG_MSG->from);
            if (type == 66 && obj->health->health != 32767)
                SfOvlEntry_80146958(obj, SF_TG_MSG->from);
        }
        break;
    case 42:
        if (obj->health->health <= 0) {
            obj->flags |= 0x80;
            if (!(obj->anim->flags & 8)) {
                obj->flags23 |= 2;
                ObjectRemoveAndIgnoreBulletHoles(obj);
            } else {
                EGSAnimShowDetailDef((SfAnimDetail *)(void *)obj->anim);
            }
        }
        break;
    case 2:
        SfOvlEntry_80150C64(obj, type);
        break;
    }
#undef SF_TG_MSG
}
#ifndef SF_PS1_MATCHING
#undef sfTgInfos
#undef sfTgModels
#undef sfTgPlayer
#undef sfTgPlayerObj
#endif

void CheckStreamRequests(int32_t wait);

/* 0x800823B0: StreamRequest (prototype MAP name). Queues a CD stream read: ignores a duplicate (same sector and owner) already on the run or pause list, takes a free slot of the 30-entry request table, fills it and appends it to the active list, asserting (stream.c line 108) when the table is full; immediate requests are serviced at once. Older callers declare a pointer return; they live in other files and are unaffected. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
uint32_t StreamRequest(uint32_t sector, uint32_t length, uint32_t buffer, uint8_t immediate, uint32_t callback, uint32_t owner)
{
#ifdef SF_PS1_MATCHING
#define SF_SR_U(x) (x)
#else
#define SF_SR_U(x) (uintptr_t)(x)
#endif
    typedef struct {
        uint32_t sector;
        uint32_t length;
        uint32_t buffer;
        uint8_t immediate;
        uint32_t callback;
        uint32_t progress;
        uint32_t owner;
        uint32_t free;
        uint32_t extra;
    } SfStreamRequest36;
    typedef struct { uint32_t value; uint32_t prev; uint32_t next; } SfStreamNode;
    extern SfStreamRequest36 SfStreamRequests[30];
    extern const char SfStreamSourceFile[];
    SfStreamNode *node;
    SfStreamNode *last;
    SfStreamRequest36 *request;
    SfStreamRequest36 *entry;
    int32_t i;

    node = (SfStreamNode *)SF_SR_U(sf_stream_system_state[0] != 0 ? sf_stream_pause : sf_stream_run);
    last = 0;
    for (; node != 0; node = (SfStreamNode *)SF_SR_U(last->next)) {
        request = (SfStreamRequest36 *)SF_SR_U(node->value);
        last = node;
        if (request->sector == sector && request->owner == owner)
            return 0;
    }
    entry = 0;
    for (i = 0; i < 30; i++) {
        if (SfStreamRequests[i].free != 0) {
            entry = &SfStreamRequests[i];
            entry->sector = sector;
            entry->length = length;
            entry->buffer = buffer;
            entry->owner = owner;
            entry->callback = callback;
            entry->progress = 0;
            entry->free = 0;
            entry->immediate = immediate;
            break;
        }
    }
    if (entry == 0)
        sf_ui_assert(1, 0, SfStreamSourceFile, 108);
    if (sf_stream_system_state[0] == 0)
        EGSListAddToEnd(sf_stream_run_address, (uint32_t)SF_SR_U(last), (uint32_t)SF_SR_U(entry));
    else
        EGSListAddToEnd(sf_stream_pause_address, (uint32_t)SF_SR_U(last), (uint32_t)SF_SR_U(entry));
    if (entry->immediate)
        CheckStreamRequests(0);
    return (uint32_t)SF_SR_U(entry);
#undef SF_SR_U
}

/* 0x800DF6EC: EGSFileStreamPause (prototype MAP name). Stops the periodic stream-ready and end-of-stream counter
 * callbacks, clears the streaming flag, runs and clears the end-of-stream callback, then issues CdlPause (1) or
 * CdlSetloc-style command 14 with param[0] = 0x80 up to ten times; on failure reports stream error 37 through
 * sub_800DF43C and returns 37, else stores three bytes of its never-written local `loc` into the stream file's
 * position bytes 12..14 (retail reads uninitialised stack here), clears the stream file and returns 0.
 * PS1-only: the host keeps the counting stub in tools/host_compat/main_b_calls.c (host contract: returns 0), so no
 * host compiler ever sees the uninitialised read. Exact body first found by main-b (resume 2026-12-03). */
#ifdef SF_PS1_MATCHING
int32_t EGSFileStreamPause(int32_t pause)
{
    uint8_t loc[8];
    uint8_t param[8];
    int ok = 0;
    int i;
    uint8_t cmd;
    uint8_t *arg;

    param[0] = 0x80;
    if (!gIsStreamingFlag)
        return 0;
    if (gCheckStreamReadyCallbackID)
        EGSDeviceCounterUnsetPeriodicCallback((int32_t *)gCheckStreamReadyCallbackID);
    gCheckStreamReadyCallbackID = 0;
    if (gCheckEndOfStreamCallbackID)
        EGSDeviceCounterUnsetPeriodicCallback((int32_t *)gCheckEndOfStreamCallbackID);
    gCheckEndOfStreamCallbackID = 0;
    if (!gIsStreamingFlag)
        return 0;
    gIsStreamingFlag = 0;
    if (gEndOfStreamCallback)
        ((void (*)(void))gEndOfStreamCallback)();
    gEndOfStreamCallback = 0;
    i = 0;
    while (ok == 0) {
        if (++i > 10)
            break;
        if ((uint8_t)pause == 1u) {
            cmd = 9;
            arg = 0;
        } else {
            cmd = 14;
            arg = param;
        }
        ok = CdControl(cmd, arg, 0);
    }
    if (!ok) {
        sub_800DF43C(37);
        return 37;
    }
    ((uint8_t *)gStreamFilePointer)[12] = loc[0];
    ((uint8_t *)gStreamFilePointer)[13] = loc[1];
    ((uint8_t *)gStreamFilePointer)[14] = loc[2];
    gStreamFilePointer = 0;
    return 0;
}
#endif
