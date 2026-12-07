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

/* 0x80086050: sub_80086050 (generic name). Walks a linked list of on-screen text strings; for each string copies every character's r/g/b from the preceding character and clamps the string's timer to gSystemTick. The demo-order alignment places TextRemoveString here, but the body does not remove anything, so the generic name is kept. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_80086050(void *list)
{
    typedef struct {
        uint8_t pad[20];
        uint8_t r, g, b;
        uint8_t pad2[21];
    } SfTextChar;
    typedef struct SfTextString {
        SfTextChar *chars;
        int32_t unk4;
        uint32_t timer;
        uint16_t length;
        uint8_t pad[10];
        struct SfTextString *next;
    } SfTextString;
    extern uint32_t gSystemTick;
    SfTextString *s;
    int32_t i;

    for (s = list; s != NULL; s = s->next) {
        for (i = 1; i < s->length; i++) {
            s->chars[i].r = s->chars[i - 1].r;
            s->chars[i].g = s->chars[i - 1].g;
            s->chars[i].b = s->chars[i - 1].b;
        }
        if (s->timer > gSystemTick)
            s->timer = gSystemTick;
    }
}
#endif

/* 0x80039A28: SpriteRecenterMulti (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Sums each member sprite's EGSTextureGetSpriteXY position relative to sf_multi_origin into the multi-sprite x/y, then divides both by the member count. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SpriteRecenterMulti(SfSpriteMulti *multi)
{
    SfMultiRecord44 *sprites;
    SfMultiXY position;
    int32_t i;

    for (i = 0; i < multi->count; i++) {
        sprites = (SfMultiRecord44 *)(uintptr_t)multi->sprites;
        EGSTextureGetSpriteXY(&sprites[i], &position);
        multi->x += position.x - sf_multi_origin.x;
        multi->y += position.y - sf_multi_origin.y;
    }
    multi->x /= multi->count;
    multi->y /= multi->count;
}
#endif

/* 0x8004D134: ParticleTaserGetDestination (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Taser destination: with a live target model, copies the current frame position (selected by taserTargetBone) and negates y, lowering it by 8 unless sniper mode (SfTaserSniperMode) is on; otherwise uses SniperGetTarget in sniper mode or the camera vector. Retail tests the target before the sniper flag, unlike the prototype. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void ParticleTaserGetDestination(uint8_t *target, int32_t *out)
{
    typedef struct SfTaserVec { int32_t v[4]; } SfTaserVec;
    extern uint8_t *SfTaserShooter;
    extern uint8_t taserTargetBone;
    extern uint8_t SfTaserSniperMode;
    extern SfTaserVec *SniperGetTargetVec(int16_t *) __asm__("SniperGetTarget");
    int16_t tmp[4];
    uint32_t idx;

    if (target != NULL && *(uint8_t **)(target + 8) != NULL
        && *(uint8_t ***)(*(uint8_t **)(target + 8) + 24) != NULL) {
        idx = taserTargetBone;
        out[0] = *(int32_t *)((*(uint8_t ***)(*(uint8_t **)(target + 8) + 24))[idx] + 20);
        out[1] = *(int32_t *)((*(uint8_t ***)(*(uint8_t **)(target + 8) + 24))[idx] + 24);
        out[2] = *(int32_t *)((*(uint8_t ***)(*(uint8_t **)(target + 8) + 24))[idx] + 28);
        out[1] = -out[1];
        if (!SfTaserSniperMode) {
            out[1] -= 8;
        }
    } else if (SfTaserSniperMode) {
        *(SfTaserVec *)out = *SniperGetTargetVec(tmp);
    } else {
        *(SfTaserVec *)out = *(SfTaserVec *)(*(uint8_t **)(SfTaserShooter + 20) + 116);
    }
}
#endif

/* 0x8005EC90: NPCGenDispatch (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Generator object message handler: records the first generated id, then (when generatorInfo is set) resets the object record's path, model and 32-byte template block, creates the object through the INIT overlay entry with iAnimationArray, asserts its anim, allocates the 88-byte NPC block, initialises the CAS state and clears the enabled-NPC count. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCGenDispatch(uint8_t *msg)
{
    typedef struct SfNpcGenBlock { int32_t w[8]; } SfNpcGenBlock;
    extern uint8_t *sfGenInfo __asm__("generatorInfo");
    typedef struct SfNpcGenRecord {
        int32_t model;
        SfNpcGenBlock block;
        int32_t opaque24[2];
        int32_t path;
        int32_t opaque30;
        uint8_t *runtime;
        int32_t opaque38[5];
    } SfNpcGenRecord;
    extern SfNpcGenRecord *sfObjInfo __asm__("gameObjectsInfo");
    extern int16_t SfHalf_801168C4;
    extern int32_t sfNpcEnabled __asm__("sf_npc_enabled_count");
    extern SfNpcGenBlock SfNpcGenTemplate;
    extern char SfNpcSourceFile[];
    extern void SfOvlEntry_8014C94C(int16_t id, void *anims);
    extern uint8_t iAnimationArray[];
    int32_t id = *(int32_t *)(msg + 8);
    uint8_t *obj;
    uint8_t *npc;

    if (SfHalf_801168C4 < 0) {
        SfHalf_801168C4 = id;
    }
    if (sfGenInfo != NULL) {
        sfObjInfo[id].path = 0;
        sfObjInfo[id].model = **(uint8_t **)(sfGenInfo + 12);
        sfObjInfo[id].block = SfNpcGenTemplate;
        SfOvlEntry_8014C94C(id, iAnimationArray);
        obj = sfObjInfo[id].runtime;
        if (*(int32_t *)(obj + 8) == 0) {
            EGSDebugAssert(1, 0, SfNpcSourceFile, 4443);
        }
        npc = EGSMemMalloc(88);
        if (npc == NULL) {
            EGSDebugAssert(1, 0, SfNpcSourceFile, 4445);
        }
        obj[33] = 0;
        *(uint8_t **)(obj + 28) = npc;
        obj[32] |= 0x40;
        PlayerCASInit(obj, 0);
        *(int32_t *)(npc + 32) = 32;
    }
    sfNpcEnabled = 0;
}
#endif

/* 0x80024C8C: PlayerEdgeGrabWithLeftHand (demo SIPHON.MAP name; not in the prototype MAP, so the name rests on demo address-order alignment only). Puts a live player gobj with an active collision block into edge-grab mode with the left-hand probe. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void PlayerEdgeGrabWithLeftHand(uint8_t *gobj)
{
    typedef struct SfEdgeGrabProbe { int32_t w[27]; } SfEdgeGrabProbe;
    extern void CollisionGobjSetModeEdgeGrab(uint8_t *gobj, SfEdgeGrabProbe *probe);
    extern SfEdgeGrabProbe SfEdgeGrabLeftHandProbe;
    uint8_t *move;

    if (gobj != NULL) {
        move = *(uint8_t **)(gobj + 12);
        if (move != NULL && *(int32_t *)(move + 416) != 0) {
            CollisionGobjSetModeEdgeGrab(gobj, &SfEdgeGrabLeftHandProbe);
        }
    }
}
#endif

/* 0x80024CD8: PlayerEdgeGrabCASAnimCB (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). CAS animation callback for edge grabs: picks the per-frame edge-grab probe table for the current action (0x19-0x1F, 0x5E) and applies it; the 0x1D/0x1E climb actions also play song 36 on the first frame. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void PlayerEdgeGrabCASAnimCB(int16_t id, int32_t action, int32_t frame)
{
    typedef struct SfEdgeGrabProbe { int32_t w[27]; } SfEdgeGrabProbe;
    typedef struct SfEdgeGrabRecord {
        int32_t opaque00[13];
        uint8_t *runtime;
        int32_t opaque38[5];
    } SfEdgeGrabRecord;
    extern SfEdgeGrabRecord *sfEdgeObjInfo __asm__("gameObjectsInfo");
    extern void CollisionGobjSetModeEdgeGrab(uint8_t *gobj, SfEdgeGrabProbe *probe);
    extern void SysPlaySong(int32_t song, int32_t channel, void *gobj, int32_t second);
    extern SfEdgeGrabProbe SfEdgeGrabProbes19[];
    extern SfEdgeGrabProbe SfEdgeGrabProbes1A[];
    extern SfEdgeGrabProbe SfEdgeGrabProbes1B[];
    extern SfEdgeGrabProbe SfEdgeGrabProbes1C[];
    extern SfEdgeGrabProbe SfEdgeGrabProbes1D[];
    extern SfEdgeGrabProbe SfEdgeGrabProbes1E[];
    uint8_t *gobj = sfEdgeObjInfo[id].runtime;

    switch (action) {
    case 0x19:
        CollisionGobjSetModeEdgeGrab(gobj, &SfEdgeGrabProbes19[frame]);
        break;
    case 0x1A:
        CollisionGobjSetModeEdgeGrab(gobj, &SfEdgeGrabProbes1A[frame]);
        break;
    case 0x1B:
    case 0x5E:
        CollisionGobjSetModeEdgeGrab(gobj, &SfEdgeGrabProbes1B[frame]);
        break;
    case 0x1D:
        if (*(*(uint8_t **)(gobj + 16) + 8) == 8) {
            SysPlaySong(0, 36, gobj, 0);
            CollisionGobjSetModeEdgeGrab(gobj, &SfEdgeGrabProbes1D[frame]);
        }
        break;
    case 0x1E:
        if (*(*(uint8_t **)(gobj + 16) + 8) == 8) {
            SysPlaySong(0, 36, gobj, 0);
            CollisionGobjSetModeEdgeGrab(gobj, &SfEdgeGrabProbes1E[frame]);
        }
        break;
    case 0x1C:
    case 0x1F:
        CollisionGobjSetModeEdgeGrab(gobj, &SfEdgeGrabProbes1C[frame]);
        break;
    }
}
#endif

/* 0x80015CA0: sub_80015CA0 (generic name). Forces the interface off, calls sub_800CA750 and pops the system state. Unnamed in both MAPs (static in the prototype, at 0x8001593C), so the generic name is kept. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_80015CA0(void)
{
    extern void InterfaceForceOff(void);
    extern void sub_800CA750(void);
    extern void SysStatePop(void);

    InterfaceForceOff();
    sub_800CA750();
    SysStatePop();
}
#endif

/* 0x80015CD0: StallOverlayCallback (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Stall overlay-load completion callback: sets the loaded flag (SfByte_801169F0). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void StallOverlayCallback(void)
{
    extern uint8_t gStallLoaded __asm__("SfByte_801169F0");

    gStallLoaded = 1;
}
#endif

/* 0x80015CE0: StallFadeCallback (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Stall fade completion callback: sets the faded flag (SfByte_80116940). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void StallFadeCallback(void)
{
    extern uint8_t gStallFaded __asm__("SfByte_80116940");

    gStallFaded = 1;
}
#endif

/* 0x80081E20: GSDeleteAnim (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Deletes an animation from the main camera display and, when the animation is still referenced, from the sniper camera display. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void GSDeleteAnim(uint8_t *anim)
{
    extern uint8_t **sfGsCamera[] __asm__("gCamera");
    extern uint8_t *sfGsSniperDisplay[] __asm__("gSniperCam");
    extern int32_t EGSDisplayDeleteAnim(uint8_t *display, uint8_t *animation);
    uint8_t *sniper = sfGsSniperDisplay[0];

    EGSDisplayDeleteAnim(*sfGsCamera[0], anim);
    if (*(void **)anim != NULL) {
        EGSDisplayDeleteAnim(sniper, anim);
    }
}
#endif

/* 0x8008B974: StringMissionFailedMsg (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Formats the mission-failed message into a stack buffer and reports it through LevelObjectivesIncomplete. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void StringMissionFailedMsg(void)
{
    extern int sprintf(char *buf, const char *fmt, ...);
    extern void LevelObjectivesIncomplete(const char *message);
    extern char *SfWord_80116198;
    extern char *SfWord_801161A8;
    extern char SfEmptyString[];
    extern char *SfWord_801161BC;
    char buf[32];

    sprintf(buf, SfWord_80116198, SfWord_801161A8, SfEmptyString, SfWord_801161BC);
    LevelObjectivesIncomplete(buf);
}
#endif

/* 0x8008BCAC: StringReplaceContactMeiXingMsg (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Removes the contact-Mei-Xing status string if it is still showing, optionally posts a replacement status message with noise, and clears the handle. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void StringReplaceContactMeiXingMsg(char *msg)
{
    extern uint16_t gContactMeiXingMsgH;
    extern int32_t TextIsStringShowing(uint16_t handle);
    extern void TextRemoveString(uint16_t handle);
    extern int32_t TextStatusMessage(char *text, int32_t mode);
    extern uint32_t TextStringMakeNoise(uint16_t handle, uint8_t enabled);

    if (TextIsStringShowing(gContactMeiXingMsgH)) {
        TextRemoveString(gContactMeiXingMsgH);
    }
    if (msg != NULL) {
        TextStringMakeNoise(TextStatusMessage(msg, 0), 1);
    }
    gContactMeiXingMsgH = 0xFFFF;
}
#endif

/* 0x8004C06C: ParticleGroupFree (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Walks a particle group's pool chain and frees every particle. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void ParticleGroupFree(uint8_t *group)
{
    typedef struct SfPoolParticle { uint8_t opaque00[38]; int16_t next; uint8_t opaque28[64]; } SfPoolParticle;
    extern SfPoolParticle SfParticlePool[];
    extern void ParticleFree(uint8_t *group, SfPoolParticle *particle, int32_t a2, int32_t index);
    int32_t i;
    int32_t next;
    SfPoolParticle *p;

    for (i = *(int16_t *)(group + 30); i >= 0; i = next) {
        p = &SfParticlePool[i];
        next = p->next;
        ParticleFree(group, p, i, i);
    }
}
#endif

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

/* 0x80056F0C: NPCShootHostage (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Marks the NPC as shooting its hostage, raises its awareness and clears flag 0x8000. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCShootHostage(int32_t id)
{
    typedef struct SfNpcObjRecord {
        int32_t opaque00[13];
        uint8_t *runtime;
        int32_t opaque38[5];
    } SfNpcObjRecord;
    extern SfNpcObjRecord *sfNpcObjInfo __asm__("gameObjectsInfo");
    extern void NPCSetAwarenessLevel(uint8_t *npc, int32_t level, int32_t mode, int32_t force);    uint8_t *obj = sfNpcObjInfo[id].runtime;

    *(uint32_t *)(*(uint8_t **)(obj + 28) + 32) |= 1;
    NPCSetAwarenessLevel(obj, 2, 1, 0);
    *(uint32_t *)(*(uint8_t **)(obj + 28) + 32) &= ~0x8000;
}
#endif

/* 0x8005AB10: NPCSetChaseStopFlag (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Sets or clears the NPC chase-stop flag (0x80000), kneels or stands the NPC accordingly and raises its awareness. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCSetChaseStopFlag(int32_t id, int32_t stop)
{
    typedef struct SfNpcObjRecord {
        int32_t opaque00[13];
        uint8_t *runtime;
        int32_t opaque38[5];
    } SfNpcObjRecord;
    extern SfNpcObjRecord *sfNpcObjInfo __asm__("gameObjectsInfo");
    extern void NPCSetAwarenessLevel(uint8_t *npc, int32_t level, int32_t mode, int32_t force);    extern void NPCKneel(uint8_t *gobj);
    extern void NPCStand(uint8_t *gobj);
    uint8_t *obj = sfNpcObjInfo[id].runtime;
    uint8_t *npc = *(uint8_t **)(obj + 28);

    if (stop) {
        *(uint32_t *)(npc + 32) |= 0x80000;
    } else {
        *(uint32_t *)(npc + 32) &= ~0x80000;
    }
    if (stop) {
        npc[75] = 0;
        NPCKneel(obj);
    } else {
        npc[75] = 0;
        npc[65] = 0;
        NPCStand(obj);
    }
    NPCSetAwarenessLevel(obj, 2, 1, 0);
}
#endif

/* 0x80050D1C: ParticleHitWall (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Spawns an 8-particle wall-hit burst at a point along the negated surface normal. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint8_t *ParticleHitWall(int32_t unused, SfOffset4 *pos, uint8_t *normal, uint32_t color)
{
    typedef struct SfHitWallVector { int32_t x, y, z, pad; } SfHitWallVector;
    extern uint32_t gSystemTick[];
    extern int32_t gParticleSmokeSize;
    extern void ParticleInitLifeColorFade(int32_t life, uint32_t color);
    extern uint8_t *ParticlePoolAllocate(int32_t count, void *owner);
    extern void ParticleStart(uint8_t *group, int32_t count);
    SfHitWallVector n;
    uint8_t *g;

    GTEMath_VectorNormal((uint32_t)normal, (uint32_t)&n);
    ParticleInitEmitterPoint(pos);
    ParticleInitLifeColorFade((gSystemTick[0] & 1) | 4, color);
    gParticleSmokeSize = 32;
    ParticleInitNegativeDirection((SfVector3 *)&n, 0x7FFF, 0);
    g = ParticlePoolAllocate(8, NULL);
    if (g != NULL) {
        g[35] = 3;
        *(int32_t *)(g + 44) = 7;
        *(int16_t *)(g + 28) = 0;
        *(int16_t *)(g + 26) = 0;
        *(int32_t *)(g + 48) = 3;
        ParticleStart(g, 8);
    }
    return g;
}
#endif

/* 0x8006CD78: SoundPlayXACASAnimCB (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). CAS animation callback: on event 86 for an NPC of type 11 in sniper mode, plays a random XA line through sub_8006CB74 at most once every 61 ticks. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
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
    extern void sub_8006CB74(void *table, uint8_t *gobj);
    uint8_t *gobj;
    uint8_t *npc;

    if (event == 86) {
        gobj = sfXaObjInfo[id].runtime;
        npc = *(uint8_t **)(gobj + 28);
        if (npc != NULL && npc[82] == 11 && sfXaSniperMode != 0
            && abs(SfWord_80116048 - sfXaExeTick) > 60) {
            sub_8006CB74(SfData_8010CFD4, gobj);
            SfWord_80116048 = sfXaExeTick;
        }
    }
}
#endif

/* 0x8008BBCC: StringContactMeiXingMsg (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Formats the contact-Mei-Xing message with the button mapped to action 1 and a level-dependent suffix, posts it as a status message with noise and queues its removal timer. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint16_t StringContactMeiXingMsg(void)
{
    extern int sprintf(char *buf, const char *fmt, ...);
    extern int32_t TextStatusMessage(char *text, int32_t mode);
    extern uint32_t TextStringMakeNoise(uint16_t handle, uint8_t enabled);
    extern void SysExeTickQueueTimer(uint32_t callback, int32_t delay, uint32_t argument);
    extern void LevelRemoveContactMeiXingMsgForAddingObjectiveMsg(void);
    extern uint16_t gContactMeiXingMsgH;
    extern uint32_t gJoyMap[];
    extern char *SfData_8010BB18[];
    extern uint16_t sfMeiXingLevel[] __asm__("gSysInfo");
    extern char *SfWord_801161C8;
    extern char *SfWord_801161C4;
    extern char *SfWord_80116324;
    extern char SfData_801216D8[];
    uint32_t i;
    uint32_t action = 1;
    char *button;

    for (i = 0; i < 9; i++) {
        if (gJoyMap[i] == action) {
            button = SfData_8010BB18[i];
            goto found;
        }
    }
    button = NULL;
found:
    sprintf(SfData_801216D8, SfWord_801161C8, button,
            (sfMeiXingLevel[0] != 10 && sfMeiXingLevel[0] != 11 && sfMeiXingLevel[0] != 12 && sfMeiXingLevel[0] != 13)
                ? SfWord_80116324 : SfWord_801161C4);
    gContactMeiXingMsgH = TextStatusMessage(SfData_801216D8, 100);
    SysExeTickQueueTimer((uint32_t)LevelRemoveContactMeiXingMsgForAddingObjectiveMsg, 99, 0xE0C00000);
    TextStringMakeNoise(gContactMeiXingMsgH, 1);
    return gContactMeiXingMsgH;
}
#endif

/* 0x80061328: NPCDropGun (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). For a live NPC, refreshes its path info, clears its move state, sets flag 0x200000 and, when it is off its current path point or flagged 0x10, drops its weapon and requests CAS action 37. Retail differs from the prototype here. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCDropGun(int32_t id)
{
    typedef struct SfDropNpc {
        uint8_t opaque00[32];
        uint32_t flags;
        uint8_t opaque24[29];
        uint8_t standing;
        uint8_t opaque42;
        uint8_t curPoint;
        uint8_t opaque44;
        uint8_t unk45;
        uint8_t opaque46;
        uint8_t nameMsgId;
        uint8_t opaque48[2];
        uint8_t unk4A;
    } SfDropNpc;
    typedef struct SfDropHealth { uint8_t opaque00[8]; int16_t health; } SfDropHealth;
    typedef struct SfDropGobj {
        uint8_t opaque00[2];
        int16_t id;
        uint8_t opaque04[20];
        SfDropHealth *healthInfo;
        SfDropNpc *npc;
    } SfDropGobj;
    typedef struct SfDropObjRecord {
        int32_t opaque00[13];
        SfDropGobj *runtime;
        int32_t opaque38[5];
    } SfDropObjRecord;
    extern SfDropObjRecord *sfDropObjInfo __asm__("gameObjectsInfo");
    extern void LevelGetPathInfo(int32_t id, int32_t *start, int32_t *path);
    extern int32_t NPCPointIQ(SfDropGobj *gobj, int32_t path);
    extern void WeaponDrop(SfDropGobj *gobj, int32_t mode);
    extern void CASRequestAction(int16_t id, int32_t action);
    extern int32_t pathInfo;
    int32_t start;
    SfDropGobj *obj = sfDropObjInfo[id].runtime;
    SfDropNpc *npc;

    if (obj->healthInfo->health > 0) {
        npc = obj->npc;
        LevelGetPathInfo(id, &start, &pathInfo);
        npc->unk4A = 0;
        npc->unk45 = 0;
        npc->nameMsgId &= 1;
        npc->flags |= 0x200000;
        if (NPCPointIQ(obj, pathInfo) != npc->curPoint || (npc->flags & 0x10)) {
            WeaponDrop(obj, 1);
            CASRequestAction(obj->id, 37);
            npc->standing = 0;
        }
    }
}
#endif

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

/* 0x8006CC94: SysSoundPlayRandTimeLimitedGobjXA (demo SIPHON.MAP name; not in the prototype MAP, so the name rests on demo address-order alignment only). When no XA is playing and the table's interval has elapsed since its last play tick, plays a random line through sub_8006CB74 and records the next allowed tick. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SysSoundPlayRandTimeLimitedGobjXA(void *table, void *gobj)
{
    typedef struct { uint32_t used; int16_t ids[32]; uint32_t next; uint32_t interval; } SfRandGobjXA;
    SfRandGobjXA *p = table;
    extern void sub_8006CB74(void *table, uint8_t *gobj);
    extern uint32_t gExeTick;

    if ((uint8_t)SysSoundIsXAPlaying() == 0 && gExeTick > p->next) {
        sub_8006CB74(p, gobj);
        p->next = gExeTick + p->interval;
    }
}
#endif

/* 0x80081E80: FlushSectorFromCache (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Releases every terrain cache block owned by a sector back to the free pool and clears the sector's cache link, asserting on an inconsistent block count. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void FlushSectorFromCache(int32_t sector)
{
    typedef struct { uint8_t pad0[32]; int32_t data; } SfTerrModel;
    typedef struct { uint8_t pad0[16]; SfTerrModel *model; } SfTerrAnim;
    typedef struct { SfTerrAnim *anim; uint8_t pad4[56]; } SfTerrSector;
    typedef struct { int32_t pad0; SfTerrAnim *owner; int32_t pad8; int32_t sector; int32_t state; } SfTerrCacheEntry;
    extern SfTerrSector *sfFlushTerrSector __asm__("gTerrSector");
    extern SfTerrCacheEntry *sfFlushTerrainCache __asm__("gTerrainCache");
    extern int32_t gNumTerrainDataBlocks;
    extern int32_t gTerrainCacheFreeBlocks;
    extern const char SfTerrainSourceFile[28];
    SfTerrAnim *anim = sfFlushTerrSector[sector].anim;
    SfTerrCacheEntry *entry;
    int32_t i;

    anim->model->data = -1;
    for (i = 0; i < gNumTerrainDataBlocks; i++) {
        entry = &sfFlushTerrainCache[i];
        if (entry->owner == anim) {
            if (entry->state < 2) {
                EGSDebugAssert(1, 0, SfTerrainSourceFile, 1171);
            }
            entry->owner = NULL;
            entry->sector = -1;
            entry->state = 1;
            gTerrainCacheFreeBlocks++;
        }
    }
}
#endif

/* 0x800E1480: EGSGeometry_AngleInterpolate (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Steps a 12-bit angle toward a target by a fixed-point fraction (mode 0) or a fixed step (mode 1), taking the shorter way round, and returns whether the target was reached. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t EGSGeometry_AngleInterpolate(int32_t from, int32_t to, int32_t step, uint8_t mode, int32_t *out, int32_t *remain)
{
    int32_t d = to - from;

    if (d > 0x800) {
        d -= 0x1000;
    } else if (d < -0x800) {
        d += 0x1000;
    }
    if (mode == 1) {
        *out = EGSMathFIXMul(d, step);
    } else {
        step = abs(step);
        if (d >= 0) {
            if (d < step) {
                *out = d;
            } else {
                *out = step;
            }
        } else if (-d < step) {
            *out = d;
        } else {
            *out = -step;
        }
    }
    *remain = d - *out;
    return 0;
}
#endif

/* 0x80059108: npcRequestKneelRelease (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Lets a kneeling NPC stand up: picks the stand-up CAS action from its current kneel state and clears the kneel flags. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t npcRequestKneelRelease(uint8_t *obj)
{
    typedef struct { int32_t definition; uint8_t pad4[72]; } SfKneelObjInfo;
    typedef struct { int16_t class_00; uint8_t pad2[18]; } SfKneelModelInfo;
    extern SfKneelObjInfo *sfKneelObjInfo __asm__("gameObjectsInfo");
    extern SfKneelModelInfo *sfKneelModelInfo __asm__("gameObjectsModelInfo");
    extern void CASRequestAction(int32_t id, int32_t action);
    uint8_t *npc = *(uint8_t **)(obj + 28);
    int32_t ok = 0;
    int32_t id;

    if ((*(uint8_t **)(obj + 16))[8] == 2 && npc[83] == 0 && npc[65] == 0) {
        id = *(int16_t *)(obj + 2);
        if ((id == 666 || sfKneelModelInfo[sfKneelObjInfo[id].definition].class_00 != 92)
            && (*(uint32_t *)(npc + 32) & 0x10000) == 0) {
            CASRequestAction(id, 11);
            ok = 1;
            npc[83] = 100;
            *(uint32_t *)(npc + 32) |= 0x10000;
        }
    }
    return ok;
}
#endif

/* 0x8008B9B4: StringInteractObjectsRemaining (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Formats the objects-remaining message, replaces the previous sub-objective status string and records the new handle. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void StringInteractObjectsRemaining(char *fmt, int32_t left)
{
    typedef struct { uint16_t handle; uint16_t pad2; char *fmt; } SfSubObjectiveString;
    extern SfSubObjectiveString mStringSubObjectiveInfo[2];
    extern int sprintf(char *out, const char *format, ...);
    extern int32_t TextIsStringShowing(uint16_t handle);
    extern void TextRemoveString(uint16_t handle);
    extern uint16_t TextStatusMessage(char *text, int32_t mode);
    char buf[128];
    int32_t i;
    int32_t slot = 2;

    sprintf(buf, fmt, left, left != 1 ? SfPluralSuffix : SfEmptyString);
    for (i = 0; i < 2; i++) {
        if (!TextIsStringShowing(mStringSubObjectiveInfo[i].handle)) {
            slot = i;
        } else if (mStringSubObjectiveInfo[i].fmt == fmt) {
            TextRemoveString(mStringSubObjectiveInfo[i].handle);
        }
    }
    if (slot != 2) {
        mStringSubObjectiveInfo[slot].fmt = fmt;
        mStringSubObjectiveInfo[slot].handle = TextStatusMessage(buf, 0);
    }
}
#endif

/* 0x80050DD4: ParticleFuse (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Spawns a fuse spark/smoke burst at a point with random lifetime and colour fade. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void ParticleFuse(int32_t *pos)
{
    typedef struct SfFuseVec { int32_t x, y, z, pad; } SfFuseVec;
    extern int rand(void);
    extern int32_t gParticleSmokeSize;
    extern void ParticleInitEmitterMask(const int32_t *origin, const int32_t *mask);
    extern void ParticleInitLifeColorFade(int32_t life, uint32_t color);
    extern uint8_t *ParticlePoolAllocate(int32_t count, void *owner);
    extern void ParticleStart(uint8_t *group, int32_t count);
    SfFuseVec dir = { 0, 0, 0, 0 };
    SfFuseVec mask = { 7, 7, 7, 0 };
    int32_t c;
    uint8_t *g;

    ParticleInitEmitterMask(pos, (const int32_t *)&mask);
    c = (rand() & 0x3F) + 100;
    ParticleInitLifeColorFade(3, ((c << 16) + (c << 8)) | c);
    gParticleSmokeSize = 0x430;
    ParticleInitDirection((const SfVector3 *)&dir, 0x1FF, 0);
    g = ParticlePoolAllocate(4, NULL);
    if (g != NULL) {
        g[35] = 8;
        *(int16_t *)(g + 28) = 0;
        *(int16_t *)(g + 26) = 0;
        *(int32_t *)(g + 44) = 9;
        *(int32_t *)(g + 48) = 0;
        ParticleStart(g, 4);
        g[36] = 3;
    }
}
#endif

/* 0x8004BEDC: ParticleFree (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Unlinks a particle from its group's chain and returns it to the pool; frees the group when it empties. Retail checks update type 8, sets draw type 5 and the -0x8000 state. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void ParticleFree(void *grp, void *particle, int32_t prev, int32_t index)
{
    typedef struct SfFreeGroup {
        int32_t opaque00;
        int32_t flags;
        uint8_t opaque08[14];
        int16_t unk16;
        uint8_t opaque18[6];
        int16_t head;
        int16_t id;
        uint8_t opaque22[2];
        uint8_t unk24;
        uint8_t unk25;
        uint8_t unk26;
        uint8_t unk27;
        uint8_t opaque28[4];
        int32_t updateType;
        int32_t drawType;
    } SfFreeGroup;
    typedef struct SfFreeParticle { uint8_t opaque00[36]; int16_t state; int16_t next; uint8_t prim[64]; } SfFreeParticle;
    extern SfCamera *sfFreeCamera[] __asm__("gCamera");
    extern SfFreeGroup *sfFreeGroupBase __asm__("group");
    extern SfFreeGroup *sfFreeFireLightGroup __asm__("SfFireLightGroup");
    extern SfFreeParticle sfFreePool[] __asm__("SfParticlePool");
    extern int16_t SfParticleActiveCount;
    extern int16_t SfHalf_801166EC;
    extern uint16_t SfHalf_801166FC;
    extern void particleGroupDelete(void *grp);
    SfAddress display;

    CameraGetDisplay(sfFreeCamera[0], &display);
    if (((SfFreeGroup *)grp)->updateType != 8) {
        if (((SfFreeGroup *)grp)->drawType != 4) {
            EGSDisplayDeletePoly((SfDisplayView *)display, (uint32_t *)((SfFreeParticle *)particle)->prim);
        } else if (((SfFreeGroup *)grp)->unk25) {
            EGSDisplayDeleteSprite((SfDisplayView *)display, (SfDisplaySprite *)((SfFreeParticle *)particle)->prim);
        }
    }
    ((SfFreeParticle *)particle)->state = -0x8000;
    SfParticleActiveCount--;
    if (index == ((SfFreeGroup *)grp)->head) {
        ((SfFreeGroup *)grp)->head = ((SfFreeParticle *)particle)->next;
        if (((SfFreeGroup *)grp)->head < 0) {
            SfHalf_801166FC = ((SfFreeGroup *)grp - sfFreeGroupBase) / sizeof(SfFreeGroup);
            ((SfFreeGroup *)grp)->unk16 = 0;
            ((SfFreeGroup *)grp)->unk27 = 0;
            ((SfFreeGroup *)grp)->unk25 = 0;
            ((SfFreeGroup *)grp)->unk26 = 0;
            ((SfFreeGroup *)grp)->drawType = 5;
            if (sfFreeFireLightGroup == (SfFreeGroup *)grp) {
                sfFreeFireLightGroup = NULL;
            }
            ((SfFreeGroup *)grp)->id = -1;
            ((SfFreeGroup *)grp)->unk24 = 0xFF;
            ((SfFreeGroup *)grp)->flags = 0;
            particleGroupDelete(grp);
        }
    } else {
        sfFreePool[prev].next = ((SfFreeParticle *)particle)->next;
    }
    ((SfFreeParticle *)particle)->next = -1;
    if (index < SfHalf_801166EC) {
        SfHalf_801166EC = index;
    }
}
#endif

/* 0x8002B820: LASERObjDispatch (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Laser object message dispatcher: on/off messages toggle the collision box and timer, the trigger message damages the player, kill messages hide or flag the model, and the init message calls the INIT overlay entry (SfOvlEntry_8014FCA0). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void LASERObjDispatch(void *message)
{
    typedef struct SfLaserHealth { uint8_t pad00[8]; int16_t health; } SfLaserHealth;
    typedef struct SfLaserObj {
        uint8_t flags0;
        uint8_t pad01[7];
        uint8_t *anim;
        uint8_t pad0C[12];
        SfLaserHealth *healthInfo;
        uint8_t pad1C[7];
        uint8_t flags23;
    } SfLaserObj;
    typedef struct SfLaserInfo { uint8_t pad00[52]; SfLaserObj *runtime; uint8_t pad38[20]; } SfLaserInfo;
    typedef struct SfLaserMsg { uint16_t id; uint16_t priority; int16_t from; int16_t pad06; int32_t to; } SfLaserMsg;
    extern SfLaserInfo *sfLaserInfos __asm__("gameObjectsInfo");
    extern SfLaserObj *sfLaserPlayer __asm__("gObjPlayer");
    extern uint8_t D_8010B6D4[];
    extern void sub_80029F74(uint8_t *timer, int32_t a, int32_t b, SfLaserObj *obj);
    extern void sub_80029FD4(uint8_t *timer, int32_t a, int32_t b, SfLaserObj *obj);
    extern void sub_8002DDBC(SfLaserObj *obj);
    extern void sub_8006A330(SfLaserObj *player, SfLaserObj *obj, int32_t kind);
    extern void SfOvlEntry_8014FCA0(SfLaserObj *obj);
    SfLaserObj *obj = sfLaserInfos[((SfLaserMsg *)message)->to].runtime;

    switch (((SfLaserMsg *)message)->id) {
    case 6:
        if (obj->healthInfo->health > 0) {
            CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)obj, 1, 0, 0, 1);
            obj->flags0 = (obj->flags0 & 0x7F) | 0x40;
            sub_80029F74(D_8010B6D4, 0, 31, obj);
        }
        break;
    case 5:
        sub_80029FD4(D_8010B6D4, 0, 31, obj);
        if (obj->healthInfo->health > 0) {
            CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)obj);
            obj->flags0 &= ~0x40;
        }
        break;
    case 26:
        if (obj->healthInfo->health > 0 && sfLaserPlayer->healthInfo->health > 0) {
            sub_8002DDBC(sfLaserPlayer);
            sub_8006A330(sfLaserPlayer, obj, 89);
        }
        break;
    case 42:
        if (obj->healthInfo->health > 0) {
            break;
        }
    case 20:
    case 21:
        if (!(obj->anim[10] & 8)) {
            obj->flags23 |= 2;
        } else {
            EGSAnimShowDetailDef((SfAnimDetail *)obj->anim);
        }
        obj->healthInfo->health = -1;
        break;
    case 2:
        SfOvlEntry_8014FCA0(obj);
        break;
    }
}
#endif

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
        sub_800C34C0((int16_t)v, pan, &left, &right, 2);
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

/* 0x8008BB2C: StringInitMessages (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Resets both sub-objective status records and formats the objectives-remaining and eliminate-target message strings. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void StringInitMessages(void)
{
    typedef struct SfSubObjString { uint16_t handle; uint16_t pad2; char *fmt; } SfSubObjString;
    extern SfSubObjString sfSubObjInfo[] __asm__("mStringSubObjectiveInfo");
    extern char SfEmptyString[];
    extern char SfPluralSuffix[];
    extern int32_t sfWord80116B2C[] __asm__("SfWord_80116B2C");
    extern char *SfStrPtr_801161D0;
    extern char *SfStrPtr_801161CC;
    extern char *SfStrPtr_80116348;
    extern char *SfStrTbl_8010DE84[];
    extern char SfText_80130130[];
    extern char gEliminateRhoemerMsg[];
    int32_t i;

    for (i = 0; i < 2; i++) {
        sfSubObjInfo[i].handle = 0xFFFF;
        sfSubObjInfo[i].fmt = 0;
    }
    sprintf(SfText_80130130, SfStrPtr_801161D0, SfStrTbl_8010DE84[0],
            sfWord80116B2C[0] != 1 ? SfPluralSuffix : SfEmptyString);
    sprintf(gEliminateRhoemerMsg, SfStrPtr_801161CC, SfStrPtr_80116348);
}
#endif

/* 0x8008B96C: StringMissionCompletedMsg (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Empty mission-completed message hook. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void StringMissionCompletedMsg(char *buf)
{
}
#endif

/* 0x80056C3C: npcHostageSetActivation (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). For a linked hostage NPC (flag 0x10), walks its chain of referenced objects and activates each live one through GSActivateGameObject, or resets its state when deactivating. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void npcHostageSetActivation(void *self, int32_t activate)
{
    typedef struct SfHsaHealth { uint8_t pad00[8]; int16_t health; } SfHsaHealth;
    typedef struct SfHsaNpc { uint8_t pad00[32]; uint32_t flags; } SfHsaNpc;
    typedef struct SfHsaObj {
        uint8_t pad00[2]; int16_t id; uint8_t pad04[20];
        SfHsaHealth *healthInfo; SfHsaNpc *npc;
        uint8_t pad20; uint8_t state21; uint8_t pad22; uint8_t flags23;
    } SfHsaObj;
    typedef struct SfHsaInfo { uint8_t pad00[48]; int32_t refId; SfHsaObj *runtime; uint8_t pad38[20]; } SfHsaInfo;
    extern SfHsaInfo *sfHsaInfos __asm__("gameObjectsInfo");
    extern void *sfHsaCamera[] __asm__("gCamera");
    extern void sfHsaActivate(SfHsaObj *obj, void *camera, int32_t flags) __asm__("GSActivateGameObject");
    SfHsaObj *obj = self;
    int32_t ref;

    if (obj->npc->flags & 0x10) {
    next:
        ref = sfHsaInfos[obj->id].refId;
        if (ref >= 0) {
            obj = sfHsaInfos[ref].runtime;
            if (obj->npc != 0) {
                if (obj->healthInfo->health > 0) {
                    if (activate) {
                        obj->state21 = 255;
                        obj->flags23 &= ~2;
                        sfHsaActivate(obj, *(void **)sfHsaCamera[0], 0);
                    } else {
                        obj->state21 = 1;
                    }
                }
                goto next;
            }
        }
    }
}
#endif

/* 0x8005123C: ParticleSparkShower (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Spawns a spark shower at a point: finds the floor below (offset in the level type 8 case), aims the burst up and seeds random spark velocities and colours. Retail uses update type 7. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void *ParticleSparkShower(int32_t *pos, int32_t size, int32_t color)
{
    typedef struct SfPssVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfPssVec;
    typedef struct SfPssGroup {
        uint8_t pad00[26];
        int16_t wind;
        int16_t floor;
        uint8_t pad1E[5];
        uint8_t unk23;
        uint8_t pad24[2];
        int8_t unk26;
        uint8_t pad27[5];
        int32_t updateType;
        int32_t drawType;
    } SfPssGroup;
    extern int16_t sfPssLevel[] __asm__("gSysInfo");
    extern int16_t SfParticleActiveCount;
    extern int32_t gParticleSmokeSize;
    extern int rand(void);
    extern int32_t ParticleFindFloor(int32_t y);
    extern void ParticleInitEmitterMask(int32_t *pos, SfPssVec *mask);
    extern void ParticleInitLifeColorFade(int32_t life, int32_t color);
    extern SfPssGroup *ParticlePoolAllocate(int32_t count, void *arg);
    extern void ParticleStart(SfPssGroup *group, int32_t count);
    SfPssGroup *g = 0;
    SfPssVec dir = {0, 4096, 0, 0};
    SfPssVec mask;
    int32_t floor;

    size--;
    mask.z = size;
    mask.y = size;
    mask.x = size;
    if (SfParticleActiveCount + 16 < 120) {
        if (sfPssLevel[0] == 8) {
            floor = pos[1] - 96;
            floor = ParticleFindFloor(floor);
        } else {
            floor = ParticleFindFloor(pos[1]);
        }
        ParticleInitEmitterMask(pos, &mask);
        ParticleInitLifeColorFade((rand() & 0x1F) + 4, color);
        gParticleSmokeSize = 1104;
        ParticleInitDirection((const SfVector3 *)&dir, ((rand() & 3) << 15) | 0x7FFF, 0);
        g = ParticlePoolAllocate((rand() & 7) + 1, 0);
        if (g != 0) {
            g->unk23 = 2;
            g->wind = -10518;
            g->updateType = 7;
            g->floor = floor;
            g->drawType = 3;
            ParticleStart(g, (rand() & 7) + 1);
            g->unk26 = -20;
        }
    }
    return g;
}
#endif

/* 0x800156DC: sub_800156DC (authored name; counterpart unnamed in both MAPs). Copies queued system messages from one queue to another in priority order, skipping messages already copied; split from the inventory span by its own return (prototype counterpart unnamed in both MAPs). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_800156DC(void *src, void *dst)
{
    typedef struct SfSmqMsg { uint16_t id; uint16_t priority; uint32_t data[6]; } SfSmqMsg;
    typedef struct SfSmqQueue { int32_t count; SfSmqMsg msgs[100]; } SfSmqQueue;
    extern uint8_t SfByte_801168D8;
    extern void EGSMiscMemcpy(void *dst, void *src, int32_t words);
    int32_t count;
    int32_t priority;
    int32_t n;
    int32_t i;
    uint16_t id;

    count = 0;
    n = ((SfSmqQueue *)src)->count;
    for (priority = 0; priority < 5; priority++) {
        if (n == 0) {
            break;
        }
        for (i = 0; i < n; i++) {
            if (((SfSmqQueue *)src)->msgs[i].priority == priority) {
                id = ((SfSmqQueue *)src)->msgs[i].id;
                if (id != 0 && (SfByte_801168D8 == 0 || (id != 10 && id != 17))) {
                    EGSMiscMemcpy(&((SfSmqQueue *)dst)->msgs[count++], &((SfSmqQueue *)src)->msgs[i], sizeof(SfSmqMsg) / 4);
                    ((SfSmqQueue *)src)->msgs[i].id = 0;
                }
            }
        }
    }
    ((SfSmqQueue *)src)->count = 0;
    ((SfSmqQueue *)dst)->count = count;
}
#endif

/* 0x80015808: SysFlushMsgQueue (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Empties both system message queues by zeroing their counts. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SysFlushMsgQueue(void)
{
    typedef struct SfSfqMsg {
        uint16_t id;
        uint16_t priority;
        uint32_t data[6];
    } SfSfqMsg;
    typedef struct SfSfqQueue {
        int32_t count;
        SfSfqMsg msgs[100];
    } SfSfqQueue;
    extern SfSfqQueue sfSfqQueue __asm__("SfSysMessageQueue");
    extern SfSfqQueue SfSysMessageQueueNext;
    int32_t i;

    for (i = 0; i < 100; i++) {
        sfSfqQueue.msgs[i].id = 0;
        SfSysMessageQueueNext.msgs[i].id = 0;
    }
    sfSfqQueue.count = 0;
    SfSysMessageQueueNext.count = 0;
}
#endif

/* 0x8005F090: NPCGetNumActive (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Counts live NPCs near the player and raises the active-NPC alert flag; retail also raises it shortly after an NPC generator spawn. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCGetNumActive(void)
{
    extern uint32_t gExeTick;
    extern uint8_t *sfNgaObjs __asm__("gameObjectsInfo");
    extern int32_t gPlayerOffset;
    extern uint32_t SfWord_801168CC;
    extern int16_t SfNpcGenLastId;
    extern uint32_t SfNpcGenLastTick;
    extern uint8_t SfByte_80116988;
    extern uint8_t NPCNumEnemyAlive;
    extern int32_t npcList[];
    extern int16_t getNPCIndex;
    int32_t i;
    int32_t id;
    uint8_t *obj;
    int32_t health;

    do {
        if (gExeTick - SfWord_801168CC >= 2) {
            SfByte_80116988 = 0;
            if (SfNpcGenLastId >= 0 && gExeTick - SfNpcGenLastTick < 20) {
                SfByte_80116988 = 1;
            }
            NPCNumEnemyAlive = 0;
            getNPCIndex = 0;
            for (i = 0; i < 6; i++) {
                id = npcList[i];
                if (id >= 0) {
                    getNPCIndex = i + 1;
                    break;
                }
            }
            while (id >= 0) {
                obj = *(uint8_t **)(sfNgaObjs + id * 76 + 52);
                health = *(int16_t *)(*(uint8_t **)(obj + 24) + 8);
                SfByte_80116988++;
                if (health > 0 && **(int16_t **)(obj + 20) == gPlayerOffset) {
                    NPCNumEnemyAlive++;
                }
                id = -1;
                for (i = getNPCIndex; i < 6; i++) {
                    id = npcList[i];
                    if (id >= 0) {
                        getNPCIndex = i + 1;
                        break;
                    }
                }
            }
            SfWord_801168CC = gExeTick;
        }
    } while (0);
}
#endif

/* 0x80082234: FixupEMDGameObject (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Relocates an EMD model's offsets and segment pointers to absolute addresses once and fetches its sector bounding box. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void FixupEMDGameObject(void *emdp, void *ownerp)
{
    typedef struct SfFxEmd { int16_t pad00; int16_t fixed; int32_t offsets[33]; int32_t pad88; uint8_t *segments[4]; } SfFxEmd;
    typedef struct SfFxOwner { uint8_t pad00[16]; int32_t *model; } SfFxOwner;
    SfFxEmd *emd = emdp;
    SfFxOwner *owner = ownerp;
    extern char SfTerrainSourceFile[];
    int32_t off;
    SfFxEmd *hdr = emd;
    int32_t seg;
    int32_t i;

    if (emd->fixed == -1) {
        EGSDisplayGetSectorBox((int16_t *)hdr, owner->model);
        return;
    }
    emd->fixed = -1;
    for (i = 3; i >= 0; i--) {
        emd->segments[i] = (uint8_t *)emd + i * 0x10000;
    }
    for (i = 0; i < 33; i++) {
        off = hdr->offsets[i];
        seg = (uint32_t)off >> 14;
        if (off == -1) {
            continue;
        }
        if (off != 0 && off > 0) {
            if (!(seg < 4)) {
                EGSDebugAssert(1, 0, SfTerrainSourceFile, 1285);
            }
            hdr->offsets[i] = (int32_t)(hdr->segments[seg] + (off & 0x3FFF));
        }
    }
    EGSDisplayGetSectorBox((int16_t *)hdr, owner->model);
}
#endif

/* 0x80082358: InitStreamRequests (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Resets the texture cache base, clears the current and run/pause stream request lists and marks all 30 stream requests free with their indices. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void InitStreamRequests(void)
{
    typedef struct SfIsrReq { uint8_t pad00[28]; int32_t free; int32_t index; } SfIsrReq;
    extern uint8_t sfIsrTextureBase[] __asm__("SfOverlayLoadBase");
    extern void *sfIsrTextureCache __asm__("gTextureCache");
    extern void *sfIsrCurrent __asm__("gCurrentStreamReq");
    extern void *sfIsrRun __asm__("gStreamReqListRun");
    extern void *sfIsrPause __asm__("gStreamReqListPause");
    extern SfIsrReq SfStreamRequests[30];
    int32_t i;

    sfIsrTextureCache = sfIsrTextureBase;
    sfIsrCurrent = 0;
    sfIsrRun = 0;
    sfIsrPause = 0;
    for (i = 0; i < 30; i++) {
        SfStreamRequests[i].free = -1;
        SfStreamRequests[i].index = i;
    }
}
#endif

/* 0x800638E4: NPCDoShootingSchedule (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Round-robins one NPC per tick through the shooting schedule: advances the shared shoot index over the NPC list and lets the next armed, aware NPC with a live target take its shot. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCDoShootingSchedule(void)
{
    typedef struct SfDssInfo { int32_t model; uint8_t pad04[48]; uint8_t *runtime; uint8_t pad38[20]; } SfDssInfo;
    typedef struct SfDssModel { int16_t type; uint8_t pad02[18]; } SfDssModel;
    extern SfDssInfo *sfDssInfos __asm__("gameObjectsInfo");
    extern SfDssModel *sfDssModels __asm__("gameObjectsModelInfo");
    extern int16_t SfNpcShootIndex;
    extern int16_t SfNpcStrafeGobjId;
    extern int32_t npcList[];
    extern void NPCTakeShot(uint8_t *obj, int32_t target);
    int32_t i;
    int32_t id;
    uint8_t *obj;
    uint8_t *npc;
    uint32_t flags;

    for (i = 5; i != -1; i--) {
        SfNpcShootIndex++;
        if (SfNpcShootIndex >= 6) {
            SfNpcShootIndex = 0;
        }
        id = npcList[SfNpcShootIndex];
        if (id < 0) {
            continue;
        }
        if (id != 666 && sfDssModels[sfDssInfos[id].model].type == 3) {
            continue;
        }
        obj = sfDssInfos[id].runtime;
        if (*(int16_t *)(*(uint8_t **)(obj + 24) + 8) == -1) {
            continue;
        }
        npc = *(uint8_t **)(obj + 28);
        flags = *(uint32_t *)(npc + 32);
        if (npc[65] && (flags & 0x2000) && (!(flags & 0x1000) || *(int16_t *)(obj + 2) == SfNpcStrafeGobjId)
            && (*(uint32_t *)(*(uint8_t **)(obj + 12) + 404) & 0x100000) && *(int32_t *)(npc + 60) == 0) {
            NPCTakeShot(obj, *(int16_t *)(npc + 44));
        }
        return;
    }
}
#endif

/* 0x8005898C: NPCPutFireOnNPCShow (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Sets an NPC on fire: attaches the NPC fire particle show at a body bone, flags the NPC as burning and handles the taser and player-offset special cases. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCPutFireOnNPCShow(int32_t id)
{
    typedef struct SfPfVec { int32_t vx; int32_t vy; int32_t vz; } SfPfVec;
    typedef struct SfPfInfo { uint8_t pad00[52]; uint8_t *runtime; uint8_t pad38[20]; } SfPfInfo;
    extern SfPfInfo *sfPfInfos __asm__("gameObjectsInfo");
    extern int32_t gPlayerOffset;
    extern uint8_t bone[][4];
    extern int16_t sfPfTaserId __asm__("gTaserGobjID");
    extern void ParticleNPCFireShow(int16_t id, SfPfVec *pos, int32_t size);
    extern void CASRequestAction(int32_t id, int32_t action);
    SfPfVec pos;
    int32_t size;
    int32_t i;
    uint8_t *obj = sfPfInfos[id].runtime;
    uint8_t *npc;

    if (*(int16_t *)(*(uint8_t **)(obj + 24) + 8) <= 0) {
        return;
    }
    if (id != gPlayerOffset && !(*(uint32_t *)(*(uint8_t **)(obj + 28) + 32) & 0x200)) {
        return;
    }
    for (i = 0; i < 4; i++) {
        size = 1024;
        if (!(i & 1)) {
            size = 512;
        }
        pos.vx = *(int32_t *)((*(uint8_t ***)(*(uint8_t **)(obj + 8) + 24))[bone[i][0]] + 20);
        pos.vy = *(int32_t *)((*(uint8_t ***)(*(uint8_t **)(obj + 8) + 24))[bone[i][0]] + 24);
        pos.vz = *(int32_t *)((*(uint8_t ***)(*(uint8_t **)(obj + 8) + 24))[bone[i][0]] + 28);
        pos.vy = -pos.vy;
        ParticleNPCFireShow(*(uint16_t *)(obj + 2) | (i << 12), &pos, size);
    }
    npc = *(uint8_t **)(obj + 28);
    if (npc != 0) {
        *(uint32_t *)(npc + 32) |= 4;
        if (*(int16_t *)(obj + 2) != sfPfTaserId) {
            CASRequestAction(*(int16_t *)(obj + 2), 80);
        }
    }
}
#endif

/* 0x80059FCC: NPCSetAwarenessLevel (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Raises an NPC's awareness level unless the player is invisible: records the sighting, fires the combat callback, releases kneeling and plays a random alert XA line when going to full alert. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCSetAwarenessLevel(uint8_t *obj, int32_t level, int32_t unused, int32_t notify)
{
    extern uint8_t npcPCInvisibleFlag;
    extern void (*sfSalCallback)(int32_t id) __asm__("sf_npc_combat_callback_word");
    extern uint8_t sfSalNumActive __asm__("SfByte_80116988");
    extern int16_t gSysInfo[];
    extern void NPCRecordPlayerSighting(uint8_t *obj);
    extern int32_t npcRequestKneelRelease(uint8_t *gobj);
    extern void npcRequestKneel(uint8_t *obj);
    extern void NPCPlayRandXA(uint8_t *obj, int32_t kind);
    extern int rand(void);
    uint8_t *npc = *(uint8_t **)(obj + 28);
    uint32_t flags = *(uint32_t *)(npc + 32);

    if ((*(int16_t *)(*(uint8_t **)(obj + 24) + 8) <= 0 || !(flags & 8)) && !npcPCInvisibleFlag) {
        if (gSysInfo[0] == 5 && npc[82] == 4) {
            level = 2;
        }
        NPCRecordPlayerSighting(obj);
        if (level != npc[72]) {
            if (notify && level == 2 && sfSalCallback != 0) {
                sfSalCallback(*(int16_t *)(obj + 2));
            }
            if (level != npc[72]) {
                if (level == 2 || (flags & 1)) {
                    npc[72] = 2;
                    npcRequestKneelRelease(obj);
                    if ((sfSalNumActive >= 2 && !(rand() & 3)) || (*(uint8_t **)(obj + 28))[82] >= 3) {
                        if (*(uint32_t *)(npc + 32) & 0x100) {
                            if (npc[82] != 9) {
                                NPCPlayRandXA(obj, 4);
                            }
                        } else {
                            NPCPlayRandXA(obj, 3);
                        }
                    }
                } else {
                    npc[72] = 1;
                    npcRequestKneel(obj);
                }
            }
        }
    }
}
#endif

/* 0x80059CF4: NPCPickNextPoint (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Chooses the next path point for an NPC: follows the first link when unaware (or for type-2 models), otherwise picks via NPCPointIQ, or randomly when the path-flag bit is set (with the retail type-6 point distance test), then records the previous point. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t NPCPickNextPoint(uint8_t *obj, uint8_t *path, int32_t cur)
{
    extern uint8_t *sfPnpInfos __asm__("gameObjectsInfo");
    extern uint8_t *sfPnpModels __asm__("gameObjectsModelInfo");
    extern int16_t SfInt16_80116A22;
    extern int32_t sfPnpPointIQ(uint8_t *obj, uint8_t *path) __asm__("NPCPointIQ");
    extern int32_t sfPnpRandom(uint8_t *path, int32_t cur, int32_t exclude) __asm__("NPCPickRandomPoint");
    uint8_t *npc = *(uint8_t **)(obj + 28);
    int32_t next = -1;
    int32_t link;
    uint32_t kind;
    int16_t id;

    if (npc[72] == 0
        || ((id = *(int16_t *)(obj + 2)) != 666
            && *(int16_t *)(sfPnpModels + *(int32_t *)(sfPnpInfos + id * 76) * 20) == 2)) {
        link = *(int8_t *)(path + cur * 12 + 8);
        kind = (*(uint16_t *)(path + link * 12 + 6) & 0xF00) >> 8;
        if (link >= 0 && kind != 1 && kind != 7) {
            next = link;
        }
    } else if (!(*(uint32_t *)(npc + 32) & 0x20000000)) {
        next = sfPnpPointIQ(obj, path);
    } else {
        if (((*(uint16_t *)(path + cur * 12 + 6) & 0xF00) >> 8) == 6
            && (int32_t)(*(uint32_t *)(*(uint8_t **)(obj + 20) + 212) & 0xFFFF3FFF) < SfInt16_80116A22 - 409) {
            *(uint32_t *)(*(uint8_t **)(obj + 28) + 32) |= 0x80000;
            npc[65] = 0;
            next = sfPnpRandom(path, cur, -1);
        } else {
            next = sfPnpRandom(path, cur, npc[68]);
        }
    }
    if (next >= 0) {
        if (npc[67] != next) {
            npc[68] = npc[67];
            npc[67] = next;
            npc[73] = 0xFF;
            return 1;
        }
        return 0;
    }
    return 0;
}
#endif

/* 0x80050258: ParticleNPCFireShow (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Spawns the burning-NPC explosion particle group tinted for taser or fire and seeded from the NPC's animation frame; retail frees the next live particle group when the pool is exhausted for the player. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void ParticleNPCFireShow(int32_t id, int32_t a1, int32_t a2)
{
    typedef struct SfNfsGroup { uint8_t pad00[30]; int16_t head; uint8_t pad20[20]; } SfNfsGroup;
    typedef struct SfNfsParticle { uint8_t pad00[36]; int16_t state; uint8_t pad26[66]; } SfNfsParticle;
    extern uint8_t *sfNfsInfos __asm__("gameObjectsInfo");
    extern int32_t sfNfsPlayer __asm__("gPlayerOffset");
    extern int16_t sfNfsTaser __asm__("gTaserGobjID");
    extern int32_t sfNfsSmokeSize __asm__("gParticleSmokeSize");
    extern int32_t sfNfsGroupCount __asm__("SfParticleGroupCount");
    extern int16_t sfNfsGroupNext __asm__("SfHalf_801166FC");
    extern SfNfsGroup *sfNfsGroups __asm__("group");
    extern SfNfsParticle sfNfsPool[] __asm__("SfParticlePool");
    extern void sfNfsInitLife(int32_t life, int32_t color) __asm__("ParticleInitLifeColorNoInfrared");
    extern uint8_t *sfNfsExplosion(int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6) __asm__("iParticleExplosion");
    extern int32_t sfNfsAnimFrame(void *anim) __asm__("sub_800D0028");
    extern void sfNfsGroupFree(void *grp) __asm__("ParticleGroupFree");
    extern int rand(void);
    int32_t obj = id & 0xFFF;
    int32_t taser = obj == sfNfsTaser;
    uint8_t *g;
    uint8_t *gobj;
    void *anim;
    SfNfsGroup *grp;
    int32_t i;
    int32_t j;
    int32_t head;

    sfNfsInitLife(16, 0x808080);
    sfNfsSmokeSize = 16;
    g = sfNfsExplosion(-1, a1, 2, taser, (int16_t)(id | 0x4000), a2, 0);
    if (g != 0) {
        gobj = *(uint8_t **)(sfNfsInfos + obj * 76 + 52);
        *(uint32_t *)g = taser == 1 ? 0x80FF0000 : 0x8000FF00;
        g[39] = rand() & 0xF;
        anim = *(void **)(gobj + 8);
        if (anim != 0) {
            g[38] = sfNfsAnimFrame(anim) + 15;
        }
    } else if (obj == sfNfsPlayer) {
        j = sfNfsGroupNext;
        for (i = 0; i < sfNfsGroupCount; i++) {
            j++;
            if (j >= sfNfsGroupCount) {
                j = 1;
            }
            grp = &sfNfsGroups[j];
            head = grp->head;
            if (head >= 0 && sfNfsPool[head].state != -0x8000) {
                sfNfsGroupFree(grp);
                return;
            }
        }
    }
}
#endif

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
    extern int32_t sfImsRegisterVAB(void *vh, void *vb) __asm__("sub_800BED04");
    extern int16_t sfImsVABComplete(void) __asm__("SoundRegisterVABComplete");
    extern void sfImsSetupAllLoaded(int32_t a, int32_t b) __asm__("sub_800BF2A0");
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

/* 0x8005EEA4: NPCFindGeneratorPath (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Picks a spawn path for an NPC generator: bails out if an unblocked path start is too far from the player, then walks the paths from a random start, skipping the near one and any already used by a live generated NPC. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t NPCFindGeneratorPath(int32_t idx)
{
    typedef struct SfFgpVec { int32_t x; int32_t y; int32_t z; } SfFgpVec;
    typedef struct SfFgpInfo { uint8_t pad00[44]; int16_t *path; uint8_t pad30[4]; uint8_t *runtime; uint8_t pad38[20]; } SfFgpInfo;
    extern SfFgpInfo *sfFgpInfos __asm__("gameObjectsInfo");
    extern uint8_t *sfFgpGens __asm__("generatorInfo");
    extern int16_t sfFgpFirst __asm__("SfHalf_801168C4");
    extern int32_t sfFgpPcPos[] __asm__("pcPos");
    extern void sfFgpDistance(SfFgpVec *a, void *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern int rand(void);
    uint8_t *gen = sfFgpGens + idx * 16;
    int32_t n = gen[4];
    int32_t skip = -1;
    int32_t start;
    int32_t i;
    int32_t j;
    int32_t p;
    int16_t *path;
    SfFgpInfo *info;
    SfFgpVec pos;
    int32_t dist;

    for (i = 0; i < n; i++) {
        path = (*(int16_t ***)(gen + 8))[i];
        if (((int8_t *)path)[8] <= 0 && ((int8_t *)path)[9] <= 0 && ((int8_t *)path)[10] <= 0) {
            pos.x = path[0];
            pos.y = path[1];
            pos.z = path[2];
            sfFgpDistance(&pos, sfFgpPcPos, &dist);
            if (dist >= 2241) {
                return -1;
            }
            skip = i;
        }
    }
    start = rand() % n;
    for (i = 0; i < n; i++) {
        p = i + start;
        if (p >= n) {
            p -= n;
        }
        if (p != skip) {
            path = (*(int16_t ***)(gen + 8))[p];
            for (j = 0; j < 5; j++) {
                if (*(int16_t *)(*(uint8_t **)(sfFgpInfos[sfFgpFirst + j].runtime + 24) + 8) > 0
                    && sfFgpInfos[sfFgpFirst + j].path == path) {
                    p = -1;
                }
            }
            if (p >= 0) {
                return p;
            }
        }
    }
    return -1;
}
#endif

/* 0x800CC47C: FinalizePointSources (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Finalizes the point light sources for the frame: binds each source to its animation frame, positions and sizes it from the collision radius, takes the model colour and offsets it along the model's facing, then terminates the list. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void FinalizePointSources(void)
{
    typedef struct SfFpsFrame { uint8_t pad00[20]; int32_t t[3]; } SfFpsFrame;
    typedef struct SfFpsModel { uint8_t pad00[28]; int32_t color; } SfFpsModel;
    typedef struct SfFpsAnim {
        uint8_t pad00[10]; uint8_t flags; uint8_t pad0B;
        SfFpsFrame *frame; SfFpsModel *model; uint8_t pad14[4];
        int16_t **matrix; uint8_t pad1C[12]; int32_t unk28;
    } SfFpsAnim;
    typedef struct SfFpsSource {
        uint8_t pad00[4]; SfFpsFrame *frame; SfFpsAnim *anim; int32_t color;
        int16_t pos[3]; int16_t radius; int32_t count; int32_t sum[3]; SfFpsAnim *anim2;
    } SfFpsSource;
    typedef struct SfFpsVec { int32_t vx; int32_t vy; int32_t vz; int32_t pad; } SfFpsVec;
    extern SfFpsSource sfFpsArray[] __asm__("gPointSourceArray");
    extern int32_t sfFpsCount __asm__("gPointSourceCount");
    extern int32_t sfFpsCollideXZ __asm__("gCollideXZ");
    extern void sfFpsInitFaceList(void) __asm__("EGSFastInitFaceList");
    SfFpsVec v;
    SfFpsSource *ps;
    SfFpsAnim *a2;
    SfFpsAnim *a;
    int32_t *t;
    int32_t i;

    for (i = 0; i < sfFpsCount; i++) {
        ps = &sfFpsArray[i];
        a2 = ps->anim2;
        a = ps->anim;
        if (i != 1 && a2 == 0) {
            continue;
        }
        if (i == 1) {
            t = a->frame->t;
            a->unk28 = 0;
            a->flags |= 2;
            ps->frame = a->frame;
        } else {
            t = a2->frame->t;
            a2->unk28 = 0;
            a2->flags |= 2;
            ps->frame = a2->frame;
        }
        ps->color = 0;
        ps->pos[0] = t[0];
        ps->pos[1] = t[1] + ((i != 0) ? 0x80 : 0x28);
        ps->pos[2] = t[2];
        ps->count = 0;
        ps->sum[2] = 0;
        ps->sum[1] = 0;
        ps->sum[0] = 0;
        if (i != 1) {
            ps->radius = sfFpsCollideXZ;
            if (i != 0) {
                ps->radius = sfFpsCollideXZ - 0x8C;
            }
        } else {
            ps->radius = sfFpsCollideXZ + 0x40;
        }
        if (a2 != 0 && (a2->flags & 0x10)) {
            ps->color = a2->model->color;
            if (i != 0) {
                v.vx = (*a2->matrix)[2];
                v.vy = (*a2->matrix)[5];
                v.vz = (*a2->matrix)[8];
                v.vy = -v.vy;
                ps->pos[0] -= v.vx >> 5;
                ps->pos[2] -= v.vz >> 5;
            }
        }
    }
    sfFpsArray[sfFpsCount].frame = 0;
    sfFpsInitFaceList();
}
#endif

/* 0x800243FC: PlayerFootCB (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Footstep callback: plays the floor-material footstep sound for the player (or a half-volume variant for flagged NPCs), triggers the overlay foot splash and registers footprints when enabled. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void PlayerFootCB(int16_t id, int32_t arg1, int32_t arg2, uint8_t right)
{
    typedef struct SfPfcPos { int32_t w[4]; } SfPfcPos;
    extern uint8_t *sfPfcInfos __asm__("gameObjectsInfo");
    extern int32_t sfPfcPlayer __asm__("gPlayerOffset");
    extern int32_t sfPfcFootFx __asm__("mFootFx");
    extern uint8_t sfPfcFootstep[] __asm__("gSoundFootstep");
    extern void sfPfcSplash(int32_t right) __asm__("SfOvlEntry_80148804");
    extern void sfPfcPlaySong(int32_t a, int32_t snd, void *gobj, int32_t d) __asm__("SysPlaySong");
    extern void sfPfcGetVolPan(int32_t a, int32_t snd, void *gobj, int16_t *vol, int16_t *pan) __asm__("SysSoundGetSongVolPan");
    extern void sfPfcPlayVolPan(int32_t a, int32_t snd, int32_t vol, int32_t pan) __asm__("sub_8006C0E8");
    extern void *sfPfcFootTex(int32_t left) __asm__("SpriteFootFxTextureGet");
    extern void sfPfcFootprint(void *frame, void *tex, SfPfcPos *pos) __asm__("EGSDisplayRegisterFootprint");
    uint8_t *gobj = *(uint8_t **)(sfPfcInfos + id * 76 + 52);
    uint32_t *floor;
    uint32_t flags;
    int32_t snd;
    int32_t r;

    if (id == sfPfcPlayer) {
        if (!(**(uint32_t **)(gobj + 16) & 0x100000)) {
            floor = *(uint32_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 12) + 416) + 60);
            if (floor != 0) {
                sfPfcPlaySong(0, sfPfcFootstep[*(uint8_t *)(floor[1] - (floor[0] == 4 ? 2 : 13)) & 0x1F] + (right != 0), gobj, 0);
            }
        }
        if (sfPfcFootFx == 1) {
            sfPfcSplash(right);
        }
    } else {
        flags = **(uint32_t **)(gobj + 16);
        if (!(flags & 0x100000)) {
            r = right != 0;
            snd = sfPfcFootstep[0] + r;
            if (flags & 4) {
                int16_t vol;
                int16_t pan;

                sfPfcGetVolPan(0, snd, gobj, &vol, &pan);
                vol >>= 1;
                sfPfcPlayVolPan(0, snd, vol, pan);
            } else {
                sfPfcPlaySong(0, snd, gobj, 0);
            }
        }
    }
    if (sfPfcFootFx == 2) {
        void *frame;
        void *tex;
        SfPfcPos pos;

        frame = *(void **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 24) + (right ? 28 : 4));
        tex = sfPfcFootTex(right == 0);
        pos = *(SfPfcPos *)(*(uint8_t **)(gobj + 12) + 336);
        sfPfcFootprint(frame, tex, &pos);
    }
}
#endif
