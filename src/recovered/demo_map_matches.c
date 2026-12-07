#include "sf/recovered.h"

/* Retail MAIN routines named from the SCUS-94362 demo SIPHON.MAP
   (sha256 a53e94afceadd6550cbad22605889bcebd757f0d6cddb5997599d3535799853c) and the
   Nov 1998 prototype SIPHON.MAP where address order, size and body agree; the
   names are naming evidence only. Bodies are reconstructed independently from the
   US retail executable and verified byte-exact against it. PS1-only: host builds
   keep their existing stand-ins (tools/host_compat). */

/* 0x80085E04: TextAddPersistentString (prototype MAP name; counterpart 0x80084D4C). Adds a persistent string to text window 0 (no timeout) through sub_8008507C, then refreshes the text state (sub_800834D8), links the string record into the persistent multi-list at SfWord_801160D8 and clears bit 7 of its flag byte. Returns the string id, or 0xFFFF when no sprite set is given or the add fails. The demo SIPHON.MAP aligns this slot with TextStatusMessage, but the body is the prototype TextAddPersistentString; the name follows the body. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint16_t TextAddPersistentString(char *str, void *sprites, int16_t x, int16_t y)
{
    extern uint32_t sub_8008507C(int32_t window, char *str, int32_t ticks, void *sprites, int16_t *x, int16_t *y);
    extern void sub_800834D8(void);
    extern uint32_t SfWord_801160D8[];
    uint16_t id;

    if (sprites == NULL)
        return 0xFFFF;
    id = sub_8008507C(0, str, -1, sprites, &x, &y);
    if (id != 0xFFFF) {
        sub_800834D8();
        sf_multi_list_add(SfWord_801160D8, (SfMultiRecord44 *)SfTextLookupStringHandle(id));
        ((uint8_t *)SfTextLookupStringHandle(id))[20] &= 0x7F;
    }
    return id;
}
#endif

/* 0x80085794: iTextGetWindowOffsets (prototype MAP name; counterpart 0x80084624). Sums the line heights of the window's strings, scales by 8 (6 for small-font windows, flag 0x10), subtracts the window's signed y adjustment, negates for the bottom window (SfTextWindows + 120) and returns the window x and the resulting y. int16 locals reproduce the original halfword arithmetic. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void iTextGetWindowOffsets(void *window, int16_t *x, int16_t *y)
{
    typedef struct { uint8_t pad[19]; uint8_t lineHeight; } SfTwString;
    typedef struct SfTwNode { SfTwString *data; uint32_t pad; struct SfTwNode *next; } SfTwNode;
    typedef struct { uint32_t flags; uint8_t pad4[3]; int8_t yAdjust; uint16_t x; uint16_t y; uint32_t pad12; SfTwNode *strings; } SfTwWindow;
    extern uint8_t SfTextWindows[];
    SfTwWindow *w = window;
    SfTwNode *node;
    int16_t lines = 0;
    int16_t scale;

    for (node = w->strings; node != NULL; node = node->next)
        lines += node->data->lineHeight;
    scale = 8;
    if (w != NULL && (w->flags & 0x10))
        scale = 6;
    lines *= scale;
    lines -= w->yAdjust;
    if (w == (SfTwWindow *)(SfTextWindows + 120))
        lines = -lines;
    lines += w->y;
    *y = lines;
    *x = w->x;
}
#endif

/* 0x8005FBCC: NPCDeactivateGenerated (prototype MAP name; counterpart 0x80060920). Deactivates a generated NPC's game object when it has a live model: passes the main camera display and, in sniper mode with weapon 12, 13 or 18 selected, the sniper camera display to GSDeactivateGameObject. Returns 1 when the object was deactivated. The existing retail binding sub_8005FBCC is kept as a caller alias. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t NPCDeactivateGenerated(uint8_t *obj)
{
    extern int32_t gCurrentWeapon[];
    extern void GSDeactivateGameObject(uint8_t *object, SfAddress display, SfAddress sniperDisplay);
    SfAddress display;
    SfAddress sniperDisplay;
    int32_t deactivated = 0;

    CameraGetDisplay(gCamera, &display);
    if (**(uint32_t **)(obj + 8) != 0) {
        sniperDisplay = 0;
        if (gSniperMode && (gCurrentWeapon[0] == 12 || gCurrentWeapon[0] == 13 || gCurrentWeapon[0] == 18))
            CameraGetDisplay((const SfCamera *)&gSniperCam, &sniperDisplay);
        GSDeactivateGameObject(obj, display, sniperDisplay);
        deactivated = 1;
    }
    return deactivated;
}
#endif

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

/* 0x800501F8: ParticleIsNPCOnFire (demo SIPHON.MAP name; not in the prototype MAP, so the name rests on demo address-order alignment only). Returns 1 when the character's fire particle group (ParticleFindGroup with id | 0x4000) exists and its middle 16 flag bits are in 1..0xFF00, otherwise 0. The existing retail binding sub_800501F8 is kept as a caller alias. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t ParticleIsNPCOnFire(int32_t id)
{
    extern void *ParticleFindGroup(int32_t id);
    int32_t onFire = 0;
    int32_t *fire = (int32_t *)ParticleFindGroup((int16_t)(id | 0x4000));

    if (fire != 0) {
        int32_t v = *fire & 0xFFFF00;
        if (v > 0 && v <= 0xFF00)
            onFire = 1;
    }
    return onFire;
}
#endif

/* 0x800588A8: NPCSurrender (demo SIPHON.MAP name; not in the prototype MAP, so the name rests on demo address-order alignment only). For a living NPC (animation health above 0) that has not surrendered yet (NPC flag 0x400000): requests action 86, and when its object record holds a weapon (byte 36 set or weapon kind 0x1000/0x2000) drops it (WeaponDrop mode 1), requests action 37 and clears NPC byte 65; then sets the surrendered flag. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCSurrender(uint8_t *gobj)
{
    extern void CASRequestAction(int32_t id, int32_t action);
    extern void WeaponDrop(void *weapon, int32_t mode);
    uint8_t *npc = *(uint8_t **)(gobj + 28);

    if (*(int16_t *)(*(uint8_t **)(gobj + 24) + 8) > 0 && !(*(uint32_t *)(npc + 32) & 0x400000)) {
        uint8_t *info;
        uint32_t kind;

        CASRequestAction(*(int16_t *)(gobj + 2), 86);
        info = (uint8_t *)((uintptr_t)(*(int16_t *)(gobj + 2) * 76) + (uintptr_t)gameObjectsInfo);
        if (info[36] != 0 || (kind = *(uint32_t *)(info + 36) & 0x3000) == 0x1000 || kind == 0x2000) {
            WeaponDrop(gobj, 1);
            CASRequestAction(*(int16_t *)(gobj + 2), 37);
            npc[65] = 0;
        }
        *(uint32_t *)(npc + 32) |= 0x400000;
    }
}
#endif

/* 0x80024190: iPlayerFlashlightChangeState (demo SIPHON.MAP name; not in the prototype MAP, so the name rests on demo address-order alignment only). Turns the player's flashlight on (EGSDisplayFlashlightOn, its point source SfPlayerFlashlightPointSource and the gun-flash glow, called with two arguments as in retail) or off (the matching off calls, clearing flag 0x10 of the player animation and EndFlash), then calls sub_8008C720 and the optional flashlight-change callback in SfWord_8011694C. The existing retail binding sub_80024190 is kept as a caller alias. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void iPlayerFlashlightChangeState(uint8_t on)
{
    extern int32_t gPlayerFlashlight;
    extern uint8_t SfPlayerFlashlightPointSource[];
    extern int32_t EGSDisplayFlashlightOff(uint32_t *light);
    extern void sub_8008C720(void);
    extern void sfFlashlightGunFlash(void *owner, int32_t kind) __asm__("EGSAnimGunFlash");
    extern void (*SfWord_8011694C)(int32_t on);

    if (on) {
        EGSDisplayFlashlightOn((uint32_t *)&gPlayerFlashlight);
        EGSDisplayPointSourceOn((uint32_t)(uintptr_t)SfPlayerFlashlightPointSource);
        sfFlashlightGunFlash(*(void **)(gObjPlayer + 8), 666);
    } else {
        EGSDisplayFlashlightOff((uint32_t *)&gPlayerFlashlight);
        EGSDisplayPointSourceOff((uint32_t)(uintptr_t)SfPlayerFlashlightPointSource);
        (*(uint8_t **)(gObjPlayer + 8))[10] &= ~0x10;
        EndFlash(*(int32_t *)(gObjPlayer + 8));
    }
    sub_8008C720();
    if (SfWord_8011694C)
        SfWord_8011694C(on);
}
#endif

/* 0x800C964C: EGSDisplaySubdividePolys (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). When stream flag bit 0 is set, redirects GsOUT_PACKET_P to the subdivision packet buffer for the current display buffer (SfOverlayLoadBase or SfSubdividePacketsB, end at +18224) and runs iSubdivideLoop(1) only, restoring the packet pointer afterwards; otherwise runs iSubdivideLoop(1) and iSubdivideLoop(0). Reports an overflow through sprintf(gErrorString, SfSubdividePacketTag) when SfWord_8011649C is set. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void EGSDisplaySubdividePolys(void)
{
    extern uint8_t sfSubdivideStreamFlags __asm__("SfStreamFlags");
    extern int16_t SfDisplayBufferIndex;
    extern uint8_t *GsOUT_PACKET_P;
    extern uint8_t *SfWord_801164A0;
    extern int32_t SfWord_8011649C;
    extern char gErrorString[];
    extern char SfSubdividePacketTag[];
    extern uint8_t SfOverlayLoadBase[];
    extern uint8_t SfSubdividePacketsB[];
    extern uint16_t iSubdivideLoop(uint8_t pass);
    uint8_t split = sfSubdivideStreamFlags & 1;
    uint8_t *saved = GsOUT_PACKET_P;

    if (split) {
        uint8_t *buf = SfOverlayLoadBase;

        if (SfDisplayBufferIndex == 0)
            buf = SfSubdividePacketsB;
        GsOUT_PACKET_P = buf;
        SfWord_801164A0 = buf + 18224;
    }
    iSubdivideLoop(1);
    if (!split)
        iSubdivideLoop(0);
    else
        GsOUT_PACKET_P = saved;
    if (SfWord_8011649C)
        sprintf(gErrorString, SfSubdividePacketTag);
}
#endif

/* 0x800D86E4: EmergencyPrintNum (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Crash-screen hex printer: formats the value with SfEmergencyHexFormat, then for each requested digit sets the sprite's u/v from the digit or letter texture-coordinate table (two bytes per glyph), draws it with DrawPrim/DrawSync and advances x by 8. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void EmergencyPrintNum(uint8_t *sprite, uint32_t n, int32_t digits)
{
    typedef struct {
        uint8_t tag[8];
        int16_t x;
        int16_t y;
        uint8_t u;
        uint8_t v;
    } SfEmergencySprite;
    extern uint8_t SfEmergencyDigitUV[20];
    extern uint8_t SfEmergencyLetterUV[12];
    extern char SfEmergencyHexFormat[];
    extern void DrawPrim(void *prim);
    extern int sprintf(char *out, const char *format, ...);
    uint8_t buf[16];
    int32_t i;
    int32_t j;
    uint8_t c;

    sprintf((char *)buf, SfEmergencyHexFormat, n);
    for (i = 0; i < digits; i++) {
        c = buf[i];
        if (c >= '0' && c <= '9') {
            j = (c - '0') * 2;
            sprite[12] = SfEmergencyDigitUV[j];
            sprite[13] = SfEmergencyDigitUV[j + 1];
        } else {
            j = (c - 'A') * 2;
            sprite[12] = SfEmergencyLetterUV[j];
            sprite[13] = SfEmergencyLetterUV[j + 1];
        }
        DrawPrim(sprite);
        DrawSync(0);
        *(int16_t *)(sprite + 8) += 8;
    }
}
#endif

/* 0x800D87E0: ServiceCallbacks (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). VSync service routine. Retail replaces the prototype hang screen with an EGSDeviceProtectedCall watchdog: once the armed start tick is more than one tick old it runs the optional timeout hook, marks the call fired and redirects the interrupted thread (BIOS context at 0x110) to EGSDeviceProtectReturn with the saved ra. Then advances the system tick when enabled and services the countdown list under sf_counter_lock, calling each entry's routine when its count reaches 1 and reloading the count. The address-only label sf_clock_service_address is kept as an alias. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void ServiceCallbacks(void)
{
    typedef struct SfCounter {
        void (*fn)(void);
        int32_t period;
        int32_t count;
        struct SfCounter *next;
    } SfCounter;
    extern uint32_t SfProtectStartTick;
    extern uint32_t SfProtectSavedRa;
    extern void (*SfProtectTimeoutHook)(void);
    extern uint8_t SfProtectFired;
    extern uint8_t SfSystemTickEnable;
    extern uint32_t sfSystemTick __asm__("sf_clock_opaque_word0");
    extern void EGSDeviceProtectReturn(void);
    uint32_t *tc = *(uint32_t **)0x110;
    SfCounter *cb;
    SfCounter *next;
    uint32_t start = SfProtectStartTick;

    lastCounterTick++;
    if (start != 0 && !SfProtectFired && start + 1 < (uint32_t)lastCounterTick) {
        if (SfProtectTimeoutHook)
            SfProtectTimeoutHook();
        SfProtectFired = 1;
        tc[34] = (uint32_t)EGSDeviceProtectReturn;
        tc[33] = SfProtectSavedRa;
    }
    if (SfSystemTickEnable == 1)
        sfSystemTick++;
    cb = sf_counter_list;
    if (cb != NULL && sf_counter_lock != 1) {
        sf_counter_lock = 1;
        do {
            next = cb->next;
            if (cb->count == 1) {
                cb->count = cb->period;
                cb->fn();
            } else {
                cb->count--;
            }
            cb = next;
        } while (cb != NULL);
        sf_counter_lock = 0;
    }
}
#endif
