#include "sf/recovered.h"
#include "sf/psx_inline.h"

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

/* US retail 0x8005B238: selects an action neighbor or the first link. */
#ifdef SF_PS1_MATCHING
int32_t *sub_8005B238(void *points, void *object)
{
    typedef struct {
        int16_t x, y, z;
        uint16_t flags;
        int8_t edges[4];
    } SfRoutePoint;
    typedef struct {
        uint8_t pad00[67];
        uint8_t current;
    } SfRouteState;
    extern int32_t SfRouteDestination_8011CED8[3];
    SfRoutePoint *table = points;
    int32_t *result = 0;
    SfRouteState *state = *(SfRouteState **)((uint8_t *)object + 28);
    int32_t i = 0;
    int32_t preferred = 1;
    int32_t *destination = SfRouteDestination_8011CED8;

    for (; i < 3; i++) {
        int32_t index = *(i + table[state->current].edges);
        if (index >= 0) {
            SfRoutePoint *point = (SfRoutePoint *)((uintptr_t)(index * sizeof(*table)) + (uintptr_t)table);
            if (((point->flags & 0xf00) >> 8) == preferred) {
                destination[0] = point->x;
                destination[1] = point->y;
                result = destination;
                result[2] = point->z;
                break;
            }
        }
    }
    if (!result) {
        SfRouteDestination_8011CED8[0] = table[table[state->current].edges[0]].x;
        SfRouteDestination_8011CED8[1] = table[table[state->current].edges[0]].y;
        SfRouteDestination_8011CED8[2] = table[table[state->current].edges[0]].z;
        result = SfRouteDestination_8011CED8;
    }
    return result;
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

/* US 0x800C956C, authored name. The retail caller runs pass 1 for
 * type 3, then pass 0 for the other types unless it switched buffers.
 * The November queue uses a 16-byte stride. Retail stores the ordering
 * table in each entry and advances by 20. Recheck capacity each time. */
#ifdef SF_PS1_MATCHING
uint16_t iSubdivideLoop(uint8_t pass)
{
    typedef struct {
        uint32_t polygon;
        uint8_t kind;
        uint8_t parameters[11];
        uint32_t orderingTable;
    } Entry;
    extern uint32_t gSubdivideCount;
    extern int32_t gPacketAreaFull;
    extern uint8_t *GsOUT_PACKET_P;
    extern Entry gSubdividePolys[];
    extern void iegsDisplay_800D59CC(Entry *entry, uint32_t orderingTable);
    uint32_t start = (uint32_t)(uintptr_t)GsOUT_PACKET_P;
    uint32_t i;

    for (i = 0; i < gSubdivideCount; i++) {
        Entry *entry = &gSubdividePolys[i];
        uint32_t kind = entry->kind;

        if (gPacketAreaFull)
            break;
        if (kind != 3 && (pass % 2))
            continue;
        if ((pass == 0) & (kind == 3))
            continue;
        iegsDisplay_800D59CC(entry, entry->orderingTable);
    }
    return (uint16_t)(((uint32_t)(uintptr_t)GsOUT_PACKET_P - start) / 40);
}
#endif

/* 0x800C964C: EGSDisplaySubdividePolys (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). When stream flag bit 0 is set, redirects GsOUT_PACKET_P to the subdivision packet buffer for the current display buffer (SfOverlayLoadBase or SfSubdividePacketsB, end at +18224) and runs iSubdivideLoop(1) only, restoring the packet pointer afterwards; otherwise runs iSubdivideLoop(1) and iSubdivideLoop(0). Reports an overflow through sprintf(gErrorString, SfSubdividePacketTag) when gPacketAreaFull is set. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void EGSDisplaySubdividePolys(void)
{
    extern uint8_t sfSubdivideStreamFlags __asm__("SfStreamFlags");
    extern int16_t SfDisplayBufferIndex;
    extern uint8_t *GsOUT_PACKET_P;
    extern uint8_t *gPacketAreaEnd;
    extern int32_t gPacketAreaFull;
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
        gPacketAreaEnd = buf + 18224;
    }
    iSubdivideLoop(1);
    if (!split)
        iSubdivideLoop(0);
    else
        GsOUT_PACKET_P = saved;
    if (gPacketAreaFull)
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
    extern int32_t CollisionGobjSetModeEdgeGrab(uint8_t *gobj, void *probe);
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
    extern int32_t CollisionGobjSetModeEdgeGrab(uint8_t *gobj, void *probe);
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

/* 0x80015BEC. SysStreamTextureCacheOverlay in the prototype SIPHON.MAP
 * (0x8001588C). See MrSapps/UnfilteredSyphon 8950f27, src/main/system.c.
 * DataStreamCallback restores the first byte of the cache key on completion.
 * The linker supplies the span between the cache and level overlay bases. */
#ifdef SF_PS1_MATCHING
void SysStreamTextureCacheOverlay(char *name, void (*callback)(uint32_t))
{
    extern int32_t DrawSync(int32_t mode);
    extern int sprintf(char *buffer, const char *format, ...);
    extern int strcmp(const char *left, const char *right);
    extern char *strcpy(char *destination, const char *source);
    extern int32_t StreamOverlay(const char *name, uint32_t destination, uint32_t capacity,
                                 uint32_t context, uint32_t completion);
    extern const char SfOverlayPathFormat[12];
    extern uint8_t SfOverlayLoadBase[];
    extern char tcOverlay[];
    extern char _tcache_size[];
    char path[56];

    DrawSync(0);
    sprintf(path, SfOverlayPathFormat, name);
    if (strcmp(name, tcOverlay) == 0) {
        callback(0);
        return;
    }

    StreamOverlay(path, (uint32_t)(uintptr_t)SfOverlayLoadBase, (uint32_t)(uintptr_t)_tcache_size,
                  (uint8_t)name[0] | 0xff000000u, (uint32_t)(uintptr_t)callback);
    strcpy(tcOverlay + 1, name + 1);
    tcOverlay[0] = 0;
}
#endif

/* 0x80015CD0: StallOverlayCallback (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Stall overlay-load completion callback: sets the loaded flag (SfByte_801169F0). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void StallOverlayCallback(uint32_t context)
{
    extern uint8_t gStallLoaded __asm__("SfByte_801169F0");

    (void)context;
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
    extern void WeaponDrop(void *weapon, int32_t mode);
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

/* US 0x8006CB74: game_batch66.c and MrSapps/UnfilteredSyphon 8950f27 sound.c
   (used with permission). Retail considers only the first four IDs. */
#ifdef SF_PS1_MATCHING
void sub_8006CB74(void *input, uint8_t *source)
{
    typedef struct {
        uint32_t used;
        const int16_t tracks[32];
    } XaSelection;
    extern int32_t rand(void);
    extern void SysPlayXA(int32_t track, void *source, int32_t queue);
    int32_t options[32];
    int32_t count = 0;
    uint32_t track = 0;
    int32_t pick;
    int16_t id = ((XaSelection *)input)->tracks[track];

    while (id != -1) {
        if (track >= 4)
            break;
        if (!(((XaSelection *)input)->used & (1u << track)))
            options[count++] = track;
        id = ((XaSelection *)input)->tracks[++track];
    }
    /* Each nonempty table resets as its last available entry is played. */
    pick = rand() % count;
    ((XaSelection *)input)->used |= 1u << options[pick];
    SysPlayXA(((XaSelection *)input)->tracks[options[pick]], source, 0);
    if (count == 1)
        ((XaSelection *)input)->used = 0;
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
    extern void sub_80029FD4(uint8_t *timer, int32_t a, int32_t b, uint8_t *obj);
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
        sub_80029FD4(D_8010B6D4, 0, 31, (uint8_t *)obj);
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
    extern uint8_t gInEOLState __asm__("SfByte_801168D8");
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
                if (id != 0 && (gInEOLState == 0 || (id != 10 && id != 17))) {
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

/* 0x8004B87C: MovementGobjJumpCAS (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Picks the jump action for a moving object: probes the three ledge edges, maps the movement flags to a climb, hop or vault action, snaps the climb target height for the vault case and requests the action through CAS before clearing the jump-request bit. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void MovementGobjJumpCAS(int32_t id)
{
    typedef struct SfMjcVec { int32_t x; int32_t y; int32_t z; int32_t w; } SfMjcVec;
    extern uint8_t *sfMjcInfos __asm__("gameObjectsInfo");
    extern uint8_t sfMjcFoundEdge(void *gobj, int32_t edge, uint8_t take) __asm__("sub_8008B164");
    extern void sfMjcRequest(int32_t id, int32_t action) __asm__("CASRequestAction");
    uint8_t *gobj = *(uint8_t **)(sfMjcInfos + (int16_t)id * 76 + 52);
    uint32_t action = 0;
    uint8_t *move;
    uint32_t flags;
    SfMjcVec v;
    int32_t top;
    int32_t floor;

    if (gobj != NULL && *(uint8_t **)(gobj + 12) != NULL && *(uint8_t **)(*(uint8_t **)(gobj + 12) + 408) != NULL) {
    if (!(*(uint32_t *)(*(uint8_t **)(gobj + 12) + 404) & 0x40000)) {
        sfMjcFoundEdge(gobj, 5, 0);
        sfMjcFoundEdge(gobj, 6, 0);
        sfMjcFoundEdge(gobj, 7, 0);
        flags = *(uint32_t *)(*(uint8_t **)(gobj + 12) + 404);
        if ((flags & 0x3000) == 0x3000) {
            action = 25;
        } else if ((flags & 0xC000) == 0xC000) {
            action = 26;
        } else if ((flags & 0x30000) == 0x30000) {
            action = 24;
        } else if (flags & 0x20) {
            action = 25;
        } else if (flags & 0x40) {
            action = 26;
        } else if (flags & 0x80) {
            action = 24;
        }
        switch (action) {
        case 25:
            sfMjcFoundEdge(gobj, 5, 1);
            break;
        case 26:
            sfMjcFoundEdge(gobj, 6, 1);
            break;
        case 24:
            sfMjcFoundEdge(gobj, 7, 1);
            move = *(uint8_t **)(gobj + 12);
            top = *(int32_t *)(move + 300);
            floor = *(int32_t *)(move + 272) - 9;
            v = *(SfMjcVec *)move;
            if (floor - 32 < top) {
                v.y = top;
            } else {
                v.y = floor;
            }
            *(SfMjcVec *)(*(uint8_t **)(*(uint8_t **)(gobj + 12) + 408) + 180) = v;
            break;
        }
        if (action != 0) {
            sfMjcRequest(*(int16_t *)(gobj + 2), action);
        }
    }
    *(uint32_t *)(*(uint8_t **)(gobj + 12) + 404) &= ~0x40000;
    }
}
#endif

/* 0x8005C728: NPCStrafeAwayFromPath (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Steers an NPC sideways off its path when another object blocks it: picks the strafe side from the relative position, records the strafing object and starts the strafe move. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCStrafeAwayFromPath(void *obj)
{
    typedef struct SfSapVec { int32_t x; int32_t y; int32_t z; int32_t w; } SfSapVec;
    typedef struct SfSapPoint { int16_t x; int16_t y; int16_t z; int16_t pad; int32_t flags; } SfSapPoint;
    typedef struct SfSapNpc { int32_t dirX; int32_t dirY; int32_t dirZ; uint8_t pad0C[20]; uint32_t flags; uint8_t pad24[12]; int16_t count; uint8_t pad32[15]; uint8_t speed; uint8_t pad42; uint8_t cur; uint8_t pad44[5]; uint8_t prev; uint8_t pad4A[2]; uint8_t mode; uint8_t pad4D[3]; } SfSapNpc;
    extern SfSapPoint *sfSapPath __asm__("pathInfo");
    extern int16_t sfSapGobj __asm__("SfNpcStrafeGobjId");
    extern int16_t sfSapPoint __asm__("SfInt16_801167A0");
    extern int16_t sfSapMoveMode __asm__("pointActionMoveMode");
    extern void sfSapDelta(SfSapPoint *path, void *obj, SfSapVec *target, void *dir) __asm__("NPCPathDeltaToAction");
    extern void sfSapNavigate(void *obj) __asm__("NPCNavigateActionPath");
    SfSapNpc *npc = *(SfSapNpc **)((uint8_t *)obj + 28);
    SfSapVec target;
    SfSapVec from;

    if (npc->count == 0x7FFE) {
        target.x = sfSapPath[npc->cur].x;
        target.y = sfSapPath[npc->cur].y;
        target.z = sfSapPath[npc->cur].z;
        sfSapDelta(sfSapPath, obj, &target, npc);
        from.x = sfSapPath[npc->prev].x;
        from.y = sfSapPath[npc->prev].y;
        from.z = sfSapPath[npc->prev].z;
        *(uint8_t *)(*(uint8_t **)(*(uint8_t **)((uint8_t *)obj + 12) + 408) + 68) = 1;
        *(SfSapVec *)(*(uint8_t **)(*(uint8_t **)((uint8_t *)obj + 12) + 408) + 72) = from;
        *(SfSapVec *)(*(uint8_t **)(*(uint8_t **)((uint8_t *)obj + 12) + 408) + 88) = target;
        npc->count = 0x7FFF;
        npc->prev = npc->cur;
        npc->flags |= 0x1000;
        sfSapMoveMode = 7;
        npc->speed = 0x7F;
        npc->mode = 0;
        sfSapGobj = *(int16_t *)((uint8_t *)obj + 2);
        return;
    }
    if (!(npc->flags & 0x1000)) {
        npc->speed = 0x7F;
        npc->mode = 0;
        sfSapGobj = *(int16_t *)((uint8_t *)obj + 2);
        sfSapMoveMode = 7;
        sfSapNavigate(obj);
        if (npc->count <= 0) {
            npc->speed = 0;
            sfSapPoint = -1;
            npc->dirX = -npc->dirX;
            npc->dirZ = -npc->dirZ;
            npc->flags |= 0x1000;
        }
    }
}
#endif

/* 0x80055ACC: ParticleUpdateShell (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Updates spent shell-casing particles: applies gravity and drift, projects them for depth sorting, and frees each casing when it reaches the floor, remembering the last freed one. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void ParticleUpdateShell(void *grp)
{
    typedef struct SfPusVec { int32_t x; int32_t y; int32_t z; int32_t w; } SfPusVec;
    typedef struct SfPusGroup { uint8_t pad00[26]; int16_t wind; int16_t floor; int16_t head; uint8_t pad20[6]; int8_t bias; uint8_t pad27[13]; } SfPusGroup;
    typedef struct SfPusParticle { SfPusVec pos; SfPusVec vel; uint8_t pad20[4]; int16_t state; int16_t next; uint8_t pad28[4]; int32_t z; uint8_t pad30[8]; int32_t xy0; int32_t xy1; uint8_t pad40[34]; int16_t angle; int16_t step; uint8_t pad66[2]; } SfPusParticle;
    extern SfPusParticle sfPusPool[] __asm__("SfParticlePool");
    extern void *sfPusLanded __asm__("SfWord_801166F4");
    extern int32_t sfPusActive __asm__("SfWord_801166E0");
    extern int32_t sfPusCos(int32_t a) __asm__("rcos");
    extern int32_t sfPusSin(int32_t a) __asm__("rsin");
    extern void sfPusProject(void *world, SfPusVec *screen) __asm__("EGSDisplayTransformWorldToScreen");
    extern void sfPusFree(void *g, void *p, int32_t prev, int32_t i) __asm__("ParticleFree");
    SfPusGroup *g = grp;
    SfPusVec screen;
    SfPusVec tip;
    int32_t prev = 0;
    int32_t i = g->head;
    int32_t next;
    SfPusParticle *p;
    int32_t depth;
    int32_t bias;

    while (i >= 0) {
        p = &sfPusPool[i];
        next = p->next;
        if (--p->state == 0) {
            goto free;
        }
        p->angle += p->step;
        tip.x = p->pos.x + (sfPusCos(p->angle) >> 10);
        tip.y = p->pos.y;
        tip.z = p->pos.z + (sfPusSin(p->angle) >> 10);
        p->angle += p->step;
        sfPusProject(p, &screen);
        if (screen.z > 0) {
            p->xy1 = (uint16_t)screen.x - (screen.y << 16);
            sfPusProject(&tip, &screen);
            if (screen.z > 0) {
                p->xy0 = (uint16_t)screen.x - (screen.y << 16);
                depth = (screen.z >> 2) - (screen.z >> 4);
                depth += (bias = g->bias - 16);
                if (depth >= 0) {
                    p->z = depth;
                } else {
                    p->z = 0;
                }
            }
        }
        if (screen.z <= 0) {
        free:
            sfPusFree(g, p, prev, i);
        } else {
            p->pos.x += p->vel.x;
            p->vel.y += g->wind;
            p->pos.y += p->vel.y >> 12;
            p->pos.z += p->vel.z;
            if (p->pos.y < g->floor) {
                sfPusFree(g, p, prev, i);
                sfPusLanded = p;
            } else {
                prev = i;
            }
        }
        i = next;
    }
    if (g->head < 0) {
        sfPusActive = 0;
    }
}
#endif

/* 0x80056740: NPCPlayRandXA (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Plays a random XA voice line of the requested kind for an NPC's voice set, avoiding the line played last and skipping when an XA line is already playing. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCPlayRandXA(uint8_t *obj, int32_t kind)
{
    typedef struct SfPrxEntry { int16_t *tracks; uint8_t count; uint8_t pad05; int16_t used; } SfPrxEntry;
    typedef struct SfPrxNpc { uint8_t pad00[44]; int16_t dist; uint8_t pad2E[34]; uint8_t timer; uint8_t pad51; uint8_t voice; uint8_t pad53; } SfPrxNpc;
    extern SfPrxEntry sfPrxTable[][6] __asm__("SfNpcXATable");
    extern int32_t sfPrxLast __asm__("SfNpcLastXA");
    extern uint8_t *sfPrxPlayer __asm__("gObjPlayer");
    extern uint8_t sfPrxBusy(void) __asm__("SysSoundIsXAPlaying");
    extern void sfPrxPlay(int32_t track, void *obj, int32_t flags) __asm__("SysPlayXA");
    extern int rand(void);
    SfPrxNpc *npc = *(SfPrxNpc **)((uint8_t *)obj + 28);
    SfPrxEntry *e;
    int32_t r;
    int32_t offset;

    if (sfPrxBusy() != 0) {
        return;
    }
    if (npc->timer != 0 && kind >= 2) {
        return;
    }
    if (npc->voice == 12) {
        return;
    }
    e = &sfPrxTable[npc->voice][kind];
    if (e->tracks == NULL) {
        return;
    }
    r = rand() % e->count;
    if (npc->voice == 10) {
        if (!(**(uint32_t **)(sfPrxPlayer + 16) & 2)) {
            return;
        }
        if (npc->dist > 256) {
            return;
        }
    }
    if (kind >= 2) {
        if (sfPrxLast == e->tracks[r]) {
            return;
        }
        if ((e->used >> r) & 1) {
            return;
        }
    }
    offset = 0;
    if (npc->voice == 0) {
        offset = *(uint16_t *)((uint8_t *)obj + 2) & 1;
    } else if (npc->voice == 2) {
        if (!(**(uint32_t **)(sfPrxPlayer + 16) & 2)) {
            return;
        }
        offset = *(uint16_t *)((uint8_t *)obj + 2) & 3;
    }
    sfPrxPlay(e->tracks[r] + offset, obj, 0);
    sfPrxLast = e->tracks[r];
    npc->timer = rand() | 0xC0;
    if (npc->voice < 2) {
        return;
    }
    e->used |= 1 << r;
    if (npc->voice < 3) {
        return;
    }
    npc->timer >>= 1;
}
#endif

/* 0x80060500: NPCActivationOK (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Decides whether an NPC may be activated: checks its path, the level alert and active-NPC limits and the pop-remove and end-activation flags, deactivating another NPC when needed. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t NPCActivationOK(int32_t id)
{
    extern uint8_t *sfAokInfos __asm__("gameObjectsInfo");
    extern uint8_t *sfAokModels __asm__("gameObjectsModelInfo");
    extern uint8_t sfAokEnd __asm__("NPCEndActivationFlag");
    extern int16_t sfAokGenId __asm__("SfNpcGenLastId");
    extern int32_t sfAokGenTick __asm__("SfNpcGenLastTick");
    extern uint8_t sfAokActive __asm__("SfByte_80116988");
    extern int16_t sfAokPopRemove __asm__("NPCPopRemoveID");
    extern int32_t sfAokActiveTick __asm__("SfWord_801168CC");
    extern int32_t sfAokTick __asm__("gExeTick");
    extern uint8_t sfAokAlert __asm__("gNPCLevelAlertFlag");
    extern int16_t sfAokLevel __asm__("gSysInfo");
    extern int16_t sfAokSpecific __asm__("gLevelSpecificNpcID");
    extern uint8_t *sfAokLevData __asm__("gLevData");
    extern void sfAokPathInfo(int32_t id, int32_t *a, int32_t *b) __asm__("LevelGetPathInfo");
    extern void sfAokDeactivate(int32_t force, int32_t id) __asm__("NPCTryToDeactivate");
    int32_t a;
    int32_t b;
    int32_t ok = 1;
    int32_t force;
    int32_t type;

    sfAokPathInfo(id, &a, &b);
    if (b == 0) {
        *(uint8_t *)(*(uint8_t **)(sfAokInfos + id * 76 + 52) + 35) |= 2;
        return 0;
    }
    if (sfAokEnd) {
        return 0;
    }
    if (sfAokGenId >= 0 && (uint32_t)(sfAokTick - sfAokGenTick) < 20) {
        if (sfAokGenId == id) {
            sfAokGenId = -1;
        } else {
            ok = 0;
        }
    } else if (sfAokAlert && sfAokLevel == 7) {
        ok = 0;
        if (id == sfAokSpecific) {
            if (sfAokActive < *(int16_t *)(sfAokLevData + 82)) {
                ok = 1;
            } else if (sfAokPopRemove < 0) {
                sfAokDeactivate(0, id);
            }
        }
    } else if (sfAokActive >= *(int16_t *)(sfAokLevData + 82)) {
        if (sfAokPopRemove < 0) {
            force = 0;
            if (sfAokLevel == 11 || sfAokLevel == 12 || sfAokLevel == 13) {
                if (id != 666) {
                    type = *(int16_t *)(sfAokModels + *(int32_t *)(sfAokInfos + id * 76) * 20);
                } else {
                    type = 666;
                }
                if (type == 101 || type == 92) {
                    force = 1;
                }
            }
            sfAokDeactivate(force, id);
        }
        ok = 0;
    }
    if (ok) {
        sfAokActive++;
        sfAokActiveTick = sfAokTick;
    }
    return ok;
}
#endif

/* 0x80077FD8: GobjLOSLoop (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Line-of-sight loop over one sector object list: tags each object's bounding box as forced or normal by type, skips the ignored objects, culls by screen and tests the ray against the rotated box, appending hits up to the 20-entry hit array. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void GobjLOSLoop(void *query, int32_t type, int32_t flags)
{
    typedef struct SfGllAnim { uint8_t pad00[12]; void *frame; uint8_t *model; } SfGllAnim;
    typedef struct SfGllGobj { uint8_t pad00[2]; int16_t id; uint8_t pad04[4]; SfGllAnim *anim; uint8_t pad0c[22]; uint8_t state; } SfGllGobj;
    typedef struct SfGllNode { SfGllGobj *gobj; uint8_t pad04[12]; struct SfGllNode *next; } SfGllNode;
    typedef struct SfGllSector { uint8_t pad00[40]; SfGllNode *lists[6]; } SfGllSector;
    typedef struct SfGllFace { int32_t count; uint8_t pad04[4]; void *normal; uint8_t buf[20]; } SfGllFace;
    typedef struct SfGllHit { uint8_t pad00[8]; int32_t type; void *box; uint8_t pad10[56]; void *owner; void *window; } SfGllHit;
    extern uint8_t *sfGllInfos __asm__("gameObjectsInfo");
    extern uint8_t *sfGllModels __asm__("gameObjectsModelInfo");
    extern SfGllSector sfGllSector __asm__("gCobjDummySector_Gobj");
    extern SfGllFace sfGllFace __asm__("losAnimFace");
    extern uint32_t sfGllHitCount __asm__("losHitCount");
    extern SfGllHit sfGllHits[] __asm__("losHitArray");
    extern int16_t sfGllCount __asm__("SfHalf_80116B38");
    extern int16_t sfGllEndZ __asm__("losEndPointZ");
    extern uint8_t sfGllRay[] __asm__("losRay");
    extern void sfGllInitBox(void *model) __asm__("InitBxv");
    extern void sfGllSetup(void *m) __asm__("LOSSetupGTE");
    extern int32_t sfGllOnScreen(int32_t z, int32_t r) __asm__("LOSOnScreen");
    extern int32_t sfGllRotBox(void *box, int32_t z, SfGllHit *hit, void *ray) __asm__("LOSRotBoxV");
    SfGllNode *node;
    SfGllGobj *gobj;
    uint8_t *model;
    SfGllGobj *ignore0;
    SfGllGobj *ignore1;
    SfGllHit *hit;
    void *box;
    int32_t objType;
    uint32_t state;
    int32_t f;
    uint8_t forced;

    node = sfGllSector.lists[type];
    ignore0 = *(SfGllGobj **)((uint8_t *)query + 160);
    ignore1 = *(SfGllGobj **)((uint8_t *)query + 164);
    sfGllFace.count = 3;
    sfGllFace.normal = sfGllFace.buf;
    hit = &sfGllHits[sfGllHitCount];
    while (node != NULL) {
        gobj = node->gobj;
        model = gobj->anim->model;
        objType = gobj->id == 666 ? 666 : *(int16_t *)(sfGllModels + *(int32_t *)(sfGllInfos + gobj->id * 76) * 20);
        state = gobj->state;
        f = 0;
        if (objType == 44 || objType == 98 || objType == 56 || objType == 30 || objType == 108 || objType == 32 || state == 9) {
            f = 1;
        }
        forced = f;
        if (*(int32_t *)(model + 116) == -1) {
            sfGllInitBox(model);
        }
        box = model + 48;
        if (!forced) {
            *(int32_t *)(model + 48) = -1;
        } else {
            *(int32_t *)(model + 48) = 0;
        }
        if (gobj == ignore1 || gobj == ignore0) {
            node = node->next;
            continue;
        }
        sfGllSetup(gobj->anim->frame);
        if (sfGllOnScreen(6000, 150) || forced) {
            sfGllCount++;
            hit->owner = gobj->anim;
            if (sfGllRotBox(box, sfGllEndZ, hit, sfGllRay)) {
                hit->window = node;
                hit->type = type;
                hit->box = box;
                if (sfGllHitCount < 19) {
                    sfGllHitCount++;
                }
                hit = &sfGllHits[sfGllHitCount];
            }
        }
        node = node->next;
    }
}
#endif

/* 0x80062918: NPCDropPickupStuff (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Makes a dying NPC drop what it carries: friendly or flagged NPCs with an attitude of 19 or 20 have it reset and their weapon replaced, the weapon is dropped, and an NPC holding a key drops it. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCDropPickupStuff(int32_t id)
{
    extern uint8_t *sfDpsInfos __asm__("gameObjectsInfo");
    extern uint8_t *sfDpsModels __asm__("gameObjectsModelInfo");
    extern int32_t sfDpsPlayer __asm__("gPlayerOffset");
    extern uint16_t SfHalf_80116926;
    extern void sfDpsReplace(uint8_t *gobj) __asm__("WeaponReplace");
    extern void sfDpsDrop(uint8_t *gobj, int32_t flag) __asm__("WeaponDrop");
    extern void sfDpsKeyDrop(uint8_t *gobj) __asm__("sub_8008D6E8");
#define SF_DPS_REC(g) (sfDpsInfos + *(int16_t *)((g) + 2) * 76)
#define SF_DPS_ATT(r) ((r)[36] != 0 ? (r)[36] \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x1000 ? 19 \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x2000 ? 20 : 0)))
    uint8_t *obj;
    uint32_t flags;
    auto inline uint8_t sfDpsHasKey(uint8_t *g);
    inline uint8_t sfDpsHasKey(uint8_t *g)
    {
        int32_t key = *(int32_t *)(SF_DPS_REC(g) + 48);
        int32_t has = 0;
        if (key != -1 && key != 666) {
            has = *(int16_t *)(sfDpsModels + *(int32_t *)(sfDpsInfos + key * 76) * 20) == 28;
        }
        return has;
    }

    obj = *(uint8_t **)(sfDpsInfos + id * 76 + 52);
    if (SF_DPS_REC(obj)[36] != 0
        || ((flags = *(uint32_t *)(SF_DPS_REC(obj) + 36)) & 0x3000) == 0x1000 || (flags & 0x3000) == 0x2000
        || *(int16_t *)(obj + 2) == sfDpsPlayer || (flags & 0x4000)) {
        if (SF_DPS_ATT(SF_DPS_REC(obj)) == 19 || SF_DPS_ATT(SF_DPS_REC(obj)) == 20) {
            *(uint32_t *)(SF_DPS_REC(obj) + 36) &= ~0x3000;
            SF_DPS_REC(obj)[36] = SfHalf_80116926;
            sfDpsReplace(obj);
        }
        sfDpsDrop(obj, 1);
        *(*(uint8_t **)(obj + 28) + 65) = 0;
    }
    if (sfDpsHasKey(obj)) {
        sfDpsKeyDrop(obj);
    }
#undef SF_DPS_REC
#undef SF_DPS_ATT
}
#endif

/* 0x8005B7B0: NPCHazmatDone (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Hazmat NPC state handler: runs the shared countdown, and when it expires near a live generator path posts the hazmat message, sets the NPC's flags and plays a random XA line; when the animation reports done it sets the level attitude, requests the done action and resets awareness. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCHazmatDone(uint8_t *obj)
{
    typedef struct SfHzdNpc { uint8_t pad00[32]; uint32_t flags; uint8_t pad24[12]; int16_t timer; uint8_t pad32[21]; uint8_t flags71; } SfHzdNpc;
    extern uint8_t *sfHzdInfos __asm__("gameObjectsInfo");
    extern uint8_t *sfHzdGen __asm__("generatorInfo");
    extern int16_t sfHzdSys __asm__("gSysInfo");
    extern int16_t SfHalf_8011677C;
    extern int16_t SfHalf_80116ACC;
    extern void sfHzdCAS(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern void sfHzdPost(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h) __asm__("SysPostMessage");
    extern int32_t sfHzdRand(void) __asm__("rand");
    extern void sfHzdXA(int32_t track, uint8_t *obj, int32_t flag) __asm__("SysPlayXA");
    extern void sfHzdAware(uint8_t *obj, int32_t level, int32_t a, int32_t b) __asm__("NPCSetAwarenessLevel");
    SfHzdNpc *npc;
    int16_t t;
    int32_t k;
    uint16_t *gen;

    npc = *(SfHzdNpc **)(obj + 28);
    if (npc->timer == 32766) {
        SfHalf_8011677C = 800;
        npc->timer = 32767;
        return;
    }
    if (*(*(uint8_t **)(obj + 16) + 8) != 1) {
        t = --SfHalf_8011677C;
        if (t > 0 && npc->timer != 32767) {
            return;
        }
        k = *(int32_t *)(sfHzdInfos + *(int16_t *)(obj + 2) * 76 + 48);
        if (k < 0) {
            return;
        }
        gen = (uint16_t *)(sfHzdGen + *(int32_t *)(sfHzdInfos + *(int16_t *)(*(uint8_t **)(sfHzdInfos + k * 76 + 52) + 2) * 76 + 48) * 16);
        if (gen == NULL) {
            return;
        }
        if (t <= 0) {
            sfHzdCAS(*(int16_t *)(obj + 2), 64);
            obj[35] = (obj[35] & ~1) | 8;
            sfHzdPost(36, 3, *(int16_t *)(obj + 2), *(int32_t *)(sfHzdInfos + *(int16_t *)(obj + 2) * 76 + 48), 0, 0, 0, 0);
            (*(SfHzdNpc **)(obj + 28))->flags |= 0x80000;
            sfHzdXA((sfHzdRand() & 4) + 370 + (*(int16_t *)(obj + 2) & 3), obj, 0);
        } else {
            if ((*gen & 0x7FF) == 0 && t >= 101) {
                SfHalf_8011677C = 100;
            }
        }
    } else {
        if (sfHzdSys == 3) {
            sfHzdInfos[*(int16_t *)(obj + 2) * 76 + 36] = 4;
        } else {
            sfHzdInfos[*(int16_t *)(obj + 2) * 76 + 36] = 2;
        }
        sfHzdCAS(*(int16_t *)(obj + 2), 37);
        npc->flags71 &= ~1;
        npc->flags = (npc->flags & ~8) | 1;
        sfHzdAware(obj, 2, 1, 0);
        npc->timer = 0;
        SfHalf_80116ACC = *(int16_t *)(obj + 2);
    }
}
#endif

/* 0x8006AFD8: SoundSetupFootsteps (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Sets up the per-surface footstep sound table for the current level: a jump table on the level number fills all 26 surface entries with the level's default sample and then overrides selected surfaces. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SoundSetupFootsteps(void)
{
    extern int16_t sfSsfLevel __asm__("gSysInfo");
    extern uint8_t sfSsfStep[] __asm__("gSoundFootstep");
    int32_t i;

#define SF_SSF_FILL(v) { uint8_t c = (v); uint8_t *a = sfSsfStep; for (i = 25; i >= 0; i--) a[i] = c; }
    switch (sfSsfLevel) {
    case 0:
    case 1:
    case 2:
    case 20:
        SF_SSF_FILL(43);
        sfSsfStep[14] = 40;
        sfSsfStep[2] = 46;
        sfSsfStep[15] = 46;
        break;
    case 3:
        SF_SSF_FILL(52);
        sfSsfStep[12] = 52;
        sfSsfStep[11] = 43;
        sfSsfStep[14] = 43;
        break;
    case 4:
        SF_SSF_FILL(43);
        break;
    case 5:
    case 6:
        SF_SSF_FILL(43);
        sfSsfStep[3] = 40;
        sfSsfStep[20] = 58;
        sfSsfStep[13] = 58;
        sfSsfStep[2] = 61;
        sfSsfStep[19] = 40;
        sfSsfStep[14] = 40;
        sfSsfStep[15] = 46;
        break;
    case 7:
    case 9:
    case 10:
        SF_SSF_FILL(55);
        sfSsfStep[11] = 43;
        sfSsfStep[15] = 61;
        break;
    case 8:
        SF_SSF_FILL(43);
        break;
    case 11:
    case 12:
    case 13:
        SF_SSF_FILL(43);
        sfSsfStep[20] = 58;
        sfSsfStep[13] = 58;
        sfSsfStep[12] = 40;
        break;
    case 14:
    case 15:
        SF_SSF_FILL(40);
        sfSsfStep[20] = 58;
        sfSsfStep[13] = 58;
        sfSsfStep[2] = 61;
        break;
    case 16:
        SF_SSF_FILL(43);
        sfSsfStep[20] = 58;
        sfSsfStep[13] = 58;
        sfSsfStep[2] = 61;
        sfSsfStep[15] = 46;
        break;
    case 17:
    case 18:
        SF_SSF_FILL(40);
        sfSsfStep[2] = 46;
        sfSsfStep[15] = 46;
        sfSsfStep[20] = 58;
        sfSsfStep[13] = 58;
        break;
    case 19:
        SF_SSF_FILL(43);
        sfSsfStep[15] = 46;
        break;
    }
#undef SF_SSF_FILL
}
#endif

/* 0x8004CD24: ParticleDamageDelay (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Returns the frame delay before a shot's damage lands: zero for sniper-mode player rifles, melee attitudes and unarmed models, otherwise the distance from the shooter's weapon tip (or a muzzle point projected from the gun frame) to the target, scaled by 1/128 for weapon 16 and (d-512)/512 otherwise. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t ParticleDamageDelay(int32_t id, int32_t *target)
{
    extern uint8_t *sfPddInfos __asm__("gameObjectsInfo");
    extern uint8_t *sfPddModels __asm__("gameObjectsModelInfo");
    extern int32_t sfPddPlayer __asm__("gPlayerOffset");
    extern int32_t sfPddSniper __asm__("gSniperMode");
    extern int32_t sfPddWeapon __asm__("gCurrentWeapon");
    extern void sfPddTip(uint8_t *gobj, int32_t *tip) __asm__("WeaponGetTip");
    extern int32_t sfPddMul(int32_t a, int32_t b) __asm__("EGSMathFIXMul");
    extern void sfPddDist(int32_t *a, int32_t *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
#define SF_PDD_REC(g) (sfPddInfos + *(int16_t *)((g) + 2) * 76)
#define SF_PDD_ATT(r) ((r)[36] != 0 ? (r)[36] \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x1000 ? 19 \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x2000 ? 20 : 0)))
    int32_t tip[3];
    int32_t dir[3];
    int32_t dist;
    uint8_t *gobj;
    uint8_t *gun;
    int32_t att;
    int32_t delay;

    gobj = *(uint8_t **)(sfPddInfos + id * 76 + 52);
    att = SF_PDD_ATT(SF_PDD_REC(gobj));
    if (sfPddSniper && id == sfPddPlayer && (att == 12 || att == 13 || att == 18)) {
        return 0;
    }
    if (att == 6 || att == 7) {
        return 0;
    }
    if ((gobj[34] == 1 || gobj[34] == 2)
        && (id == sfPddPlayer || (*(int32_t *)(*(uint8_t **)(gobj + 28) + 32) & 0x200))) {
        sfPddTip(gobj, tip);
    } else {
        if (*(int16_t *)(gobj + 2) == 666) {
            return 0;
        }
        if (*(int16_t *)(sfPddModels + *(int32_t *)SF_PDD_REC(gobj) * 20) != 3) {
            return 0;
        }
        gun = *(uint8_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 24) + 16);
        tip[0] = *(int32_t *)(gun + 20);
        tip[1] = *(int32_t *)(gun + 24);
        tip[2] = *(int32_t *)(gun + 28);
        tip[1] = -tip[1];
        dir[0] = *(int16_t *)(gun + 4);
        dir[1] = *(int16_t *)(gun + 10);
        dir[2] = *(int16_t *)(gun + 16);
        dir[1] = -dir[1];
        dir[0] = sfPddMul(dir[0], 256);
        dir[1] = sfPddMul(dir[1], 256);
        dir[2] = sfPddMul(dir[2], 256);
        tip[0] += dir[0];
        tip[1] += dir[1];
        tip[2] += dir[2];
    }
    sfPddDist(tip, target, &dist);
    if ((*(int16_t *)(gobj + 2) != sfPddPlayer ? SF_PDD_ATT(SF_PDD_REC(gobj)) : sfPddWeapon) != 16) {
        delay = (dist - 512) >> 9;
    } else {
        delay = dist >> 7;
    }
    if (delay < 0) {
        delay = 0;
    }
    return delay;
#undef SF_PDD_REC
#undef SF_PDD_ATT
}
#endif

/* 0x8005BB74: NPCThrowGrenade (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Lets an NPC throw a grenade at the player: checks the grenade slot and range, records the thrower, aims from the NPC's view origin and sets the throw timer from the weapon's fuse and a random spread. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCThrowGrenade(uint8_t *obj)
{
    extern uint8_t *sfNtgInfos __asm__("gameObjectsInfo");
    extern int32_t sfNtgPlayer __asm__("gPlayerOffset");
    extern int32_t sfNtgWeapon __asm__("gCurrentWeapon");
    struct sfNtgGs { uint8_t ready, b1, b2, b3; int32_t weapon; };
    extern struct sfNtgGs *sfNtgGrenade[] __asm__("SfNpcGrenadeGobjs");
    extern int32_t sfNtgPos[] __asm__("grenadePos");
    extern int32_t sfNtgPc[] __asm__("pcPos");
    extern int32_t sfNtgView[] __asm__("SfNpcViewOrigin");
    extern int32_t sfNtgTick __asm__("gExeTick");
    struct sfNtgWi { int32_t w0, w4, w8, w12, w16; uint32_t w20; int32_t w24, w28; };
    extern struct sfNtgWi sfNtgWeaponInfo[] __asm__("gWeaponInfo");
    extern void *sfNtgPath __asm__("pathInfo");
    extern int16_t npcGrenadeThrowerID;
    extern uint16_t SfHalf_80116926;
    extern int32_t sfNtgLink(uint8_t *obj) __asm__("NPCGetGrenadeLink");
    extern void sfNtgDelta(void *path, uint8_t *obj, int32_t *pos, uint8_t *npc) __asm__("NPCPathDeltaToAction");
    extern void sfNtgRequest(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern void sfNtgSeen(uint8_t *obj, int32_t a, int32_t b) __asm__("NPCSetLOSFirstSeen");
    extern int32_t sfNtgRand(void) __asm__("rand");
#define SF_NTG_REC(g) (sfNtgInfos + *(int16_t *)((g) + 2) * 76)
#define SF_NTG_ATT(r) ((r)[36] != 0 ? (r)[36] \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x1000 ? 19 \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x2000 ? 20 : 0)))
    uint8_t *npc;
    int32_t r;
    uint32_t w;

    npc = *(uint8_t **)(obj + 28);
    if (sfNtgGrenade[1]->ready != 0 && npc[76] == 0 && !(**(uint32_t **)(obj + 16) & 0x1000000)) {
        if (sfNtgLink(obj) >= 0) {
            npcGrenadeThrowerID = *(int16_t *)(obj + 2);
            npc[65] = 0;
            if (sfNtgPos[1] - sfNtgView[1] < 640) {
                sfNtgPos[0] = sfNtgPc[0] + (sfNtgRand() & 63) - 31;
                sfNtgPos[2] = sfNtgPc[2] + (sfNtgRand() & 63) - 31;
            } else {
                sfNtgPos[1] += 128;
            }
            sfNtgGrenade[1]->weapon = (*(uint32_t *)(SF_NTG_REC(obj) + 36) & 0x3000) != 0x2000 ? 19 : 20;
            sfNtgDelta(sfNtgPath, obj, sfNtgPos, npc);
            sfNtgRequest(*(int16_t *)(obj + 2), 59);
            *(int32_t *)(npc + 36) = sfNtgTick;
            sfNtgSeen(obj, 1, 0);
            r = sfNtgRand();
            w = sfNtgWeaponInfo[*(int16_t *)(obj + 2) != sfNtgPlayer ? SF_NTG_ATT(SF_NTG_REC(obj)) : sfNtgWeapon].w20;
            npc[65] = 0;
            npc[76] = ((w >> 26) & 31)
                + 20 + (r & 31);
        } else {
            if (SF_NTG_ATT(SF_NTG_REC(obj)) == 19 || SF_NTG_ATT(SF_NTG_REC(obj)) == 20) {
                SF_NTG_REC(obj)[36] = SfHalf_80116926;
            }
            *(int16_t *)(npc + 48) = 0;
        }
    }
#undef SF_NTG_REC
#undef SF_NTG_ATT
}
#endif

/* 0x8006B2D4: SysInitSound (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Initialises the sound system: opens the sound hog until it succeeds, clears the song handles, waits for the SPU with a retry, loads the player, ambient, radio and music banks, registers the XA and MIDI blocks and restores the master volumes and stereo flag. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SysInitSound(int32_t name, int32_t arg1)
{
    struct sfSisSlot { int32_t type, song, source; };
    extern int32_t *D_801167E8;
    extern void *D_8011601C;
    extern int32_t *SfWord_801167F0;
    extern void *SfWord_801167F4;
    extern uint8_t SfByte_80116024;
    extern uint8_t SfSoundExciteShootByte;
    extern int32_t SfSoundExciteChaseLevel;
    extern int32_t SfWord_80116804;
    extern int32_t SfWord_80116808;
    extern int32_t SfWord_8011680C;
    extern int8_t SfSoundMasterVolume;
    extern int8_t SfByte_80116021;
    extern int8_t SfByte_80116022;
    extern uint8_t SfSoundStereoFlag;
    extern char D_80116028[];
    extern char D_80116030[];
    extern char D_80116038[];
    extern char D_80116040[];
    extern char D_80012174[];
    extern char D_80012180[];
    extern int32_t SfSongHandles[];
    extern struct sfSisSlot sfSisSlots[] __asm__("SfData_8011E8C8");
    extern int32_t sfSisOpen(int32_t name, int32_t arg, void ***hog) __asm__("EGSHogOpen");
    extern int32_t sfSisCount(void **hog) __asm__("EGSHogGetBlockCount");
    extern int32_t sfSisBlock(void **hog, int32_t i, void **out) __asm__("EGSHogGetBlock");
    extern int32_t sfSisBlockName(void **hog, int32_t i, char **out) __asm__("EGSHogGetBlockName");
    extern int32_t sfSisByName(void *hog, char *name, void **out) __asm__("EGSHogGetBlockByName");
    extern void sfSisAssert(int32_t a, int32_t b, char *file, int32_t line) __asm__("EGSDebugAssert");
    extern char *sfSisStrcpy(char *d, char *s) __asm__("strcpy");
    extern int32_t sfSisStrlen(char *s) __asm__("strlen");
    extern int32_t sfSisStrcmp(char *a, char *b) __asm__("strcmp");
    extern int32_t sfSisVab(void *vh, void *vb) __asm__("sub_800BED04");
    extern int16_t sfSisVabDone(void) __asm__("SoundRegisterVABComplete");
    extern void sfSisFree(void *p) __asm__("EGSMemFree");
    extern void sfSisMidi(void *p) __asm__("SoundRegisterMIDI");
    extern void sfSisLoaded(int32_t a, int32_t b) __asm__("sub_800BF2A0");
    extern void sfSisReverbOn(void) __asm__("ReverbOn");
    extern void sfSisFootsteps(void) __asm__("SoundSetupFootsteps");
    extern void sfSisMaster(int32_t ch, int32_t vol) __asm__("SetMasterVolume");
    extern void sfSisStereo(int32_t mode) __asm__("SetStereoMode");
    extern void sfSisExcite(int32_t level) __asm__("SysSetMusicExciteLevel");
    extern void sfSisFinish(void) __asm__("sub_8006C824");
    char buf[32];
    void **hog;
    void *vb;
    char *blockName;
    void *vh;
    int32_t count;
    int32_t i;
    int32_t bank = 0;
    uint32_t j;

    if (name == 0) {
        return;
    }
retry:
    while (sfSisOpen(name, arg1, &hog) != 0) {
    }
    D_801167E8 = (int32_t *)*hog + *(int32_t *)*hog;
    for (i = 3; i >= 0; i--) {
        SfSongHandles[i] = 0;
    }
    count = sfSisCount(hog);
    if (count >= 10) {
        sfSisAssert(1, 0, D_80012174, 449);
    }
    for (i = 0; i < count; i++) {
        sfSisBlock(hog, i, &vb);
        sfSisBlockName(hog, i, &blockName);
        sfSisStrcpy(buf, blockName);
        buf[(uint8_t)sfSisStrlen(buf) - 1] = 'H';
        sfSisByName(D_8011601C, buf, &vh);
        if (sfSisStrcmp(blockName, D_80116028) == 0) {
            bank = 1;
        } else if (sfSisStrcmp(blockName, D_80116030) == 0) {
            bank = 0;
        } else if (sfSisStrcmp(blockName, D_80116038) == 0) {
            bank = 2;
        } else if (sfSisStrcmp(blockName, D_80012180) == 0) {
            bank = 3;
        }
        SfSongHandles[bank] = sfSisVab(vh, vb);
        j = 0;
        while (!sfSisVabDone() && j++ < 25000) {
        }
        if (j >= 25000) {
            goto retry;
        }
    }
    sfSisFree(D_801167E8);
    if (sfSisByName(D_8011601C, D_80116040, &SfWord_801167F4) == 0) {
        sfSisMidi(SfWord_801167F4);
    }
    if (*D_801167E8 != 0) {
        sfSisMidi(SfWord_801167F0 = D_801167E8 + *D_801167E8);
    } else {
        SfWord_801167F0 = 0;
    }
    sfSisLoaded(3, 5);
    sfSisReverbOn();
    SfByte_80116024 = 1;
    SfSoundExciteShootByte = 0;
    SfSoundExciteChaseLevel = 0;
    SfWord_80116804 = 0;
    SfWord_80116808 = 0;
    SfWord_8011680C = -1;
    for (i = 0; i < 10; i++) {
        sfSisSlots[i].type = -1;
        sfSisSlots[i].song = -1;
        sfSisSlots[i].source = 0;
    }
    sfSisFootsteps();
    sfSisMaster(0, SfSoundMasterVolume);
    sfSisMaster(1, SfByte_80116021);
    sfSisMaster(2, SfByte_80116022);
    sfSisStereo(SfSoundStereoFlag);
    sfSisExcite(1);
    sfSisFinish();
}
#endif

/* 0x80069CB0: DamageGOBJ (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Applies damage to a game object: resolves the attacker and target records, handles invulnerability, armour and the level-specific overrides, updates health, notifies the overlay handler bound at 0x80146A5C and dispatches the death or damaged messages. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void DamageGOBJ(int16_t from, int16_t by, int16_t to, int16_t amount, int16_t type)
{
    typedef struct SfDgHealth { int16_t h0; int16_t h2; int16_t from; int16_t h6; int16_t health; int16_t by; int16_t amount; int16_t type; } SfDgHealth;
    typedef struct SfDgAim { int16_t targetId; int16_t pad[49]; int32_t targetPos[4]; int32_t aimPos[3]; } SfDgAim;
    typedef struct SfDgTune { int32_t pad[8]; int32_t flags; } SfDgTune;
    typedef struct SfDgGobj {
        int16_t h0; int16_t id; int32_t w4; int32_t w8; int32_t w12;
        void *cas; SfDgAim *aim; SfDgHealth *health; SfDgTune *tune;
        uint8_t b32; uint8_t b33; uint8_t kind; uint8_t b35;
    } SfDgGobj;
    typedef struct SfDgInfo { int32_t model; int32_t pad[8]; uint8_t att; uint8_t pad37[15]; SfDgGobj *gobj; int32_t rest[5]; } SfDgInfo;
    typedef struct SfDgLos { int32_t pos[3]; int32_t active; } SfDgLos;
    extern SfDgInfo *sfDgInfos __asm__("gameObjectsInfo");
    extern int16_t *sfDgModels __asm__("gameObjectsModelInfo");
    extern int32_t sfDgPlayer __asm__("gPlayerOffset");
    extern int32_t sfDgWeapon __asm__("gCurrentWeapon");
    extern uint8_t SfByte_801168D1;
    extern SfDgLos mLosOverride;
    extern int16_t sfDgLevel __asm__("gSysInfo");
    extern void sfDgGrenade(int32_t from, int32_t *pos) __asm__("ParticleGrenadeLauncher");
    extern void sfDgCasRequest(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern void sfDgCas(int32_t id, int32_t action) __asm__("DamageGobjCAS");
    extern void sfDgLevelHook(SfDgGobj *gobj) __asm__("SfOvlEntry_80146A5C");
    SfDgGobj *target;
    SfDgGobj *attacker;
    int32_t weapon;
    int32_t *pos;
    uint8_t special;
    int16_t scaled;

#define SF_DG_REC(g) ((uint8_t *)sfDgInfos + (g)->id * 76)
#define SF_DG_ATT(r) ((r)[36] != 0 ? (r)[36] \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x1000 ? 19 \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x2000 ? 20 : 0)))
    if (from != -1) {
        if (sfDgInfos[from].gobj->id != sfDgPlayer) {
            weapon = SF_DG_ATT(SF_DG_REC(sfDgInfos[from].gobj));
        } else {
            weapon = sfDgWeapon;
        }
    } else {
        weapon = -1;
    }
#undef SF_DG_REC
#undef SF_DG_ATT
    target = sfDgInfos[to].gobj;
    if (from != -1) {
        attacker = sfDgInfos[from].gobj;
    } else {
        attacker = 0;
    }
    if (from == sfDgPlayer && SfByte_801168D1 != 0) {
        if (to == from) {
            return;
        }
        scaled = amount * 10;
        if (amount < scaled) {
            amount = scaled;
        } else {
            amount = 32767;
        }
    }
    if (target->kind == 2 && target->tune != 0 && !(target->tune->flags & 0x200)) {
        return;
    }
    if (type != 2194 && weapon == 16) {
        if (to == attacker->aim->targetId) {
            if (to == sfDgPlayer && mLosOverride.active != 0) {
                pos = mLosOverride.pos;
            } else {
                pos = attacker->aim->targetPos;
            }
        } else {
            pos = attacker->aim->aimPos;
        }
        sfDgGrenade(from, pos);
        return;
    }
    if (by != sfDgPlayer && to != 666 && sfDgModels[sfDgInfos[to].model * 10] == 46) {
        return;
    }
    special = 0;
    if (sfDgLevel == 4 && target->health->health == 32767) {
        special = target->cas != 0;
    }
    target->health->from = from;
    target->health->by = by;
    target->health->amount = (from != -1 && (target->b32 & 0x10)) ? 0 : amount;
    target->health->type = type;
    if (target->cas != 0 && target->health->health > 0 && !special) {
        sfDgCasRequest(to, 14);
    } else {
        sfDgCas(to, 14);
        if (special) {
            sfDgLevelHook(target);
        }
    }
}
#endif

/* 0x80046584: WeaponSubRound (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Consumes one round from the firing object's current weapon: decrements the loaded count (or reserve for clipless weapons), runs the inlined fired callback, starts the reload when the clip empties and refreshes the weapon display for the player. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void WeaponSubRound(void *gobj_view)
{
    typedef struct SfWsInfo { uint8_t pad0[9]; uint8_t clipSize; uint8_t pad10[2]; uint32_t clipShift : 3; uint32_t bits3 : 13; int8_t fireSong; int8_t npcFireSnd; int16_t npcAlertSnd; uint8_t pad18[14]; } SfWsInfo;
    typedef struct SfWsState { uint16_t reserve; uint16_t loaded; } SfWsState;
    typedef struct SfWsNpc { uint8_t pad0[56]; int16_t burst; int16_t pad58; int32_t reloadAction; uint8_t pad64[13]; int8_t sndVariant; uint8_t pad78[7]; uint8_t reloadTimer; } SfWsNpc;
    typedef struct SfWsAnim { uint8_t pad0[60]; int32_t state; } SfWsAnim;
    typedef struct SfWsModel { uint8_t pad0[408]; SfWsAnim *anim; } SfWsModel;
    typedef struct SfWsCas { uint32_t flags; uint32_t w4; uint8_t active; } SfWsCas;
    typedef struct SfWsGobj { int16_t h0; int16_t id; int32_t w4; int32_t w8; SfWsModel *model; SfWsCas *cas; int32_t w20; int32_t w24; SfWsNpc *npc; } SfWsGobj;
    extern SfWsInfo gWeaponInfo[];
    extern SfWsState gWeaponState[];
    extern int32_t gCurrentWeapon;
    extern int32_t gPlayerOffset;
    extern uint8_t *sfWsInfos __asm__("gameObjectsInfo");
    extern void *SfWeaponFiredCallback;
    extern void SysPlaySong(int32_t type, int32_t song, void *source, int32_t variant);
    extern void SysPlayWpnSnd(int32_t type, int32_t song, void *source, int32_t variant);
    extern void NPCSoundGobj(int32_t type, int32_t id, void *position, int32_t value);
    extern int32_t WeaponReload(int32_t weapon);
    extern void CASRequestAction(int32_t id, int32_t action);
    extern void WeaponPlayReloadSndCASAnimCB(int32_t id, int32_t action, int32_t arg);
    extern void InterfaceWeaponDisplayUpdate(void);
    SfWsGobj *gobj = (SfWsGobj *)gobj_view;
    int32_t weapon;
    uint8_t reload;
    int32_t snd;
    SfWsState *state;
    auto inline void sfWsFired(int32_t first, int32_t second);
    inline void sfWsFired(int32_t first, int32_t second)
    {
        if (SfWeaponFiredCallback != 0)
            ((void (*)(int16_t, int16_t))SfWeaponFiredCallback)(first, second);
    }


    if (gobj->id != gPlayerOffset) {
#define SF_WS_REC (sfWsInfos + gobj->id * 76)
        weapon = SF_WS_REC[36] != 0 ? SF_WS_REC[36]
            : ((*(uint32_t *)(SF_WS_REC + 36) & 0x3000) == 0x1000 ? 19
            : ((*(uint32_t *)(SF_WS_REC + 36) & 0x3000) == 0x2000 ? 20 : 0));
#undef SF_WS_REC
        snd = gWeaponInfo[weapon].npcFireSnd;
        if (snd == -2) {
            SysPlaySong(1, gWeaponInfo[weapon].fireSong, gobj, 0);
        } else if (snd >= 0) {
            SysPlayWpnSnd(1, snd, gobj, gobj->npc->sndVariant);
        }
        sfWsFired(gobj->id, weapon);
        if (gWeaponInfo[weapon].clipShift) {
            gobj->npc->burst--;
            if ((gWeaponInfo[weapon].clipShift) && gobj->npc->burst == 0) {
                gobj->npc->burst = gWeaponInfo[weapon].clipSize;
                reload = 1;
            } else {
                reload = 0;
            }
        } else {
            reload = 1;
        }
        if (gobj->cas != 0 && reload) {
            if ((uint32_t)(weapon - 6) >= 2 && weapon != 16) {
                gobj->npc->reloadAction = 62;
            } else {
                gobj->npc->reloadAction = 85;
            }
            gobj->npc->reloadTimer = 20;
            if (gobj->model->anim->state == 5) {
                CASRequestAction(gobj->id, 5);
            }
            CASRequestAction(gobj->id, gobj->npc->reloadAction);
        }
    } else {
        state = &gWeaponState[gCurrentWeapon];
        if (state->loaded != 0) {
            if (gCurrentWeapon != 14) {
                state->loaded--;
            }
            if (gWeaponInfo[gCurrentWeapon].fireSong >= 0) {
                SysPlaySong(1, gWeaponInfo[gCurrentWeapon].fireSong, gobj, 0);
                if ((uint32_t)(gCurrentWeapon - 19) >= 2) {
                    NPCSoundGobj(0, gPlayerOffset, 0, gWeaponInfo[gCurrentWeapon].npcAlertSnd);
                    sfWsFired(gPlayerOffset, gCurrentWeapon);
                }
            }
        }
        if (gobj->cas->active != 8) {
            if (!(gWeaponInfo[gCurrentWeapon].clipShift) || (state->loaded == 0 && state->reserve != 0)) {
                if ((uint32_t)(gCurrentWeapon - 6) >= 2 && gCurrentWeapon != 16) {
                    if ((uint8_t)WeaponReload(gCurrentWeapon)) {
                        if (gobj->model->anim->state == 5) {
                            CASRequestAction(gobj->id, 5);
                        }
                        CASRequestAction(gobj->id, 62);
                    }
                } else if (!(gobj->cas->flags & 0xC)) {
                    if (gobj->model->anim->state == 5) {
                        CASRequestAction(gobj->id, 5);
                    }
                    CASRequestAction(gobj->id, 85);
                } else if (gCurrentWeapon != 16) {
                    WeaponPlayReloadSndCASAnimCB(gobj->id, 85, 0);
                }
            }
        }
        InterfaceWeaponDisplayUpdate();
    }
}
#endif

/* 0x8005A694: NPCGetMoveMode (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Chooses an NPC's movement mode (5 run, 6 walk, 7 stand/kneel) from its flags, awareness, target range and the level-13 retreat logic, requesting kneel or kneel-release as needed, and stores it in the NPC record. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint8_t NPCGetMoveMode(void *obj_view)
{
    typedef struct SfGmTarget { int16_t targetId; int16_t pad2[105]; int32_t threat; } SfGmTarget;
    typedef struct SfGmNpc { int32_t dirX; int32_t dirY; int32_t dirZ; int32_t dirW; uint8_t pad16[16]; uint32_t flags; uint8_t pad36[8]; int16_t range; uint8_t pad46[24]; uint8_t moveMode; uint8_t nameMsgId; uint8_t awareness; } SfGmNpc;
    typedef struct SfGmCas { uint8_t pad0[8]; uint8_t active; } SfGmCas;
    typedef struct SfGmGobj { int16_t h0; int16_t id; int32_t w4; int32_t w8; void *pos; SfGmCas *cas; SfGmTarget *target; int32_t w24; SfGmNpc *npc; } SfGmGobj;
    typedef struct SfGmVec { int32_t x; int32_t y; int32_t z; } SfGmVec;
    extern uint8_t *sfGmInfos __asm__("gameObjectsInfo");
    extern SfGmGobj *sfGmPlayer __asm__("gObjPlayer");
    extern int16_t sfGmLevel __asm__("gSysInfo");
    extern SfGmVec sfGmView __asm__("SfNpcViewOrigin");
    extern SfGmVec sfGmPc __asm__("pcPos");
    extern SfGmVec D_8011CEB8;
    extern int32_t D_80115FF8;
    extern uint8_t SfByte_801167C8;
    extern uint8_t SfByte_8011691C;
    extern int32_t sfGmFuzzy(void *a, void *b, int32_t *dist) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern int32_t sfGmNormal(void *in, void *out) __asm__("GTEMath_VectorNormal");
    extern int32_t npcRequestKneelRelease(uint8_t *obj);
    extern void SysPlayXA(int32_t xa, void *obj, int32_t arg);
    extern void CASRequestAction(int32_t id, int32_t action);
    extern int rand(void);
    auto inline void sfGmFlatNorm(SfGmVec *out, SfGmVec *a, SfGmVec *b);
    auto inline void sfGmFlatNorm(SfGmVec *out, SfGmVec *a, SfGmVec *b)
    {
        out->x = a->x - b->x;
        out->y = a->y - b->y;
        out->z = a->z - b->z;
        out->y = 0;
        sfGmNormal(out, out);
    }
#define obj ((SfGmGobj *)obj_view)
#define SF_GM_REC(i) (sfGmInfos + (i) * 76)
#define SF_GM_NEUTRAL(r) ((r)[36] == 0 && (*(uint32_t *)((r) + 36) & 0x3000) != 0x1000 && (*(uint32_t *)((r) + 36) & 0x3000) != 0x2000)
    SfGmNpc *npc = obj->npc;
    uint8_t mode;
    int32_t dist;
    int32_t r;
    int32_t flags;

    flags = npc->flags;
    if ((flags & 0x4000) && obj->target->targetId >= 0) {
        mode = 6;
    } else if ((flags & 3) || ((flags & 0x8000000) && npc->awareness != 0) || (flags & 8)) {
        mode = 7;
        if (sfGmLevel != 13) {
            goto done;
        }
        dist = 3200;
        if (obj->target->targetId >= 0) {
            sfGmFuzzy(&sfGmView, (*(SfGmGobj **)(SF_GM_REC(obj->target->targetId) + 52))->pos, &dist);
        }
        if (SF_GM_NEUTRAL(SF_GM_REC(obj->id))
            && (dist < 480 || (sfGmPlayer->target->threat & ~0xC000) >= 2744)) {
            if (obj->target->targetId < 0) {
                goto retreat;
            }
            D_80115FF8 = 1;
            mode = 5;
            if (SfByte_801167C8 == 0) {
                r = rand();
                if ((r & 0xF) < 13) {
                    SysPlayXA((r & 1) | 0x120, obj, 0);
                }
                SfByte_801167C8 = 1;
            }
        } else if (obj->target->targetId < 0 || dist > 1600) {
        retreat:
            sfGmFlatNorm(&D_8011CEB8, &sfGmView, &sfGmPc);

            if (D_8011CEB8.x * npc->dirX + D_8011CEB8.z * npc->dirZ < 0 || npc->range < 320) {
                D_80115FF8 = -1;
                mode = 7;
            } else {
                goto range;
            }
        } else {
        range:
            if (npc->range > 1600) {
                mode = 5;
            } else if (npc->range > 640) {
                D_80115FF8 = 1;
                mode = 6;
            } else {
                mode = 7;
            }
        }
        if (SF_GM_NEUTRAL(SF_GM_REC(obj->id)) || D_80115FF8 < 0) {
            if (D_80115FF8 > 0) {
                if (obj->cas->active != 2 && !(npc->flags & 0x10000)) {
                    CASRequestAction(obj->id, 10);
                    npc->flags |= 0x10000;
                }
            } else if (D_80115FF8 < 0) {
                npcRequestKneelRelease((uint8_t *)obj);
            }
        }
    } else {
        mode = 6;
        if (npc->awareness != 0) {
            mode = 7;
            if (npc->range < 800 && (npc->flags & 0x2000) && npc->nameMsgId >= 80 && (obj->id & 1) && !SfByte_8011691C) {
                mode = 6;
            }
        }
    }
done:
    npc->moveMode = mode;
    return mode;
#undef SF_GM_NEUTRAL
#undef SF_GM_REC
#undef obj
}
#endif

/* 0x80061410: NPCDoDamage (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Applies a hit to an NPC: scales damage by armour and hit location, raises awareness and sightings, plays the hurt XA or sound, and triggers the damaged or death handling. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCDoDamage(void *obj_view)
{
    typedef struct SfNdHealth { int16_t h0; int16_t h2; int16_t from; int16_t armor; int16_t health; int16_t h10; int16_t h12; int16_t type; } SfNdHealth;
    typedef struct SfNdNpc { uint8_t pad0[32]; uint32_t flags; uint8_t pad36[35]; uint8_t nameMsgId; uint8_t pad72[6]; uint8_t hitDelay; uint8_t pad79; uint8_t xaTimer; uint8_t b81; uint8_t xaState; uint8_t b83; } SfNdNpc;
    typedef struct SfNdFrame { uint8_t pad0[20]; int32_t x; int32_t y; int32_t z; } SfNdFrame;
    typedef struct SfNdAnim { uint8_t pad0[12]; SfNdFrame *frame; } SfNdAnim;
    typedef struct SfNdCas { uint32_t flags; } SfNdCas;
    typedef struct SfNdGobj { int16_t h0; int16_t id; int32_t w4; SfNdAnim *anim; int32_t w12; SfNdCas *cas; int32_t w20; SfNdHealth *health; SfNdNpc *npc; } SfNdGobj;
    typedef struct SfNdVec { int32_t x; int32_t y; int32_t z; int32_t pad; } SfNdVec;
    extern uint8_t *sfNdInfos __asm__("gameObjectsInfo");
    extern int16_t *sfNdModels __asm__("gameObjectsModelInfo");
    extern int32_t gPlayerOffset;
    extern SfNdGobj *sfNdPlayer __asm__("gObjPlayer");
    extern uint16_t sfNdLevel __asm__("gSysInfo");
    extern int32_t gLevelGameObjCount;
    extern int16_t D_8011690C;
    extern SfNdVec SfNpcViewOrigin;
    extern void NPCSoundGobj(int32_t type, int32_t id, void *position, int32_t value);
    extern void NPCDamaged(int32_t npc, int32_t attacker);
    extern void NPCRecordPlayerSighting(uint8_t *gobj);
    extern void NPCSetAwarenessLevel(uint8_t *npc, int32_t level, int32_t mode, int32_t force);
    extern void PickupRemoveUseMsg(int32_t id);
    extern int32_t SysSoundIsXAPlaying(void);
    extern void NPCPlayRandXA(void *obj, int32_t kind);
    extern void SysPlayXA(int32_t xa, void *obj, int32_t arg);
    extern void SysStopXA(void);
    extern void sub_8006C328(int32_t state);
    extern void SysPlaySong(int32_t type, int32_t song, void *source, int32_t variant);
    extern int rand(void);
#define obj ((SfNdGobj *)obj_view)
    SfNdHealth *health = obj->health;
    int32_t id = obj->id;
    SfNdNpc *npc = obj->npc;
    int32_t amount = health->health * 64000;
    int32_t armor = health->armor;
    int16_t slot;
    int32_t xa;

    if (armor < 100) {
        armor = 100;
    }
    NPCSoundGobj(4, id, 0, amount / armor + 640);
    if (obj->health->health > 0) {
        if (sfNdLevel == 13 || sfNdLevel == 14) {
            slot = D_8011690C;
            if (slot >= 0 && slot < gLevelGameObjCount) {
                NPCDamaged(obj->id, slot);
            }
        }
        SfNpcViewOrigin.x = obj->anim->frame->x;
        SfNpcViewOrigin.y = obj->anim->frame->y;
        SfNpcViewOrigin.z = obj->anim->frame->z;
        SfNpcViewOrigin.y = -SfNpcViewOrigin.y;
        NPCRecordPlayerSighting((uint8_t *)obj);
        NPCSetAwarenessLevel((uint8_t *)obj, 2, 1, 0);
        if (npc->hitDelay == 0 && obj->health->h12 != 0) {
            if (obj->id != 666 && sfNdModels[*(int32_t *)(sfNdInfos + obj->id * 76) * 10] == 92) {
                PickupRemoveUseMsg(obj->id);
            }
            if (npc->nameMsgId > 40 && !(npc->flags & 2)) {
                npc->nameMsgId -= 20;
            }
        }
        if (!(uint8_t)SysSoundIsXAPlaying()) {
            if (npc->xaState == 9) {
                NPCPlayRandXA(obj, 4);
            } else if (npc->xaTimer == 0 && npc->xaState == 2
                && obj->health->from != gPlayerOffset && (sfNdPlayer->cas->flags & 2)) {
                xa = !(rand() & 1) ? 326 : 338;
                SysPlayXA(xa + (obj->id & 3), obj, 0);
                npc->xaTimer = 255;
            }
        }
        if (obj->npc->xaState >= 3 && (uint32_t)(npc->xaState - 10) >= 2) {
            NPCPlayRandXA(obj, 0);
        } else {
            SysPlaySong(2, rand() % 5 + 37, obj, 0);
        }
    } else if ((uint8_t)SysSoundIsXAPlaying()) {
        if ((npc->flags & 2) && npc->xaState == 12) {
            SysStopXA();
        } else {
            sub_8006C328(npc->xaState);
        }
    } else if (npc->xaState != 3) {
        if (obj->health->type == 18) {
            if (npc->xaState != 9) {
                SysPlayXA((rand() & 3) ? 151 : 150, obj, 0);
            }
        } else if (obj->health->type != 89) {
            NPCPlayRandXA(obj, 1);
        }
    }
#undef obj
}
#endif

/* 0x80045F84: WeaponDrop (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Drops the weapon an object is carrying: detaches it from the carrier, places it at the carrier's position with a mode-dependent offset (including the vest height adjustment), registers it in the pickup list and refreshes the pickup display state. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void WeaponDrop(void *weapon, int32_t mode)
{
    typedef struct SfWdFrame { int16_t m[3][3]; int16_t pad18; int32_t t[3]; int32_t w32; } SfWdFrame;
    typedef struct SfWdAnim { uint8_t pad0[9]; uint8_t kind; uint8_t flags; uint8_t pad11; SfWdFrame *frame; void *master; int16_t pad20; int16_t type; void *w24; } SfWdAnim;
    typedef struct SfWdSector { uint8_t pad0[16]; struct { uint8_t pad0[32]; int16_t *display; } *model; } SfWdSector;
    typedef struct SfWdHealth { uint8_t pad0[6]; int16_t armor; int16_t health; } SfWdHealth;
    typedef struct SfWdMove { uint8_t pad0[300]; int32_t height; } SfWdMove;
    typedef struct SfWdAnimRoot { uint8_t pad0[12]; uint8_t *pos; uint8_t pad16[8]; SfWdFrame **frames; } SfWdAnimRoot;
    typedef struct SfWdGobj { int16_t h0; int16_t id; int32_t w4; SfWdAnimRoot *anim; SfWdMove *move; int32_t w16; int32_t w20; SfWdHealth *health; } SfWdGobj;
    extern int32_t SfWeaponPickupList[30];
    extern SfWdAnim *SfWeaponPickupInfo[30];
    extern SfWdFrame SfWeaponPickupFrames[30];
    extern uint8_t **sfWdCamera __asm__("gCamera");
    extern uint8_t *sfWdInfos __asm__("gameObjectsInfo");
    extern int32_t gPlayerOffset;
    extern void *SfWeaponPickupDefaultData;
    extern int32_t EGSDisplayDeleteAnim(uint8_t *display, uint8_t *animation);
    extern SfWdSector *sfWdSector(void *pos) __asm__("EGSDisplayGetPointSector");
    extern void *MatrixNormal_0(void *a, void *b);
    extern SfWdAnim *sfWdAlloc(int32_t owner, int32_t *index) __asm__("iWeaponAllocateAnim");
    extern void sfWdAdd(uint8_t *display, SfWdAnim *anim) __asm__("EGSDisplayAddAnim");
#define gobj ((SfWdGobj *)weapon)
#define SF_WD_INFO(i) (sfWdInfos + (i) * 76)
    int32_t i;
    SfWdAnim *anim;
    SfWdAnim *vest;
    SfWdSector *sector;
    SfWdFrame *frame;
    int32_t slot;
    int32_t owner = -1;

    for (i = 0; i < 30; i++) {
        if (SfWeaponPickupList[i] == (int32_t)gobj) {
            anim = SfWeaponPickupInfo[i];
            anim->flags &= ~0x10;
            anim->w24 = 0;
            anim->kind = 17;
            anim->w24 = 0;
            if (!(uint8_t)mode) {
                SfWeaponPickupList[i] = -1;
                anim->frame = 0;
                EGSDisplayDeleteAnim(*sfWdCamera, (uint8_t *)anim);
            } else {
                sector = sfWdSector(anim->frame->t);
                if (sector != 0) {
                    owner = sector->model->display[1];
                    SfWeaponPickupList[i] = owner;
                    SfWeaponPickupFrames[i] = *anim->frame;
                    frame = &SfWeaponPickupFrames[i];
                    SfWeaponPickupFrames[i].w32 = 0;
                    anim->frame = frame;
                    frame->m[0][0] = 0;
                    frame->m[2][0] = 0;
                    frame->m[1][1] = 0;
                    frame->m[1][2] = 0;
                    MatrixNormal_0(frame, frame);
                    frame->t[1] = -(gobj->move->height + 40);
                    anim->type = SF_WD_INFO(gobj->id)[36] ? SF_WD_INFO(gobj->id)[36]
                        : (*(uint32_t *)(SF_WD_INFO(gobj->id) + 36) & 0x3000) == 0x1000 ? 19
                        : (*(uint32_t *)(SF_WD_INFO(gobj->id) + 36) & 0x3000) == 0x2000 ? 20 : 0;
                } else {
                    SfWeaponPickupList[i] = -1;
                    anim->frame = 0;
                    EGSDisplayDeleteAnim(*sfWdCamera, (uint8_t *)anim);
                }
                SF_WD_INFO(gobj->id)[36] = 0;
            }
        }
    }
    if ((uint8_t)mode) {
        if ((gobj->id == gPlayerOffset || (*(uint32_t *)(SF_WD_INFO(gobj->id) + 36) & 0x4000))
            && gobj->health->armor != 0 && gobj->health->health <= 0) {
            if (owner < 0) {
                sector = sfWdSector(gobj->anim->pos + 20);
                if (sector != 0) {
                    owner = sector->model->display[1];
                }
            }
            if (owner >= 0) {
                vest = sfWdAlloc(owner, &slot);
                SfWeaponPickupFrames[slot] = *gobj->anim->frames[13];
                SfWeaponPickupFrames[slot].t[1] = -(gobj->move->height + 40);
                SfWeaponPickupFrames[slot].w32 = 0;
                vest->type = 128;
                if (gobj->id != gPlayerOffset) {
                    *(uint32_t *)(SF_WD_INFO(gobj->id) + 36) &= ~0x4000;
                }
                vest->master = SfWeaponPickupDefaultData;
                sfWdAdd(*sfWdCamera, vest);
            }
        }
    }
#undef SF_WD_INFO
#undef gobj
}
#endif

/* 0x8002B38C: GLASSObjDispatch (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Message dispatcher for glass objects: initialises and resets the pane, handles damage, shatter and gas-cloud messages through a 41-entry jump table and notifies the overlay handler bound at 0x8014F818. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void GLASSObjDispatch(void *message)
{
    typedef struct SfGlassHealth { uint8_t pad00[8]; int16_t health; } SfGlassHealth;
    typedef struct SfGlassFrame { uint8_t pad00[20]; int32_t x; int32_t y; int32_t z; } SfGlassFrame;
    typedef struct SfGlassAnim { uint8_t pad00[10]; uint8_t flags; uint8_t pad0B; SfGlassFrame *frame; } SfGlassAnim;
    typedef struct SfGlassCas { uint32_t flags; uint8_t pad04[4]; uint8_t active; } SfGlassCas;
    typedef struct SfGlassObj {
        uint8_t flags0;
        uint8_t flags1;
        int16_t id;
        uint8_t pad04[4];
        SfGlassAnim *anim;
        uint8_t pad0C[4];
        SfGlassCas *cas;
        uint8_t pad14[4];
        SfGlassHealth *healthInfo;
        uint8_t pad1C[7];
        uint8_t flags23;
    } SfGlassObj;
    typedef struct SfGlassInfo { int32_t model; uint8_t pad04[48]; SfGlassObj *runtime; uint8_t pad38[20]; } SfGlassInfo;
    typedef struct SfGlassModel { int16_t type; uint8_t pad02[18]; } SfGlassModel;
    typedef struct SfGlassMsg { uint16_t id; uint16_t priority; int32_t from; int32_t to; } SfGlassMsg;
    typedef struct SfGlassVec { int32_t x; int32_t y; int32_t z; } SfGlassVec;
    extern SfGlassInfo *sfGlassInfos __asm__("gameObjectsInfo");
    extern SfGlassModel *sfGlassModels __asm__("gameObjectsModelInfo");
    extern SfGlassObj *sfGlassPlayer __asm__("gObjPlayer");
    extern int32_t gPlayerOffset;
    extern int16_t sfGlassLevel __asm__("gSysInfo");
    extern int32_t CobjAddBulletCollisionBoxGobj(void *gobj, uint8_t kind, int32_t box, uint8_t enabled);
    extern int32_t CobjRemoveBulletCollisionBoxGobj(void *gobj);
    extern void DamageGOBJ(int16_t from, int16_t by, int16_t to, int16_t amount, int16_t type);
    extern void sub_8006AE14(int32_t from, void *pos, uint8_t arg);
    extern void SfOvlEntry_8014F818(SfGlassObj *obj, int32_t type);
#define msg ((SfGlassMsg *)message)
    SfGlassObj *obj = sfGlassInfos[msg->to].runtime;
    int32_t type;
    SfGlassVec pos;
    SfGlassVec player;

    if (obj->id != 666) {
        type = sfGlassModels[sfGlassInfos[obj->id].model].type;
    } else {
        type = 666;
    }

    switch (msg->id) {
    case 6:
        if (type == 0x56) {
            break;
        }
        if (!(obj->anim->flags & 8)) {
            CobjAddWindowGobj(obj, 1, 0, 0);
        } else {
            CobjAddBulletCollisionBoxGobj(obj, 1, 0, 0);
        }
        if (!(obj->flags0 & 1)) {
            CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)obj, 1, 0, type != 0x56 || sfGlassLevel != 6, 1);
        }
        break;
    case 5:
        if (type == 0x56) {
            break;
        }
        if (!(obj->anim->flags & 8)) {
            CobjRemoveWindowGobj(obj);
        } else {
            CobjRemoveBulletCollisionBoxGobj(obj);
        }
        if (!(obj->flags0 & 1)) {
            CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)obj);
        }
        break;
    case 26:
        if (obj->healthInfo->health > 0) {
            if (type == 0x20) {
                SysPostMessage(26, 4, obj->id, gPlayerOffset, 0, 0, 0, 0);
            } else if (type != 0x55) {
                pos.x = obj->anim->frame->x;
                pos.y = obj->anim->frame->y;
                pos.z = obj->anim->frame->z;
                pos.y = -pos.y;
                player.x = sfGlassPlayer->anim->frame->x;
                player.y = sfGlassPlayer->anim->frame->y;
                player.z = sfGlassPlayer->anim->frame->z;
                player.y = -player.y;
                if (type == 0x2D
                    || ((type == 0x37 || pos.y < player.y + 105)
                        && ((sfGlassPlayer->cas->flags & 8) || sfGlassPlayer->cas->active == 8 || (sfGlassPlayer->cas->flags & 0x400)))) {
                    DamageGOBJ(-1, msg->from, obj->id, obj->healthInfo->health, 15);
                }
            }
        }
        break;
    case 42:
        if (obj->healthInfo->health > 0) {
            break;
        }
        obj->flags1 |= 0x80;
    case 13:
        if (obj->healthInfo->health <= 0 && !(obj->flags0 & 0x80)) {
            obj->flags0 |= 0x80;
            if (!(obj->anim->flags & 8)) {
                obj->flags23 |= 2;
            } else {
                EGSAnimShowDetailDef((SfAnimDetail *)obj->anim);
            }
            if (type == 0x70 && msg->id == 13) {
                pos.x = obj->anim->frame->x;
                pos.y = obj->anim->frame->y;
                pos.z = obj->anim->frame->z;
                pos.y = -pos.y;
                sub_8006AE14(msg->from, &pos, 0);
            }
        }
        break;
    case 2:
        SfOvlEntry_8014F818(obj, type);
        break;
    }
#undef msg
}
#endif

/* 0x8005D088: NPCRandomActions (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Chooses idle random actions for non-player characters: surrender, kneel and kneel-release requests and random XA voice lines, gated by the NPC's info record, the player's current weapon class and whether the NPC is in the active display sector. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCRandomActions(uint8_t *obj_view)
{
    typedef struct SfRaRec { int32_t model; uint8_t pad4[32]; uint32_t flags36; uint8_t pad40[12]; struct SfRaGobj *runtime; uint8_t pad56[20]; } SfRaRec;
    typedef struct SfRaModel { int16_t type; int16_t pad2; int32_t w4, w8, w12, w16; } SfRaModel;
    typedef struct SfRaWeapon { int32_t w0, w4, w8; uint32_t w12; int32_t w16, w20, w24, w28; } SfRaWeapon;
    typedef struct SfRaTarget { int16_t id; int16_t pad2; uint32_t flags; uint8_t pad8[80]; int16_t threat; } SfRaTarget;
    typedef struct SfRaNpc { uint8_t pad0[32]; uint32_t flags; uint8_t pad36[29]; uint8_t mode; uint8_t pad66[5]; uint8_t nameMsgId; uint8_t pad72[2]; uint8_t count; uint8_t b75; uint8_t b76; uint8_t pad77[5]; uint8_t b82; } SfRaNpc;
    typedef struct SfRaCas { uint8_t pad0[8]; uint8_t active; } SfRaCas;
    typedef struct SfRaGobj { int16_t h0; int16_t id; int32_t w4; void *anim; int32_t w12; void *cas; SfRaTarget *target; int32_t w24; SfRaNpc *npc; } SfRaGobj;
    extern uint8_t *sfRaInfoBytes __asm__("gameObjectsInfo");
#define SF_RA_REC(i) ((SfRaRec *)((uintptr_t)((i) * 76) + (uintptr_t)sfRaInfoBytes))
    extern SfRaModel *sfRaModels __asm__("gameObjectsModelInfo");
    extern SfRaGobj *sfRaPlayer __asm__("gObjPlayer");
    extern int32_t gPlayerOffset;
    extern int16_t sfRaLevel __asm__("gSysInfo");
    extern int32_t sfRaWeapon __asm__("gCurrentWeapon");
    extern SfRaWeapon sfRaWeaponInfo[] __asm__("gWeaponInfo");
    extern uint8_t sfRaInSector(void *anim) __asm__("EGSDisplayHMDInActiveSector");
    extern void NPCSurrender(uint8_t *gobj);
    extern int32_t npcRequestKneelRelease(uint8_t *obj);
    extern void npcRequestKneel(uint8_t *obj);
    extern void NPCPlayRandXA(uint8_t *obj, int32_t kind);
    extern int rand(void);
#define obj ((SfRaGobj *)obj_view)
#define SF_RA_TYPE(id) ((id) != 666 ? sfRaModels[SF_RA_REC(id)->model].type : 666)
#define SF_RA_WB(r) (*(uint8_t *)&(r)->flags36)
#define SF_RA_ARMED(r) (SF_RA_WB(r) != 0 || ((r)->flags36 & 0x3000) == 0x1000 || ((r)->flags36 & 0x3000) == 0x2000)
#define SF_RA_NPC_WEAPON(r) (SF_RA_WB(r) != 0 ? SF_RA_WB(r) : ((r)->flags36 & 0x3000) != 0x1000 ? (((r)->flags36 & 0x3000) == 0x2000 ? 0x14 : 0) : 0x13)
    SfRaNpc *npc = obj->npc;
    SfRaRec *rec;
    SfRaRec *info;
    int32_t r;
    int32_t id;

    if (SF_RA_TYPE(obj->id) == 0x5C) {
        return;
    }
    if (!sfRaInSector(obj->anim)) {
        return;
    }
    if (!(obj->target->flags & 8)) {
        return;
    }
    if (sfRaLevel == 13 && obj->npc->b82 >= 3) {
        return;
    }
    if (++npc->count <= 20) {
        return;
    }
    if (obj->id != 666 && sfRaModels[(rec = SF_RA_REC(obj->id))->model].type == 101) {
        if (!(npc->flags & 0x100)) {
            return;
        }
        if (SF_RA_ARMED(rec)) {
            return;
        }
        if (sfRaPlayer->target->id != obj->id) {
            return;
        }
        if (sfRaPlayer->target->threat < 51) {
            return;
        }
        NPCSurrender(obj_view);
        return;
    }
    info = SF_RA_REC(obj->id);
    if (!SF_RA_ARMED(info) && npc->nameMsgId < 2) {
        if (obj->npc->flags & 0x80000) {
            return;
        }
        obj->npc->flags |= 0x80000;
        NPCSurrender(obj_view);
        return;
    }
    if (npc->count <= 60) {
        return;
    }
    if (obj->npc->flags & 0x80000) {
        return;
    }
    if (npc->flags & 0x400) {
        return;
    }
    if (npc->mode) {
        return;
    }
    r = rand() & 7;
    if (r < 4) {
        if (((SfRaCas *)obj->cas)->active == 2) {
            npcRequestKneelRelease(obj_view);
        } else {
            npcRequestKneel(obj_view);
        }
    }
    if (r < 6) {
        if (sfRaLevel == 14) {
            SfRaTarget *target = obj->target;

            if (target->id != gPlayerOffset && target->threat <= 0 && !(*(uint32_t *)sfRaPlayer->cas & 0x200000)) {
                target->id = gPlayerOffset;
                npc->flags |= 0x100000;
            }
        }
        NPCPlayRandXA(obj_view, 5);
        npc->count = 0;
        return;
    }
    info = SF_RA_REC(obj->id);
    if (SF_RA_ARMED(info) && (obj->target->flags & 8) && npc->b75 != 1 && (npc->flags & 0x2001) == 0x2000) {
        id = obj->id;
        npc->mode = !((sfRaWeaponInfo[id != gPlayerOffset ? SF_RA_NPC_WEAPON(SF_RA_REC(id)) : sfRaWeapon].w12 >> 8) & 7) ? 1 : 3;
        npc->b76 = 0;
        npc->flags |= 0x10000000;
    }
    npc->count = 0;
#undef obj
#undef SF_RA_REC
#undef SF_RA_TYPE
#undef SF_RA_WB
#undef SF_RA_ARMED
#undef SF_RA_NPC_WEAPON
}
#endif

/* 0x8005FD4C: NPCTryToDeactivate (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Picks the least important active NPC to deactivate (generated NPCs first, then ones outside the active display sector, dead or idle ones), skipping the player's target, level-specific NPCs and NPCs attached to a type-28 parent; when none qualifies it flags the requested object instead. Rate-limited against the last deactivation and the last NPC generator spawn. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCTryToDeactivate(int32_t force, int32_t id2)
{
    typedef struct SfTdRec { int32_t model; uint8_t pad4[44]; int32_t parent; struct SfTdGobj *runtime; uint8_t pad56[20]; } SfTdRec;
    typedef struct SfTdModel { int16_t type; int16_t pad2; int32_t w4, w8, w12, w16; } SfTdModel;
    typedef struct SfTdNpc { uint8_t pad0[32]; uint32_t flags; uint8_t pad36[8]; int16_t base; uint8_t pad46[19]; uint8_t b65; } SfTdNpc;
    typedef struct SfTdAnim { uint8_t pad0[8]; uint8_t flags; } SfTdAnim;
    typedef struct SfTdHealth { uint8_t pad0[8]; int16_t health; } SfTdHealth;
    typedef struct SfTdGobj { int16_t h0; int16_t id; int32_t w4; SfTdAnim *anim; int32_t w12; void *cas; int16_t *target; SfTdHealth *hp; SfTdNpc *npc; int16_t pad32; uint8_t state; uint8_t flags23; } SfTdGobj;
    extern SfTdRec *sfTdInfo __asm__("gameObjectsInfo");
    extern SfTdModel *sfTdModels __asm__("gameObjectsModelInfo");
    extern SfTdGobj *sfTdPlayer __asm__("gObjPlayer");
    extern uint32_t gExeTick;
    extern int32_t npcList[];
    extern int16_t getNPCIndex;
    extern uint32_t SfWord_801167AC;
    extern int16_t SfHalf_80116B44;
    extern int16_t NPCPopRemoveID;
    extern int16_t SfNpcGenLastId;
    extern uint32_t SfNpcGenLastTick;
    extern int16_t gLevelSpecificNpcID;
    extern int16_t gLevelSpecificNpcID2;
    extern uint8_t sfTdInSector(SfTdAnim *anim) __asm__("EGSDisplayHMDInActiveSector");
    extern int32_t NPCDeactivateGenerated(SfTdGobj *obj);
#define SF_TD_TYPE(i) ((i) != 666 ? sfTdModels[sfTdInfo[i].model].type : 666)
    auto inline uint8_t sfTdParentIs(SfTdGobj *o, int32_t t)
    {
        int32_t p = sfTdInfo[o->id].parent;

        return p != -1 && p != 666 && sfTdModels[sfTdInfo[p].model].type == t;
    }
    int32_t best = 0;
    int32_t target = *sfTdPlayer->target;
    SfTdGobj *victim = NULL;
    int32_t id;
    int32_t i;
    int32_t type;
    int32_t score;
    SfTdGobj *obj;
    SfTdNpc *npc;

    if (gExeTick - SfWord_801167AC < 6) {
        return;
    }
    if (SfNpcGenLastId >= 0 && gExeTick - SfNpcGenLastTick < 21) {
        return;
    }
    getNPCIndex = 0;
    {
        int32_t j;

        for (j = 0; j < 6; j++) {
            id = npcList[j];
            if (id >= 0) {
                getNPCIndex = j + 1;
                break;
            }
        }
    }
    while (id >= 0) {
        type = SF_TD_TYPE(id);
        obj = sfTdInfo[id].runtime;
        npc = obj->npc;
        if (type != 0x65 && type != 0x5C && type != 3 && !sfTdParentIs(obj, 0x1C) && !(obj->flags23 & 1)
            && id != gLevelSpecificNpcID && id != gLevelSpecificNpcID2
            && (force || (npc->flags & 0x20)
                || (obj->hp->health == -1 && obj->state != 8 && !(obj->anim->flags & 0x40))
                || !sfTdInSector(obj->anim))
            && id != target) {
            score = npc->base;
            if (npc->flags & 0x20) {
                score += 100;
            }
            if (!sfTdInSector(obj->anim)) {
                score += 1000000;
            } else {
                if (obj->state != 8 && !(obj->anim->flags & 0x40)) {
                    score += 100000;
                }
                if (obj->hp->health == -1) {
                    score += 10000;
                }
                if (!(npc->flags & 0x100)) {
                    score += 1000;
                }
            }
            if (best < score) {
                best = score;
                victim = obj;
            }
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
    if (victim != NULL) {
        victim->npc->b65 = 0;
        if (victim->npc->flags & 0x20) {
            if (!NPCDeactivateGenerated(victim)) {
                return;
            }
        } else {
            victim->flags23 |= 2;
        }
        SfHalf_80116B44 = id2;
        NPCPopRemoveID = victim->id;
        SfWord_801167AC = gExeTick;
        return;
    }
    {
        int32_t type2 = SF_TD_TYPE(id2);
        SfTdGobj *gobj = sfTdInfo[id2].runtime;

        if (type2 != 0x65 && type2 != 0x5C && type2 != 3 && !sfTdParentIs(gobj, 0x1C) && !(gobj->npc->flags & 8)
            && !(gobj->flags23 & 1) && id2 != gLevelSpecificNpcID && id2 != gLevelSpecificNpcID2) {
            gobj->flags23 |= 2;
        }
    }
}
#endif

/* 0x8005D5B0: NPCIQ (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Per-frame NPC awareness update: refreshes move mode, handles player sightings and the invisibility cheat, steps the awareness level (unaware, suspicious, alert) with its countdown, releases kneeling NPCs that should stand, runs the shooting logic, and arms the 40-frame reaction to a nearby or audible player when the NPC can act on it. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCIQ(struct SfIqGobj *obj)
{
    typedef struct SfIqHealth { uint8_t pad0[8]; int16_t health; } SfIqHealth;
    typedef struct SfIqRt { uint8_t pad0[24]; SfIqHealth *hp; } SfIqRt;
    typedef struct SfIqRec { int32_t model; uint8_t pad4[32]; union { uint32_t w; uint8_t b; } u36; uint8_t pad40[8]; int32_t parent; SfIqRt *runtime; uint8_t pad56[20]; } SfIqRec;
    typedef struct SfIqModel { int16_t type; int16_t pad2; int32_t w4, w8, w12, w16; } SfIqModel;
    typedef struct SfIqNpc { uint8_t pad0[32]; uint32_t flags; uint8_t pad36[8]; int16_t s44; uint8_t pad46[6]; int16_t s52; int16_t s54; uint8_t pad56[4]; int32_t w60; uint8_t pad64; uint8_t b65; uint8_t pad66; uint8_t b67; uint8_t b68; uint8_t pad69[2]; uint8_t b71; uint8_t b72; uint8_t pad73[2]; uint8_t b75; uint8_t b76; uint8_t pad77[7]; uint8_t b84; } SfIqNpc;
    typedef struct SfIqAnim { uint8_t pad0[8]; uint8_t flags; } SfIqAnim;
    typedef struct SfIqCas { uint8_t pad0[4]; uint32_t flags; uint8_t pad8[80]; int16_t s88; uint8_t pad90[122]; int32_t w212; } SfIqCas;
    typedef struct SfIqW16 { uint32_t flags; } SfIqW16;
    typedef struct SfIqGobj { int16_t h0; int16_t id; int32_t w4; SfIqAnim *anim; int32_t w12; SfIqW16 *w16; SfIqCas *cas; SfIqRt *hp; SfIqNpc *npc; } SfIqGobj;
    extern SfIqRec *sfIqInfo __asm__("gameObjectsInfo");
    extern SfIqModel *sfIqModels __asm__("gameObjectsModelInfo");
    extern int32_t gPlayerOffset;
    extern int16_t SfNpcStrafeGobjId;
    extern uint8_t npcPCInvisibleFlag;
    extern int16_t SfInt16_80116A22;
    extern uint8_t SfByte_8011691C;
    extern int32_t sfIqPcPos[] __asm__("pcPos");
    extern int32_t sfIqViewOrigin[] __asm__("SfNpcViewOrigin");
    extern void sfIqMoveMode(SfIqGobj *obj) __asm__("NPCGetMoveMode");
    extern void sfIqSetAware(SfIqGobj *obj, int32_t level, int32_t mode, int32_t force) __asm__("NPCSetAwarenessLevel");
    extern void sfIqSighting(SfIqGobj *obj) __asm__("NPCRecordPlayerSighting");
    extern void sfIqKneelRelease(SfIqGobj *obj) __asm__("npcRequestKneelRelease");
    extern void sfIqSetLOS(SfIqGobj *obj, int32_t seen, int32_t arg) __asm__("NPCSetLOSFirstSeen");
    extern void sfIqShoot(SfIqGobj *obj, int32_t arg) __asm__("doShootingLogic");
    extern int32_t sfIqFuzzy(int32_t *a, int32_t *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern void sfIqCas(int32_t id, int32_t action) __asm__("CASRequestAction");
#define SF_IQ_ALERT() \
    if (npc->b67 != npc->b68 && !(npc->flags & 0x08000000)) npc->flags |= 0x200000
    SfIqNpc *npc = obj->npc;
    uint32_t flags = npc->flags;
    int32_t sawPlayer;
    SfIqRec *rec;
    uint8_t b71;
    int32_t dist;

    if (!(flags & 0x400))
        sfIqMoveMode(obj);
    if (obj->id != 666 && sfIqModels[sfIqInfo[obj->id].model].type == 2) {
        sfIqSetAware(obj, 2, 0, 0);
        SfNpcStrafeGobjId = obj->id;
    }
    sawPlayer = flags & 0x100;
    if (npcPCInvisibleFlag) {
        sawPlayer = 0;
        npc->s54 = 0;
        npc->flags &= ~0x100;
    }
    if (npc->s54 > 0) {
        if (npc->b72 == 0) {
            sfIqSetAware(obj, 2, 0, 1);
            SF_IQ_ALERT();
        } else if (npc->b72 == 1) {
            sfIqSetAware(obj, 2, 0, 0);
        } else {
            sfIqSighting(obj);
        }
    }
    if (npc->b72 == 0 && sawPlayer) {
        sfIqSetAware(obj, 2, 0, 1);
        SF_IQ_ALERT();
    }
    if (npc->b72 == 1) {
        if (sawPlayer) {
            sfIqSetAware(obj, 2, 0, 1);
            SF_IQ_ALERT();
        } else if (--npc->s52 <= 0 && !(flags & 0x400)) {
            sfIqSighting(obj);
            if (flags & 0x4000) {
                sfIqSetAware(obj, 2, 1, 0);
                npc->flags &= ~0x4000;
            }
        }
    }
    if (npc->b72 == 2) {
        if (npc->flags & 0x20000000) {
            if (obj->npc->flags & 0x80000) {
                int32_t t = obj->cas->w212;

                if (SfInt16_80116A22 < (t & ~0xC000) || (t & 0x8000)) {
                    obj->npc->flags &= ~0x80000;
                    npc->b65 = 0;
                    sfIqKneelRelease(obj);
                    npc->b65 = 127;
                    npc->b76 = 0;
                }
            }
        } else if (obj->cas->flags & 8) {
            if (--npc->s52 <= 0 && !(flags & 0x400))
                sfIqSetAware(obj, 1, 0, 0);
        } else if (sawPlayer && (obj->anim->flags & 0x40)) {
            sfIqSetLOS(obj, 1, 1);
        }
        if (!(flags & 0x8000))
            sfIqShoot(obj, obj->cas->s88);
    }
    npc->s54 = 0;
    if (npc->b84)
        return;
    npc->flags &= ~0x40000;
    if (flags & 0x40000000) {
        if (npc->b72 == 0)
            sfIqSetAware(obj, 2, 0, 1);
        sfIqFuzzy(sfIqPcPos, sfIqViewOrigin, &dist);
        if (dist < 512) {
            npc->b84 = 40;
            npc->flags |= 0x40000;
        }
    }
    npc->flags &= ~0x40000000;
    if (npc->flags & 0x40000)
        return;
    if (npc->b72 == 0 || (npc->flags & 0x400) || (flags & 0x800) || (npc->flags & 0x08000000))
        return;
    if (SfByte_8011691C || !(flags & 0x100))
        return;
    if (!sfIqInfo[obj->id].u36.b && (sfIqInfo[obj->id].u36.w & 0x3000) != 0x1000 && (sfIqInfo[obj->id].u36.w & 0x3000) != 0x2000)
        return;
    b71 = npc->b71;
    if (b71 <= 50 || npc->b75 == 1)
        return;
    if (obj->cas->s88 < 80 && (npc->flags & 0x2000) && npc->s44 >= (100 - b71) * 32)
        return;
    if (sfIqInfo[gPlayerOffset].runtime->hp->health <= 0)
        return;
    if (!(npc->flags & 0x40000) && (obj->w16->flags & 8) && obj->npc->w60 == 0) {
        sfIqCas(obj->id, 76);
        npc->w60 = 76;
    }
    npc->b84 = 40;
    npc->flags |= 0x40000;
#undef SF_IQ_ALERT
}
#endif

/* 0x8005C9E4: initPointAction (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Starts the scripted action for an NPC's current path point (kneel-and-shoot, roll, strafe, grenade, flip switch, open door, look, disarm bomb), including the surrender check, grenade weapon swap and bomb-disarm message, then primes the NPC from the chosen action script and calls doPointAction. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void initPointAction(struct SfPaPath *path, struct SfPaGobj *obj, int32_t kind)
{
    typedef struct SfPaPath { uint8_t pad0[6]; uint16_t flags; uint8_t pad8[4]; } SfPaPath;
    typedef struct SfPaScript { int16_t kind; uint16_t duration; uint8_t pad4[2]; uint16_t moveMode; int16_t shoot; } SfPaScript;
    typedef struct SfPaHealth { uint8_t pad0[8]; int16_t health; } SfPaHealth;
    typedef struct SfPaRt { uint8_t pad0; uint8_t flags1; uint8_t pad2[22]; SfPaHealth *hp; } SfPaRt;
    typedef struct SfPaRec { int32_t model; uint8_t pad4[32]; union { uint32_t w; uint8_t b; } u36; uint8_t pad40[8]; int32_t parent; SfPaRt *runtime; uint8_t pad56[20]; } SfPaRec;
    typedef struct SfPaModel { int16_t type; int16_t pad2; int32_t w4, w8, w12, w16; } SfPaModel;
    typedef struct SfPaNpc { uint8_t pad0[32]; uint32_t flags; uint8_t pad36[4]; SfPaScript *script; uint8_t pad44[4]; int16_t s48; uint8_t pad50[15]; uint8_t b65; uint8_t b66; uint8_t b67; uint8_t pad68[2]; uint8_t b70; uint8_t pad71; uint8_t b72; uint8_t b73; } SfPaNpc;
    typedef struct SfPaCas { int16_t id; uint8_t pad2[86]; int16_t s88; } SfPaCas;
    typedef struct SfPaGobj { int16_t h0; int16_t id; uint8_t pad4[16]; SfPaCas *cas; void *hp; SfPaNpc *npc; uint8_t pad32[3]; uint8_t flags23; } SfPaGobj;
    extern SfPaRec *sfPaInfo __asm__("gameObjectsInfo");
    extern SfPaModel *sfPaModels __asm__("gameObjectsModelInfo");
    extern SfPaGobj *sfPaPlayer __asm__("gObjPlayer");
    extern int32_t gPlayerOffset;
    extern uint8_t *SfNpcGrenadeGobjs[];
    extern int16_t SfNpcStrafeGobjId;
    extern int16_t SfInt16_801167A0;
    extern int16_t npcGrenadeThrowerID;
    extern uint16_t SfHalf_80116926;
    extern int16_t gSysInfo[];
    extern SfPaScript kneelStandShoot[], kneelRollShootRoll[], strafeOutStrafeBack[], look[], openDoor[], flipSwitch[], disarmBomb[], grenade[];
    extern void sfPaPost(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h) __asm__("SysPostMessage");
    extern void sfPaXA(int32_t id, SfPaGobj *obj, int32_t c) __asm__("SysPlayXA");
    extern void sfPaBox(SfPaGobj *obj, int32_t a, int32_t b, int32_t c, int32_t d) __asm__("CobjAddCollisionBoxGobj");
    extern void sfPaSurrender(SfPaGobj *obj) __asm__("NPCSurrender");
    extern int32_t sfPaGrenadeLink(SfPaGobj *obj) __asm__("NPCGetGrenadeLink");
    extern void sfPaKneelRelease(SfPaGobj *obj) __asm__("npcRequestKneelRelease");
    extern void sfPaDo(SfPaGobj *obj, int32_t kind) __asm__("doPointAction");
#define SF_PA_TYPE(i) sfPaModels[sfPaInfo[i].model].type
    SfPaNpc *npc = obj->npc;
    uint32_t flags = npc->flags;
    int32_t action;
    int32_t ref;
    SfPaRt *bomb;

    npc->flags = flags | 0x800;
    action = path[npc->b67].flags & 0xF;
    if ((action == 0 && (action = kind) == 0) || sfPaInfo[gPlayerOffset].runtime->hp->health <= 0)
        goto none;
    npc->flags = flags | 0xC00;
    if (npc->b72 == 0 || action == kind) {
        if (action != 4) {
            if (action != 6) {
                npc->flags &= ~0x400;
                return;
            }
            npc->script = look;
        } else {
            if (!(npc->flags & 8))
                goto flip;
            ref = sfPaInfo[obj->id].parent;
            bomb = sfPaInfo[ref].runtime;
            if (bomb == NULL || (bomb->flags1 & 0x80))
                goto skip;
            npc->script = disarmBomb;
            sfPaPost(20, 3, obj->id, ref, 0, 0, 0, 0);
            obj->flags23 &= ~1;
            npc->flags &= ~8;
            sfPaXA((obj->id & 3) + 378, obj, 0);
            if (!(npc->flags & 0x20000)) {
                sfPaBox(obj, 1, 0, 1, 1);
                npc->flags |= 0x20000;
            }
        }
    } else {
        switch (action) {
        case 1:
            if (obj->id != 666 && SF_PA_TYPE(obj->id) == 101 && !sfPaInfo[obj->id].u36.b
                && (sfPaInfo[obj->id].u36.w & 0x3000) != 0x1000 && (sfPaInfo[obj->id].u36.w & 0x3000) != 0x2000
                && sfPaPlayer->cas->id == obj->id && sfPaPlayer->cas->s88 > 50) {
                sfPaSurrender(obj);
                goto skip;
            }
            npc->script = kneelStandShoot;
            break;
        case 2:
            if (npc->b72 == 0 || (npc->flags & 0x100))
                goto skip;
            npc->script = kneelRollShootRoll;
            npc->b73 = npc->b67;
            break;
        case 7:
            if (npc->b72 == 0 || (npc->flags & 0x100) || SfInt16_801167A0 >= 0)
                goto skip;
            npc->script = strafeOutStrafeBack;
            npc->b73 = npc->b67;
            sfPaKneelRelease(obj);
            SfNpcStrafeGobjId = obj->id;
            SfInt16_801167A0 = obj->id;
            break;
        case 3:
            if (npc->b72 != 2 || !*SfNpcGrenadeGobjs[1] || sfPaGrenadeLink(obj) < 0)
                goto skip;
            npcGrenadeThrowerID = obj->id;
            npc->b65 = 0;
            if (!(sfPaInfo[obj->id].u36.b ? sfPaInfo[obj->id].u36.b == 19 : (sfPaInfo[obj->id].u36.w & 0x3000) == 0x1000)
                && !(sfPaInfo[obj->id].u36.b ? sfPaInfo[obj->id].u36.b == 20 : (sfPaInfo[obj->id].u36.w & 0x3000) != 0x1000 && (sfPaInfo[obj->id].u36.w & 0x3000) == 0x2000)) {
                SfHalf_80116926 = sfPaInfo[obj->id].u36.b;
                sfPaInfo[obj->id].u36.b = (sfPaInfo[obj->id].u36.w & 0x3000) != 0x2000 ? 19 : 20;
            }
            npc->script = grenade;
            break;
        skip:
            npc->flags &= ~0x400;
            break;
        case 4:
            if (gSysInfo[0] == 13 && obj->id != 666 && SF_PA_TYPE(obj->id) == 101) {
                npc->flags &= ~0x400;
                obj->npc->flags |= 0x80000;
                break;
            }
        flip:
            npc->script = flipSwitch;
            break;
        case 5:
            npc->script = openDoor;
            break;
        default:
        none:
            npc->flags &= ~0x400;
            return;
        }
    }
    if (npc->flags & 0x400) {
        npc->flags &= ~0x800;
        npc->b66 = 0;
        npc->s48 = npc->script->duration;
        npc->b70 = npc->script->moveMode;
        if (npc->script->shoot)
            npc->flags |= 0x8000;
        else
            npc->flags &= ~0x8000;
        sfPaDo(obj, npc->script->kind);
    }
#undef SF_PA_TYPE
}
#endif

/* 0x80062220: NPCAimAll (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Per-frame NPC aim update: drops back to the default CAS action when the NPC has gone idle or holds a weapon that cannot aim; otherwise, for the strafe leader (optionally retargeting a hostage) or an alerted NPC, checks that it is armed and its target is visible, then aims at the target's frame or the line-of-sight override position. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCAimAll(struct SfNaGobj *obj)
{
    typedef struct SfNaVec { int32_t x, y, z; } SfNaVec;
    typedef struct SfNaFrame { uint8_t pad0[20]; int32_t x, y, z; } SfNaFrame;
    typedef struct SfNaAnim { uint8_t pad0[12]; SfNaFrame *frame; uint8_t pad16[8]; SfNaFrame **frames; } SfNaAnim;
    typedef struct SfNaNpc { uint8_t pad0[16]; SfNaVec lastSeen; uint8_t pad28[4]; uint32_t flags; uint8_t pad36[36]; uint8_t b72; } SfNaNpc;
    typedef struct SfNaCas { int16_t id; int16_t pad2; uint32_t flags; uint8_t pad8[80]; int16_t s88; uint8_t pad90[74]; uint32_t w164; } SfNaCas;
    typedef struct SfNaW16 { uint32_t flags; } SfNaW16;
    typedef struct SfNaGobj { int16_t h0; int16_t id; int32_t w4; SfNaAnim *anim; int32_t w12; SfNaW16 *w16; SfNaCas *cas; void *hp; SfNaNpc *npc; uint8_t pad32[2]; uint8_t state; } SfNaGobj;
    typedef struct SfNaRec { int32_t model; uint8_t pad4[32]; union { uint32_t w; uint8_t b; } u36; uint8_t pad40[12]; SfNaGobj *runtime; uint8_t pad56[20]; } SfNaRec;
    typedef struct SfNaWeapon { uint8_t pad0[12]; uint32_t w12; uint8_t pad16[16]; } SfNaWeapon;
    typedef struct SfNaLos { SfNaVec pos; int32_t active; } SfNaLos;
    extern SfNaRec *sfNaInfo __asm__("gameObjectsInfo");
    extern int32_t gPlayerOffset;
    extern uint32_t gExeTick;
    extern int32_t gCurrentWeapon;
    extern int16_t SfNpcStrafeGobjId;
    extern SfNaLos mLosOverride;
    extern SfNaWeapon sfNaWeapons[] __asm__("gWeaponInfo");
    extern int32_t sfNaHostage(int32_t id, int32_t arg) __asm__("NPCPickHostageTarget");
    extern void sfNaAim(SfNaGobj *obj, SfNaVec *pos, int32_t a, int32_t b) __asm__("AnimateGobjRequestAim");
    extern void sfNaCas(int32_t id, int32_t action) __asm__("CASRequestAction");
#define SF_NA_WEAPON(r) ((r).u36.b ? (r).u36.b : ((r).u36.w & 0x3000) == 0x1000 ? 19 : ((r).u36.w & 0x3000) == 0x2000 ? 20 : 0)
#define SF_NA_UNARMED(i) (!sfNaInfo[i].u36.b && (sfNaInfo[i].u36.w & 0x3000) != 0x1000 && (sfNaInfo[i].u36.w & 0x3000) != 0x2000)
#define SF_NA_POS() \
    if (tid == gPlayerOffset && mLosOverride.active) { \
        pos.x = mLosOverride.pos.x; \
        pos.y = mLosOverride.pos.y; \
        pos.z = mLosOverride.pos.z; \
    } else if (t->state == 1 || t->state == 2) { \
        pos.x = (*t->anim->frames)->x; \
        pos.y = (*t->anim->frames)->y; \
        pos.z = (*t->anim->frames)->z; \
        pos.y = -pos.y - 8; \
    } else { \
        pos.x = t->anim->frame->x; \
        pos.y = t->anim->frame->y; \
        pos.z = t->anim->frame->z; \
        pos.y = -pos.y; \
    }
    int32_t tid = obj->cas->id;
    SfNaVec pos;
    SfNaGobj *t;

    if (!(obj->w16->flags & 0x100) || obj->w16 == NULL)
        return;
    if (!(obj->npc->flags & 0x10)) {
        if (obj->cas->s88 <= 0 && !(obj->npc->flags & 0x10000000) && gExeTick - obj->cas->w164 >= 40)
            goto refuse;
        if (((sfNaWeapons[SF_NA_WEAPON(sfNaInfo[obj->id])].w12 >> 3) & 7) == 2 && !(obj->npc->flags & 0x2000))
            goto refuse;
    }
    if (SfNpcStrafeGobjId == obj->id) {
        if (obj->w16->flags & 0x400)
            return;
        if (obj->id != gPlayerOffset) {
            if (SF_NA_UNARMED(obj->id))
                return;
        } else if (!gCurrentWeapon) {
            return;
        }
        if (obj->npc->flags & 0x10) {
            int32_t h = sfNaHostage(SfNpcStrafeGobjId, 0);

            if (h >= 0) {
                tid = h;
                obj->cas->id = h;
            }
        }
        if (tid < 0)
            return;
        t = sfNaInfo[tid].runtime;
        if (!t->anim || (t->npc && !(t->npc->flags & 0x200)))
            return;
        SF_NA_POS();
        sfNaAim(obj, &pos, 1, 0);
    } else if (obj->npc->b72 == 2 && tid >= 0) {
        if (obj->id != gPlayerOffset) {
            if (!SF_NA_UNARMED(obj->id))
                goto armed;
            return;
        }
        if (!gCurrentWeapon)
            return;
    armed:
        t = sfNaInfo[tid].runtime;
        if (!t->anim || (t->npc && !(t->npc->flags & 0x200)))
            return;
        SF_NA_POS();
        if ((obj->cas->flags & 2) || tid != gPlayerOffset)
            sfNaAim(obj, &pos, 1, 1);
        else
            sfNaAim(obj, &obj->npc->lastSeen, 1, 1);
    }
    return;
refuse:
    if (!(obj->npc->flags & 0x20000000) && (!(obj->npc->flags & 1) || obj->cas->id < 0))
        sfNaCas(obj->id, 45);
#undef SF_NA_POS
#undef SF_NA_UNARMED
#undef SF_NA_WEAPON
}
#endif

/* 0x80061874: NPCObjDispatch (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). NPC object message handler: creates the NPC record on spawn, runs scripted actions and damage on the scratchpad stack, handles surrender requests from the player, activation and deactivation, bomb-hostage rearming, interaction use, and saving and restoring NPC state (generator, path and awareness). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCObjDispatch(struct SfNoMsg *msg)
{
    typedef struct SfNoMsg { uint16_t id; int16_t pad2; int32_t from; int32_t to; int32_t *save; uint8_t *state; } SfNoMsg;
    typedef struct SfNoFrame { uint8_t pad0[12]; void *frame; } SfNoFrame;
    typedef struct SfNoState { uint8_t pad0[8]; uint8_t mode; } SfNoState;
    typedef struct SfNoHealth { uint8_t pad0[8]; int16_t health; } SfNoHealth;
    typedef struct SfNoNpc { uint8_t pad0[32]; uint32_t flags; uint8_t pad36[14]; int16_t baseY; uint8_t pad52[15]; uint8_t curPoint; uint8_t pad68[4]; uint8_t awareness; uint8_t pad73[15]; } SfNoNpc;
    typedef struct SfNoGobj { uint8_t flags0; uint8_t flags1; int16_t id; int32_t w4; SfNoFrame *anim; int32_t w12; SfNoState *state; void *cas; SfNoHealth *health; SfNoNpc *npc; uint8_t b32; uint8_t b33; uint8_t b34; uint8_t b35; } SfNoGobj;
    typedef struct SfNoRec { int32_t model; uint8_t pad4[32]; union { uint32_t w; uint8_t b; } u36; uint8_t pad40[8]; int32_t refId; SfNoGobj *runtime; uint8_t pad56[20]; } SfNoRec;
    typedef struct SfNoModel { int16_t type; uint8_t pad2[18]; } SfNoModel;
    typedef struct SfNoGen { uint8_t gen, path, variant; } SfNoGen;
    typedef struct SfNoMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfNoMatrix;
    extern SfNoRec *sfNoInfo __asm__("gameObjectsInfo");
    extern SfNoModel *sfNoModels __asm__("gameObjectsModelInfo");
    extern int32_t gPlayerOffset;
    extern void (*sfNoInteract)(int32_t id) __asm__("gObjectInteractionCallback");
    extern uint16_t sfNoLevel __asm__("gSysInfo");
    extern int16_t sfNoDamageFrom __asm__("D_8011690C");
    extern int16_t sfNoGenBase __asm__("SfHalf_801168C4");
    extern SfNoGen sfNoGen[] __asm__("SfData_8012D688");
    extern uint8_t iAnimationArray[];
    extern char SfNpcSourceFile[];
    extern void sfNoAnimInit(int32_t id, void *anims) __asm__("SfOvlEntry_8014C94C");
    extern void *EGSMemMalloc(int32_t size);
    extern void sfNoMatrix(int32_t id, SfNoMatrix *m) __asm__("LevelGetGameObjectMatrix");
    extern void sfNoSetMatrix(void *frame, int32_t a, SfNoMatrix *m) __asm__("EGSFrameSetMatrix");
    extern void sfNoInit(SfNoGobj *obj) __asm__("NPCGobjInit");
    extern void sfNoSurrender(SfNoGobj *obj) __asm__("NPCSurrender");
    extern void sfNoCas(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern void sfNoUse(int32_t id) __asm__("UseObject");
    extern void sfNoRestore(int32_t id, int32_t point, int32_t save, int32_t awareness) __asm__("NPCRestore");
#define SF_NO_TYPE(i) ((i) == 666 ? 666 : sfNoModels[sfNoInfo[i].model].type)
    SfNoGobj *obj = sfNoInfo[msg->to].runtime;
    SfNoNpc *npc;
    SfNoHealth *health;
    SfNoGobj *ref;
    SfNoMatrix m;
    int32_t save;
    int32_t refId;
    int32_t type;

    switch (msg->id) {
    case 2:
        if (obj->npc == NULL) {
            sfNoAnimInit(obj->id, iAnimationArray);
            npc = EGSMemMalloc(88);
            if (npc == NULL)
                EGSDebugAssert(1, 0, SfNpcSourceFile, 5470);
            obj->npc = npc;
            sfNoMatrix(obj->id, &m);
            npc->baseY = m.t[1];
            sfNoSetMatrix(obj->anim->frame, 0, &m);
            obj->b32 |= 0x40;
            sfNoInit(obj);
            obj->b33 = 0;
        }
        obj->w4 = -1;
        break;
    case 10:
        if (!(obj->b35 & 2))
            SF_SPAD_CALL1(NPCDoAction, obj);
        obj->npc->flags &= ~0x10000;
        break;
    case 13:
        sfNoDamageFrom = msg->from;
        SF_SPAD_CALL1(NPCDoDamage, obj);
        break;
    case 26:
        if (msg->from == gPlayerOffset) {
            if (obj->id == 666 || sfNoModels[sfNoInfo[obj->id].model].type != 101 || sfNoInfo[obj->id].u36.b
                || (sfNoInfo[obj->id].u36.w & 0x3000) == 0x1000 || (sfNoInfo[obj->id].u36.w & 0x3000) == 0x2000) {
                if (!(obj->npc->flags & 2))
                    obj->npc->flags |= 0x40000000;
            } else {
                sfNoSurrender(obj);
            }
        }
        break;
    case 5:
        SF_SPAD_CALL1(NPCDeactivate, (uint16_t)obj->id);
        break;
    case 6:
        SF_SPAD_CALL1(NPCActivate, (uint16_t)obj->id);
        if (obj->state->mode == 10)
            sfNoCas(obj->id, 63);
        sfNoCas(obj->id, 5);
        break;
    case 18:
        if (obj->health->health > 0 && SF_NO_TYPE(obj->id) != 92) {
            refId = sfNoInfo[obj->id].refId;
            if (refId >= 0 && (ref = sfNoInfo[refId].runtime) != NULL) {
                type = SF_NO_TYPE(ref->id);
                if (type == 46 && (ref->flags1 & 0x80))
                    break;
            }
            obj->b35 &= ~2;
        }
        break;
    case 20:
    case 39:
        if (!(obj->flags0 & 0x20)) {
            obj->flags0 |= 0x20;
            sfNoInteract(obj->id);
            sfNoUse(obj->id);
        }
        break;
    case 41:
        save = 0;
        if (SF_NO_TYPE(obj->id) == 92 && (uint16_t)(sfNoLevel - 11) < 2 && (obj->flags0 & 0x20)) {
            obj->health->health = -1;
            save = 128;
            *msg->save = save;
            *(int16_t *)msg->state = 0;
            break;
        }
        health = obj->health;
        if (health->health <= 0 || obj->npc->curPoint == 255)
            break;
        if (obj->b35 & 2) {
            health->health = -1;
        } else {
            save = obj->npc->flags;
            save |= 0x40;
            if (obj->flags0 & 0x20)
                save |= 0x80;
            else
                save &= ~0x80;
            if (save & 0x20) {
                if (save & 0x200) {
                    int32_t slot = obj->id - sfNoGenBase;

                    save = (save & 0xFF) | (sfNoGen[slot].gen << 8) | (sfNoGen[slot].path << 16) | (sfNoGen[slot].variant << 24);
                } else {
                    save = 0;
                }
            }
            *msg->save = save;
            *(int16_t *)msg->state = obj->npc->awareness | (obj->npc->curPoint << 8);
        }
        if ((obj->npc->flags & 0x20) && save == 0)
            obj->health->health = -1;
        break;
    case 42: {
        int32_t saved = *msg->save;

        if (saved != 0) {
            sfNoRestore(obj->id, msg->state[0], saved, msg->state[1]);
        } else if (obj->health->health <= 0) {
            obj->health->health = -1;
            obj->b35 |= 2;
        }
        break;
    }
    }
#undef SF_NO_TYPE
}
#endif

/* 0x8006090C: NPCKill (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). NPC death handler: plays the death sound, clears line-of-sight state and requests the death CAS action, ends any burst; then, when the NPC stands on a path, either drops it to a linked ledge point (kind 7) or picks the linked cover point farthest along the killer's push direction, sets up the fall/move path and damages a carried hostage. Removes the NPC's collision box and returns the resulting state (0, 15 or 17). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t NPCKill(int32_t id, int32_t killer, int32_t arg)
{
    typedef struct SfNkVec { int32_t x, y, z, w; } SfNkVec;
    typedef struct SfNkPoint { int16_t x, y, z; uint16_t flags; int8_t links[3]; uint8_t pad11; } SfNkPoint;
    typedef struct SfNkPath { uint8_t pad0[68]; uint8_t active; uint8_t pad69[3]; SfNkVec from; SfNkVec to; } SfNkPath;
    typedef struct SfNkMove { uint8_t pad0[300]; int32_t y; uint8_t pad304[100]; uint32_t flags; SfNkPath *path; } SfNkMove;
    typedef struct SfNkMat { uint8_t pad0[20]; int32_t t[3]; } SfNkMat;
    typedef struct SfNkAnim { uint8_t pad0[12]; SfNkMat *mat; } SfNkAnim;
    typedef struct SfNkCas { int16_t tid; } SfNkCas;
    typedef struct SfNkNpc { uint8_t pad0[32]; uint32_t flags; uint8_t pad36[14]; int16_t y; uint8_t pad52[13]; uint8_t burst; uint8_t pad66; uint8_t curPoint; } SfNkNpc;
    typedef struct SfNkGobj { int16_t h0; int16_t id; int32_t w4; SfNkAnim *anim; SfNkMove *move; void *state; SfNkCas *cas; void *health; SfNkNpc *npc; uint8_t pad32[3]; uint8_t b35; } SfNkGobj;
    typedef struct SfNkRec { int32_t model; uint8_t pad4[32]; union { uint32_t w; uint8_t b; } u36; uint8_t pad40[8]; int32_t ref; SfNkGobj *runtime; uint8_t pad56[20]; } SfNkRec;
    typedef struct SfNkModel { int16_t type; uint8_t pad2[18]; } SfNkModel;
    typedef struct SfNkWeapon { uint8_t pad0[12]; uint32_t flags; uint8_t pad16[4]; uint32_t low : 6, nearDamage : 10, farDamage : 10, rate : 5, high : 1; uint8_t pad24[8]; } SfNkWeapon;
    extern SfNkRec *sfNkInfo __asm__("gameObjectsInfo");
    extern SfNkModel *sfNkModels __asm__("gameObjectsModelInfo");
    extern SfNkPoint *sfNkPath __asm__("pathInfo");
    extern int16_t sfNkTaser __asm__("gTaserGobjID");
    extern SfNkWeapon sfNkWeapons[] __asm__("gWeaponInfo");
    extern void sfNkPathInfo(int32_t id, int32_t *start, SfNkPoint **path) __asm__("LevelGetPathInfo");
    extern void sfNkSound(int32_t kind, int32_t id, void *pos, int32_t volume) __asm__("NPCSoundGobj");
    extern void sfNkSeen(SfNkGobj *obj, int32_t a, int32_t b) __asm__("NPCSetLOSFirstSeen");
    extern void sfNkCasAction(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern int32_t sfNkRand(void) __asm__("rand");
    extern void sfNkMoveTo(SfNkMove *move, SfNkVec *to, int32_t a, int32_t b, int32_t c) __asm__("sub_80027094");
    extern void sfNkDamage(int32_t from, int32_t by, int32_t to, int16_t damage, int16_t action) __asm__("DamageGOBJ");
    extern void sfNkFall(int32_t id) __asm__("sub_80056698");
    extern void sfNkNormal(SfNkVec *in, SfNkVec *out) __asm__("GTEMath_VectorNormal");
    extern void sfNkDist(SfNkVec *from, SfNkVec *to, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern void sfNkRemoveBox(SfNkGobj *obj) __asm__("CobjRemoveCollisionBoxGobj");
#define SF_NK_WEAPON(i) (sfNkInfo[i].u36.b ? sfNkInfo[i].u36.b : (sfNkInfo[i].u36.w & 0x3000) == 0x1000 ? 19 : (sfNkInfo[i].u36.w & 0x3000) == 0x2000 ? 20 : 0)
#define SF_NK_TYPE(i) ((i) == 666 ? 666 : sfNkModels[sfNkInfo[i].model].type)
#define SF_NK_KIND(p) (((p)->flags & 0xF00) >> 8)
    SfNkGobj *obj = sfNkInfo[id].runtime;
    SfNkNpc *npc = obj->npc;
    int32_t start;
    int32_t dist;
    int32_t ret;
    int32_t k;
    int32_t i;
    int32_t link;
    int32_t best;
    int32_t found;
    int32_t refId;
    SfNkPoint *cur;
    SfNkPoint *p;
    SfNkGobj *ref;
    SfNkGobj *kobj;
    int32_t type;

    sfNkPathInfo(obj->id, &start, &sfNkPath);
    sfNkSound(4, id, NULL, 640);
    sfNkSeen(obj, 0, 0);
    obj->b35 &= ~1;
    sfNkCasAction(obj->id, 45);
    ret = 0;
    if (npc->burst) {
        if (!((sfNkWeapons[SF_NK_WEAPON(obj->id)].flags >> 8) & 7) || (sfNkRand() & 1))
            npc->burst = 0;
        else
            obj->cas->tid = -1;
    }
    if (obj->move->flags & 0x100000) {
        SfNkVec a;
        SfNkVec b;

        cur = (SfNkPoint *)(npc->curPoint * sizeof(SfNkPoint) + (uint32_t)sfNkPath);
        if (SF_NK_KIND(cur) == 7) {
            link = -1;
            for (k = 0; k < 3; k++) {
                if (k[cur->links] != k && k[cur->links] >= 0 && SF_NK_KIND(&sfNkPath[k[cur->links]]) == 7) {
                    link = k[cur->links];
                    break;
                }
            }
            if (link >= 0) {
                b.x = sfNkPath[link].x;
                b.y = sfNkPath[link].y;
                b.z = sfNkPath[link].z;
                a.x = sfNkPath[npc->curPoint].x;
                a.y = sfNkPath[npc->curPoint].y;
                a.z = sfNkPath[npc->curPoint].z;
                obj->move->path->active = 1;
                obj->move->path->from = a;
                obj->move->path->to = b;
                b.y += 64;
                sfNkMoveTo(obj->move, &b, 1351, 170, arg);
                b.y -= 64;
                npc->y = b.y;
                obj->move->y = b.y;
                refId = sfNkInfo[obj->id].ref;
                ret = 15;
                if (refId >= 0 && (ref = sfNkInfo[refId].runtime) != NULL && (type = SF_NK_TYPE(ref->id)) == 55
                    && !(npc->flags & 0x1000000)) {
                    sfNkDamage(obj->id, obj->id, ref->id, sfNkWeapons[SF_NK_WEAPON(obj->id)].nearDamage, 2194);
                    ret = 17;
                }
                if (ret == 15 && obj->id != sfNkTaser && a.y - b.y > 1280)
                    sfNkFall(obj->id);
            }
        } else if (killer >= 0) {
            SfNkVec d;
            SfNkVec c;

            kobj = sfNkInfo[killer].runtime;
            found = -1;
            if (kobj->anim != NULL) {
            a.x = kobj->anim->mat->t[0];
            a.y = kobj->anim->mat->t[1];
            a.z = kobj->anim->mat->t[2];
            a.y = -a.y;
            b.x = obj->anim->mat->t[0];
            b.y = obj->anim->mat->t[1];
            b.z = obj->anim->mat->t[2];
            b.y = -b.y;
            best = 0;
            d.x = a.x - b.x;
            d.y = a.y - b.y;
            d.z = a.z - b.z;
            d.y = 0;
            sfNkNormal(&d, &d);
            a.x += d.x;
            a.y += d.y;
            a.z += d.z;
            for (i = 0; i < 3; i++) {
                id = i[sfNkPath[npc->curPoint].links];
                if (id != i && id >= 0) {
                    p = (SfNkPoint *)(id * sizeof(SfNkPoint) + (uint32_t)sfNkPath);
                    if (SF_NK_KIND(p) == 1 && (p->flags & 0xF) == SF_NK_KIND(p)) {
                        c.x = p->x;
                        c.y = p->y;
                        c.z = p->z;
                        c.y = a.y;
                        sfNkDist(&a, &c, &dist);
                        if (best < dist) {
                            found = id;
                            best = dist;
                        }
                    }
                }
            }
            if (found >= 0) {
                SfNkVec f;
                SfNkVec e;

                e.x = sfNkPath[found].x;
                e.y = sfNkPath[found].y;
                e.z = sfNkPath[found].z;
                f.x = sfNkPath[npc->curPoint].x;
                f.y = sfNkPath[npc->curPoint].y;
                f.z = sfNkPath[npc->curPoint].z;
                obj->move->path->active = 1;
                obj->move->path->from = f;
                obj->move->path->to = e;
                e.y += 64;
                sfNkMoveTo(obj->move, &e, 1351, 170, arg);
                e.y -= 64;
                refId = sfNkInfo[obj->id].ref;
                ret = 17;
                if (refId >= 0 && (ref = sfNkInfo[refId].runtime) != NULL && (type = SF_NK_TYPE(ref->id)) == 55
                    && !(npc->flags & 0x1000000))
                    sfNkDamage(obj->id, obj->id, ref->id, sfNkWeapons[SF_NK_WEAPON(obj->id)].nearDamage, 2194);
            }
            }
        }
    }
    if (npc->flags & 0x20000) {
        sfNkRemoveBox(obj);
        npc->flags &= ~0x20000;
    }
    return ret;
#undef SF_NK_KIND
#undef SF_NK_TYPE
#undef SF_NK_WEAPON
}
#endif

/* 0x8002D58C: SPECIALObjDispatch (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Message dispatcher for special level objects (switch on the message id, then on the object's model type): handles quip, door/teleport, song, end-of-level, ambient, scrim, snap-to-wall camera and level-callback triggers for activate (18) and deactivate (19) messages, reports and restores the object flag word (41/42) and forwards movie-done (45). Retail adds the snap-to-wall (119) and callback (127) types and the mission-failed checkpoint path to the prototype routine. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SPECIALObjDispatch(void *msgp)
{
    typedef struct SfSpVec { int32_t x, y, z, w; } SfSpVec;
    typedef struct SfSpMsg { uint16_t id; uint16_t pad2; int32_t w4; int32_t to; void *data; } SfSpMsg;
    typedef struct SfSpHealth { uint8_t pad0[8]; int16_t health; } SfSpHealth;
    typedef struct SfSpState { uint8_t pad0[8]; uint8_t mode; } SfSpState;
    typedef struct SfSpGobj { int16_t h0; int16_t id; uint32_t time; uint8_t pad8[8]; SfSpState *state; uint8_t pad20[4]; SfSpHealth *health; uint8_t pad28[6]; uint8_t kind; } SfSpGobj;
    typedef struct SfSpRec { int32_t model; uint8_t pad4[20]; int32_t t[3]; uint16_t flags; uint8_t pad38[2]; int32_t path; uint8_t pad44[4]; int32_t ref; SfSpGobj *runtime; uint8_t pad56[20]; } SfSpRec;
    typedef struct SfSpModel { int16_t type; uint8_t pad2[18]; } SfSpModel;
    extern SfSpRec *sfSpInfo __asm__("gameObjectsInfo");
    extern SfSpModel *sfSpModels __asm__("gameObjectsModelInfo");
    extern SfSpGobj *sfSpPlayer __asm__("gObjPlayer");
    extern uint32_t gExeTick;
    extern uint8_t gAddingObjectiveViaQuip;
    extern uint8_t SfByte_80116B24;
    extern char *sfSpCheckpointMsg __asm__("SfWord_801162E0");
    extern uint8_t (*SfObjectQuipObjectCallback)(int16_t id);
    extern void (*SfObjectSpecialObjectCallback)(int16_t id);
    extern void (*SfObjectSpecialAmbientCallback)(int16_t id, int32_t type);
    extern int32_t (*SfObjectCallback_80115E60)(int16_t id);
    extern void (*SfObjectCallback_80115E64)(void *data, int32_t on);
    extern void (*sfSpMovieDone)(int16_t id) __asm__("gObjectMovieDoneCallback");
    extern void sfSpQuip(int32_t id) __asm__("ObjectDoQuip");
    extern uint8_t LevelDoEOL(int32_t a) __asm__("sub_80017698");
    extern void sfSpAmbient(int32_t id, int32_t type) __asm__("ObjectUpdateAmbientObjectSetting");
    extern void sfSpScrim(int32_t on) __asm__("GameCameraSetScrimOnFlag");
    extern void sfSpSnap(int32_t enabled, int32_t object, SfSpVec *pos, int32_t extra, int32_t option) __asm__("GameCameraSetModeSnapToWall");
    extern uint8_t sfSpCheckMode(int32_t mode) __asm__("GameCameraCheckMode");
    extern void sfSpGetBehind(void) __asm__("GameCameraRequestGetBehind");
    extern void sfSpTeleport(int16_t id, int32_t sector) __asm__("ObjectTeleportPlayer");
    extern void sfSpPlaySong(int32_t a, int32_t song, void *obj, int32_t d) __asm__("SysPlaySong");
    extern int32_t sfSpStrlen(char *s) __asm__("strlen");
    extern void sfSpCtrMsg(char *s, int32_t len) __asm__("LevelMissionCtrMsg");
    extern void sfSpContinue(void) __asm__("SaveCreateContinue");
    extern void sfSpPost(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h) __asm__("SysPostMessage");
#define SF_SP_TYPE(i) ((i) == 666 ? 666 : sfSpModels[sfSpInfo[i].model].type)
    SfSpMsg *msg = msgp;
    int32_t id = msg->to;
    SfSpRec *info = &sfSpInfo[(int16_t)msg->to];
    int32_t type = SF_SP_TYPE(id);
    int32_t kind;
    uint8_t ok;
    uint8_t v;
    SfSpGobj *obj;
    SfSpVec pos;
    SfSpVec pos2;

    switch (msg->id) {
    case 18:
        switch (type) {
        case 93:
            if (!(info->flags & 0x20) && (SfObjectQuipObjectCallback == NULL || SfObjectQuipObjectCallback((int16_t)id))) {
                gAddingObjectiveViaQuip = 0;
                info->flags |= 0x20;
                sfSpQuip(id);
            }
            break;
        case 95:
        case 34:
            if (!(info->flags & 0x20)) {
                int32_t ref = sfSpInfo[id].ref;

                info->flags |= 0x20;
                if (type == 95 && sfSpInfo[id].path == 99) {
                    if (!SfByte_80116B24 && sfSpPlayer->health->health > 0 && sfSpPlayer->state->mode != 6) {
                        sfSpCtrMsg(sfSpCheckpointMsg, sfSpStrlen(sfSpCheckpointMsg) * 2 + 24);
                        sfSpContinue();
                    }
                    break;
                }
                obj = (type == 34 && ref != -1) ? sfSpInfo[ref].runtime : NULL;
                if (obj != NULL && obj->kind == 13) {
                    ok = obj->time >= gExeTick;
                    if (ok) {
                        info->flags &= ~0x20;
                        sfSpTeleport((int16_t)id, -1);
                    }
                } else if (SfObjectSpecialObjectCallback != NULL) {
                    SfObjectSpecialObjectCallback((int16_t)id);
                }
            }
            break;
        case 104:
            {
            int32_t song = -1;

            if (SfObjectCallback_80115E60 != NULL)
                song = SfObjectCallback_80115E60((int16_t)id);
            if (song >= 0)
                sfSpPlaySong(0, song, info->runtime, 0);
            }
            break;
        case 105:
            break;
        case 14:
            if (!(info->flags & 0x20) && LevelDoEOL(0))
                info->flags |= 0x20;
            break;
        case 115:
            sfSpAmbient(id, 115);
            if (SfObjectSpecialAmbientCallback != NULL)
                SfObjectSpecialAmbientCallback((int16_t)id, 115);
            break;
        case 116:
            {
            int32_t path = sfSpInfo[id].path;
            sfSpAmbient(id, 116);
            if (path != 1)
                sfSpScrim(1);
            else
                sfSpScrim(0);
            }
            break;
        case 119:
            {
                int32_t ref = sfSpInfo[id].ref;

                pos.x = sfSpInfo[(int16_t)id].t[0];
                pos.y = sfSpInfo[(int16_t)id].t[1];
                pos.z = sfSpInfo[(int16_t)id].t[2];
                sfSpSnap(1, 0, &pos, 0, 1);
                if (ref != -1 && SF_SP_TYPE(ref) == 34) {
                    ok = 1;
                    if (sfSpInfo[ref].ref != -1) {
                        obj = sfSpInfo[sfSpInfo[ref].ref].runtime;
                        if (obj->kind == 13)
                            ok = obj->time >= gExeTick;
                    }
                    if (ok)
                        sfSpTeleport((int16_t)ref, -1);
                }
            }
            break;
        case 127:
            if (!(info->flags & 0x40)) {
                info->flags |= 0x40;
                if (SfObjectCallback_80115E64 != NULL)
                    SfObjectCallback_80115E64(msg->data, 1);
            }
            break;
        }
        break;
    case 19:
        if (type == 119) {
            pos2.x = sfSpInfo[(int16_t)id].t[0];
            pos2.y = sfSpInfo[(int16_t)id].t[1];
            pos2.z = sfSpInfo[(int16_t)id].t[2];
            if (sfSpCheckMode(4))
                sfSpGetBehind();
            sfSpSnap(0, 0, &pos2, 0, 1);
        } else if (type == 127) {
            if (info->flags & 0x40) {
                info->flags &= ~0x40;
                if (SfObjectCallback_80115E64 != NULL)
                    SfObjectCallback_80115E64(msg->data, 0);
            }
        }
        break;
    case 45:
        kind = SF_SP_TYPE(id);
        if ((kind == 95 || kind == 34) && sfSpMovieDone != NULL)
            sfSpMovieDone((int16_t)id);
        break;
    case 41:
        *(int32_t *)msg->data = (int16_t)info->flags;
        break;
    case 42:
        type = SF_SP_TYPE(id);
        v = *(uint8_t *)msg->data;
        info->flags = v;
        if (((v & 0x20) && type == 116) || ((v & 0x40) && type == 127))
            sfSpPost(18, 3, id, id, 0, 0, 0, 0);
        break;
    case 2:
        info->flags &= ~0x60;
        if (type == 104)
            sfSpPost(18, 3, id, id, 0, 0, 0, 0);
        break;
    }
#undef SF_SP_TYPE
}
#endif

/* 0x80063B10: GetSortOrder (demo SIPHON.MAP name; not in the prototype MAP, so the name rests on demo address-order alignment only). Returns the 16-bit sort value from sub_80076380 for an animation, doubled when bit 0x20 of the animation's byte 11 is set. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
int16_t GetSortOrder(uint8_t *anim)
{
    extern int32_t sub_80076380(uint8_t *anim);
    int32_t value = sub_80076380(anim);
    int16_t result = value;

    if (anim[11] & 0x20) {
        result = value * 2;
    }
    return result;
}
#endif

/* 0x8001987C: sub_8001987C (authored name; counterpart unnamed in both MAPs). Two-mode save/restore helper: mode 0 records a word and its address into the save pair, mode 1 restores the saved word when the flag equals the mode; returns 1 on success and 0 otherwise. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
int32_t sub_8001987C(int32_t mode, int32_t *value, uint8_t flag, int32_t *save)
{
    uint8_t ok = 1;

    switch (mode) {
    case 0:
        save[0] = *value;
        save[1] = (int32_t)value;
        break;
    case 1:
        if (flag == mode) {
            *value = save[0];
        } else {
            ok = 0;
        }
        break;
    default:
        ok = 0;
        break;
    }
    return ok;
}
#endif

/* 0x80044780: sub_80044780 (authored name; counterpart unnamed in both MAPs). Steps gMultiTextures word 79 (0x8010C37C, inside the demo-MAP gMultiTextures span) up or down through sub_80040B50 and, when it changed, forwards the new value to the overlay entry at 0x8014E1B8; returns its byte result, or 0 when nothing changed. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
uint8_t sub_80044780(uint8_t up)
{
    extern long gMultiTextures[];
    extern uint8_t sub_80040B50(uint8_t up, long *value);
    extern uint8_t SfOvlEntry_8014E1B8(uint8_t up, long value);

    if (!sub_80040B50(up, &gMultiTextures[79])) {
        return 0;
    }
    return SfOvlEntry_8014E1B8(up, gMultiTextures[79]);
}
#endif

/* 0x800447E4: sub_800447E4 (authored name; counterpart unnamed in both MAPs). Same step-and-forward helper as sub_80044780 for gMultiTextures word 80 (0x8010C380) and the overlay entry at 0x80146DE8. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
uint8_t sub_800447E4(uint8_t up)
{
    extern long gMultiTextures[];
    extern uint8_t sub_80040B50(uint8_t up, long *value);
    extern uint8_t SfOvlEntry_80146DE8(uint8_t up, long value);

    if (!sub_80040B50(up, &gMultiTextures[80])) {
        return 0;
    }
    return SfOvlEntry_80146DE8(up, gMultiTextures[80]);
}
#endif

/* 0x8006C9D4: SysSoundQueueXA (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Queues an XA track: resolves the track through sub_8006C874 unless the song is -1, resets the queued XA state words and schedules iSndQueueXACB through EGSDisplayQueueInterrupt after 100 ticks. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void SysSoundQueueXA(int32_t song, int32_t track)
{
    extern int16_t SfQueuedXaFieldB0;
    extern int16_t SfQueuedXaFieldB2;
    extern int16_t SfQueuedXaFieldB4;
    extern int32_t sub_8006C874(int32_t song, int32_t track);
    extern void iSndQueueXACB(void);

    if (song == -1) {
        SfQueuedXaFieldB4 = track;
    } else {
        SfQueuedXaFieldB4 = sub_8006C874(song, track);
    }
    SF_ENGINE_XA_QUEUE_WORD = 0xfffffffdu;
    SfQueuedXaFieldB0 = -1;
    SfQueuedXaFieldB2 = -1;
    EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)iSndQueueXACB, 100, 0);
}
#endif

/* 0x800404D0: sub_800404D0 (authored name; counterpart unnamed in both MAPs). Tears down the seven weapon-strip sprite groups: hides each in the interface window, disposes of its temporary sprites and destroys the group. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void sub_800404D0(void)
{
    extern SfSpriteMulti SfWeaponStripMultis[];
    extern void *gInterfaceWindow;
    int32_t i;

    for (i = 0; i < 7; i++) {
        SpriteHideMulti((uint32_t)(uintptr_t)gInterfaceWindow, &SfWeaponStripMultis[i]);
        SpriteDisposeTemporary((SfSpriteRecord44 *)(uintptr_t)SfWeaponStripMultis[i].sprites);
        SpriteDestroyMulti(&SfWeaponStripMultis[i]);
    }
}
#endif

/* 0x80084620: sub_80084620 (authored name; counterpart unnamed in both MAPs). Deletes the display polys of the text lines from window*2 up to line 10 from the text camera. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void sub_80084620(int32_t window)
{
    typedef struct SfTxtLine { uint32_t tag; uint8_t pad_4[20]; } SfTxtLine;
    extern SfTxtLine SfTextLines[];
    extern void *gTextCamera;
    int32_t i = window * 2;
    SfTxtLine *line = &SfTextLines[i];

    for (; i < 10; i++, line++) {
        if (line->tag) {
            EGSDisplayDeletePoly(gTextCamera, &line->tag);
        }
    }
}
#endif

/* 0x8002234C: GameCameraCreateScrimAnim (demo SIPHON.MAP name; not in the prototype MAP, so the name rests on demo address-order alignment only). Creates the scrim animation for a model in a fresh frame (flags 0x01300000), fixes up the EMD object, sets the model's halfword at +2 to 240 and adds the animation to the display. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void GameCameraCreateScrimAnim(uint8_t *model)
{
    typedef struct SfScrimView { uint32_t anim; int32_t state; int8_t flag; } SfScrimView;
    extern void sfScrimFrameCreate(uint32_t *frame) __asm__("EGSFrameCreate");
    extern void FixupEMDGameObject(void *emdp, void *ownerp);
    extern SfScrimView SfScrimState;
    uint32_t frame;

    sfScrimFrameCreate(&frame);
    EGSAnimSimpleCreate((SfAddress)model, frame, 0x01300000, (uint8_t **)&SfScrimState.anim);
    FixupEMDGameObject(model, (void *)SfScrimState.anim);
    *(int16_t *)(model + 2) = 240;
    GSAddAnim(SfScrimState.anim);
}
#endif

/* 0x800223BC: GameCameraSetScrimFlag (demo SIPHON.MAP name; not in the prototype MAP, so the name rests on demo address-order alignment only). Stores the scrim on/off flag byte. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void GameCameraSetScrimFlag(int8_t flag)
{
    typedef struct SfScrimView { uint32_t anim; int32_t state; int8_t flag; } SfScrimView;
    extern SfScrimView SfScrimState;
    SfScrimState.flag = flag;
}
#endif

/* 0x800223CC: GameCameraSetScrimFR (demo SIPHON.MAP name; not in the prototype MAP, so the name rests on demo address-order alignment only). Stores the scrim frame-rate/state word from a byte argument. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void GameCameraSetScrimFR(uint8_t fr)
{
    typedef struct SfScrimView { uint32_t anim; int32_t state; int8_t flag; } SfScrimView;
    extern SfScrimView SfScrimState;
    SfScrimState.state = fr;
}
#endif

/* 0x800208F4: sub_800208F4 (authored name; counterpart unnamed in both MAPs). Searches the inventory node list at 0x80119398 for a node whose entry is the given entry or, when no entry is given, whose id and three key words match; returns the node or 0. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void *sub_800208F4(int32_t id, int32_t *key, void *entry)
{
    typedef struct SfInvKey { int32_t id; int32_t key[3]; } SfInvKey;
    typedef struct SfInvNode { SfInvKey *entry; int32_t pad_04; struct SfInvNode *next; } SfInvNode;
    extern SfInvNode *SfData_80119398[];
    SfInvNode *node = SfData_80119398[0];
    SfInvKey *e;

    if (key == 0 && entry == 0)
        return 0;
    for (; node; node = node->next) {
        e = node->entry;
        if (e == entry)
            return node;
        if (entry == 0 && e->id == id && e->key[0] == key[0] && e->key[1] == key[1] && e->key[2] == key[2])
            return node;
    }
    return node;
}
#endif

/* 0x8008A31C: sub_8008A31C (authored name; counterpart unnamed in both MAPs). Moves items whose state word (+76) is below 2 to the end of the list and shrinks its count, then calls sub_80089684 with the list as both list and target. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void sub_8008A31C(void *object, void *arg)
{
    SfEfGroup *list = arg;
    SfEfEdge *item;
    int32_t i;

    for (i = 0; i < list->count; i++) {
        item = list->items[i];
        if (item->kind < 2) {
            list->items[i] = list->items[list->count - 1];
            list->items[list->count - 1] = item;
            list->count--;
        }
    }
    sub_80089684(object, (SfEfCollect *)list, list);
}
#endif

/* 0x800DE414: EGSMemMalloc (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Static-chunk allocator: returns 0 for a zero size, asserts that the chunk is initialised (egsmem.c line 93), moves the gStaticChunkCurrent cursor down by the size rounded to a word, asserts it stays above gStaticChunk (line 100) and returns the new cursor. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void *EGSMemMalloc(int32_t size)
{
    extern uint32_t gStaticChunk;
    extern const char SfEgsmemSourceFile[];
    uint32_t cur = gStaticChunkCurrent;
    uint32_t ptr;

    if (size == 0)
        return 0;
    if (!cur)
        EGSDebugAssert(1, 0, SfEgsmemSourceFile, 93);
    ptr = cur - size;
    ptr -= ptr & 3;
    if (ptr < gStaticChunk)
        EGSDebugAssert(1, 0, SfEgsmemSourceFile, 100);
    gStaticChunkCurrent = ptr;
    return (void *)ptr;
}
#endif

/* 0x800C818C: EGSDisplayAddAnim (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Adds an animation to a display camera's anim list unless its model is hidden or it is already attached, records the camera id in the animation and returns 1 when added. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t EGSDisplayAddAnim(uint32_t display, uint32_t animation)
{
    typedef struct SfAaModel { uint8_t pad_00[40]; uint32_t flags; } SfAaModel;
    typedef struct SfAaAnim { uint32_t node; uint8_t pad_04[4]; uint8_t flags; uint8_t pad_09[7]; SfAaModel *model; } SfAaAnim;
    typedef struct SfAaCamera { uint8_t pad_00[20]; int32_t id; uint8_t pad_18[116]; uint32_t anims; } SfAaCamera;
    SfAaCamera *camera = (SfAaCamera *)display;
    SfAaAnim *anim = (SfAaAnim *)animation;

    if (camera->id != 0)
        return 0;
    if (anim == 0)
        return 1;
    if (anim->node != 0)
        return 0;
    if ((anim->model->flags & 0x2400000) == 0x400000)
        anim->flags |= 0x10;
    anim->node = EGSListAdd(&camera->anims, (uint32_t)anim);
    return 0;
}
#endif

/* 0x80090CDC: sub_80090CDC (authored name; counterpart unnamed in both MAPs). Plays song 42 (or 43 on levels 5-8 for any id other than 36) at a copy of the player position through SysPlaySong, then queues sub_8008CF34 on the tick timer after 8 ticks. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void sub_80090CDC(int32_t id)
{
    typedef struct SfSpVec { int32_t w[4]; } SfSpVec;
    typedef struct SfSpObj { uint8_t pad_00[12]; SfSpVec *pos; } SfSpObj;
    extern void SysPlaySong(int32_t song, int32_t channel, int32_t first, SfSpVec *pos);
    extern void sub_8008CF34(void);
    extern int16_t gSysInfo;
    SfSpVec pos = *((SfSpObj *)gObjPlayer)->pos;
    int32_t song;
    if (id == 36 || !(gSysInfo == 5 || gSysInfo == 6 || gSysInfo == 7 || gSysInfo == 8))
        song = 42;
    else
        song = 43;
    SysPlaySong(2, song, 0, &pos);
    SysExeTickQueueTimer(sub_8008CF34, 8, 0);
}
#endif

/* 0x8008B668: sub_8008B668 (authored name; counterpart unnamed in both MAPs). Formats the first weapon-name table entry into the shared buffer SfData_80121718 and returns the empty string, the ' shell' or ' bullet' suffix pointer, or the formatted buffer for item 20, by the two flag bytes. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
char *sub_8008B668(int16_t id, uint8_t named, uint8_t shell)
{
    extern int sprintf(char *buffer, const char *format, ...);
    extern const char *SfWord_80116164;
    extern char SfData_80121718[];
    extern char SfData_8011637C[];
    extern char *SfWord_8010DE68[];
    extern char *SfWord_8011617C;
    extern char *SfWord_80116188;
    extern char SfEmptyString[];
    char *s;

    sprintf(SfData_80121718, SfWord_80116164, SfData_8011637C, SfWord_8010DE68[0]);
    if (named) {
        if (shell) {
            if (id != 20)
                s = SfWord_8011617C;
            else
                s = SfData_80121718;
        } else {
            s = SfWord_80116188;
        }
    } else {
        s = SfEmptyString;
    }
    return s;
}
#endif

/* 0x800C1234: sub_800C1234 (authored name; counterpart unnamed in both MAPs). Records the XA volume and pan in gLastXAVol/gLastXAPan, scales the volume to 60 percent capped at 127, converts it to left/right levels through sub_800C34C0 (mode 2) and applies them with SsSetSerialVol when either is non-zero. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void sub_800C1234(int32_t unused0, int32_t unused1, int16_t volume, int16_t pan)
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
    sub_800C34C0((int16_t)scaled, pan, &left, &right, 2);
    if (left || right)
        SsSetSerialVol(0, left, right);
}
#endif

/* 0x80020578: GameCameraModeGetDefaultWatchOffset (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Copies the default watch offset vector (lead-table entry +16) for a camera mode, as GameCameraModeGetDefaultLeadOffset does for the lead offset. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void GameCameraModeGetDefaultWatchOffset(int32_t mode, void *out)
{
    typedef struct LeadVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } LeadVec;
    typedef struct LeadMode {
        int32_t lead;
        uint8_t opaque04[56];
    } LeadMode;
    typedef struct LeadEntry {
        LeadVec lead_offset;
        LeadVec watch_offset;
        uint8_t opaque20[32];
        int32_t distance;
        uint8_t opaque44[100];
    } LeadEntry;
    LeadEntry *leads = (LeadEntry *)(uintptr_t)*(uint32_t *)&sf_game_camera_control.unknown_70[0];
    LeadMode *modes = (LeadMode *)(uintptr_t)*(uint32_t *)&sf_game_camera_control.unknown_70[4];
    *(LeadVec *)out = leads[modes[mode].lead].watch_offset;
}
#endif

/* 0x800205E0: GameCameraModeGetDefaultDistance (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Stores the default distance word (lead-table entry +64) for a camera mode. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void GameCameraModeGetDefaultDistance(int32_t mode, int32_t *out)
{
    typedef struct LeadVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } LeadVec;
    typedef struct LeadMode {
        int32_t lead;
        uint8_t opaque04[56];
    } LeadMode;
    typedef struct LeadEntry {
        LeadVec lead_offset;
        LeadVec watch_offset;
        uint8_t opaque20[32];
        int32_t distance;
        uint8_t opaque44[100];
    } LeadEntry;
    LeadEntry *leads = (LeadEntry *)(uintptr_t)*(uint32_t *)&sf_game_camera_control.unknown_70[0];
    LeadMode *modes = (LeadMode *)(uintptr_t)*(uint32_t *)&sf_game_camera_control.unknown_70[4];
    *out = leads[modes[mode].lead].distance;
}
#endif

/* 0x80087DA0: sub_80087DA0 (authored name; counterpart unnamed in both MAPs). Initialises the 30-entry collision fake-face pool that follows mCollisionFakeFacePool: links each face to its four zeroed vertices, its zeroed normal and its cleared flag byte, then calls CollisionClearFakeFaces. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void sub_80087DA0(void)
{
    typedef struct FakeVert {
        int16_t x;
        int16_t y;
        int16_t z;
        int16_t pad;
    } FakeVert;
    typedef struct FakeFace {
        int32_t unk00;
        int32_t unk04;
        int32_t unk08;
        uint8_t *flag;
        FakeVert *normal;
        FakeVert normal_data;
        FakeVert *verts[4];
    } FakeFace;
    typedef struct FakeFacePool {
        FakeFace faces[30];
        FakeVert verts[30][4];
    } FakeFacePool;
    extern FakeFacePool SfData_8012CD3C;
    extern uint8_t SfData_8012D624[30];
    extern void CollisionClearFakeFaces(void);
    FakeFace *face;
    int32_t i;
    int32_t j;

    for (i = 0; i < 30; i++) {
        face = &SfData_8012CD3C.faces[i];
        face->unk08 = 0;
        for (j = 0; j < 4; j++) {
            face->verts[j] = &SfData_8012CD3C.verts[i][j];
            ((FakeVert *)SfData_8012CD3C.verts + i * 4)[j].x = 0;
            ((FakeVert *)SfData_8012CD3C.verts + i * 4)[j].y = 0;
            ((FakeVert *)SfData_8012CD3C.verts + i * 4)[j].z = 0;
        }
        face->normal = &face->normal_data;
        face->normal_data.x = 0;
        face->normal_data.y = 0;
        face->normal_data.z = 0;
        face->flag = &SfData_8012D624[i];
        SfData_8012D624[i] = 0;
        face->unk00 = 0;
        face->unk04 = 0;
    }
    CollisionClearFakeFaces();
}
#endif

/* 0x80016DA0: sub_80016DA0 (authored name; counterpart unnamed in both MAPs). Moves a frame to an object's start position plus its extra offset: returns at once when the extra record is missing or its offset is zero, otherwise copies the position, negates y, adds the offset and applies it with EGSFrameSetPosition. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void sub_80016DA0(void *arg)
{
    typedef struct Vec {
        int32_t x;
        int32_t y;
        int32_t z;
    } Vec;
    typedef struct Frame {
        uint8_t pad00[20];
        Vec position;
    } Frame;
    typedef struct Holder {
        uint8_t pad00[12];
        Frame *frame;
    } Holder;
    typedef struct Offset {
        uint8_t pad00[388];
        Vec offset;
    } Offset;
    typedef struct Owner {
        uint8_t pad00[8];
        Holder *holder;
        Offset *extra;
    } Owner;
    Owner *owner = (Owner *)arg;
    Offset *extra = owner->extra;
    Frame *frame;
    Vec *off;
    Vec pos;

    if (!extra) return;
    off = &extra->offset;
    if (!off->x && !off->y && !off->z) return;    frame = owner->holder->frame;
    pos.x = frame->position.x;
    pos.y = frame->position.y;
    pos.z = frame->position.z;
    pos.y = -pos.y;
    pos.x += off->x;
    pos.y += off->y;
    pos.z += off->z;
    EGSFrameSetPosition((SfFrame *)frame, 0, (const SfVector3 *)&pos);
}
#endif

/* 0x80029FD4: sub_80029FD4 (authored name; counterpart unnamed in both MAPs). Removes an object's entry from a tick-timer record (the counterpart of sub_80029F74): finds the entry, shifts the rest down, decrements the count and stops the object's song through SfObjectStopSong when its song bits are set. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void sub_80029FD4(uint8_t *timer, int32_t a, int32_t b, uint8_t *obj)
{
    extern uint32_t SfObjectStopSong(uint32_t kind, uint8_t *gobj);
    int32_t n;
    int32_t i;
    int32_t j;

    if (--*(int32_t *)(timer + 4) < 0)
        *(int32_t *)(timer + 4) = 0;
    n = *(int32_t *)(timer + 4);
    for (i = 0; i < n; i++) {
        if (*(int32_t *)(timer + 8 + i * 4) == *(int16_t *)(obj + 2))
            break;
    }
    for (j = i + 1; i < n; i++, j++)
        *(int32_t *)(timer + 8 + i * 4) = *(int32_t *)(timer + 8 + j * 4);
    *(int32_t *)(timer + 8 + n * 4) = -1;
    if (obj[1] & 0x7F)
        SfObjectStopSong(a, obj);
}
#endif

/* 0x80015CF0: SysStall (demo SIPHON.MAP name; not in the prototype MAP, so the name rests on demo address-order alignment only). Pushes system state 9, clears the stall flags, records the callback, sets letterbox mode 3, starts a fade into StallFadeCallback, stops XA and streaming, then formats '<overlay>.OVL' and streams it through SysStreamTextureCacheOverlay with StallOverlayCallback, or marks the stall done when no overlay is given. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void SysStall(char *overlay, int32_t mode, void (*callback)(void))
{
    extern int16_t SfHalf_80116978;
    extern uint8_t SfByte_80116940;
    extern uint8_t SfByte_801169F0;
    extern void (*SfWord_80116B04)(void);
    extern char SfData_8013C720[];
    extern char SfData_80115CA0[];
    extern uint16_t SfStreamFlags;
    extern void SysStopXA(void);
    extern void sub_800CA780(int32_t a, int32_t b, void (*callback)(void));
    extern int sprintf(char *buf, const char *fmt, ...);
    extern char *strcpy(char *dst, const char *src);
    extern void SysStreamTextureCacheOverlay(char *name, void (*callback)(uint32_t));
    extern void StallOverlayCallback(uint32_t context);
    extern void StallFadeCallback(void);
    char buf[24];

    SysStatePush(9);
    SfByte_801169F0 = 0;
    SfByte_80116940 = 0;
    SfWord_80116B04 = callback;
    SfHalf_80116978 = 0;
    GameSysSetLetterBoxMode(3);
    sub_800CA780(1, mode, StallFadeCallback);
    SysStopXA();
    SfStreamFlags &= ~1;
    if (overlay) {
        sprintf(buf, SfData_80115CA0, overlay);
        strcpy(SfData_8013C720, buf);
        SysStreamTextureCacheOverlay(buf, StallOverlayCallback);
    } else {
        SfByte_801169F0 = 1;
    }
}
#endif

/* 0x80088290: sub_80088290 (authored name; counterpart unnamed in both MAPs). Point-in-convex-polygon test in the x/z plane: for each edge computes the edge normal and the point offset and returns 0 (clearing the inside flag) when the point lies outside; returns 1 otherwise. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
int32_t sub_80088290(void *point, void *polygon, uint8_t *inside)
{
    typedef struct Vec {
        int32_t vx;
        int32_t vy;
        int32_t vz;
        int32_t pad;
    } Vec;
    typedef struct Poly {
        int32_t count;
        Vec v[1];
    } Poly;
    Vec n;
    Vec r;
    int32_t d[2];
    int32_t i;
    int32_t j;

    *inside = 1;
    for (i = 0; i < ((Poly *)polygon)->count; i++) {
        if (i + 1 == ((Poly *)polygon)->count)
            j = 0;
        else
            j = i + 1;
        n.vx = ((Poly *)polygon)->v[i].vz - ((Poly *)polygon)->v[j].vz;
        n.vz = ((Poly *)polygon)->v[j].vx - ((Poly *)polygon)->v[i].vx;
        r.vx = ((Vec *)point)->vx - ((Poly *)polygon)->v[i].vx;
        r.vz = ((Vec *)point)->vz - ((Poly *)polygon)->v[i].vz;
        d[0] = r.vx * n.vx + r.vz * n.vz;
        if (d[0] > 0) {
            *inside = 0;
            break;
        }
    }
    return 1;
}
#endif

/* 0x8008BF10: sub_8008BF10 (authored name; counterpart unnamed in both MAPs). Removes use-message slot idx from the 6-byte message table SfHalf_80121758 by shifting the later entries down and decrementing the count SfWord_8011683C; counterpart of UnfilteredSyphon's static func_8008A550 (pickup.c). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_8008BF10(int32_t idx)
{
    typedef struct SfUseMsg {
        uint16_t textId;
        int16_t objId;
        int16_t msgId;
    } SfUseMsg;
    extern int32_t SfWord_8011683C;
    extern SfUseMsg SfHalf_80121758[];
    int32_t i;
    int32_t j;

    for (SfWord_8011683C--, j = idx, i = idx + 1; j < SfWord_8011683C; j++, i++) {
        SfHalf_80121758[j].textId = SfHalf_80121758[i].textId;
        SfHalf_80121758[j].msgId = SfHalf_80121758[i].msgId;
        SfHalf_80121758[j].objId = SfHalf_80121758[i].objId;
    }
    SfHalf_80121758[SfWord_8011683C].textId = 0xFFFF;
    SfHalf_80121758[SfWord_8011683C].msgId = -1;
    SfHalf_80121758[SfWord_8011683C].objId = -1;
}
#endif

/* 0x80017698: sub_80017698 (prototype SIPHON.MAP name LevelDoEOL; UnfilteredSyphon level.c; kept under its existing binding name sub_80017698 because overlay sources call it by that name). LevelDoEOL: unless already ending, asks the optional SfLevelEOLCallback (skipped when forced), then sets both end-of-level flags, resets the interface mode, saves the player's health and armour, stops controller vibration, deactivates the joystick menu, marks the EOL fade started and fades out into sub_80017630; returns 1 when started. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t sub_80017698(uint8_t force)
{
    typedef struct SfEolHealth {
        uint8_t pad00[6];
        int16_t armor;
        int16_t health;
    } SfEolHealth;
    typedef struct SfEolObj {
        uint8_t pad00[24];
        SfEolHealth *healthInfo;
    } SfEolObj;
    extern uint8_t (*SfLevelEOLCallback)(void);
    extern uint8_t SfByte_80115CC8;
    extern uint8_t SfByte_80115CC9;
    extern uint8_t SfByte_80116B25;
    extern int32_t SfWord_801169CC;
    extern int32_t SfWord_80116A0C;
    extern SfEolObj *sfEolPlayer __asm__("gObjPlayer");
    extern void sub_80017630(void);
    extern void sub_800CA780(int32_t a, int32_t b, void (*callback)(void));

    if (force || SfLevelEOLCallback == 0 || SfLevelEOLCallback()) {
        if (!SfByte_80115CC9 && !SfByte_80115CC8) {
            SfByte_80115CC8 = 1;
            SfByte_80115CC9 = 1;
            InterfaceSetMode(0);
            SfWord_801169CC = sfEolPlayer->healthInfo->health;
            SfWord_80116A0C = sfEolPlayer->healthInfo->armor;
            EGSDeviceControllerVibrate(2, 0, 0);
            JoystickDeactivateMenu(1);
            SfByte_80116B25 = 1;
            sub_800CA780(1, 4, sub_80017630);
            return 1;
        }
    }
    return 0;
}
#endif

/* 0x80035B24: sub_80035B24 (authored name; counterpart unnamed in both MAPs). Per-tick update of a four-slot input record (28-byte slots at +96): re-tests the pending flag at +368 against the three slot words, clears all slot words and the word at +24 when JoystickIsDirInputDeactivated reports directional input deactivated, and counts the timer at +364 down to zero. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void sub_80035B24(uint8_t *obj)
{
    typedef struct Slot {
        int32_t pad0[2];
        int32_t a;
        int32_t b;
        int32_t c;
        int32_t pad1[2];
    } Slot;
    extern int32_t JoystickIsDirInputDeactivated(void);
    Slot *slots = *(Slot **)(obj + 96);
    
    int32_t i;

    if (obj[368] == 1) {
        obj[368] = 0;
        for (i = 0; i < 4; i++) {
            if (slots[i].a || slots[i].b || slots[i].c) {
                obj[368] = 1;
                break;
            }
        }
    }
    if ((uint8_t)JoystickIsDirInputDeactivated()) {
        for (i = 0; i < 4; i++) {
            slots[i].a = 0;
            slots[i].b = 0;
            slots[i].c = 0;
        }
        *(int32_t *)(obj + 24) = 0;
    }
    if (*(int32_t *)(obj + 364) > 0) {
        *(int32_t *)(obj + 364) -= 1;
    }
}
#endif

/* 0x800DE878: EGSCollideGetTransformedCenterBottom (prototype SIPHON.MAP name; it follows EGSCollideGetUntransformedBox directly in both the prototype and retail). Takes the untransformed collision box, builds the bottom-centre point (x and z midpoints, minimum y) and transforms it by the object's frame matrix into the output vector. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
int32_t EGSCollideGetTransformedCenterBottom(uint8_t *gobj, uint32_t unused, void *out)
{
    int32_t box[8];
    int32_t half[4];
    int32_t center[4];
    uint32_t matrix[8];

    (void)unused;
    EGSCollideGetUntransformedBox((const SfAnim *)gobj, (SfBounds *)box);
    half[0] = (box[4] - box[0] >= 0) ? (box[4] - box[0]) >> 1 : -((box[0] - box[4]) >> 1);
    half[1] = 0;
    half[2] = (box[6] - box[2] >= 0) ? (box[6] - box[2]) >> 1 : -((box[2] - box[6]) >> 1);
    center[0] = box[0] + half[0];
    center[1] = box[1] + half[1];
    center[2] = box[2] + half[2];
    EGSFrameGetMatrix(*(SfAddress *)(gobj + 12), 0, matrix);
    EGSGeometry_TransformPoint((const SfVector3 *)center, (SfMatrix32 *)matrix, (SfVector3 *)out);
    return 0;
}
#endif

/* 0x80019954: sub_80019954 (authored name; counterpart unnamed in both MAPs). Per-camera update: runs sub_80019D60 and sub_80019DBC on the scratchpad stack, the camera's vtable entry +4, sub_80019F24 on the scratchpad stack, vtable entry +8, then sub_80019E18 on the scratchpad stack. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void sub_80019954(SfCamera *camera)
{
    typedef void (*SfCameraFn)(SfCamera *camera);

    SF_SPAD_CALL1(sub_80019D60, camera);
    SF_SPAD_CALL1(sub_80019DBC, camera);
    (*(SfCameraFn *)(*(uint8_t **)((uint8_t *)camera + 8) + 4))(camera);
    SF_SPAD_CALL1(sub_80019F24, camera);
    (*(SfCameraFn *)(*(uint8_t **)((uint8_t *)camera + 8) + 8))(camera);
    SF_SPAD_CALL1(sub_80019E18, camera);
    SF_LOAD_DELAY();
}
#endif

/* 0x8001D29C: SfGameCameraModeConfigure (authored name; counterpart unnamed in both MAPs). Configures camera mode `mode` in the 60-byte mode table SfGameCameraModeTable: stores the kind, the two optional words when non-zero, copies the optional 16-byte position and target records, and stores the option byte. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void SfGameCameraModeConfigure(int32_t mode, int32_t kind, int32_t a2, int32_t a3, void *position, void *target, uint8_t option)
{
    typedef struct { int32_t w[4]; } SfCamModeQuad;
    typedef struct { uint8_t pad0[12]; int32_t kind; int32_t a2; int32_t a3; SfCamModeQuad position; SfCamModeQuad target; uint8_t option; uint8_t pad1[3]; } SfCamModeEntry;
    typedef struct { SfCamModeEntry *modes; } SfCamModeTable; extern SfCamModeTable SfGameCameraModeTable;
    SfGameCameraModeTable.modes[mode].kind = kind;
    if (a2)
        SfGameCameraModeTable.modes[mode].a2 = a2;
    if (a3)
        SfGameCameraModeTable.modes[mode].a3 = a3;
    if (position)
        SfGameCameraModeTable.modes[mode].position = *(SfCamModeQuad *)position;
    if (target)
        SfGameCameraModeTable.modes[mode].target = *(SfCamModeQuad *)target;
    SfGameCameraModeTable.modes[mode].option = option;
}
#endif

/* 0x8002062C: sub_8002062C (authored name; counterpart unnamed in both MAPs). Reads the lead-entry distance (+0x40) selected by the current camera mode's lead index into *out, through the lead and mode tables held in the camera control words at +0x70 and +0x74. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void sub_8002062C(int32_t *out)
{
    typedef struct LeadVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } LeadVec;
    typedef struct LeadMode {
        int32_t lead;
        uint8_t opaque04[56];
    } LeadMode;
    typedef struct LeadEntry {
        LeadVec lead_offset;
        LeadVec watch_offset;
        uint8_t opaque20[16];
        int32_t value30;
        uint8_t opaque34[12];
        int32_t distance;
        uint8_t opaque44[100];
    } LeadEntry;
    LeadEntry *leads = (LeadEntry *)(uintptr_t)*(uint32_t *)&sf_game_camera_control.unknown_70[0];
    LeadMode *modes = (LeadMode *)(uintptr_t)*(uint32_t *)&sf_game_camera_control.unknown_70[4];
    *out = leads[modes[sf_game_camera_control.mode_58].lead].distance;
}
#endif

/* 0x80020684: sub_80020684 (authored name; counterpart unnamed in both MAPs). Sets the lead-entry distance (+0x40) selected by camera mode `mode` to `value` (counterpart of sub_8002062C). Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void sub_80020684(int32_t mode, int32_t value)
{
    typedef struct LeadVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } LeadVec;
    typedef struct LeadMode {
        int32_t lead;
        uint8_t opaque04[56];
    } LeadMode;
    typedef struct LeadEntry {
        LeadVec lead_offset;
        LeadVec watch_offset;
        uint8_t opaque20[16];
        int32_t value30;
        uint8_t opaque34[12];
        int32_t distance;
        uint8_t opaque44[100];
    } LeadEntry;
    LeadEntry *leads = (LeadEntry *)(uintptr_t)*(uint32_t *)&sf_game_camera_control.unknown_70[0];
    LeadMode *modes = (LeadMode *)(uintptr_t)*(uint32_t *)&sf_game_camera_control.unknown_70[4];
    leads[modes[mode].lead].distance = value;
}
#endif

/* 0x800206CC: sub_800206CC (authored name; counterpart unnamed in both MAPs). Sets the lead-entry word at +0x30 selected by camera mode `mode` to `value`. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void sub_800206CC(int32_t mode, int32_t value)
{
    typedef struct LeadVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } LeadVec;
    typedef struct LeadMode {
        int32_t lead;
        uint8_t opaque04[56];
    } LeadMode;
    typedef struct LeadEntry {
        LeadVec lead_offset;
        LeadVec watch_offset;
        uint8_t opaque20[16];
        int32_t value30;
        uint8_t opaque34[12];
        int32_t distance;
        uint8_t opaque44[100];
    } LeadEntry;
    LeadEntry *leads = (LeadEntry *)(uintptr_t)*(uint32_t *)&sf_game_camera_control.unknown_70[0];
    LeadMode *modes = (LeadMode *)(uintptr_t)*(uint32_t *)&sf_game_camera_control.unknown_70[4];
    leads[modes[mode].lead].value30 = value;
}
#endif

/* 0x8002E13C: sub_8002E13C (authored name; counterpart unnamed in both MAPs). Takes an object's frame translation and the third column of its rotation (both with y negated), steps 192 units back along that axis with EGSMathFIXMul, raises the point by 48 and uses it with the object's id to show fire through ParticleFireShow (1024, 1). Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void sub_8002E13C(uint8_t *obj)
{
    typedef struct SfLookVec4 { int32_t vx, vy, vz, pad; } SfLookVec4;
    typedef struct SfLookMat { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfLookMat;
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern void *ParticleFireShow(int16_t id, void *pos, int32_t size, int32_t type);
    SfLookVec4 scaled;
    SfLookVec4 pos;
    SfLookVec4 out;
    SfLookVec4 dir;
    SfLookMat *mat;

    mat = *(SfLookMat **)(*(uint8_t **)(obj + 8) + 12);
    pos.vx = mat->t[0];
    pos.vy = mat->t[1];
    pos.vz = mat->t[2];
    pos.vy = -pos.vy;
    dir.vx = mat->m[0][2];
    dir.vy = mat->m[1][2];
    dir.vz = mat->m[2][2];
    dir.vy = -dir.vy;
    scaled.vx = EGSMathFIXMul(dir.vx, 192);
    scaled.vy = EGSMathFIXMul(dir.vy, 192);
    scaled.vz = EGSMathFIXMul(dir.vz, 192);
    out.vx = pos.vx - scaled.vx;
    out.vy = pos.vy - scaled.vy;
    out.vz = pos.vz - scaled.vz;
    out.vy -= 48;
    ParticleFireShow(*(int16_t *)(obj + 2), &out, 1024, 1);
}
#endif

/* 0x80040FDC: sub_80040FDC (authored name; counterpart unnamed in both MAPs). Initialises `count` 24-byte flat line primitives: builds each with EGSDisplayBuildLineF in the colour tagged 0x40, sets or clears the semi-transparency bit from `semi`, and adds primitives whose tag word is still zero to the interface window's display list; returns the array. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
uint8_t *sub_80040FDC(uint8_t *lines, int32_t count, uint32_t color, int32_t semi)
{
    typedef struct SfLineSlot { uint32_t tag; uint8_t pad4[11]; uint8_t flags; uint8_t pad16[8]; } SfLineSlot;
    extern int32_t EGSDisplayBuildLineF(uint32_t a1, int32_t a2, int32_t a3, int32_t a4);
    extern void *gInterfaceWindow;
    SfLineSlot *line;
    int32_t i;

    line = (SfLineSlot *)lines;
    color = (color & 0xFFFFFF) | 0x40000000;
    for (i = 0; i < count; i++, line++) {
        EGSDisplayBuildLineF((uint32_t)line, color, 0x4000400, 0x4000400);
        if (semi)
            line->flags |= 2;
        else
            line->flags &= ~2;
        if (line->tag == 0)
            EGSDisplayAddPoly((SfDisplayView *)gInterfaceWindow, (uint32_t *)line);
    }
    return lines;
}
#endif

/* 0x80020990: SfGameCameraModeRequest (authored name; counterpart unnamed in both MAPs). Requests camera mode `mode`: when enabled it asks sub_80020A8C, otherwise sub_80020B70; on success while still disabled it walks the request list at SfData_80119398 and sets *enabled when an entry for `mode` exists. Returns 1 on success, 0 otherwise. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
int32_t SfGameCameraModeRequest(uint8_t *enabled, int32_t mode, SfVector3 *position, int32_t extra)
{
    extern uint8_t sub_80020A8C(int32_t mode, SfVector3 *position, int32_t extra);
    extern uint8_t sub_80020B70(int32_t mode, SfVector3 *position, int32_t extra);
    extern int32_t **SfCameraRequestList[] __asm__("SfData_80119398");
    int32_t **node;

    if ((*enabled && sub_80020A8C(mode, position, extra)) || (!*enabled && sub_80020B70(mode, position, extra))) {
        if (!*enabled) {
            for (node = SfCameraRequestList[0]; node != 0; node = (int32_t **)node[2]) {
                if (**node == mode) {
                    *enabled = 1;
                    break;
                }
            }
        }
        return 1;
    }
    return 0;
}
#endif

/* 0x8003D000: InterfaceAddNPC (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Records an NPC's object index in the radar slot table by the NPC's radar slot byte, then for each of the two level-specific NPCs whose id matches and whose marker text is set adds a 60-tick text marker and calls the optional level-specific add callback. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void InterfaceAddNPC(int32_t index)
{
    extern char *gLevelSpecificNpcName; extern char *gLevelSpecificNpc2Name; extern int16_t gLevelSpecificNpcID; extern int16_t gLevelSpecificNpcID2; extern int16_t SfRadarNpcIds[]; extern void (*SfInterfaceAddLevelSpecificNPCCallback)(int16_t id); extern uint16_t TextAddMarker(uint16_t marker, char *str, int32_t ticks, void *sprites);
    uint8_t *npc;

    npc = *(uint8_t **)((uint8_t *)(uintptr_t)SF_CAS_OBJECT_STATE(index) + 28);
    SfRadarNpcIds[(int8_t)npc[77]] = index;
    if (gLevelSpecificNpcName != 0 && index == gLevelSpecificNpcID) {
        TextAddMarker(index, gLevelSpecificNpcName, 60, 0);
        if (SfInterfaceAddLevelSpecificNPCCallback != 0)
            SfInterfaceAddLevelSpecificNPCCallback((int16_t)index);
    }
    if (gLevelSpecificNpc2Name != 0 && index == gLevelSpecificNpcID2) {
        TextAddMarker(index, gLevelSpecificNpc2Name, 60, 0);
        if (SfInterfaceAddLevelSpecificNPCCallback != 0)
            SfInterfaceAddLevelSpecificNPCCallback((int16_t)index);
    }
}
#endif

/* 0x80085D04: TextStatusMessage (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Adds a status-window string (window 6) and, when it was added, sets its expiry to `ticks` from now or, for 0, to 24 ticks plus two per character; multi-line strings have their glyphs raised by eight per extra line. Returns the string id or 0xFFFF. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint16_t TextStatusMessage(char *msg, int32_t ticks)
{
    typedef struct SfStatusGlyph { uint8_t pad0[6]; uint16_t y; uint8_t pad8[36]; } SfStatusGlyph;
    typedef struct SfStatusText { SfStatusGlyph *glyphs; uint8_t pad4[4]; uint32_t end_tick; uint16_t length; uint8_t pad14[5]; uint8_t lines; } SfStatusText; extern uint16_t TextAddString(uint8_t window, char *text, int32_t time, int32_t flags); extern SfAddress SfTextLookupStringHandle(uint16_t handle); extern uint32_t gSystemTick;
    SfStatusText *text;
    uint16_t id;
    uint32_t tick;
    uint32_t lines;
    int32_t offset;
    int32_t i;

    id = TextAddString(6, msg, -1, 0);
    if (id != 0xFFFF) {
        text = (SfStatusText *)(uintptr_t)SfTextLookupStringHandle(id);
        if (ticks != 0)
            text->end_tick = gSystemTick + ticks;
        else
        {
            tick = gSystemTick + 24;
            text->end_tick = tick + (text->length << 1);
        }
        lines = text->lines;
        if (lines >= 2) {
            offset = (lines - 1) * 8;
            for (i = 0; i < text->length; i++)
                text->glyphs[i].y -= offset;
        }
    }
    return id;
}
#endif

/* 0x8003BD80: sub_8003BD80 (authored name; counterpart unnamed in both MAPs). Cycles the six radar NPC arrow primitives on gSystemTick modulo 6: adds the current slot's arrow to the interface window when its radar word is at least 3686 and it is not yet listed, and deletes listed arrows other than the current and previous slots. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void sub_8003BD80(void)
{
    extern uint32_t gSystemTick; extern void *gInterfaceWindow; extern int32_t SfRadarNpcWords[]; extern uint32_t SfRadarNpcArrowPolys[6][12]; extern int32_t EGSDisplayDeletePoly(SfDisplayView *view, uint32_t *poly);
    uint32_t *poly;
    int32_t slot;
    int32_t prev;
    int32_t i;

    slot = gSystemTick % 6;
    prev = 5;
    if (slot != 0)
        prev = slot - 1;
    for (i = 0, poly = SfRadarNpcArrowPolys[0]; i < 6; poly += 12, i++) {
        if (slot == i && SfRadarNpcWords[i] >= 3686) {
            if (poly[0] == 0)
                EGSDisplayAddPoly((SfDisplayView *)gInterfaceWindow, poly);
        } else if (i != prev && poly[0] != 0) {
            EGSDisplayDeletePoly((SfDisplayView *)gInterfaceWindow, poly);
        }
    }
}
#endif

/* 0x800E154C: sub_800E154C (authored name; counterpart unnamed in both MAPs). Splits a 3-vector into its component along a unit vector (the FIX dot product times the unit vector, via sfVectorDotFIX and EGSMathFIXMul) and the remaining component across it; returns 0. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
int32_t sub_800E154C(int32_t *vector, SfFixVector3 *unit, SfFixVector3 *along, SfFixVector3 *across)
{
    int32_t dot;

    sfVectorDotFIX(vector, &unit->x, &dot);
    along->x = EGSMathFIXMul(unit->x, dot);
    along->y = EGSMathFIXMul(unit->y, dot);
    along->z = EGSMathFIXMul(unit->z, dot);
    across->x = vector[0] - along->x;
    across->y = vector[1] - along->y;
    across->z = vector[2] - along->z;
    return 0;
}
#endif

/* 0x80017ED8: sub_80017ED8 (prototype and demo SIPHON.MAP name LevelObjectiveAdd; already bound under this name for its callers). Adds objective `objective` to the NPC objective state: when its bit is not yet set in words 6 and 7 it sets both and, at most once per gExeTick, plays the optional quip (clearing any pending Mei-Xing contact message first) or queues the delayed contact or objective message timer. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_80017ED8(int32_t objective, int32_t quipFrom)
{
    extern uint32_t *SfNpcObjectiveState;
    extern uint32_t mLastTickAddedObjectives;
    extern uint32_t gExeTick;
    extern uint8_t gAddingObjectiveViaQuip;
    extern uint8_t gPlayerRadioFlag;
    extern void LevelRemoveContactMeiXingMsgForAddingObjectiveMsg(int32_t unused);
    extern uint16_t ObjectDoQuip(int32_t id);
    extern void SysExeTickQueueTimer(void *callback, int32_t ticks, int32_t data);
    extern void SfLevelContactDelayedCallback(int32_t argument);
    extern void iLevelAddingObjectiveMsgDelayed(int32_t argument);
    uint32_t *state = SfNpcObjectiveState;
    uint32_t bit;
    uint16_t quip;

    if (state != 0) {
        bit = 1 << objective;
        if (!(state[6] & bit)) {
            state[6] |= bit;
            state[7] |= bit;
            if (mLastTickAddedObjectives != gExeTick) {
                if (gAddingObjectiveViaQuip)
                    LevelRemoveContactMeiXingMsgForAddingObjectiveMsg(0);
                gAddingObjectiveViaQuip = 0;
                if ((int16_t)quipFrom != -1)
                    quip = ObjectDoQuip((int16_t)quipFrom);
                else
                    quip = 0xFFFF;
                if (quip != 0xFFFF) {
                    gAddingObjectiveViaQuip = 1;
                } else if (gPlayerRadioFlag) {
                    gAddingObjectiveViaQuip = 1;
                    SysExeTickQueueTimer(SfLevelContactDelayedCallback, 1, 0);
                } else {
                    SysExeTickQueueTimer(iLevelAddingObjectiveMsgDelayed, 1, 0);
                }
                mLastTickAddedObjectives = gExeTick;
            }
        }
    }
}
#endif

/* 0x80019E18: sub_80019E18 (authored name; counterpart unnamed in both MAPs). Updates a camera frame tracker: copies the frame translation (y negated) into the tracked position, derives pitch and yaw from the frame's local Z axis and, when the local Y axis points down, flips both by half a turn before updating the tracked angles. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void sub_80019E18(void *object)
{
    typedef struct SfFrameTrackerView {
        uint8_t unknown_00[12];
        int32_t *frame_0c;
        SfPositionState position_10;
        SfPositionState angles_40;
        SfOffset4 forward_70;
    } SfFrameTrackerView;
    SfFrameTrackerView *tracker = object;
    SfOffset4 position;
    SfOffset4 angles;
    SfOffset4 up;

    position.word[0] = tracker->frame_0c[5];
    position.word[1] = tracker->frame_0c[6];
    position.word[2] = tracker->frame_0c[7];
    position.word[1] = -position.word[1];
    sub_80019A3C(&tracker->position_10, &position, 1);
    EGSFrameGetLocalZ((SfMatrix32 *)tracker->frame_0c, 0, (SfVector3 *)&tracker->forward_70);
    EGSGeometryFIX_VectorGetAngleFromXZPlane(&tracker->forward_70, &angles.word[0]);
    EGSGeometry_VectorGetXZAngleFromZAxis(&tracker->forward_70, &angles.word[1]);
    angles.word[2] = 0;
    EGSFrameGetLocalY((SfMatrix32 *)tracker->frame_0c, 0, (SfVector3 *)&up);
    if ((int32_t)up.word[1] < 0) {
        if ((int32_t)angles.word[0] >= 0)
            angles.word[0] = 2048 - angles.word[0];
        else
            angles.word[0] = -2048 - angles.word[0];
        if ((int32_t)angles.word[1] >= 0)
            angles.word[1] -= 2048;
        else
            angles.word[1] += 2048;
    }
    sub_80019A3C(&tracker->angles_40, &angles, 1);
}
#endif

/* 0x8008CB5C: sub_8008CB5C (prototype and demo SIPHON.MAP name PickUpInventory (0x118 after UseObject in every build); already bound under this name for its callers). Takes an inventory pickup once: marks the object's taken bit (0x20), runs UseObject and, for a model with detail whose animation has detail flag 8 in state 11, removes its damage display and shows its detail definition. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_8008CB5C(int16_t id)
{
    typedef struct SfPuObject {
        uint8_t flags_00;
        uint8_t pad01;
        int16_t id_02;
        uint8_t pad04[4];
        SfAnimDetail *anim_08;
        uint8_t pad0c[22];
        uint8_t state_22;
    } SfPuObject;
    typedef struct SfPuRecord {
        int32_t definition_00;
        uint8_t pad04[48];
        SfPuObject *object_34;
        uint8_t pad38[20];
    } SfPuRecord;
    typedef struct SfPuModel {
        int32_t pad00;
        uint8_t *detail_04;
        uint8_t pad08[12];
    } SfPuModel;
    extern SfPuRecord *gameObjectsInfoWords;
    extern SfPuModel *gameObjectsModelInfoWords;
    extern void UseObject(int16_t id);
    extern void EGSDisplayRemoveDamage(void *object);
    SfPuObject *object = gameObjectsInfoWords[id].object_34;

    if (!(object->flags_00 & 0x20)) {
        object->flags_00 |= 0x20;
        UseObject(id);
        if (*gameObjectsModelInfoWords[gameObjectsInfoWords[object->id_02].definition_00].detail_04 != 0
            && (((uint8_t *)object->anim_08)[10] & 8) && object->state_22 == 11) {
            EGSDisplayRemoveDamage(object);
            EGSAnimShowDetailDef(object->anim_08);
        }
    }
}
#endif

/* 0x8001D494: sub_8001D494 (prototype and demo SIPHON.MAP name GameCameraSetModeDeath (directly before GameCameraResetModeToDefault); already bound under this name for its callers). Selects the death camera mode (12) through GameCameraSetMode, passing the caller's arguments through with `enabled` and `option` as the trailing bytes. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_8001D494(uint8_t enabled, int32_t kind, int32_t a2, int32_t a3, SfVector3 *position, int32_t a5, int32_t extra, uint8_t option)
{
    extern void GameCameraSetMode(int32_t mode, int32_t kind, int32_t a2, int32_t a3, SfVector3 *position, int32_t a5, int32_t extra, uint8_t enabled, uint8_t option);

    GameCameraSetMode(12, kind, a2, a3, position, a5, extra, enabled, option);
}
#endif

/* 0x8001D4DC: GameCameraResetModeToDefault (prototype and demo SIPHON.MAP name, directly after GameCameraSetModeDeath). Disables camera modes 1-12 with `option`, flushes the camera request list SfData_80119398, enables mode 0, clears SfGameCameraAction and sets the byte flag SfByte_80119218. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void GameCameraResetModeToDefault(uint8_t option)
{
    extern void GameCameraSetMode(int32_t mode, int32_t kind, int32_t a2, int32_t a3, SfVector3 *position, int32_t a5, int32_t extra, uint8_t enabled, uint8_t option);
    extern int32_t SfGameCameraAction;
    extern uint8_t SfByte_80119218;
    extern uint32_t SfData_80119398[];
    int32_t mode;

    for (mode = 1; mode < 13; mode++) {
        GameCameraSetMode(mode, 0, 0, 0, 0, 0, 0, 0, option);
    }
    EGSListFlush(SfData_80119398);
    GameCameraSetMode(0, 0, 0, 0, 0, 0, 0, 1, option);
    SfGameCameraAction = 0;
    SfByte_80119218 = 1;
}
#endif

/* 0x800287AC: sub_800287AC (authored name; counterpart is an unnamed static CAS helper in the prototype). Selects the CAS sequence for a request: among the set's sequences whose sub-index bit is enabled in the runtime CAS mask, whose action matches the request (or is unrestricted) and which are not empty placeholders, returns the sub-index of the lowest priority value (later entries win ties), or 0 when none qualifies. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t sub_800287AC(uint8_t *runtime, uint8_t *set, uint8_t *request)
{
    typedef struct SfCasSequence {
        int16_t action_00;
        int16_t sub_02;
        uint8_t pad04[2];
        uint8_t actions_06[3];
        uint8_t pad09[3];
        uint8_t prio_0c;
        uint8_t byte_0d;
        uint8_t byte_0e;
        uint8_t next_0f;
        void *on_start_10;
        uint8_t start_msg_14;
        uint8_t pad15[3];
    } SfCasSequence;
    typedef struct SfCasRuntime {
        uint8_t pad00[16];
        uint32_t *cas_10;
    } SfCasRuntime;
    typedef struct SfCasSet {
        uint8_t pad00[24];
        SfCasSequence *sequences_18;
        uint8_t pad1c[14];
        int16_t count_2a;
    } SfCasSet;
    uint8_t best = 0xFF;
    int32_t found = -1;
    int32_t count = ((SfCasSet *)set)->count_2a;
    int32_t i;

    for (i = 0; i < count; i++) {
        SfCasSequence *seq = &((SfCasSet *)set)->sequences_18[i];

        if ((*((SfCasRuntime *)runtime)->cas_10 & (1 << seq->sub_02)) && seq->prio_0c <= best
            && (seq->action_00 < 0 || seq->action_00 == 0 || seq->action_00 == request[1])
            && !(seq->actions_06[0] == 0xFF && seq->actions_06[1] == 0xFF && seq->actions_06[2] == 0xFF
                 && seq->byte_0d == 0 && seq->byte_0e == 0 && seq->next_0f == 0
                 && seq->on_start_10 == 0 && seq->start_msg_14 == 0)) {
            best = seq->prio_0c;
            found = seq->sub_02;
        }
    }
    return found == -1 ? 0 : found;
}
#endif

/* 0x80056588: NPCInit (prototype and demo SIPHON.MAP name). Resets the NPC subsystem state: clears the six NPC list slots and their flags, resets the strafe, generator, pop-removal and shoot trackers, live counts, line-of-sight override and visibility distance, sets the alert generation delay to 140, clears the last-played index of every NPC XA table entry and sets the XA spacing to 2048. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCInit(void)
{
    typedef struct SfNpcXAEntry {
        int16_t *tracks_00;
        int16_t count_04;
        int16_t last_06;
    } SfNpcXAEntry;
    extern int32_t npcList[];
    extern uint8_t SfBytes_8011678C[];
    extern int16_t SfNpcStrafeGobjId;
    extern int16_t SfInt16_801167A0;
    extern int16_t SfNpcGenLastId;
    extern int16_t SfHalf_801168C4;
    extern int16_t SfHalf_801167B0;
    extern int16_t SfHalf_801167B4;
    extern int16_t NPCPopRemoveID;
    extern int16_t SfHalf_80116B44;
    extern int16_t SfHalf_80116914;
    extern uint8_t SfByte_80116988;
    extern int32_t SfWord_801168CC;
    extern uint8_t gNPCLevelAlertFlag;
    extern int32_t SfNpcGenLastTick;
    extern uint8_t SfNpcLiveCountSide0;
    extern uint8_t SfNpcLiveCountSide1;
    extern uint8_t SfByte_80116976;
    extern uint8_t SfByte_801167C0;
    extern uint8_t SfByte_801167C4;
    extern int16_t SfHalf_801169BA;
    extern int32_t SfWord_80116794;
    extern int32_t mLosOverride[];
    extern int32_t npcVisibilityDistance;
    extern uint8_t SfByte_8011691C;
    extern uint8_t SfByte_80116961;
    extern uint8_t NPCEndActivationFlag;
    extern int16_t SfHalf_80116A92;
    extern uint8_t direction;
    extern int16_t SfHalf_80116A06;
    extern int16_t SfNpcShootIndex;
    extern uint8_t SfByte_801167C8;
    extern uint8_t NPCLevelAlertGenDelay;
    extern SfNpcXAEntry SfNpcXATable[12][6];
    extern int16_t SfInt16_80116A22;
    extern int16_t SfHalf_80116ACC;
    int32_t i;
    int32_t j;

    for (i = 0; i < 6; i++) {
        npcList[i] = -1;
        SfBytes_8011678C[i] = 0;
    }
    SfByte_80116988 = 0;
    SfWord_801168CC = 0;
    gNPCLevelAlertFlag = 0;
    SfNpcStrafeGobjId = -1;
    SfInt16_801167A0 = -1;
    SfNpcGenLastId = -1;
    SfNpcGenLastTick = -40;
    SfHalf_801168C4 = -1;
    SfHalf_801167B0 = -1;
    SfHalf_801167B4 = -1;
    NPCPopRemoveID = -1;
    SfHalf_80116B44 = -1;
    SfHalf_80116914 = -1;
    SfNpcLiveCountSide0 = 0;
    SfNpcLiveCountSide1 = 0;
    SfByte_80116976 = 0;
    SfByte_801167C0 = 0;
    SfByte_801167C4 = 0;
    SfHalf_801169BA = 0;
    SfWord_80116794 = 0;
    mLosOverride[3] = 0;
    npcVisibilityDistance = 0;
    SfByte_8011691C = 0;
    SfByte_80116961 = 0;
    NPCEndActivationFlag = 0;
    SfHalf_80116A92 = 0;
    direction = 0;
    SfHalf_80116A06 = 0;
    SfNpcShootIndex = 0;
    SfByte_801167C8 = 0;
    NPCLevelAlertGenDelay = 140;
    for (j = 0; j < 12; j++) {
        for (i = 5; i >= 0; i--)
            SfNpcXATable[j][i].last_06 = 0;
    }
    SfInt16_80116A22 = 2048;
    SfHalf_80116ACC = -1;
}
#endif

/* 0x80019768: SfCameraAccessInfo (authored name; already bound under this name for its callers). Reads or writes one camera info field by access kind through sub_8001987C (word fields) and sub_800198CC (vector fields); kinds 4-6 apply only when the info matches the current record and kind 8 only when it does not. Returns 1 on success, 0 when the info is empty (for kinds other than 0) or the kind is unsupported. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
int32_t SfCameraAccessInfo(int32_t frame, uint8_t *info, int32_t access, uint8_t *current)
{
    extern int32_t sub_8001987C(int32_t mode, int32_t *value, uint8_t flag, int32_t *save);
    extern int32_t sub_800198CC(int32_t mode, uint8_t *vector, int32_t flag, uint8_t *record);
    int32_t *value = (int32_t *)info;
    int32_t *save = (int32_t *)current;
    int32_t ok = 1;

    if (*value != 0 || access == 0) {
        switch (access) {
        case 0:
            sub_8001987C(frame, value, 0, save);
            break;
        case 1:
            sub_800198CC(frame, (uint8_t *)(value + 1), 0, (uint8_t *)save);
            break;
        case 2:
            sub_800198CC(frame, (uint8_t *)(value + 5), 0, (uint8_t *)save);
            break;
        case 3:
            sub_800198CC(frame, (uint8_t *)(value + 9), 0, (uint8_t *)save);
            break;
        case 7:
            sub_800198CC(frame, (uint8_t *)(value + 25), 0, (uint8_t *)save);
            break;
        case 9:
            sub_8001987C(frame, value + 33, 1, save);
            break;
        default:
            if (*value == *save) {
                switch (access) {
                case 4:
                    sub_800198CC(frame, (uint8_t *)(value + 13), 0, (uint8_t *)save);
                    break;
                case 5:
                    sub_800198CC(frame, (uint8_t *)(value + 17), 0, (uint8_t *)save);
                    break;
                case 6:
                    sub_800198CC(frame, (uint8_t *)(value + 21), 0, (uint8_t *)save);
                    break;
                default:
                    ok = 0;
                    break;
                }
            } else if (access == 8) {
                sub_800198CC(frame, (uint8_t *)(value + 29), 0, (uint8_t *)save);
            } else {
                ok = 0;
            }
            break;
        }
    } else {
        ok = 0;
    }
    return ok;
}
#endif

/* 0x8002E230: sub_8002E230 (authored name; already bound under this name for its callers). Shows fire once (flag bit 1): derives the same y-inverted, offset frame point as sub_8002E13C, calls ParticleFireShow with the object's id (1024, 0), then refreshes the object through sub_8002AF78. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void sub_8002E230(uint8_t *obj)
{
    typedef struct SfLookVec4 { int32_t vx, vy, vz, pad; } SfLookVec4;
    typedef struct SfLookMat { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfLookMat;
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern void *ParticleFireShow(int16_t id, void *pos, int32_t size, int32_t type);
    extern void sub_8002AF78(uint8_t *obj);
    SfLookVec4 scaled;
    SfLookVec4 pos;
    SfLookVec4 out;
    SfLookVec4 dir;
    SfLookMat *mat;

    if (!(obj[0] & 2)) {
        mat = *(SfLookMat **)(*(uint8_t **)(obj + 8) + 12);
        obj[0] |= 2;
        pos.vx = mat->t[0];
        pos.vy = mat->t[1];
        pos.vz = mat->t[2];
        pos.vy = -pos.vy;
        dir.vx = mat->m[0][2];
        dir.vy = mat->m[1][2];
        dir.vz = mat->m[2][2];
        dir.vy = -dir.vy;
        scaled.vx = EGSMathFIXMul(dir.vx, 192);
        scaled.vy = EGSMathFIXMul(dir.vy, 192);
        scaled.vz = EGSMathFIXMul(dir.vz, 192);
        out.vx = pos.vx - scaled.vx;
        out.vy = pos.vy - scaled.vy;
        out.vz = pos.vz - scaled.vz;
        out.vy -= 48;
        ParticleFireShow(*(int16_t *)(obj + 2), &out, 1024, 0);
        sub_8002AF78(obj);
    }
}
#endif

/* 0x8006C328: sub_8006C328 (authored name; already bound under this name for its callers). Selects a sector window for one of twelve XA stream states and, when an XA stream is playing (PlayingXA) with its current sector inside that window, stops it through SysStopXA. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void sub_8006C328(uint32_t index)
{
    typedef struct SfXaState { int32_t request; int32_t word4; int16_t sector; } SfXaState;
    extern int32_t SfWord_80128DA0;
    extern int32_t PlayingXA(void);
    extern void SysStopXA(void);
    int32_t lo = 0;
    int32_t hi = 0;
    SfXaState *xa = (SfXaState *)&SfWord_80128DA0;

    switch (index) {
    case 0:
    case 1:
        lo = 386;
        hi = 475;
        break;
    case 2:
        lo = 316;
        hi = 381;
        break;
    case 3:
        lo = 206;
        hi = 217;
        break;
    case 4:
        lo = 277;
        hi = 296;
        break;
    case 5:
        lo = 244;
        hi = 276;
        break;
    case 6:
        lo = 137;
        hi = 149;
        break;
    case 7:
        lo = 234;
        hi = 243;
        break;
    case 8:
        lo = 218;
        hi = 233;
        break;
    case 9:
        lo = 297;
        hi = 315;
        break;
    case 10:
        lo = 482;
        hi = 495;
        break;
    case 11:
        lo = 476;
        hi = 481;
        break;
    }
    if (PlayingXA() && xa->sector >= lo && xa->sector <= hi)
        SysStopXA();
}
#endif

/* 0x80091AEC: sub_80091AEC (prototype SIPHON.MAP name ObjectBombDamagedCallback; kept as sub_80091AEC because the PARK2 overlay binding declares a different return type). Bomb damaged callback: on the first hit of a model-type-46 bomb object it sets the bomb flag and plays XA 106 through SysPlayXA. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_80091AEC(int16_t id)
{
    typedef struct SfQrObject {
        uint8_t flags_00;
        uint8_t flags_01;
    } SfQrObject;
    typedef struct SfQrRecord {
        int32_t definition_00;
        uint8_t pad04[48];
        SfQrObject *object_34;
        uint8_t pad38[20];
    } SfQrRecord;
    typedef struct SfQrModel {
        int16_t type_00;
        uint8_t pad02[18];
    } SfQrModel;
    extern SfQrRecord *gameObjectsInfoWords;
    extern SfQrModel *gameObjectsModelInfoWords;
    extern uint8_t SfByte_80116844;
    extern void SysPlayXA(int32_t track, void *entity, int32_t force);

    if (!SfByte_80116844 && !(gameObjectsInfoWords[id].object_34->flags_01 & 0x80) && id != 666
        && gameObjectsModelInfoWords[gameObjectsInfoWords[id].definition_00].type_00 == 46) {
        SfByte_80116844 = 1;
        SysPlayXA(106, 0, 1);
    }
}
#endif

/* 0x80091B9C: sub_80091B9C (prototype SIPHON.MAP name ObjectBombDeath; already bound under this name for its callers). Bomb death: latches the death XA once, marks the bomb as detonated, posts the level failure through sub_80017970 once, then kills everyone around the player through DamageKillAllPeople (message 18). DamageKillAllPeople (retail 0x8006A398) is the prototype and demo SIPHON.MAP name of the call target: the prototype ObjectBombDeath makes the same call with 0x12, and the routine follows a DamageDestroyImmediately-sized span as in both MAPs. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_80091B9C(int32_t reason, int32_t xa, int32_t secondary, int32_t id)
{
    extern uint8_t SfByte_80116848;
    extern uint8_t SfByte_80116960;
    extern int32_t SfWord_80116B4C;
    extern uint8_t SfByte_80116B24;
    extern int32_t gPlayerOffset;
    extern void sub_80017970(int16_t objective, int32_t message, int32_t mode);
    extern void DamageKillAllPeople(int32_t object, int32_t message);

    if (!SfByte_80116848) {
        SfWord_80116B4C = xa;
        SfByte_80116848 = 1;
        xa = -1;
    } else {
        xa = -1;
    }
    SfByte_80116960 = 1;
    if (!SfByte_80116B24) {
        SfByte_80116B24 = 1;
        sub_80017970((int16_t)reason, xa, (uint8_t)secondary);
    }
    DamageKillAllPeople(gPlayerOffset, 18);
}
#endif

/* 0x8006C874: sub_8006C874 (demo SIPHON.MAP name iSndGetLevelQuip at the aligned position (not in the prototype MAP); kept as sub_8006C874 because existing callers bind it under this name). Returns the XA quip track for a level-relative track number: picks one of ten per-level-group int16 track tables by gSysInfo and returns entry track-1, or 177 when the level has no table. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
int32_t sub_8006C874(int32_t song, int32_t track)
{
    extern int16_t gSysInfo;
    extern int16_t SfQuipTrack_8010CE90[];
    extern int16_t SfQuipTrack_8010CEDC[];
    extern int16_t SfQuipTrack_8010CF10[];
    extern int16_t SfQuipTrack_8010CF3C[];
    extern int16_t SfQuipTrack_8010CF60[];
    extern int16_t SfQuipTrack_8010CF6C[];
    extern int16_t SfQuipTrack_8010CF7C[];
    extern int16_t SfQuipTrack_8010CF90[];
    extern int16_t SfQuipTrack_8010CF98[];
    extern int16_t SfQuipTrack_8010CFB0[];

    switch (gSysInfo) {
    case 0: case 1: case 2:
        return SfQuipTrack_8010CE90[track - 1];
    case 3: case 4:
        return SfQuipTrack_8010CEDC[track - 1];
    case 5: case 6:
        return SfQuipTrack_8010CF10[track - 1];
    case 7: case 8: case 9: case 10:
        return SfQuipTrack_8010CF3C[track - 1];
    case 11: case 12:
        return SfQuipTrack_8010CF60[track - 1];
    case 13:
        return SfQuipTrack_8010CF6C[track - 1];
    case 14: case 15:
        return SfQuipTrack_8010CF7C[track - 1];
    case 16:
        return SfQuipTrack_8010CF90[track - 1];
    case 17: case 18:
        return SfQuipTrack_8010CF98[track - 1];
    case 19:
        return SfQuipTrack_8010CFB0[track - 1];
    }
    return 177;
}
#endif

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

/* 0x800CDBC8: sub_800CDBC8 (authored name; already bound under this name for its callers). Depth-fogs a primitive colour: when gFogFlag is set and the depth lies past the near fog distance from gTerrainFog, scales the RGB bytes at +20..+22 by the remaining distance to the far fog plane (clearing them at or beyond it). Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void sub_800CDBC8(uint8_t *prim, int32_t depth)
{
    extern int32_t gFogFlag;
    int32_t fogNear = gTerrainFog & 0xFFFF;
    int32_t shift = (gTerrainFog >> 16) - 1;
    int32_t fogFar = fogNear + ((0x1000 - fogNear) >> shift);
    int32_t range = fogFar - fogNear;
    int32_t r, g, b;
    int32_t dist;

    if (gFogFlag != 0 && fogNear < depth) {
        dist = fogFar - depth;
        if (depth >= fogFar) {
            prim[20] = prim[21] = prim[22] = 0;
        } else {
            r = prim[20] * dist / range;
            g = prim[21] * dist / range;
            b = prim[22] * dist / range;
            prim[20] = r;
            prim[21] = g;
            prim[22] = b;
        }
    }
}
#endif

/* 0x80030DA8: sub_80030DA8 (authored name; counterpart unnamed in both MAPs). Updates a linked object's range level: takes the cached range when either side is the player's type-2 object, otherwise the fuzzy XZ distance from the object to the linked object's frame position (Y negated) through EGSGeometry_GetFuzzyXZDistancePoint2Point, and stores (reference - distance) >> 5. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void sub_80030DA8(uint8_t *objPtr)
{
    typedef struct { uint8_t pad[20]; int32_t vx, vy, vz; } SfRangeFrame;
    typedef struct { uint8_t pad[12]; SfRangeFrame *frame; } SfRangeAnim;
    typedef struct { uint8_t pad[44]; int16_t range; } SfRangeInfo;
    typedef struct { int16_t index; uint8_t pad[46]; int16_t *base; int16_t level; } SfRangeLink;
    typedef struct { uint8_t pad0[2]; int16_t id; uint8_t pad4[4]; SfRangeAnim *anim; void *move; uint8_t pad16[4]; SfRangeLink *link; uint8_t pad24[4]; SfRangeInfo *info; uint8_t pad32[2]; uint8_t type; } SfRangeObj;
    SfRangeObj *obj = (SfRangeObj *)objPtr;
    extern void EGSGeometry_GetFuzzyXZDistancePoint2Point(void *a, void *b, int32_t *distance);
    SfRangeLink *link = obj->link;
    SfRangeObj *other = (SfRangeObj *)SF_CAS_OBJECT_STATE(link->index);
    int32_t pos[3];
    int32_t dist;

    if (obj->type == 2 && other->id == gPlayerOffset) {
        dist = obj->info->range;
    } else if (other->type == 2 && obj->id == gPlayerOffset) {
        dist = other->info->range;
    } else {
        pos[0] = other->anim->frame->vx;
        pos[1] = other->anim->frame->vy;
        pos[2] = other->anim->frame->vz;
        pos[1] = -pos[1];
        EGSGeometry_GetFuzzyXZDistancePoint2Point(obj->move, pos, &dist);
    }
    link->level = (*link->base - dist) >> 5;
}
#endif

/* 0x80035C04: sub_80035C04 (authored name; counterpart is an unnamed static joystick helper in the prototype (UnfilteredSyphon joystick.c func_80036848)). Reloads the four joystick direction slots from the default set selected by the camera mode (GameCameraGetMode): each slot's two words are refreshed from the defaults unless bit 5 of the word is set. The bit test is the prototype's JoyTestBit inline, written as a statement-expression macro. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_80035C04(uint8_t *joyPtr)
{
    typedef struct { int32_t keep0; int32_t keep1; int32_t pad08[4]; int32_t type; } SfJoyDirSlot;
    typedef struct { int32_t value0; int32_t value1; } SfJoyDirDefault;
    typedef struct { uint8_t pad00[24]; int32_t altSet; uint8_t pad1c[68]; SfJoyDirSlot *dirs; uint8_t pad64[240]; SfJoyDirDefault *defaults; } SfJoyDirOwner;
    SfJoyDirOwner *joy = (SfJoyDirOwner *)joyPtr;
#define JoyTestBit(bitsArg, nArg) ({ \
        uint8_t *bits_ = (bitsArg); \
        int32_t n_ = (nArg); \
        uint32_t misalign_ = (uint32_t)bits_ & 3; \
        int32_t word_; \
        int32_t bit_; \
        if (misalign_ != 0) { \
            n_ += misalign_ * 8; \
            bits_ = (uint8_t *)((uint32_t)bits_ & ~3); \
        } \
        word_ = n_ >> 5; \
        bit_ = 1 << (n_ & 0x1F); \
        (((uint32_t *)bits_)[word_] & bit_) != 0; \
    })
    SfJoyDirSlot *dirs = joy->dirs;
    SfJoyDirDefault *defaults;
    SfJoyDirDefault *def;
    int32_t set;
    int32_t i;

    switch (GameCameraGetMode()) {
    case 6:
    case 7:
    case 8:
    case 9:
        set = 4;
        break;
    case 2:
        set = 3;
        break;
    case 1:
    case 4:
        set = 2;
        break;
    default:
        set = joy->altSet != 0;
        break;
    }
    defaults = joy->defaults + set * 4;
    for (i = 0; i < 4; i++) {
        def = &defaults[dirs[i].type];
        if (!JoyTestBit((uint8_t *)&dirs[i].keep0, 5)) {
            dirs[i].keep0 = def->value0;
        }
        if (!JoyTestBit((uint8_t *)&dirs[i].keep1, 5)) {
            dirs[i].keep1 = def->value1;
        }
    }
#undef JoyTestBit
}
#endif

/* 0x80066848: sub_80066848 (prototype and demo SIPHON.MAP name NPCCopDeactivateWashingtonCallback (prototype 0x80065CD0, demo 0x800674F8); kept as sub_80066848 because existing callers bind it under this name). Deactivation callback for a Washington cop: for a class-53 object id, resolves the game object and its model info and clears it from the active set as the prototype callback does. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_80066848(int16_t id)
{
    typedef struct SfNcwObj { uint8_t pad00; uint8_t flags01; } SfNcwObj;
    typedef struct SfNcwInfo { int32_t model; uint8_t pad04[44]; int32_t refId; SfNcwObj *runtime; uint8_t pad38[20]; } SfNcwInfo;
    typedef struct SfNcwModel { int16_t type; uint8_t pad02[18]; } SfNcwModel;
    extern SfNcwInfo *sfNcwInfos __asm__("gameObjectsInfo");
    extern SfNcwModel *sfNcwModels __asm__("gameObjectsModelInfo");
    int32_t ref = sfNcwInfos[id].refId;

    if (ref != -1 && id != 666 && sfNcwModels[sfNcwInfos[id].model].type == 53
        && ref != 666 && sfNcwModels[sfNcwInfos[ref].model].type == 46
        && !(sfNcwInfos[ref].runtime->flags01 & 0x80)) {
        DamageDestroyImmediately(-1, id);
    }
}
#endif

/* 0x80066934: sub_80066934 (authored name; no symbol between NPCCopDeactivateWashingtonCallback and NPCHazmatStart in the demo SIPHON.MAP, so likely an unnamed static). Reactivates a game object: clears bit 2 of flags byte 23, calls GSActivateGameObject(object, *gCamera, 0) and then sets bit 0. A new function start split from the 364-byte inventory entry at 0x80066848. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void sub_80066934(int32_t id)
{
    typedef struct SfNhsObj { uint8_t pad00[35]; uint8_t flags23; } SfNhsObj;
    typedef struct SfNhsInfo { uint8_t pad00[52]; SfNhsObj *runtime; uint8_t pad38[20]; } SfNhsInfo;
    extern SfNhsInfo *sfNhsInfos __asm__("gameObjectsInfo");
    extern void *sfNhsCamera[] __asm__("gCamera");
    extern void sfNhsActivate(SfNhsObj *obj, void *camera, int32_t flags) __asm__("GSActivateGameObject");
    SfNhsObj *obj = sfNhsInfos[id].runtime;

    obj->flags23 &= ~2;
    sfNhsActivate(obj, *(void **)sfNhsCamera[0], 0);
    obj->flags23 |= 1;
}
#endif

/* 0x80087E74: sub_80087E74 (prototype and demo SIPHON.MAP name CollisionGobjAddFakeFace (prototype 0x80086BF8, demo 0x8008ABCC); kept as sub_80087E74 because existing callers bind it under this name). Adds a fake collision face to a game object's face list: takes the next of the 30 mCollisionFakeFacePool faces, copies the polygon's vertices and normal, stores the flags byte, clears the face's bit halfword and sets its bit 15 (SfCobjBitSet), then links the face at the head of the object's anim face list. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_80087E74(uint8_t *gobjPtr, uint8_t *polyPtr, uint8_t flags)
{
    typedef struct { int16_t x; int16_t y; int16_t z; } FakeVertex;
    typedef struct {
        int32_t count;
        uint8_t *flags;
        int16_t *normalPtr;
        int16_t normal[3];
        uint16_t bits;
        FakeVertex *verts[4];
    } FakeCollisionFace;
    typedef struct FakeFace {
        struct FakeFace *prev;
        struct FakeFace *next;
        FakeCollisionFace face;
    } FakeFace;
    typedef struct { int32_t count; FakeFace faces[30]; } FakeFacePool;
    typedef struct { int32_t vx; int32_t vy; int32_t vz; int32_t pad; } PolyVert;
    typedef struct { int32_t count; PolyVert v[4]; int32_t nx; int32_t ny; int32_t nz; } FriendlyPoly;
    extern FakeFacePool sfFakeFacePool __asm__("mCollisionFakeFacePool");
    FriendlyPoly *poly = (FriendlyPoly *)polyPtr;
    FakeFace *f;
    FakeCollisionFace *face;
    uint8_t *anim;
    int32_t i;

    if (sfFakeFacePool.count < 30) {
        f = &sfFakeFacePool.faces[sfFakeFacePool.count];
        face = &f->face;
        face->count = poly->count;
        for (i = 0; i < poly->count; i++) {
            face->verts[i]->x = poly->v[i].vx;
            face->verts[i]->y = poly->v[i].vy;
            face->verts[i]->z = poly->v[i].vz;
        }
        face->normal[0] = poly->nx;
        face->normal[1] = poly->ny;
        face->normal[2] = poly->nz;
        face->normalPtr = face->normal;
        *face->flags = flags;
        f->face.bits = 0;
        SfCobjBitSet(&f->face.bits, 15);
        f->prev = NULL;
        anim = *(uint8_t **)(gobjPtr + 8);
        f->next = *(FakeFace **)(anim + 40);
        anim = *(uint8_t **)(gobjPtr + 8);
        *(FakeFace **)(anim + 40) = f;
        if (f->next != NULL) {
            f->next->prev = f;
        }
        sfFakeFacePool.count++;
    }
}
#endif

/* 0x800E19F0: sub_800E19F0 (prototype and demo SIPHON.MAP name EGSGeometry_VectorAlignAlongPlane (prototype 0x800DB578, demo 0x800E0D10); kept as sub_800E19F0 because existing callers bind it under this name). Aligns a vector along a plane: removes the component along the unit normal (FIX dot product via sfVectorDotFIX), returns 1 with a zero output when nothing remains, otherwise normalises the remainder (GTEMath_VectorNormal) and rescales it to the input's length (EGSMath_VectorModulus); returns 0. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t sub_800E19F0(int32_t *vector, SfFixVector3 *normal, int32_t *output)
{
    int32_t d[4];
    int32_t proj[4];
    int32_t *o = proj;
    int32_t dot;
    int32_t len;

    sfVectorDotFIX(vector, &normal->x, &dot);
    o[0] = EGSMathFIXMul(normal->x, dot);
    o[1] = EGSMathFIXMul(normal->y, dot);
    o[2] = EGSMathFIXMul(normal->z, dot);
    d[0] = vector[0] - proj[0];
    d[1] = vector[1] - proj[1];
    d[2] = vector[2] - proj[2];
    if (d[0] == 0 && d[1] == 0 && d[2] == 0) {
        output[0] = 0;
        output[1] = 0;
        output[2] = 0;
        return 1;
    }
    GTEMath_VectorNormal((uint32_t)(uintptr_t)d, (uint32_t)(uintptr_t)d);
    EGSMath_VectorModulus(vector, &len);
    output[0] = EGSMathFIXMul(d[0], len);
    output[1] = EGSMathFIXMul(d[1], len);
    output[2] = EGSMathFIXMul(d[2], len);
    return 0;
}
#endif

/* 0x8001A924: sub_8001A924 (authored name; counterpart is an unnamed static camera spring helper in the prototype (UnfilteredSyphon camera.c func_8001A3A0)). Steps a camera XZ vector spring: projects target offset, velocity and acceleration onto the XZ direction to the target, runs the scalar spring step (sub_8001A7AC), and writes back the new velocity, acceleration and the rounded 20.12 position step. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_8001A924(uint8_t *springPtr)
{
    typedef struct { int32_t vx; int32_t vy; int32_t vz; int32_t pad; } SfSpringVec32;
    typedef struct {
        int32_t value;
        int32_t vel;
        int32_t accel;
        int32_t target;
        int32_t w16;
        int32_t w20;
        int32_t maxVel;
        int32_t maxAccel;
        int32_t gain;
    } SfCameraSpring;
    typedef struct {
        SfSpringVec32 value;
        SfSpringVec32 vel;
        SfSpringVec32 accel;
        SfSpringVec32 target;
        int32_t w64[8];
        int32_t maxVel;
        int32_t maxAccel;
        int32_t gain;
    } SfCameraSpringVec;
    extern void sfCameraSpringStep(SfCameraSpring *spring) __asm__("sub_8001A7AC");
    auto inline int32_t sfSpringRound(int32_t x)
    {
        x = x >= 0 ? x + 0xFFF : x - 0xFFF;
        return x >= 0 ? x >> 12 : -(-x >> 12);
    }
    SfCameraSpringVec *s = (SfCameraSpringVec *)springPtr;
    SfSpringVec32 d;
    SfSpringVec32 dir;
    SfSpringVec32 step;
    SfCameraSpring sp;

    if (s->value.vx == s->target.vx && s->vel.vx == 0 && s->accel.vx == 0 &&
        s->value.vz == s->target.vz && s->vel.vz == 0 && s->accel.vz == 0) {
        return;
    }
    d.vx = s->target.vx - s->value.vx;
    d.vy = 0;
    d.vz = s->target.vz - s->value.vz;
    if (d.vx != 0 || d.vz != 0) {
        GTEMath_VectorNormal((uint32_t)(uintptr_t)&d, (uint32_t)(uintptr_t)&dir);
        sp.value = 0;
        sp.target = EGSMathFIXMul(d.vx, dir.vx) + EGSMathFIXMul(d.vz, dir.vz);
        sp.vel = EGSMathFIXMul(s->vel.vx, dir.vx) + EGSMathFIXMul(s->vel.vz, dir.vz);
        sp.accel = EGSMathFIXMul(s->accel.vx, dir.vx) + EGSMathFIXMul(s->accel.vz, dir.vz);
        sp.maxVel = s->maxVel;
        sp.maxAccel = s->maxAccel;
        sp.gain = s->gain;
        sfCameraSpringStep(&sp);
        step.vx = EGSMathFIXMul(dir.vx, sp.vel);
        step.vy = dir.vy;
        step.vz = EGSMathFIXMul(dir.vz, sp.vel);
    } else {
        step.vx = 0;
        step.vy = 0;
        step.vz = 0;
    }
    s->accel.vx = step.vx - s->vel.vx;
    s->accel.vy = s->accel.vy;
    s->accel.vz = step.vz - s->vel.vz;
    s->vel.vx = step.vx;
    s->vel.vy = s->vel.vy;
    s->vel.vz = step.vz;
    step.vx = sfSpringRound(step.vx);
    step.vy = sfSpringRound(step.vy);
    step.vz = sfSpringRound(step.vz);
    s->value.vx += step.vx;
    s->value.vy = s->value.vy;
    s->value.vz += step.vz;
}
#endif

/* 0x8001ABE4: sub_8001ABE4 (authored name; counterpart is an unnamed static camera spring helper in the prototype (UnfilteredSyphon camera.c func_8001A660)). Steps a camera 3D vector spring: the full XYZ form of sub_8001A924, projecting onto the unit direction to the target, running the scalar spring step (sub_8001A7AC) and applying the rounded velocity to the value. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_8001ABE4(uint8_t *springPtr)
{
    typedef struct { int32_t vx; int32_t vy; int32_t vz; int32_t pad; } SfSpringVec32;
    typedef struct {
        int32_t value;
        int32_t vel;
        int32_t accel;
        int32_t target;
        int32_t w16;
        int32_t w20;
        int32_t maxVel;
        int32_t maxAccel;
        int32_t gain;
    } SfCameraSpring;
    typedef struct {
        SfSpringVec32 value;
        SfSpringVec32 vel;
        SfSpringVec32 accel;
        SfSpringVec32 target;
        int32_t w64[8];
        int32_t maxVel;
        int32_t maxAccel;
        int32_t gain;
    } SfCameraSpringVec;
    extern void sfCameraSpringStep(SfCameraSpring *spring) __asm__("sub_8001A7AC");
    auto inline int32_t sfSpringRound(int32_t x)
    {
        x = x >= 0 ? x + 0xFFF : x - 0xFFF;
        return x >= 0 ? x >> 12 : -(-x >> 12);
    }
    SfCameraSpringVec *s = (SfCameraSpringVec *)springPtr;
    SfSpringVec32 d;
    SfSpringVec32 dir;
    SfSpringVec32 step;
    SfCameraSpring sp;

    if (s->value.vx == s->target.vx && s->vel.vx == 0 && s->accel.vx == 0 &&
        s->value.vy == s->target.vy && s->vel.vy == 0 && s->accel.vy == 0 &&
        s->value.vz == s->target.vz && s->vel.vz == 0 && s->accel.vz == 0) {
        return;
    }
    d.vx = s->target.vx - s->value.vx;
    d.vy = s->target.vy - s->value.vy;
    d.vz = s->target.vz - s->value.vz;
    if (d.vx != 0 || d.vy != 0 || d.vz != 0) {
        GTEMath_VectorNormal((uint32_t)(uintptr_t)&d, (uint32_t)(uintptr_t)&dir);
        sp.value = 0;
        sp.target = EGSMathFIXMul(d.vx, dir.vx) + EGSMathFIXMul(d.vy, dir.vy) + EGSMathFIXMul(d.vz, dir.vz);
        sp.vel = EGSMathFIXMul(s->vel.vx, dir.vx) + EGSMathFIXMul(s->vel.vy, dir.vy) +
                 EGSMathFIXMul(s->vel.vz, dir.vz);
        sp.accel = EGSMathFIXMul(s->accel.vx, dir.vx) + EGSMathFIXMul(s->accel.vy, dir.vy) +
                   EGSMathFIXMul(s->accel.vz, dir.vz);
        sp.maxVel = s->maxVel;
        sp.maxAccel = s->maxAccel;
        sp.gain = s->gain;
        sfCameraSpringStep(&sp);
        step.vx = EGSMathFIXMul(dir.vx, sp.vel);
        step.vy = EGSMathFIXMul(dir.vy, sp.vel);
        step.vz = EGSMathFIXMul(dir.vz, sp.vel);
    } else {
        step.vx = 0;
        step.vy = 0;
        step.vz = 0;
    }
    s->accel.vx = step.vx - s->vel.vx;
    s->accel.vy = step.vy - s->vel.vy;
    s->accel.vz = step.vz - s->vel.vz;
    s->vel = step;
    step.vx = sfSpringRound(step.vx);
    step.vy = sfSpringRound(step.vy);
    step.vz = sfSpringRound(step.vz);
    s->value.vx += step.vx;
    s->value.vy += step.vy;
    s->value.vz += step.vz;
}
#endif

/* 0x8007E6CC: SfAnimateGobjRecoilSlot (authored name already used by existing callers; counterpart is an unnamed static in the prototype (UnfilteredSyphon animate.c func_8007D6CC; the counterpart target list mislabels it AnimateInit)). Starts a recoil animation slot for a game object: finds the object's slot (or a free one) among the seven 96-byte SfAnimateSlots entries and initialises its aim and recoil state, as the prototype's unnamed animate.c helper does. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t SfAnimateGobjRecoilSlot(void *gobj, uint8_t *mode)
{
    typedef struct SfAnimSlot {
        uint8_t opaque00;
        uint8_t active;
        uint8_t opaque02[2];
        void *gobj;
        uint8_t mode;
        uint8_t opaque09[3];
        int32_t aimRequest;
        uint8_t aimArg;
        uint8_t opaque11[47];
        uint8_t recoil;
        uint8_t opaque41[3];
        int32_t recoilTime;
        uint8_t hit;
        uint8_t opaque49[3];
        int32_t hitTime;
        uint8_t opaque50[16];
    } SfAnimSlot;
    extern SfAnimSlot SfAnimateSlots[7];
    int32_t i;
    uint8_t m;

    if (gobj == 0) {
        return -1;
    }
    for (i = 0; i < 7; i++) {
        if (gobj == SfAnimateSlots[i].gobj && SfAnimateSlots[i].active) {
            if (SfAnimateSlots[i].mode == 1) {
                if (*mode == 0) {
                    SfAnimateSlots[i].mode = *mode;
                    SfAnimateSlots[i].recoilTime = 0;
                    SfAnimateSlots[i].hitTime = 0;
                }
                return i;
            }
            *mode = SfAnimateSlots[i].mode;
            return i;
        }
    }
    for (i = 0; i < 7; i++) {
        if (!SfAnimateSlots[i].active) {
            break;
        }
    }
    if (i >= 7) {
        return -1;
    }
    SfAnimateSlots[i].active = 1;
    SfAnimateSlots[i].gobj = gobj;
    m = *mode;
    SfAnimateSlots[i].aimRequest = 0;
    SfAnimateSlots[i].aimArg = 1;
    SfAnimateSlots[i].recoil = 0;
    SfAnimateSlots[i].recoilTime = 0;
    SfAnimateSlots[i].hit = 0;
    SfAnimateSlots[i].hitTime = 0;
    SfAnimateSlots[i].mode = m;
    return i;
}
#endif

/* 0x800297A8: SfCASApply_800297A8 (authored name already used by existing callers; counterpart is an unnamed static in the prototype (UnfilteredSyphon cas.c func_8002AC1C)). Applies a CAS (camera/action sequence) entry: starts the sequence through sub_800284C8 and posts the resulting system message (SysPostMessage with a byte message id). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SfCASApply_800297A8(uint8_t *rtPtr, void *queue)
{
    typedef struct SfCASSlots {
        int32_t current;
        int32_t action[3];
        int32_t state[3];
        int32_t set[3];
        uint8_t req[3][2];
        uint8_t opaque2e[2];
        int32_t sub[3];
    } SfCASSlots;
    typedef struct SfCASAnimSet {
        uint8_t opaque00[28];
        void (*onDone)(int16_t id, int32_t set);
        int32_t doneMsg;
        uint8_t opaque24[8];
    } SfCASAnimSet;
    typedef struct SfCASAction {
        uint8_t opaque00[20];
        uint8_t doneCall;
        uint8_t donePost;
        uint8_t opaque16[10];
    } SfCASAction;
    typedef struct SfCASQueueHead {
        uint8_t opaque00[8];
        SfCASSlots slots;
    } SfCASQueueHead;
    typedef struct SfCASState {
        uint8_t opaque00[12];
        SfCASQueueHead *queue;
        SfCASAnimSet *animSets;
        SfCASAction *actionTable;
    } SfCASState;
    typedef struct SfCASRuntime {
        uint8_t opaque00[2];
        int16_t id;
        uint8_t opaque04[12];
        SfCASState *cas;
    } SfCASRuntime;
    extern void sfCASStartSequence(SfCASRuntime *rt, SfCASAnimSet *set, uint8_t *req, int32_t sub) __asm__("sub_800284C8");
    extern void sfCASPost(uint8_t msg, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h) __asm__("SysPostMessage");
    SfCASRuntime *rt = (SfCASRuntime *)rtPtr;
    SfCASSlots *t;
    SfCASAnimSet *set;
    SfCASAction *action;
    int32_t idx;
    int32_t sub;
    int32_t i;

    t = &rt->cas->queue->slots;
    for (i = 0; i < 3; i++) {
        if (t->state[i] == 2) {
            idx = t->set[i];
            sub = t->sub[i];
            set = &rt->cas->animSets[idx];
            action = &rt->cas->actionTable[t->action[i]];
            t->current = i;
            sfCASStartSequence(rt, set, t->req[i], sub);
            if (action->doneCall && set->onDone != 0) {
                set->onDone(rt->id, idx);
            }
            if (action->donePost && set->doneMsg != 0) {
                sfCASPost(set->doneMsg, 5, rt->id, rt->id, 0, 0, 0, 0);
            }
            t->state[i] = 0;
            t->action[i] = 0xFF;
            t->set[i] = 0;
            t->req[i][0] = 0;
            t->req[i][1] = 0;
            t->sub[i] = 0;
        }
    }
}
#endif

/* 0x80019F24: sub_80019F24 (authored name; counterpart is an unnamed static camera helper in the prototype (UnfilteredSyphon camera.c func_800199A0)). Updates the camera's nine 324-byte move records at camera+432, stepping each active move through sub_80019A3C and sub_8001A0A4. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint8_t sub_80019F24(uint8_t *cameraPtr)
{
    typedef struct SfCamMoveVec3 {
        int32_t x;
        int32_t y;
        int32_t z;
    } SfCamMoveVec3;
    typedef struct SfCamMoveRange {
        int32_t w[4];
    } SfCamMoveRange;
    typedef struct SfCameraMove {
        uint8_t active;
        uint8_t opaque01[3];
        int32_t type;
        uint8_t opaque08[52];
        SfCamMoveVec3 value;
        uint8_t opaque48[4];
        SfCamMoveVec3 target;
        uint8_t opaque58[4];
        uint8_t motion[48];
        int32_t changed[3];
        uint8_t opaque98[4];
        SfCamMoveRange min;
        SfCamMoveRange max;
        SfCamMoveRange nextMin;
        SfCamMoveRange nextMax;
        uint8_t limit[12];
        uint8_t opaqueE8[36];
        uint8_t nextLimit[12];
        uint8_t opaque118[44];
    } SfCameraMove;
    typedef struct SfCameraMoves {
        uint8_t opaque000[432];
        SfCameraMove move[9];
    } SfCameraMoves;
    extern void sfCameraMoveMotion(uint8_t *motion, SfCamMoveVec3 *value, int32_t full) __asm__("sub_80019A3C");
    extern void sfCameraMoveStep(SfCameraMove *move) __asm__("sub_8001A0A4");
    SfCameraMoves *cam = (SfCameraMoves *)cameraPtr;
    uint8_t ret = 1;
    int32_t i;
    SfCameraMove *move;
    int32_t full;

    for (i = 0; i < 9; i++) {
        move = &cam->move[i];
        if (move != 0 && move->active == 1) {
            full = move->type != 0;
            sfCameraMoveMotion(move->motion, &move->value, full);
            sfCameraMoveStep(move);
            if (!full) {
                if (move->changed[0] == 0) {
                    move->value.x = move->target.x;
                } else {
                    move->changed[0] = 0;
                }
            } else {
                if (move->changed[0] == 0) {
                    move->value.x = move->target.x;
                } else {
                    move->changed[0] = 0;
                }
                if (move->changed[1] == 0) {
                    move->value.y = move->target.y;
                } else {
                    move->changed[1] = 0;
                }
                if (move->changed[2] == 0) {
                    move->value.z = move->target.z;
                } else {
                    move->changed[2] = 0;
                }
            }
            move->min = move->nextMin;
            move->max = move->nextMax;
            EGSMiscMemcpy(move->limit, move->nextLimit, 12);
        }
    }
    return ret;
}
#endif

/* 0x8008798C: sub_8008798C (authored name; counterpart is an unnamed static text helper in the prototype (UnfilteredSyphon text.c func_80086710)). Looks up a controller-button icon glyph for a text escape code ('c'/'o', 'sq'/'se'/'st', 'x', 't', 'l1'/'l2', 'r1'/'r2') in the SfTextIconGlyphs u/v/width triples, fills the character's width, height 8 and texture u/v, and returns the advance (width + 2), or 0 for an unknown code. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t sub_8008798C(uint8_t *str, uint8_t *chPtr)
{
    typedef struct SfTextIconChar {
        uint8_t opaque00[8];
        int16_t w;
        int16_t h;
        uint8_t opaque0c[2];
        uint8_t u;
        uint8_t v;
    } SfTextIconChar;
    extern uint8_t SfTextIconGlyphs[];
    SfTextIconChar *ch = (SfTextIconChar *)chPtr;
    uint8_t *glyph;
    uint8_t u;
    uint8_t v;
    uint8_t w;

    glyph = 0;
    switch (str[0]) {
    case 'c':
    case 'o':
        glyph = SfTextIconGlyphs + 15;
        break;
    case 's':
        switch (str[1]) {
        case 'q':
            glyph = SfTextIconGlyphs + 21;
            break;
        case 'e':
            glyph = SfTextIconGlyphs + 24;
            break;
        case 't':
            glyph = SfTextIconGlyphs + 33;
            break;
        }
        break;
    case 'x':
        glyph = SfTextIconGlyphs + 18;
        break;
    case 't':
        glyph = SfTextIconGlyphs + 12;
        break;
    case 'l':
        switch (str[1]) {
        case '1':
            glyph = SfTextIconGlyphs + 6;
            break;
        case '2':
            glyph = SfTextIconGlyphs;
            break;
        }
        break;
    case 'r':
        switch (str[1]) {
        case '1':
            glyph = SfTextIconGlyphs + 9;
            break;
        case '2':
            glyph = SfTextIconGlyphs + 3;
            break;
        }
        break;
    }
    if (glyph != 0) {
        w = glyph[2];
        u = glyph[0];
        v = glyph[1];
        ch->w = w;
        ch->h = 8;
        ch->u = u;
        ch->v = v;
        return w + 2;
    }
    return 0;
}
#endif

/* 0x800835C8: sub_800835C8 (authored name; counterpart is an unnamed static text helper in the prototype (UnfilteredSyphon text.c func_80082CE8)). Re-aligns a text string's 44-byte characters line by line: for each run of increasing x, shifts the run so it is right-aligned (flag 0x40), centred (flag 8) or left-aligned to the string's x offset. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_800835C8(uint8_t *string)
{
    typedef struct SfTextChar {
        uint8_t opaque00[4];
        int16_t x;
        uint8_t opaque06[2];
        uint16_t w;
        uint8_t opaque0a[34];
    } SfTextChar;
    typedef struct SfTextString {
        SfTextChar *chars;
        uint8_t opaque04[8];
        uint16_t length;
        int16_t xOffset;
        uint8_t opaque10[4];
        uint8_t flags;
    } SfTextString;
    SfTextString *text = (SfTextString *)string;
    SfTextChar *start = text->chars;
    SfTextChar *end;
    int32_t offset;

    for (end = start; start < &text->chars[text->length]; end++) {
        while (end[1].x > end->x && end < &text->chars[text->length - 1]) {
            end++;
        }
        if (text->flags & 0x40) {
            offset = text->xOffset - (end->x + end->w);
        } else if (text->flags & 8) {
            offset = text->xOffset - (((end->x + end->w) - start->x) / 2 + start->x);
        } else {
            offset = text->xOffset - start->x;
        }
        if (offset != 0) {
            for (; start <= end; start++) {
                start->x += offset;
            }
        } else {
            start = end + 1;
        }
    }
}
#endif

/* 0x8001E710: sub_8001E710 (authored name; counterpart is an unnamed static game-camera helper in the prototype (UnfilteredSyphon gamecam.c func_8001E5D8)). Computes a camera look target 0x2C0 units ahead of the camera position along its angle (EGSGeometry_VectorRotateYXZ), stores it with the SfGameCamTargetScale vector in the camera, clears the look flag and selects camera move 2 (CameraAccessMoveInfo); returns 1. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t sub_8001E710(int32_t *out)
{
    typedef struct SfGcuVec {
        int32_t vx;
        int32_t vy;
        int32_t vz;
        int32_t pad;
    } SfGcuVec;
    typedef struct SfGcuCam {
        uint8_t opaque000[436];
        int32_t posMode;
        uint8_t opaque1b8[52];
        SfGcuVec posTarget;
        uint8_t opaque1fc[1872];
        int32_t angleMode;
        uint8_t opaque950[4];
        SfGcuVec angleValue;
        uint8_t opaque964[952];
        SfGcuVec lookTarget;
        uint8_t opaqued2c[4];
        SfGcuVec lookScale;
        uint8_t lookActive;
    } SfGcuCam;
    extern SfGcuCam *sfGcuCamera __asm__("gCamera");
    extern SfGcuVec SfGameCamTargetScale;
    SfGcuVec *result = (SfGcuVec *)out;
    SfGcuVec pos;
    SfGcuVec angle;
    SfGcuVec off;
    SfGcuVec scale;

    scale = SfGameCamTargetScale;
    if (sfGcuCamera->angleMode == 0) {
        angle.vx = sfGcuCamera->angleValue.vx;
    } else {
        angle = sfGcuCamera->angleValue;
    }
    off.vx = 0;
    off.vy = 0;
    off.vz = 0x2C0;
    EGSGeometry_VectorRotateYXZ(&off.vx, &angle.vx, &off.vx);
    if (sfGcuCamera->posMode == 0) {
        pos.vx = sfGcuCamera->posTarget.vx;
    } else {
        pos = sfGcuCamera->posTarget;
    }
    result->vx = pos.vx + off.vx;
    result->vy = pos.vy + off.vy;
    result->vz = pos.vz + off.vz;
    sfGcuCamera->lookTarget = *result;
    sfGcuCamera->lookScale = scale;
    sfGcuCamera->lookActive = 0;
    CameraAccessMoveInfo((SfCamera *)sfGcuCamera, 1, 2, 1);
    return 1;
}
#endif

/* 0x80083800: sub_80083800 (authored name; retail-only routine, absent from both MAPs). Clips a two-endpoint screen segment against the text window's horizontal bounds (x 134 and -150): rejects it when both endpoints lie outside the same bound or outside the -88..72 y range, otherwise slides each outside endpoint along the segment onto the bound; returns 1 if anything remains visible. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
int32_t sub_80083800(int32_t *p0, int32_t *p1, int32_t *delta, int32_t *codes)
{
    int32_t dx = 0;
    int32_t dy = 0;
    int32_t i;
    int32_t *p;
    int32_t j;

    for (i = 0; i < 2; i++) {
        p = p1;
        if (i == 0) {
            p = p0;
        }
        j = !i;
        if (delta[0] == 0) {
            continue;
        }
        if ((codes[i] & 2) && !(codes[j] & 2)) {
            dx = p[0] - 134;
            dy = delta[1] * dx / delta[0];
            p[0] -= dx;
            p[1] -= dy;
        }
        if ((codes[i] & 1) && !(codes[j] & 1)) {
            dx = p[0] + 150;
            dy = delta[1] * dx / delta[0];
            p[0] -= dx;
            p[1] -= dy;
        }
        if (p[1] < -88 || p[1] > 72) {
            p[0] += dx;
            p[1] += dy;
            return 0;
        }
    }
    return 1;
}
#endif

/* 0x8008398C: sub_8008398C (authored name; retail-only routine, absent from both MAPs). Vertical twin of sub_80083800: clips the segment against y 72 and -88 (rejecting it outside the -150..134 x range) and slides each outside endpoint onto the bound; returns 1 if anything remains visible. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
int32_t sub_8008398C(int32_t *p0, int32_t *p1, int32_t *delta, int32_t *codes)
{
    int32_t dy = 0;
    int32_t dx = 0;
    int32_t i;
    int32_t *p;
    int32_t j;

    for (i = 0; i < 2; i++) {
        p = p1;
        if (i == 0) {
            p = p0;
        }
        j = !i;
        if (delta[1] == 0) {
            continue;
        }
        if ((codes[i] & 8) && !(codes[j] & 8)) {
            dy = p[1] - 72;
            dx = delta[0] * dy / delta[1];
            p[0] -= dx;
            p[1] -= dy;
        }
        if ((codes[i] & 4) && !(codes[j] & 4)) {
            dy = p[1] + 88;
            dx = delta[0] * dy / delta[1];
            p[0] -= dx;
            p[1] -= dy;
        }
        if (p[0] < -150 || p[0] > 134) {
            p[0] += dx;
            p[1] += dy;
            return 0;
        }
    }
    return 1;
}
#endif

/* 0x80066D74: sub_80066D74 (address-order counterpart of NPCDamagedByPC in the prototype and demo SIPHON.MAP files (demo 0x80067B78); kept under its existing caller name, and extended in retail). Handles an NPC being damaged by the player: unless on level 14, for an NPC with flag 1 it sets the hit-non-target flag for model classes other than 53/76/92 and, for class 53, either flags its death or plays one of the 342/346 XA pain lines with a random pitch; finally raises the NPC's awareness (NPCSetAwarenessLevel). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_80066D74(int32_t id)
{
    typedef struct SfNdHealth {
        uint8_t opaque00[8];
        int16_t health;
    } SfNdHealth;
    typedef struct SfNdNpc {
        uint8_t opaque00[32];
        uint32_t flags;
        uint8_t opaque24[44];
        int8_t xaPitch;
        uint8_t opaque51;
        uint8_t state;
    } SfNdNpc;
    typedef struct SfNdObj {
        uint8_t opaque00[2];
        uint16_t half02;
        uint8_t opaque04[20];
        SfNdHealth *health;
        SfNdNpc *npc;
    } SfNdObj;
    extern int16_t sfNdLevel[] __asm__("gSysInfo");
    extern uint8_t SfByte_801167C4;
    extern uint8_t SfByte_80116976;
    extern int rand(void);
    SfNdObj *obj = *(SfNdObj **)((uint8_t *)&gameObjectsInfo[id] + 0x34);
    int32_t type;
    int16_t tracks[2];

    if (sfNdLevel[0] != 14) {
        if (obj->npc->flags & 1) {
            type = id == 666 ? 666 : gameObjectsModelInfo[gameObjectsInfo[id].definition_00].class_00;
            if (type != 53 && type != 76 && type != 92) {
                SfByte_801167C4 = 1;
            }
            if (type == 53) {
                if (obj->health->health > 0) {
                    if ((uint8_t)SysSoundIsXAPlaying() == 0 && obj->npc->state != 5) {
                        tracks[0] = 342;
                        tracks[1] = 346;
                        SysPlayXA(tracks[rand() & 1] + (obj->half02 & 3), obj, 0);
                        obj->npc->xaPitch = (rand() & 0x3F) - 128;
                    }
                } else {
                    SfByte_80116976 = 1;
                }
            }
        }
    }
    NPCSetAwarenessLevel((uint8_t *)obj, 2, 0, 1);
}
#endif

/* 0x80027AB8: sub_80027AB8 (address-order counterpart of PlayerReloadCAS in the prototype and demo SIPHON.MAP files (demo 0x8002923C, between PlayerChangeSniperWpnCAS and PlayerReinit); kept under its existing data-table name, and retail adds a mode argument and the mode-100 sound path). Starts a reload for a game object's weapon: for mode 100 plays the reload sound CAS callback; otherwise, outside sniper modes 2 and 3, reloads (WeaponReload) and requests CAS action 5 when ready, then action 0x3E, or 0x55 for the manual-reload weapons 6, 7 and 16. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_80027AB8(int16_t id, int32_t mode)
{
    typedef struct SfRlCasState {
        uint8_t opaque00[60];
        int32_t state;
    } SfRlCasState;
    typedef struct SfRlCas {
        uint8_t opaque000[408];
        SfRlCasState *state;
    } SfRlCas;
    typedef struct SfRlGobj {
        uint8_t opaque00[2];
        int16_t id;
        uint8_t opaque04[8];
        SfRlCas *cas;
    } SfRlGobj;
    extern int32_t gCurrentWeapon[];
    SfRlGobj *gobj = *(SfRlGobj **)((uint8_t *)&gameObjectsInfo[id] + 0x34);
    int32_t weapon;
    int32_t kind;
    uint8_t manual;

    if (gobj->id != gPlayerOffset) {
        weapon = *((uint8_t *)&gameObjectsInfo[gobj->id] + 36);
        if (weapon == 0) {
            kind = *(int32_t *)((uint8_t *)&gameObjectsInfo[gobj->id] + 36) & 0x3000;
            if (kind != 0x1000) {
                weapon = kind == 0x2000 ? 0x14 : 0;
            } else {
                weapon = 0x13;
            }
        }
    } else {
        weapon = gCurrentWeapon[0];
    }
    if (mode == 100) {
        WeaponPlayReloadSndCASAnimCB(id, 100, 1);
    } else if ((uint32_t)(gSniperMode - 2) >= 2) {
        manual = 0;
        if (weapon == 0x10 || (uint32_t)(weapon - 6) < 2) {
            manual = 1;
        }
        if ((uint8_t)WeaponReload(weapon) || manual) {
            if (gobj->cas->state->state == 5) {
                CASRequestAction(gobj->id, 5);
            }
            if (!manual) {
                CASRequestAction(gobj->id, 0x3E);
            } else {
                CASRequestAction(gobj->id, 0x55);
            }
        }
    }
}
#endif

/* 0x8002E55C: sub_8002E55C (authored name already used by existing callers; counterpart is an unnamed static in the prototype (UnfilteredSyphon object.c func_8002D190)). Updates a two-part object's damage state from its armor: state 2 below a third, 1 below two thirds, else 0. It copies the health between the type-0x2C main part and its 0x38 part (ObjectMatchToRefID or the linked record), stores a changed state in both parts and, on leaving state 0, starts the damage effect (sub_8002E13C). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_8002E55C(void *gobj, int16_t type)
{
    typedef struct SfDsHealth {
        uint8_t opaque00[6];
        int16_t armor;
        int16_t health;
    } SfDsHealth;
    typedef struct SfDsFrame {
        int16_t opaque00[2];
        int16_t m2;
        int16_t opaque06[2];
        int16_t m5;
        int16_t opaque0C[2];
        int16_t m8;
        int16_t opaque12;
        int32_t pos[3];
    } SfDsFrame;
    typedef struct SfDsAnim {
        uint8_t opaque00[12];
        SfDsFrame *frame;
    } SfDsAnim;
    typedef struct SfDsGobj {
        uint8_t opaque00[2];
        int16_t id;
        int32_t state;
        SfDsAnim *anim;
        uint8_t opaque0C[12];
        SfDsHealth *health;
    } SfDsGobj;
    extern void sub_8002E13C(SfDsGobj *gobj);
    SfDsHealth *armor = ((SfDsGobj *)gobj)->health;
    int32_t state;
    int32_t old;
    SfDsGobj *main;
    SfDsGobj *part;
    SfDsFrame *frame;
    int32_t dir[3];
    int32_t pos[3];
    int32_t hp = armor->armor;
    int32_t third = hp / 3;
    int32_t twoThirds = hp * 2 / 3;

    if (armor->health < third) {
        state = 2;
    } else if (armor->health < twoThirds) {
        state = 1;
    } else {
        state = 0;
    }
    if (type == 0x2C) {
        main = gobj;
        part = (SfDsGobj *)ObjectMatchToRefID(main->id, 0x38);
        part->health->health = main->health->health;
    } else {
        main = *(SfDsGobj **)((uint8_t *)&gameObjectsInfo[*(int32_t *)((uint8_t *)&gameObjectsInfo[((SfDsGobj *)gobj)->id] + 0x30)] + 0x34);
        part = gobj;
        main->health->health = part->health->health;
    }
    old = main->state;
    if (state != old) {
        frame = main->anim->frame;
        part->state = state;
        main->state = state;
        pos[0] = frame->pos[0];
        pos[1] = frame->pos[1];
        pos[2] = frame->pos[2];
        pos[1] = -pos[1];
        dir[0] = frame->m2;
        dir[1] = frame->m5;
        dir[2] = frame->m8;
        dir[1] = -dir[1];
        if (old == 0) {
            sub_8002E13C(main);
        }
    }
}
#endif

/* 0x800669B4: sub_800669B4 (authored name; address-order counterpart of the prototype NPCHazmatStop (demo 0x80067754), which retail reduces to the flag update). Stops a hazmat NPC: clears its flag bit 0 and sets bit 3 in the object's flag byte at +35. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_800669B4(int32_t id)
{
    uint8_t *obj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[id] + 0x34);

    obj[35] = (obj[35] & ~1) | 8;
}
#endif

/* 0x800669F4: sub_800669F4 (authored name already used by existing callers; counterpart is an unnamed static in the prototype (UnfilteredSyphon npc.c func_80065F5C)). Stops a hazmat NPC (sub_800669B4) and, if it still has health, destroys it immediately (DamageDestroyImmediately). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_800669F4(int32_t id, int32_t by)
{
    typedef struct SfHzHealth {
        uint8_t opaque00[8];
        int16_t health;
    } SfHzHealth;
    typedef struct SfHzObj {
        uint8_t opaque00[24];
        SfHzHealth *health;
    } SfHzObj;
    extern void sub_800669B4(int32_t id);
    SfHzObj *obj = *(SfHzObj **)((uint8_t *)&gameObjectsInfo[id] + 0x34);

    sub_800669B4(id);
    if (obj->health->health > 0) {
        DamageDestroyImmediately(id, by);
    }
}
#endif

/* 0x80016B98: sub_80016B98 (authored name; counterpart is an unnamed static in the prototype (UnfilteredSyphon game.c func_80016690)). Re-activates the level terrain on the scratchpad stack (TerrainUpdateActivation), services stream requests and posts level message 17. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_80016B98(void)
{
    SF_SPAD_STACK_ENTER();
    TerrainUpdateActivation(0);
    SF_SPAD_STACK_LEAVE();
    CheckStreamRequests(0);
    SysPostMessage(17, 0, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
}
#endif

/* 0x80016BFC: GameSysEOL (prototype SIPHON.MAP name at the aligned position (prototype 0x800166EC); retail extends the body). End of level: stops controller vibration and resets text. Below level 19 it refills a dead player's health and armor, advances to the next level, and saves the screen. Otherwise it letterboxes the display, forces the interface off, stops the display and halts with code 5. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void GameSysEOL(void)
{
    typedef struct SfEolHealth {
        uint8_t opaque00[6];
        int16_t armor;
        int16_t health;
    } SfEolHealth;
    typedef struct SfEolPlayer {
        uint8_t opaque00[24];
        SfEolHealth *health;
    } SfEolPlayer;
    extern int16_t sfEolLevel[] __asm__("gSysInfo");
    extern SfEolPlayer *sfEolPlayer __asm__("gObjPlayer");
    extern int32_t SfWord_801169CC;
    extern int32_t SfWord_80116A0C;
    extern void sub_80014D24(int32_t level);
    extern void sub_80092590(void);
    extern void InterfaceForceOff(void);
    extern void EGSDisplayStopLevel(void);

    EGSDeviceControllerVibrate(2, 0, 0);
    TextInitialize(0);
    if (sfEolLevel[0] < 19) {
        if (sfEolPlayer->health->health <= 0) {
            sfEolPlayer->health->health = SfWord_801169CC;
            sfEolPlayer->health->armor = SfWord_80116A0C;
        }
        sfEolLevel[0]++;
        sub_80014D24(sfEolLevel[0]);
        sub_80092590();
        SysSaveScreen();
        return;
    }
    GameSysSetLetterBoxMode(3);
    InterfaceForceOff();
    EGSDisplayStopLevel();
    SysHalt(5);
}
#endif

/* 0x80016CE4: sub_80016CE4 (authored name; counterpart is an unnamed empty static in the prototype (UnfilteredSyphon game.c func_80016840)). Empty routine. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_80016CE4(void)
{
}
#endif

/* 0x80016CEC: GameSysGetYRotationFromZ (prototype SIPHON.MAP name at the aligned position (prototype 0x80016848)). Stores the Y rotation of a direction vector (ratan2 of its x and z) and returns 0. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t GameSysGetYRotationFromZ(int32_t *dir, int32_t *rotY)
{
    *rotY = ratan2(dir[0], dir[2]);
    return 0;
}
#endif

/* 0x80016D2C: GameSysRestartLevel (prototype SIPHON.MAP name at the aligned position (prototype 0x80016888)). Empty routine. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void GameSysRestartLevel(void)
{
}
#endif

/* 0x80090490: sub_80090490 (authored name; pickup-area sibling of UseKey). Checks whether the player can use a pickup area with the current weapon. The weapon comes from gCurrentWeapon for the player object, otherwise from the object record byte at +36 or its 0x3000 flags (19 or 20). It scans the active use records for kind 3 and, if weapon 25 meets model class 92 or weapon 24 meets class 88, sends message 34 to the player (sub_80025204) and returns 1. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
int32_t sub_80090490(void)
{
    typedef struct SfUseRecord {
        int16_t ref_id;
        int16_t kind;
        int16_t unknown_04;
    } SfUseRecord;
    extern void sub_80025204(int16_t player, int32_t message);
    extern int32_t gPlayerOffsetWords[];
    extern int32_t gCurrentWeapon;
    extern int32_t SfWord_8011683C;
    extern SfUseRecord SfHalf_8012175A[];
    int32_t id = *(int16_t *)(gObjPlayer + 2);
    int32_t weapon;
    int32_t model;
    int32_t flags;
    int32_t i;

    if (id != gPlayerOffsetWords[0]) {
        if (gameObjectsInfo[id].opaque24[0] != 0) {
            weapon = gameObjectsInfo[id].opaque24[0];
        } else {
            flags = *(uint32_t *)gameObjectsInfo[id].opaque24 & 0x3000;
            if (flags != 0x1000) {
                weapon = (flags == 0x2000) ? 20 : 0;
            } else {
                weapon = 19;
            }
        }
    } else {
        weapon = gCurrentWeapon;
    }
    for (i = 0; i < SfWord_8011683C; i++) {
        if (SfHalf_8012175A[i].kind == 3) {
            if (SfHalf_8012175A[i].ref_id != 666) {
                model = gameObjectsModelInfo[gameObjectsInfo[SfHalf_8012175A[i].ref_id].definition_00].class_00;
            } else {
                model = 666;
            }
            if ((weapon == 25 && model == 92) || (weapon == 24 && model == 88)) {
                sub_80025204((int16_t)gPlayerOffsetWords[0], 34);
                return 1;
            }
        }
    }
    return 0;
}
#endif

/* 0x8006C1A0: SndSysCheckXADoneCallback (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position (demo 0x8006CCE4)). While an XA stream is playing, re-queues itself for the next tick through SysExeTickQueueTimer. Once it stops, calls the player's callback with the player. Retail passes a player record where the prototype passes a bare callback. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SndSysCheckXADoneCallback(void *player)
{
    typedef struct SfXaSequence {
        uint8_t (*ready)(void);
        int32_t *tracks;
        int32_t count;
        int32_t index;
    } SfXaSequence;
    typedef struct SfXaPlayer {
        void (*callback)(void *player);
        SfXaSequence *sequence;
    } SfXaPlayer;

    if ((uint8_t)SysSoundIsXAPlaying()) {
        SysExeTickQueueTimer(SndSysCheckXADoneCallback, 1, (int32_t)player);
    } else if (player != NULL) {
        ((SfXaPlayer *)player)->callback(player);
    }
}
#endif

/* 0x8006C204: sub_8006C204 (authored name; unnamed static inside the demo SIPHON.MAP SndSysCheckXADoneCallback span). Plays the next XA track of a player's sequence through SysPlayXA, advances the sequence index and, while tracks remain, queues SndSysCheckXADoneCallback after 20 ticks. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void sub_8006C204(void *player)
{
    typedef struct SfXaSequence {
        uint8_t (*ready)(void);
        int32_t *tracks;
        int32_t count;
        int32_t index;
    } SfXaSequence;
    typedef struct SfXaPlayer {
        void (*callback)(void *player);
        SfXaSequence *sequence;
    } SfXaPlayer;
    extern void SndSysCheckXADoneCallback(void *player);
    extern void SysPlayXA(int32_t track, void *entity, int32_t force);
    SfXaSequence *sequence = ((SfXaPlayer *)player)->sequence;

    SysPlayXA(sequence->tracks[sequence->index], 0, 1);
    if (++sequence->index < sequence->count) {
        SysExeTickQueueTimer(SndSysCheckXADoneCallback, 20, (int32_t)player);
    }
}
#endif

/* 0x8006C280: sub_8006C280 (authored name; unnamed static inside the demo SIPHON.MAP SndSysCheckXADoneCallback span). Waits for an XA sequence's optional ready callback and then queues sub_8006C204 for the next tick. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void sub_8006C280(void *player)
{
    typedef struct SfXaSequence {
        uint8_t (*ready)(void);
        int32_t *tracks;
        int32_t count;
        int32_t index;
    } SfXaSequence;
    typedef struct SfXaPlayer {
        void (*callback)(void *player);
        SfXaSequence *sequence;
    } SfXaPlayer;
    extern void sub_8006C204(void *player);
    uint8_t (*ready)(void) = ((SfXaPlayer *)player)->sequence->ready;

    if (ready == NULL || ready()) {
        SysExeTickQueueTimer(sub_8006C204, 1, (int32_t)player);
    }
}
#endif

/* 0x8006C2E4: sub_8006C2E4 (authored name kept because overlay bindings already call it; the demo SIPHON.MAP names the aligned routine SysSoundStartXAString (demo 0x8006CE28), uncertain). Starts an XA sequence: stops current XA, sets the player's callback to sub_8006C280, rewinds the sequence index and runs sub_8006C280. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void sub_8006C2E4(void *player)
{
    typedef struct SfXaSequence {
        uint8_t (*ready)(void);
        int32_t *tracks;
        int32_t count;
        int32_t index;
    } SfXaSequence;
    typedef struct SfXaPlayer {
        void (*callback)(void *player);
        SfXaSequence *sequence;
    } SfXaPlayer;
    extern void SysStopXA(void);
    extern void sub_8006C280(void *player);

    SysStopXA();
    ((SfXaPlayer *)player)->callback = sub_8006C280;
    ((SfXaPlayer *)player)->sequence->index = 0;
    sub_8006C280(player);
}
#endif

/* 0x80051684: ParticleSparkFence (prototype SIPHON.MAP name at the aligned position (prototype 0x800520CC); retail derives the kind from sub_800D0028). Spawns fence sparks toward the player: normalises the horizontal vector from the hit point to the player, emits ParticleHitWall with colour 0xFFC8C8 and stores the player-animation-derived kind (sub_800D0028 + 28) in the group byte at +38. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void ParticleSparkFence(int32_t *pos)
{
    typedef struct SfSparkVector {
        int32_t vx;
        int32_t vy;
        int32_t vz;
        int32_t pad;
    } SfSparkVector;
    extern uint8_t *ParticleHitWall(int32_t unused, SfOffset4 *pos, uint8_t *normal, uint32_t color);
    SfSparkVector dir;
    SfSparkVector target;
    int32_t kind;
    uint8_t *particle;

    kind = (int16_t)sub_800D0028(*(uint8_t **)(gObjPlayer + 8)) + 28;
    target = **(SfSparkVector **)(gObjPlayer + 12);
    target.vy = pos[1];
    dir.vx = target.vx - pos[0];
    dir.vy = target.vy - pos[1];
    dir.vz = target.vz - pos[2];
    GTEMath_VectorNormal((uint32_t)(uintptr_t)&dir, (uint32_t)(uintptr_t)&dir);
    particle = ParticleHitWall(-1, (SfOffset4 *)pos, (uint8_t *)&dir, 0xFFC8C8);
    if (particle != NULL) {
        particle[38] = kind;
    }
}
#endif

/* 0x80051768: ParticleElectricalSparkShow (prototype SIPHON.MAP name at the aligned position (prototype 0x800521DC)). Empty routine. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void ParticleElectricalSparkShow(void)
{
}
#endif

/* 0x80051770: ParticleElectricalSparkHide (prototype SIPHON.MAP name at the aligned position (prototype 0x800521E4)). Empty routine. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void ParticleElectricalSparkHide(void)
{
}
#endif

/* 0x80051778: ParticleElectricalSpark (prototype SIPHON.MAP name at the aligned position (prototype 0x800521EC)). Emits an electrical spark burst at a point: 1-8 particles with a life of 5-12, a fixed upward direction from rodata, smoke size 32, and wind -0x2000. Returns the particle group. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint8_t *ParticleElectricalSpark(int32_t unused, const SfOffset4 *pos, uint32_t color)
{
    extern SfOffset4 SfData_80011F60;
    extern int32_t gParticleSmokeSize;
    extern uint8_t *ParticlePoolAllocate(int32_t count, int32_t flags);
    extern void ParticleStart(uint8_t *particle, int32_t count);
    extern int rand(void);
    SfOffset4 dir = SfData_80011F60;
    int32_t count;
    int32_t life;
    uint8_t *particle;

    ParticleInitEmitterPoint(pos);
    count = (rand() & 7) + 1;
    life = (rand() & 7) + 5;
    ParticleInitAngle(1365, 0, 255);
    ParticleInitLifeColorFade(life, color);
    gParticleSmokeSize = 32;
    ParticleInitDirection((const SfVector3 *)&dir, 2047, 0);
    particle = ParticlePoolAllocate(count, 0);
    if (particle != 0) {
        particle[35] = 8;
        *(int16_t *)(particle + 26) = -8192;
        *(int32_t *)(particle + 44) = 7;
        *(int16_t *)(particle + 28) = 0;
        *(int32_t *)(particle + 48) = 3;
        ParticleStart(particle, count);
    }
    return particle;
}
#endif

/* 0x8003F2F0: sub_8003F2F0 (authored name; the prototype counterpart func_8003F8A0 (interface.c) is unnamed in the prototype SIPHON.MAP). Computes the target-cursor anchor for the object held in the player's record (runtime pointer at record offset 52): in states 1 and 2 it blends animation frames 0 and 13 3:1 with y negated, otherwise it copies the object's move position. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_8003F2F0(void *output)
{
    typedef struct SfVec32 { int32_t vx, vy, vz, pad; } SfVec32;
    typedef struct SfFrame { uint8_t unknown_00[20]; int32_t vx, vy, vz; } SfFrame;
    typedef struct SfAnim { uint8_t unknown_00[24]; SfFrame **frames; } SfAnim;
    typedef struct SfObj { uint8_t unknown_00[8]; SfAnim *anim; SfVec32 *move; uint8_t unknown_10[18]; uint8_t state; } SfObj;
    SfObj *obj = *(SfObj **)&gameObjectsInfo[**(int16_t **)(gObjPlayer + 20)].opaque24[16];
    SfVec32 a;
    SfVec32 b;

    if (obj->state == 1 || obj->state == 2) {
        a.vx = obj->anim->frames[0]->vx;
        a.vy = obj->anim->frames[0]->vy;
        a.vz = obj->anim->frames[0]->vz;
        a.vy = -a.vy;
        b.vx = obj->anim->frames[13]->vx;
        b.vy = obj->anim->frames[13]->vy;
        b.vz = obj->anim->frames[13]->vz;
        b.vy = -b.vy;
        ((SfVec32 *)output)->vx = (a.vx * 3 + b.vx) >> 2;
        ((SfVec32 *)output)->vy = (a.vy * 3 + b.vy) >> 2;
        ((SfVec32 *)output)->vz = (a.vz * 3 + b.vz) >> 2;
    } else {
        *(SfVec32 *)output = *obj->move;
    }
}
#endif

/* 0x8003D99C: sub_8003D99C (authored name; the prototype counterpart func_8003DF74 (interface.c) is unnamed in the prototype SIPHON.MAP). Grows or shrinks one radar line polygon pair (SfRadarLinePolysC) toward its target width from the point table at 0x80011B7C, resetting both lines to 0x04000400 when done. Returns 1 once the line has finished. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t sub_8003D99C(int32_t index, uint8_t grow)
{
    typedef struct SfIfacePoint { int16_t x; int16_t y; } SfIfacePoint;
    typedef struct SfIfaceLinePoly { uint32_t pad_0[4]; uint32_t xy0; uint32_t xy1; } SfIfaceLinePoly;
    extern const SfIfacePoint SfData_80011B7C[];
    extern SfIfaceLinePoly SfRadarLinePolysC[];
    const SfIfacePoint *point = &SfData_80011B7C[index];
    int32_t width;
    int32_t next;
    int32_t done;
    int32_t x;

    index *= 2;
    if (grow || SfRadarLinePolysC[index].xy0 != SfRadarLinePolysC[index].xy1) {
        width = (int16_t)SfRadarLinePolysC[index].xy1 - (int16_t)SfRadarLinePolysC[index].xy0;
        if (grow) {
            if (SfRadarLinePolysC[index].xy0 == SfRadarLinePolysC[index].xy1) {
                x = (point->x - 3) & 0xFFFF;
                SfRadarLinePolysC[index + 1].xy0 = x | (point->y << 16);
                SfRadarLinePolysC[index + 1].xy1 = x | ((point->y + 4) << 16);
                SfRadarLinePolysC[index].xy0 = x | ((point->y + 5) << 16);
            }
            next = width + 8;
            if (next > 52) {
                width = 53;
                done = 1;
            } else {
                width = next;
                done = 0;
            }
        } else {
            width -= 8;
            if (width < 0) {
                width = 0;
            }
            done = 0;
        }
        {
            int32_t px = point->x;
            SfRadarLinePolysC[index].xy1 = (uint16_t)(px + (width - 3)) | ((point->y + 5) << 16);
        }
        return done;
    }
    {
        SfIfaceLinePoly *p = SfRadarLinePolysC;
        int32_t line = index + 1;
        p[line].xy1 = 0x04000400;
        p[line].xy0 = 0x04000400;
        p[index].xy1 = 0x04000400;
        SfRadarLinePolysC[index].xy0 = 0x04000400;
        return 1;
    }
}
#endif

/* 0x8002E390: sub_8002E390 (authored name; the prototype counterpart func_8002CFC4 (object.c) is unnamed in the prototype SIPHON.MAP). Sets an object's state and propagates it to the linked reference object: posts message 20/5 when the reference is flagged, and when the new state is higher marks the reference, kills model type 52 references for state 0, records the attacker and applies DamageGOBJ type 15. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_8002E390(void *object, uint32_t state)
{
    typedef struct SfLsHealth { uint8_t unknown_00[4]; int16_t lastAttacker; uint8_t unknown_06[2]; int16_t health; uint8_t unknown_0A[2]; int16_t unknown_0C; } SfLsHealth;
    typedef struct SfLsAnim { uint8_t unknown_00[10]; uint8_t flags; } SfLsAnim;
    typedef struct SfLsObj { uint8_t flags0; uint8_t unknown_01; int16_t id; uint32_t state; SfLsAnim *anim; uint8_t unknown_0C[12]; SfLsHealth *health; } SfLsObj;
    typedef struct SfLsInfo { int32_t model; uint8_t unknown_04[44]; int32_t ref; SfLsObj *runtime; uint8_t unknown_38[20]; } SfLsInfo;
    typedef struct SfLsModel { int16_t type; uint8_t unknown_02[18]; } SfLsModel;
    extern SfLsInfo *sfLsInfos __asm__("gameObjectsInfo");
    extern SfLsModel *sfLsModels __asm__("gameObjectsModelInfo");
    extern void sfLsShowDetail(void *anim) __asm__("EGSAnimShowDetailDef");
    extern void sfLsPost(int32_t id, int32_t kind, int32_t from, int32_t to, int32_t a, int32_t b, int32_t c, int32_t d) __asm__("SysPostMessage");
    extern void sfLsDamage(int16_t from, int16_t by, int16_t to, int16_t amount, int16_t type) __asm__("DamageGOBJ");
    SfLsObj *gobj = object;
    SfLsAnim *anim = gobj->anim;
    int32_t ref = sfLsInfos[gobj->id].ref;
    SfLsObj *target;

    gobj->state = state;
    if (anim->flags & 8) {
        sfLsShowDetail(anim);
    }
    if (ref != -1) {
        target = sfLsInfos[ref].runtime;
        if (target->flags0 & 2) {
            sfLsPost(20, 5, gobj->id, ref, 0, 0, 0, 0);
        }
        if (target->state < state) {
            target->state = state;
            if (ref != 666 && sfLsModels[sfLsInfos[ref].model].type == 52 && state == 0) {
                if (target->anim->flags & 8) {
                    sfLsShowDetail(target->anim);
                }
                target->flags0 |= 0x80;
                target->health->health = 0;
            }
            target->health->unknown_0C = 0;
            target->health->lastAttacker = gobj->id;
            sfLsDamage(-1, gobj->id, target->id, target->health->health, 15);
        }
    }
}
#endif

/* 0x8001FB0C: sub_8001FB0C (authored name; the prototype counterpart func_8001F864 (gamecam.c) is unnamed in the prototype SIPHON.MAP). Applies a game-camera setup: projection angle, frame position from the eye vector and orientation toward the watch point, then runs sub_8001F1B8 and sub_80022120. Like the original, the non-scalar field-of-view path stores a 16-byte block into the 4-byte local, overrunning the saved-register slots. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t sub_8001FB0C(void *camera)
{
    typedef struct SfGcV4 { int32_t vx, vy, vz, pad; } SfGcV4;
    typedef struct SfGcCam {
        uint8_t **display;
        uint8_t unknown_004[432];
        int32_t posMode; int32_t unknown_1B8; SfGcV4 pos;
        uint8_t unknown_1CC[624];
        int32_t watchMode; int32_t unknown_440; SfGcV4 watch;
        uint8_t unknown_454[300];
        int32_t eyeMode; int32_t unknown_584; SfGcV4 eye;
        uint8_t unknown_598[1596];
        int32_t fovMode; int32_t unknown_BD8; SfGcV4 fov;
    } SfGcCam;
    extern int32_t sfGcSetAngle(uint8_t **display, int32_t angle) __asm__("EGSCameraSetProjectionAngle");
    extern int32_t sfGcSetPos(uint8_t *frame, int32_t relative, SfGcV4 *pos) __asm__("EGSFrameSetPosition");
    extern int32_t sfGcSetDir(uint8_t *frame, int32_t relative, SfGcV4 *dir, int32_t up) __asm__("EGSFrameSetOrientation");
    extern void sfGcA(void) __asm__("sub_8001F1B8");
    extern void sfGcB(void) __asm__("sub_80022120");
    SfGcCam *cam = camera;
    SfGcV4 pos;
    SfGcV4 eye;
    SfGcV4 at;
    SfGcV4 watch;
    SfGcV4 dir;
    int32_t fov;
    uint8_t *frame;

    if (cam->fovMode == 0) {
        fov = cam->fov.vx;
    } else {
        *(SfGcV4 *)&fov = cam->fov;
    }
    sfGcSetAngle(cam->display, fov);
    frame = *cam->display;
    if (cam->posMode == 0) {
        pos.vx = cam->pos.vx;
    } else {
        pos = cam->pos;
    }
    if (cam->eyeMode == 0) {
        eye.vx = cam->eye.vx;
    } else {
        eye = cam->eye;
    }
    at = eye;
    sfGcSetPos(frame, 0, &at);
    if (cam->watchMode == 0) {
        watch.vx = cam->watch.vx;
    } else {
        watch = cam->watch;
    }
    dir.vx = watch.vx - pos.vx;
    dir.vy = watch.vy - pos.vy;
    dir.vz = watch.vz - pos.vz;
    sfGcSetDir(frame, 0, &dir, 0);
    sfGcA();
    sfGcB();
    return 1;
}
#endif

/* 0x80030CC8: sub_80030CC8 (authored name; the prototype counterpart func_80031A0C (sniper.c) is unnamed in the prototype SIPHON.MAP). Sniper-camera setup: sets the projection angle, refreshes the frame info through CameraAccessFrameInfo and copies the optional 36-byte view matrix into the display frame. Like the original, the non-scalar projection path stores a 16-byte block into the 8-byte local, overrunning the saved-register slots. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t sub_80030CC8(void *camera)
{
    typedef struct SfSnQuad { int32_t w[4]; } SfSnQuad;
    typedef struct SfSnMatrix { int32_t w[9]; } SfSnMatrix;
    typedef struct SfSnCam {
        SfSnMatrix **display;
        uint8_t unknown_004[3024];
        int32_t projMode; int32_t unknown_BD8; SfSnQuad proj;
        uint8_t unknown_BEC[296];
        SfSnMatrix *view;
    } SfSnCam;
    extern int32_t sfSnSetAngle(SfSnMatrix **display, int32_t angle) __asm__("EGSCameraSetProjectionAngle");
    extern void sfSnAccess(void *camera, int32_t a, int32_t b, int32_t c) __asm__("CameraAccessFrameInfo");
    SfSnCam *cam = camera;
    int32_t proj[2];

    if (cam->projMode == 0) {
        proj[0] = cam->proj.w[0];
    } else {
        *(SfSnQuad *)proj = cam->proj;
    }
    sfSnSetAngle(cam->display, proj[0]);
    sfSnAccess(cam, 0, 0, 9);
    proj[1] = (int32_t)cam->view;
    if (proj[1]) {
        **cam->display = *(SfSnMatrix *)proj[1];
    }
    return 1;
}
#endif

/* 0x80089440: sub_80089440 (authored name; the prototype counterpart func_80087C28 (friendly.c) is unnamed in the prototype SIPHON.MAP). Classifies a found collision face by its height span relative to the reference Y and the vertical velocity, adding it to one of five 16-entry face groups and recording its mid height; returns when the target group is full. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_80089440(void *context, void *collect, void *found)
{
    typedef struct SfFcFace { int32_t unknown_00; int32_t y0; uint8_t unknown_08[12]; int32_t y1; uint8_t unknown_18[40]; int32_t mid; uint8_t unknown_44[8]; uint32_t kind; } SfFcFace;
    typedef struct SfFcGroup { int32_t count; SfFcFace *faces[16]; uint8_t unknown_44[40]; } SfFcGroup;
    typedef struct SfFcCollect { uint8_t unknown_000[36]; SfFcGroup groups[5]; uint8_t unknown_240[4]; int32_t vy; uint8_t unknown_248[12]; int32_t refY; } SfFcCollect;
    SfFcCollect *c = collect;
    SfFcFace *face = found;
    int32_t ref;
    int32_t mid;
    int32_t sum;
    int32_t lo;
    int32_t hi;

    ref = c->refY;
    sum = face->y0 + face->y1;
    if (sum >= 0) {
        mid = (sum >> 1) - ref;
    } else {
        mid = -(-sum >> 1) - ref;
    }
    if (face->y0 < face->y1) {
        lo = face->y0 - ref;
        hi = face->y1 - ref;
    } else {
        lo = face->y1 - ref;
        hi = face->y0 - ref;
    }
    if (face->kind >= 3 && ((c->vy >= 0 && hi >= 200 && lo <= c->vy + 224) || (hi >= c->vy + 200 && lo <= 224))) {
        if (c->groups[3].count >= 16) {
            return;
        }
        c->groups[3].faces[c->groups[3].count++] = face;
        face->mid = mid;
    } else if (face->kind >= 2 && lo < 80) {
        if (lo <= 32 && hi >= -48) {
            if (c->groups[0].count >= 16) {
                return;
            }
            c->groups[0].faces[c->groups[0].count++] = face;
            face->mid = mid;
        }
        if (c->groups[1].count >= 16) {
            return;
        }
        c->groups[1].faces[c->groups[1].count++] = face;
        face->mid = mid;
    } else if (face->kind >= 2 && hi >= 80 && lo <= 200) {
        if (c->groups[2].count >= 16) {
            return;
        }
        c->groups[2].faces[c->groups[2].count++] = face;
        face->mid = mid;
    } else if (face->kind >= 3 && hi >= 224 && lo <= 416) {
        if (c->groups[4].count >= 16) {
            return;
        }
        c->groups[4].faces[c->groups[4].count++] = face;
        face->mid = mid;
    }
}
#endif

/* 0x80024FFC: sub_80024FFC (authored name; the prototype counterpart func_80026B84 (player.c) is unnamed in the prototype SIPHON.MAP). Player use-object fix-up: when the camera reference is a model type 119 object it snaps the game camera to that object's position, then looks the player at the use target (or at its animation frame position with y negated while the target's runtime is still animating) unless the player's NPC state is 9. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_80024FFC(void *object, void *used, int32_t slot, int32_t camera)
{
    typedef struct SfPuV3 { int32_t x, y, z; } SfPuV3;
    typedef struct SfPuFrame { uint8_t unknown_00[20]; SfPuV3 pos; } SfPuFrame;
    typedef struct SfPuAnim { uint8_t unknown_00[12]; SfPuFrame *frame; } SfPuAnim;
    typedef struct SfPuObj { uint8_t unknown_00[8]; SfPuAnim *anim; uint8_t unknown_0C[22]; uint8_t npcState; } SfPuObj;
    typedef struct SfPuInfo { int32_t model; uint8_t unknown_04[20]; SfPuV3 t; uint8_t unknown_24[16]; SfPuObj *runtime; uint8_t unknown_38[20]; } SfPuInfo;
    typedef struct SfPuModel { int16_t type; uint8_t unknown_02[18]; } SfPuModel;
    extern SfPuInfo *sfPuInfos __asm__("gameObjectsInfo");
    extern SfPuModel *sfPuModels __asm__("gameObjectsModelInfo");
    extern int16_t sfPuTarget __asm__("SfUseInfoTarget");
    extern int32_t sfPuSnap(int32_t enabled, int32_t object, SfPuV3 *position, int32_t extra, int32_t option) __asm__("GameCameraSetModeSnapToWall");
    extern void sfPuTeleport(void *gobj, void *position, SfPuV3 *lookAt, int32_t roll) __asm__("MovementGobjTeleport_ByXZLookAtPoint");
    SfPuV3 pos;
    auto inline void sfPuInfoPos(int16_t id, SfPuV3 *out)
    {
        out->x = sfPuInfos[id].t.x;
        out->y = sfPuInfos[id].t.y;
        out->z = sfPuInfos[id].t.z;
    }
    auto inline void sfPuFixOn(int16_t id, int32_t extra, SfPuV3 *out)
    {
        out->x = sfPuInfos[id].t.x;
        out->y = sfPuInfos[id].t.y;
        out->z = sfPuInfos[id].t.z;
        sfPuSnap(1, 0, out, extra, 1);
    }
    auto inline int32_t sfPuInactive(int16_t id)
    {
        SfPuObj *runtime = sfPuInfos[id].runtime;
        int16_t result = 0;
        if (runtime == 0 || runtime->anim == 0) {
            result = 1;
        }
        return result;
    }

    if (camera != -1 && camera != 666 && sfPuModels[sfPuInfos[camera].model].type == 119) {
        sfPuFixOn(camera, slot, &pos);
    }
    if (sfPuInactive(sfPuTarget)) {
        sfPuInfoPos(sfPuTarget, &pos);
    } else {
        pos.x = ((SfPuObj *)used)->anim->frame->pos.x;
        pos.y = ((SfPuObj *)used)->anim->frame->pos.y;
        pos.z = ((SfPuObj *)used)->anim->frame->pos.z;
        pos.y = -pos.y;
    }
    if (((SfPuObj *)used)->npcState != 9) {
        sfPuTeleport(object, 0, &pos, 0);
    }
}
#endif

/* 0x800732D8: sub_800732D8 (authored name; the prototype counterpart func_80072E34 (cobj.c) is unnamed in the prototype SIPHON.MAP). Collision push-out: sums the contact normals whose Y is at least the physics minimum, then adds each qualifying normal scaled by -0xCCCC (or by 0x0CCCC000 / |sum| when there are several) to the output vector. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_800732D8(void *physics, void **contacts, int32_t count, void *out)
{
    typedef struct SfCcV4 { int32_t x, y, z, pad; } SfCcV4;
    typedef struct SfCcV3 { int32_t x, y, z; } SfCcV3;
    typedef struct SfCcContact { uint8_t unknown_00[68]; SfCcV3 normal; } SfCcContact;
    typedef struct SfCcPhys { uint8_t unknown_00[36]; int32_t minNormalY; } SfCcPhys;
    extern void sfCcModulus(SfCcV4 *v, int32_t *len) __asm__("EGSMath_VectorModulus");
    extern int32_t sfCcMul(int32_t a, int32_t b) __asm__("EGSMathFIXMul");
    SfCcV4 sum = { 0, 0, 0, 0 };
    SfCcV4 push;
    int32_t len;
    int32_t i;
    int32_t n = 0;
    int32_t scale;
    int32_t *v;

    for (i = 0; i < count; i++) {
        if (((SfCcContact *)contacts[i])->normal.y >= ((SfCcPhys *)physics)->minNormalY) {
            sum.x += ((SfCcContact *)contacts[i])->normal.x;
            sum.y += ((SfCcContact *)contacts[i])->normal.y;
            n++;
            sum.z += ((SfCcContact *)contacts[i])->normal.z;
        }
    }
    if (n > 0) {
        scale = 0xCCCC;
        if (n >= 2) {
            sfCcModulus(&sum, &len);
            scale = 0x0CCCC000 / len;
        }
        for (i = 0; i < count; i++) {
            if (((SfCcContact *)contacts[i])->normal.y >= ((SfCcPhys *)physics)->minNormalY) {
                v = &push.x;
                v[0] = sfCcMul(((SfCcContact *)contacts[i])->normal.x, -scale);
                v[1] = sfCcMul(((SfCcContact *)contacts[i])->normal.y, -scale);
                v[2] = sfCcMul(((SfCcContact *)contacts[i])->normal.z, -scale);
                ((SfCcV3 *)out)->x += push.x;
                ((SfCcV3 *)out)->y += push.y;
                ((SfCcV3 *)out)->z += push.z;
            }
        }
    }
}
#endif

/* 0x80032784: sub_80032784 (placeholder name kept because src/xport host callers reference sub_80032784; the prototype counterpart is TargetInitGobj (target.c) in the prototype SIPHON.MAP). Initialises a game object's target record (allocating 216 bytes when none is supplied): clears the 15-entry history, selects the 54-byte profile for the target kind, installs the kind's five action handlers and resets the target ids, timers and flags. Retail stores 0x80000000 at +168 and also resets the id at +92, unlike the prototype. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_80032784(void *object, void *info, int32_t kind, uint8_t reaction)
{
    typedef void (*SfTgAction)(void);
    typedef struct SfTgInfo {
        int16_t targetId;
        int16_t unknown_02;
        uint32_t flags;
        SfTgAction actions[5];
        SfTgAction extra;
        uint8_t unknown_20[16];
        uint8_t *profile;
        int16_t history[15];
        int16_t unknown_52;
        int16_t unknown_54;
        int16_t unknown_56;
        uint8_t unknown_58[2];
        int16_t unknown_5A;
        int16_t unknown_5C;
        int16_t unknown_5E;
        int16_t unknown_60;
        uint8_t unknown_62[66];
        int32_t unknown_A4;
        int32_t unknown_A8;
        int32_t reactionA;
        int32_t reactionB;
        uint8_t unknown_B4[8];
        int16_t unknown_BC;
        uint8_t unknown_BE[2];
        int32_t unknown_C0;
        uint8_t unknown_C4[8];
        int32_t startTick;
        int32_t lastTick;
        int32_t threat;
    } SfTgInfo;
    typedef struct SfTgObj { uint8_t unknown_00[20]; SfTgInfo *target; } SfTgObj;
    extern char SfTargetSourceFile[];
    extern uint8_t SfTargetProfiles[];
    extern int32_t sfTgTick __asm__("gExeTick");
    extern void *sfTgAlloc(int32_t size) __asm__("EGSMemMalloc");
    extern void sfTgAssert(int32_t enabled, int32_t code, char *file, int32_t line) __asm__("EGSDebugAssert");
    extern void sfTgA(void) __asm__("sub_80030DA8");
    extern void sfTgB(void) __asm__("sub_80030EEC");
    extern void sfTgC(void) __asm__("sub_80030FA4");
    extern void sfTgD(void) __asm__("sub_8003129C");
    extern void sfTgE(void) __asm__("sub_80031488");
    extern void sfTgF(void) __asm__("sub_80031858");
    SfTgInfo *target = info;
    int32_t i;

    if (target == 0) {
        target = sfTgAlloc(sizeof(SfTgInfo));
        if (target == 0) {
            sfTgAssert(1, 0, SfTargetSourceFile, 1345);
        }
    }
    ((SfTgObj *)object)->target = target;
    for (i = 0; i < 15; i++) {
        target->history[i] = 0;
    }
    target->profile = &SfTargetProfiles[kind * 54];
    if (kind == 1) {
        target->actions[0] = sfTgA;
        target->actions[1] = sfTgB;
        target->actions[2] = sfTgC;
        target->actions[3] = sfTgD;
        target->actions[4] = sfTgE;
        target->extra = 0;
    } else if (kind == 2) {
        target->actions[0] = sfTgA;
        target->actions[1] = sfTgB;
        target->actions[2] = sfTgC;
        target->actions[3] = sfTgD;
        target->actions[4] = sfTgE;
        target->extra = 0;
    } else if (kind == 3) {
        target->actions[0] = sfTgA;
        target->actions[1] = sfTgC;
        target->actions[2] = sfTgD;
        target->actions[3] = sfTgE;
        target->actions[4] = sfTgF;
        target->extra = 0;
    } else if (kind == 0) {
        target->actions[0] = 0;
    }
    target->reactionA = reaction;
    target->reactionB = reaction;
    target->unknown_A8 = 0x80000000;
    target->unknown_52 = 0;
    target->unknown_54 = 0;
    target->unknown_56 = 0;
    target->unknown_A4 = 0;
    target->unknown_60 = 0;
    target->unknown_02 = 0;
    target->threat = 0;
    target->unknown_C0 = 0;
    target->flags &= ~8;
    target->flags &= ~2;
    target->targetId = -1;
    target->unknown_BC = -1;
    target->unknown_5A = -1;
    target->unknown_5E = -1;
    target->unknown_5C = -1;
    target->startTick = sfTgTick;
    target->lastTick = sfTgTick;
    target->flags |= 1;
}
#endif

/* 0x800358DC: sub_800358DC (authored name; the prototype counterpart func_80036520 (joystick.c) is unnamed in the prototype SIPHON.MAP). Converts a stick vector to an XZ direction: analog input gets a dead zone below 56, normalisation at 127 and linear scaling in between; digital input yields 8-way unit components (2896 on diagonals, 4096 otherwise). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_800358DC(void *stick, uint8_t analog, void *direction)
{
    typedef struct SfJsV4 { int32_t x, y, z, pad; } SfJsV4;
    extern void sfJsModulus(SfJsV4 *v, int32_t *len) __asm__("EGSMath_VectorModulus");
    extern void sfJsNormal(SfJsV4 *in, SfJsV4 *out) __asm__("GTEMath_VectorNormal");
    SfJsV4 *in = stick;
    SfJsV4 *out = direction;
    int32_t len;

    if (analog) {
        *out = *in;
        out->y = 0;
        sfJsModulus(out, &len);
        if (len < 56) {
            out->x = 0;
            out->y = 0;
            out->z = 0;
        } else if (len >= 127) {
            sfJsNormal(out, out);
        } else {
            out->x = (out->x << 12) * (len - 55);
            out->y = (out->y << 12) * (len - 55);
            out->z = (out->z << 12) * (len - 55);
            out->x = out->x / (len * 72);
            out->y = out->y / (len * 72);
            out->z = out->z / (len * 72);
        }
        return;
    }
    out->y = 0;
    if (in->x != 0 && in->z != 0) {
        out->x = in->x > 0 ? 2896 : in->x < 0 ? -2896 : 0;
        out->z = in->z > 0 ? 2896 : in->z < 0 ? -2896 : 0;
    } else {
        out->x = in->x > 0 ? 4096 : in->x < 0 ? -4096 : 0;
        out->z = in->z > 0 ? 4096 : in->z < 0 ? -4096 : 0;
    }
}
#endif

/* 0x800876F0: sub_800876F0 (placeholder name kept because src/xport host drafts reference it; the prototype counterpart func_80086474 (text.c) is unnamed in the prototype SIPHON.MAP). Text glyph lookup: maps a character code to its glyph index for the normal or mini font, using the upper-case, lower-case, digit and punctuation glyph tables through two switch jump tables. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint8_t sub_800876F0(uint8_t c, uint8_t *chPtr, uint8_t mini)
{
    typedef struct SfTextGlyphChar {
        uint8_t opaque00[8];
        int16_t w;
        int16_t h;
        uint8_t opaque0c[2];
        uint8_t u;
        uint8_t v;
    } SfTextGlyphChar;
    typedef uint8_t SfGlyph[3];
    extern SfGlyph SfTextGlyphsUpper[];
    extern SfGlyph SfTextGlyphsLower[];
    extern SfGlyph SfTextGlyphsDigits[];
    extern SfGlyph SfTextMiniGlyphsLetters[];
    extern SfGlyph SfTextMiniGlyphsDigits[];
    extern uint8_t SfTextPunctGlyphs[];
    SfTextGlyphChar *ch = (SfTextGlyphChar *)chPtr;
    uint8_t *glyph;
    uint8_t u;
    uint8_t v;
    uint8_t w;
    int32_t r;

    if (mini) {
        switch (c) {
        case 'a' ... 'z':
            glyph = SfTextMiniGlyphsLetters[c - 'a'];
            break;
        case 'A' ... 'Z':
            glyph = SfTextMiniGlyphsLetters[c - 'A'];
            break;
        case '0' ... '9':
            glyph = SfTextMiniGlyphsDigits[c - '0'];
            break;
        case ':':
            glyph = SfTextPunctGlyphs + 44;
            break;
        case '?':
            glyph = SfTextPunctGlyphs + 52;
            break;
        case '!':
            glyph = SfTextPunctGlyphs + 56;
            break;
        case '.':
            glyph = SfTextPunctGlyphs + 48;
            break;
        case ',':
            glyph = SfTextPunctGlyphs + 68;
            break;
        case '\'':
            glyph = SfTextPunctGlyphs + 60;
            break;
        case '"':
            glyph = SfTextPunctGlyphs + 64;
            break;
        case '-':
            glyph = SfTextPunctGlyphs + 72;
            break;
        default:
            glyph = 0;
            break;
        }
        ch->h = 6;
    } else {
        switch (c) {
        case 'a' ... 'z':
            glyph = SfTextGlyphsLower[c - 'a'];
            break;
        case 'A' ... 'Z':
            glyph = SfTextGlyphsUpper[c - 'A'];
            break;
        case '0' ... '9':
            glyph = SfTextGlyphsDigits[c - '0'];
            break;
        case ':':
            glyph = SfTextPunctGlyphs;
            break;
        case '?':
            glyph = SfTextPunctGlyphs + 12;
            break;
        case '!':
            glyph = SfTextPunctGlyphs + 16;
            break;
        case '.':
            glyph = SfTextPunctGlyphs + 8;
            break;
        case '/':
            glyph = SfTextPunctGlyphs + 4;
            break;
        case ',':
            glyph = SfTextPunctGlyphs + 28;
            break;
        case '\'':
            glyph = SfTextPunctGlyphs + 20;
            break;
        case '"':
            glyph = SfTextPunctGlyphs + 24;
            break;
        case '-':
            glyph = SfTextPunctGlyphs + 32;
            break;
        case '(':
            glyph = SfTextPunctGlyphs + 36;
            break;
        case ')':
            glyph = SfTextPunctGlyphs + 40;
            break;
        default:
            glyph = 0;
            break;
        }
        ch->h = 8;
    }
    if (glyph != 0) {
        u = glyph[0];
        v = glyph[1];
        w = glyph[2];
        ch->u = u;
        ch->w = w;
        ch->v = v;
        r = w;
        if (mini) {
            return r + 1;
        }
        return r + 2;
    }
    ch->w = 0;
    return 0;
}
#endif

/* 0x8004B20C: sub_8004B20C (placeholder name kept because src/xport host drafts reference it; the prototype counterpart func_8004BC70 (movement.c) is unnamed in the prototype SIPHON.MAP). Joystick-driven character turn and move: converts the stick through sub_80038E1C, takes the heading with ratan2, interpolates the object's facing toward it and scales the forward velocity by the stick magnitude. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_8004B20C(uint8_t *gobj, int32_t *out)
{
    typedef struct SfMvVec { int32_t vx, vy, vz, pad; } SfMvVec;
    typedef struct SfMvCharMove {
        int32_t turnSnap;
        int32_t turnRate;
        uint8_t opaque08[16];
        SfMvVec vel;
        uint8_t opaque28[20];
        int32_t type;
        int32_t prevType;
    } SfMvCharMove;
    typedef struct SfMvInfo {
        uint8_t opaque000[192];
        int32_t pos[4];
        int32_t delta[4];
        int32_t vel[4];
        uint8_t opaque0f0[164];
        uint32_t edgeFlags;
        SfMvCharMove *charMove;
    } SfMvInfo;
    typedef struct SfMvCas {
        uint32_t flags;
        uint8_t opaque04[4];
        uint8_t active;
    } SfMvCas;
    typedef struct SfMvGobj {
        uint8_t opaque00[12];
        SfMvInfo *move;
        SfMvCas *cas;
    } SfMvGobj;
    typedef struct SfMvObjectInfo {
        uint8_t opaque00[52];
        void *runtime;
        uint8_t opaque38[20];
    } SfMvObjectInfo;
    extern SfMvObjectInfo *sfMvObjects __asm__("gameObjectsInfo");
    extern int32_t sfMvJoystickId __asm__("gCASJoystickGobjID");
    extern void sfMvJoystickTurn(int32_t *out) __asm__("sub_80038E1C");
    auto inline void sfMvArctan(int32_t x, int32_t z, int32_t *result);
    auto inline void sfMvArctan(int32_t x, int32_t z, int32_t *result)
    {
        *result = ratan2(x, z);
    }
    SfMvGobj *g = (SfMvGobj *)gobj;
    SfMvInfo *move = g->move;
    SfMvCharMove *cm = move->charMove;
    SfMvVec angle;
    SfMvVec d;
    int32_t target;
    int32_t step;
    int32_t remain;
    int32_t yaw;
    int32_t speed;

    if ((move->edgeFlags & 0x104) != 4) {
        return;
    }
    if ((void *)gobj == sfMvObjects[sfMvJoystickId].runtime) {
        sfMvJoystickTurn(out);
        return;
    }
    *(SfMvVec *)out = cm->vel;
    if (out[0] == 0 && out[1] == 0 && out[2] == 0) {
        return;
    }
    d.vx = g->move->delta[0] >= 0 ? g->move->delta[0] >> 12 : -(-g->move->delta[0] >> 12);
    d.vy = g->move->delta[1] >= 0 ? g->move->delta[1] >> 12 : -(-g->move->delta[1] >> 12);
    d.vz = g->move->delta[2] >= 0 ? g->move->delta[2] >> 12 : -(-g->move->delta[2] >> 12);
    angle.vx = g->move->pos[0] + d.vx;
    if (angle.vx > 2048) {
        angle.vx -= 4096;
    } else if (angle.vx < -2048) {
        angle.vx += 4096;
    }
    angle.vy = g->move->pos[1] + d.vy;
    if (angle.vy > 2048) {
        angle.vy -= 4096;
    } else if (angle.vy < -2048) {
        angle.vy += 4096;
    }
    angle.vz = g->move->pos[2] + d.vz;
    if (angle.vz > 2048) {
        angle.vz -= 4096;
    } else if (angle.vz < -2048) {
        angle.vz += 4096;
    }
    yaw = angle.vy;
    sfMvArctan(out[0], out[2], &target);
    if ((g->cas->flags & 0x4000000)
        || ((cm->type == 5 || (uint32_t)(cm->type - 8) < 2)
            && !(cm->prevType == 5 || (uint32_t)(cm->prevType - 8) < 2))
        || g->cas->active == 9) {
        speed = 0;
    } else if ((cm->type == 5 || (uint32_t)(cm->type - 8) < 2)
               && (cm->prevType == 5 || (uint32_t)(cm->prevType - 8) < 2)) {
        speed = cm->turnSnap;
    } else {
        speed = cm->turnRate;
    }
    EGSGeometry_AngleInterpolate(yaw, target, speed, 1, &step, &remain);
    step <<= 12;
    if (speed == 0x1000) {
        g->move->delta[1] += step;
    } else {
        g->move->vel[1] += step;
    }
}
#endif

/* 0x8004AE84: sub_8004AE84 (placeholder name kept because src/xport host drafts reference it; the prototype counterpart func_8004B8E8 (movement.c) is unnamed in the prototype SIPHON.MAP). Movement integration step: adds the translation and rotation velocities to the object's position and rotation, clamping each delta component to the configured limits and recording edge flags. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_8004AE84(uint8_t *gobj)
{
    typedef struct SfMvVec { int32_t vx, vy, vz, pad; } SfMvVec;
    typedef struct SfMvInfo {
        uint8_t opaque000[32];
        SfMvVec transVel;
        uint8_t opaque030[112];
        SfMvVec rotVel;
        uint8_t opaque0b0[16];
        SfMvVec pos;
        SfMvVec delta;
        uint8_t opaque0e0[180];
        uint32_t edgeFlags;
    } SfMvInfo;
    typedef struct SfMvCas {
        uint32_t flags;
        uint8_t opaque04[4];
        uint8_t active;
    } SfMvCas;
    typedef struct SfMvGobj {
        uint8_t opaque00[12];
        SfMvInfo *move;
        SfMvCas *cas;
    } SfMvGobj;
    extern void sfMvModulus(SfMvVec *v, int32_t *len) __asm__("EGSMath_VectorModulus");
    auto inline void sfMvClampAbs(int32_t *v, int32_t limit);
    auto inline void sfMvClampAbs(int32_t *v, int32_t limit)
    {
        int32_t x = *v;

        if (x > limit) {
            *v = limit;
        } else if (x < -limit) {
            *v = -limit;
        } else {
            *v = x;
        }
    }
    SfMvGobj *g = (SfMvGobj *)gobj;
    SfMvVec angle;
    SfMvVec add = { 0, 0, 0, 0 };
    SfMvVec d;
    int32_t speed;

    d.vx = g->move->delta.vx >= 0 ? g->move->delta.vx >> 12 : -(-g->move->delta.vx >> 12);
    d.vy = g->move->delta.vy >= 0 ? g->move->delta.vy >> 12 : -(-g->move->delta.vy >> 12);
    d.vz = g->move->delta.vz >= 0 ? g->move->delta.vz >> 12 : -(-g->move->delta.vz >> 12);
    angle.vx = g->move->pos.vx + d.vx;
    if (angle.vx > 2048) {
        angle.vx -= 4096;
    } else if (angle.vx < -2048) {
        angle.vx += 4096;
    }
    angle.vy = g->move->pos.vy + d.vy;
    if (angle.vy > 2048) {
        angle.vy -= 4096;
    } else if (angle.vy < -2048) {
        angle.vy += 4096;
    }
    angle.vz = g->move->pos.vz + d.vz;
    if (angle.vz > 2048) {
        angle.vz -= 4096;
    } else if (angle.vz < -2048) {
        angle.vz += 4096;
    }
    angle.vz <<= 12;
    if ((g->cas->flags & 8) && g->cas->active == 1 && !(g->move->edgeFlags & 0x100)) {
        d = g->move->transVel;
        d.vy = 0;
        sfMvModulus(&d, &speed);
        if (angle.vz > 0x4FA4F ? speed >= 0x3321 : speed > 0xB320) {
            SfMvVec rv;
            int32_t bank;

            rv = g->move->rotVel;
            bank = -rv.vy * 4;
            sfMvClampAbs(&bank, 0xC16C1);
            add.vz = bank - angle.vz;
            add.vz = add.vz >= 0 ? add.vz >> 3 : -(-add.vz >> 3);
        } else {
            add.vz = angle.vz >= 0 ? -(angle.vz >> 1) : -angle.vz >> 1;
        }
    } else {
        add.vz = angle.vz >= 0 ? -(angle.vz >> 1) : -angle.vz >> 1;
    }
    g->move->delta.vx += add.vx;
    g->move->delta.vy += add.vy;
    g->move->delta.vz += add.vz;
}
#endif

/* 0x80035F4C: sub_80035F4C (placeholder name kept because src/xport host drafts reference it; the prototype counterpart func_800369AC (joystick.c) is unnamed in the prototype SIPHON.MAP). Joystick local/world vector transform: builds a yaw-only basis from the camera frame matrix (choosing the X or Z axis by tilt) and transforms a vector from camera-local to world space or back, returning zero for a zero XZ input. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_80035F4C(SfTransformVector4 *local, SfTransformVector4 *world, uint8_t toWorld)
{
    typedef struct SfJsVec { int32_t vx, vy, vz, pad; } SfJsVec;
    typedef struct SfJsMatrix { int16_t m[3][3]; int32_t t[3]; } SfJsMatrix;
    typedef struct SfJsDisplay { SfJsMatrix *frame; } SfJsDisplay;
    typedef struct SfJsCamera { SfJsDisplay *display; } SfJsCamera;
    extern SfJsCamera *sfJsCamera __asm__("gCamera");
    SfJsVec x;
    SfJsVec y;
    SfJsVec z;
    SfJsMatrix m;
    int32_t *px;
    int32_t *pz;

    if (toWorld == 1 && local->x == 0 && local->z == 0) {
        world->x = 0;
        world->y = 0;
        world->z = 0;
        return;
    }
    if (toWorld == 0 && world->x == 0 && world->z == 0) {
        local->x = 0;
        local->y = 0;
        local->z = 0;
        return;
    }
    m.m[0][0] = sfJsCamera->display->frame->m[0][0];
    m.m[0][1] = -sfJsCamera->display->frame->m[0][1];
    m.m[0][2] = sfJsCamera->display->frame->m[0][2];
    m.m[1][0] = -sfJsCamera->display->frame->m[1][0];
    m.m[1][1] = sfJsCamera->display->frame->m[1][1];
    m.m[1][2] = -sfJsCamera->display->frame->m[1][2];
    m.m[2][0] = sfJsCamera->display->frame->m[2][0];
    m.m[2][1] = -sfJsCamera->display->frame->m[2][1];
    m.m[2][2] = sfJsCamera->display->frame->m[2][2];
    x.vx = m.m[0][0];
    x.vy = m.m[1][0];
    x.vz = m.m[2][0];
    y.vx = m.m[0][1];
    y.vy = m.m[1][1];
    y.vz = m.m[2][1];
    z.vx = m.m[0][2];
    z.vy = m.m[1][2];
    z.vz = m.m[2][2];
    if ((x.vy < 0 ? -x.vy : x.vy) >= 0xB50) {
        x.vx = z.vz;
        z.vy = 0;
        x.vy = 0;
        x.vz = -z.vx;
    } else {
        x.vy = 0;
        z.vx = -x.vz;
        z.vy = 0;
        z.vz = x.vx;
    }
    if (toWorld == 1) {
        px = &x.vx;
        px[0] = EGSMathFIXMul(x.vx, local->x);
        px[1] = EGSMathFIXMul(x.vy, local->x);
        px[2] = EGSMathFIXMul(x.vz, local->x);
        pz = &z.vx;
        pz[0] = EGSMathFIXMul(z.vx, local->z);
        pz[1] = EGSMathFIXMul(z.vy, local->z);
        pz[2] = EGSMathFIXMul(z.vz, local->z);
        world->x = x.vx + z.vx;
        world->y = x.vy + z.vy;
        world->z = x.vz + z.vz;
    } else {
        local->x = EGSMathFIXMul(world->x, x.vx) + EGSMathFIXMul(world->y, x.vy)
                   + EGSMathFIXMul(world->z, x.vz);
        local->y = 0;
        local->z = EGSMathFIXMul(world->x, z.vx) + EGSMathFIXMul(world->y, z.vy)
                   + EGSMathFIXMul(world->z, z.vz);
    }
}
#endif

/* 0x80087208: sub_80087208 (placeholder name kept because src/xport host drafts reference it; the prototype counterpart func_80085F98 (text.c) is unnamed in the prototype SIPHON.MAP). Typewriter text reveal: advances the visible character count from the start tick and speed, plays the reveal blip (SysPlaySong 5 with channel 3 in system state 7, otherwise 4) once per tick, flashes the leading characters white and fades every shown character toward the string colour. Returns 1 while the string is still changing. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t sub_80087208(void *arg)
{
    typedef struct SfTextChar { uint8_t pad0[20]; uint8_t r, g, b; uint8_t pad23[21]; } SfTextChar;
    typedef struct SfTextStr {
        SfTextChar *chars;
        int32_t startTick;
        int32_t pad8;
        uint16_t length;
        uint16_t pad14;
        uint8_t r, g, b, pad19;
        uint8_t flags;
        uint8_t pad21;
        uint16_t speed;
    } SfTextStr;
    extern int32_t sfTxTick __asm__("gSystemTick");
    extern int32_t sfTxState __asm__("gSystemState");
    extern int32_t SfTextRevealSoundTick;
    extern void sfTxPlaySong(int32_t, int32_t, int32_t, int32_t) __asm__("SysPlaySong");
    SfTextStr *s = (SfTextStr *)arg;
    int32_t t;
    int32_t shown;
    int32_t lead;
    int32_t count;
    int32_t i;
    int32_t j;
    uint8_t dr;
    uint8_t dg;
    uint8_t db;
    SfTextChar *ch;

    t = sfTxTick;
    t -= s->startTick;
    if (!(s->flags & 2)) {
        t = t * s->speed;
        t = (t >= 0) ? t >> 12 : -(-t >> 12);
    }
    if (s->length < t) {
        shown = s->length;
    } else {
        if (s->length != 0 && sfTxTick != SfTextRevealSoundTick &&
            ((s->flags & 4) || sfTxState == 4)) {
            SfTextRevealSoundTick = sfTxTick;
            if (sfTxState == 7) {
                sfTxPlaySong(5, 3, 0, 0);
            } else {
                sfTxPlaySong(5, 4, 0, 0);
            }
        }
        shown = t;
    }
    lead = s->speed >> 12;
    if (shown + lead >= 0 && shown < s->length) {
        count = (s->flags & 2) ? 1 : lead;
        for (i = 0; i < count; i++) {
            j = shown + i;
            if (j >= s->length) {
                break;
            }
            if (j >= 0) {
                ch = &s->chars[j];
                ch->r = 0xFF;
                ch->g = 0xFF;
                ch->b = 0xFF;
            }
        }
    }
    ch = s->chars;
    for (i = 0; i < shown; i++, ch++) {
        dr = (s->r - ch->r) / 4;
        dg = (s->g - ch->g) / 4;
        db = (s->b - ch->b) / 4;
        if (dr) {
            ch->r += dr;
        } else if (ch->r < s->r) {
            ch->r++;
        } else if (ch->r > s->r) {
            ch->r--;
        }
        if (dg) {
            ch->g += dg;
        } else if (ch->g < s->g) {
            ch->g++;
        } else if (ch->g > s->g) {
            ch->g--;
        }
        if (db) {
            ch->b += db;
        } else if (ch->b < s->b) {
            ch->b++;
        } else if (ch->b > s->b) {
            ch->b--;
        }
    }
    ch--;
    if (shown != s->length || ch->r != s->r || ch->b != s->g || ch->g != s->b) {
        return 1;
    }
    return 0;
}
#endif

/* 0x8006DAE0: sub_8006DAE0 (placeholder name kept because src/xport host drafts reference it; the prototype counterpart func_8006DDB4 (collision.c) is unnamed in the prototype SIPHON.MAP). Collision detector follow update: transforms each attached detector's offset through its frame (or the object's animation frame), stores the object-relative position in the detector's movement info, and in mode 3 limits the follow detector's step to 16 units. Returns 1. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t sub_8006DAE0(void *arg)
{
    typedef struct SfCdVec { int32_t vx, vy, vz, pad; } SfCdVec;
    typedef struct SfCdDet {
        void *frame;
        SfCdVec offset;
        uint8_t pad20[40];
        SfCdVec cur;
        uint8_t pad76[48];
        SfCdVec next;
        SfCdVec delta;
        uint8_t pad156[216];
        struct SfCdDet *link;
    } SfCdDet;
    typedef struct SfCdInfo {
        int32_t mode;
        uint8_t pad4[32];
        SfCdDet *follow;
        uint8_t pad40[12];
        SfCdDet *anim;
        SfCdDet *push;
    } SfCdInfo;
    typedef struct SfCdRuntime { SfCdVec pos; uint8_t pad16[400]; SfCdInfo *info; } SfCdRuntime;
    typedef struct SfCdAnim { uint8_t pad0[12]; void *frame; } SfCdAnim;
    typedef struct SfCdObj { uint8_t pad0[8]; SfCdAnim *anim; SfCdRuntime *rt; } SfCdObj;
    extern const SfCdVec sfCdZero __asm__("SfCollisionZeroQuad");
    extern void sfCdTransform(SfCdVec *, void *, void *, SfCdVec *) __asm__("EGSFrameTransformPoint");
    extern void sfCdUpdateCurrent(SfCdVec *) __asm__("MovementBasicInfoUpdateCurrent");
    extern void sfCdUpdate(SfCdVec *, SfCdVec *) __asm__("MovementBasicInfoUpdate");
    extern void sfCdModulus(SfCdVec *, int32_t *) __asm__("EGSMath_VectorModulus");
    extern void sfCdScale(SfCdVec *, int32_t, SfCdVec *) __asm__("EGSMathINT_VectorScaleToLength");
    SfCdObj *obj = (SfCdObj *)arg;
    SfCdVec pos;
    SfCdVec off = sfCdZero;
    SfCdVec world;
    SfCdVec rel;
    SfCdVec d;
    int32_t len;
    SfCdInfo *info;
    SfCdDet *det;

    info = obj->rt->info;
    pos = obj->rt->pos;
    det = info->follow;
    if (det != NULL) {
        sfCdTransform(&det->offset, det->frame, NULL, &world);
        rel.vx = world.vx - pos.vx;
        rel.vy = world.vy - pos.vy;
        rel.vz = world.vz - pos.vz;
        rel.vx += off.vx;
        rel.vy += off.vy;
        rel.vz += off.vz;
        sfCdUpdateCurrent(&det->cur);
        sfCdUpdate(&det->cur, &rel);
        if (obj->rt->info->mode == 3) {
            d.vx = det->next.vx - det->cur.vx;
            d.vy = det->next.vy - det->cur.vy;
            d.vz = det->next.vz - det->cur.vz;
            sfCdModulus(&d, &len);
            if (len > 16) {
                sfCdScale(&det->delta, 16, &d);
            }
            rel.vx = det->cur.vx + d.vx;
            rel.vy = det->cur.vy + d.vy;
            rel.vz = det->cur.vz + d.vz;
            sfCdUpdate(&det->cur, &rel);
        }
    }
    det = info->anim;
    if (det != NULL) {
        sfCdTransform(&det->offset, obj->anim->frame, NULL, &world);
        rel.vx = world.vx - pos.vx;
        rel.vy = world.vy - pos.vy;
        rel.vz = world.vz - pos.vz;
        sfCdUpdateCurrent(&det->cur);
        sfCdUpdate(&det->cur, &rel);
    }
    for (det = info->push; det != NULL; det = det->link) {
        if (det != info->follow) {
            sfCdTransform(&det->offset, det->frame, NULL, &world);
            rel.vx = world.vx - pos.vx;
            rel.vy = world.vy - pos.vy;
            rel.vz = world.vz - pos.vz;
            rel.vx += off.vx;
            rel.vy += off.vy;
            rel.vz += off.vz;
            sfCdUpdateCurrent(&det->cur);
            sfCdUpdate(&det->cur, &rel);
        }
    }
    return 1;
}
#endif

/* 0x8001E350: sub_8001E350 (placeholder name kept because src/xport host drafts reference it; the prototype counterpart func_8001E218 (gamecam.c) is unnamed in the prototype SIPHON.MAP). Game camera orbit placement: derives the view direction from the camera angle, backs the eye off by the camera distance from the offset focus point, and in camera-control mode 1 steps the eye at most 16 units toward the position target before storing eye, unit scale and the move info. When the distance mode is non-zero it copies the whole 16-byte distance record into a 4-byte local, as the retail code does. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t sub_8001E350(void)
{
    typedef struct SfGcVec { int32_t vx, vy, vz, pad; } SfGcVec;
    typedef struct SfGcSVec { int16_t vx, vy, vz, pad; } SfGcSVec;
    typedef struct SfGcMat { int16_t m[3][3]; int32_t t[3]; } SfGcMat;
    typedef struct SfGcParam { int32_t mode; int32_t pad4; SfGcVec value; } SfGcParam;
    typedef struct SfGcCamera {
        uint8_t pad0[436];
        int32_t posMode;
        uint8_t pad440[52];
        SfGcVec posTarget;
        uint8_t pad508[1548];
        SfGcParam dist;
        uint8_t pad2080[300];
        SfGcParam angle;
        uint8_t pad2404[952];
        SfGcVec eye;
        uint8_t pad3372[4];
        SfGcVec scale;
        uint8_t reset;
    } SfGcCamera;
    typedef struct SfGcState {
        uint8_t pad0[88];
        int32_t mode;
        uint8_t pad92[44];
        int32_t offX, offY, offZ;
    } SfGcState;
    extern SfGcCamera *sfGcCamera __asm__("gCamera");
    extern SfGcVec sfGcScaleInit __asm__("SfByte_800101D0");
    extern SfGcState sfGcState __asm__("sf_game_camera_control");
    extern int32_t sfGcFixMul(int32_t, int32_t) __asm__("EGSMathFIXMul");
    extern void sfGcFrameInfo(SfGcCamera *, int32_t, int32_t, int32_t) __asm__("CameraAccessFrameInfo");
    extern void sfGcMoveInfo(SfGcCamera *, int32_t, int32_t, int32_t) __asm__("CameraAccessMoveInfo");
    extern void sfGcModulus(SfGcVec *, int32_t *) __asm__("EGSMath_VectorModulus");
    extern void sfGcNormal(SfGcVec *, SfGcVec *) __asm__("GTEMath_VectorNormal");
    extern void sfGcRotMatrixYXZ(SfGcSVec *, SfGcMat *) __asm__("RotMatrixYXZ");
    SfGcVec cur;
    SfGcVec angle;
    SfGcVec dir;
    SfGcVec off;
    SfGcVec eye;
    SfGcVec scale;

    scale = sfGcScaleInit;
    if (sfGcCamera->angle.mode == 0) {
        angle.vx = sfGcCamera->angle.value.vx;
    } else {
        angle = sfGcCamera->angle.value;
    }
    {
        SfGcVec *a = &angle;
        SfGcVec *d = &dir;
        {
            SfGcMat m;
            SfGcSVec rot;

            rot.vx = -a->vx;
            rot.vy = a->vy;
            rot.vz = -a->vz;
            sfGcRotMatrixYXZ(&rot, &m);
            m.m[0][1] = -m.m[0][1];
            m.m[1][0] = -m.m[1][0];
            m.m[1][2] = -m.m[1][2];
            m.m[2][1] = -m.m[2][1];
            d->vx = m.m[0][2];
            d->vy = m.m[1][2];
            d->vz = m.m[2][2];
        }
    }    {
        int32_t dist;

        if (sfGcCamera->dist.mode == 0) {
            dist = sfGcCamera->dist.value.vx;
        } else {
            *(SfGcVec *)&dist = sfGcCamera->dist.value;
        }
        off.vx = sfGcFixMul(dir.vx, dist);
        off.vy = sfGcFixMul(dir.vy, dist);
        off.vz = sfGcFixMul(dir.vz, dist);
    }
    sfGcFrameInfo(sfGcCamera, 0, 1, 1);
    cur = sfGcCamera->eye;
    cur.vx += sfGcState.offX;
    cur.vy += sfGcState.offY;
    cur.vz += sfGcState.offZ;
    eye.vx = cur.vx - off.vx;
    eye.vy = cur.vy - off.vy;
    eye.vz = cur.vz - off.vz;
    if (sfGcState.mode == 1) {
        SfGcVec p;
        SfGcVec delta;
        int32_t len;

        if (sfGcCamera->posMode == 0) {
            p.vx = sfGcCamera->posTarget.vx;
        } else {
            p = sfGcCamera->posTarget;
        }
        delta.vx = p.vx - eye.vx;
        delta.vy = p.vy - eye.vy;
        delta.vz = p.vz - eye.vz;
        sfGcModulus(&delta, &len);
        if (len > 16) {
            sfGcNormal(&delta, &delta);
            delta.vx = sfGcFixMul(delta.vx, 16);
            delta.vy = sfGcFixMul(delta.vy, 16);
            delta.vz = sfGcFixMul(delta.vz, 16);
            eye.vx += delta.vx;
            eye.vy += delta.vy;
            eye.vz += delta.vz;
        } else {
            eye = p;
        }
    }
    scale.vx = 1;
    scale.vy = 1;
    scale.vz = 1;
    sfGcCamera->eye = eye;
    sfGcCamera->scale = scale;
    sfGcCamera->reset = 0;
    sfGcMoveInfo(sfGcCamera, 1, 0, 1);
    return 1;
}
#endif

/* 0x8001E8A4: sub_8001E8A4 (placeholder name kept because src/xport host drafts reference it; the prototype counterpart func_8001E76C (gamecam.c) is unnamed in the prototype SIPHON.MAP). Game camera cut: fetches the camera move info, snaps every camera parameter (position, look, eye, distance, angle, roll and field of view) straight to its target, refreshes the watch point and orbit placement, resets the move target and scale, then rebuilds the view on the scratchpad stack. Keeps the retail 16-byte copies into the 4-byte distance and field-of-view slots. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_8001E8A4(void)
{
    typedef struct SfCcVec { int32_t vx, vy, vz, pad; } SfCcVec;
    typedef struct SfCcParam { int32_t mode; uint8_t pad4[52]; SfCcVec target; } SfCcParam;
    typedef struct SfCcCamera {
        uint8_t pad0[436];
        SfCcParam pos;
        uint8_t pad508[252];
        SfCcParam look;
        uint8_t pad832[576];
        SfCcParam eye;
        uint8_t pad1480[576];
        SfCcParam dist;
        uint8_t pad2128[252];
        SfCcParam angle;
        uint8_t pad2452[252];
        SfCcParam roll;
        uint8_t pad2776[252];
        SfCcParam fov;
        uint8_t pad3100[256];
        SfCcVec moveTarget;
        uint8_t pad3372[4];
        SfCcVec moveScale;
        uint8_t moveReset;
    } SfCcCamera;
    extern SfCcCamera *sfCcCamera __asm__("gCamera");
    extern void sfCcMoveInfo(SfCcCamera *, int32_t, int32_t, int32_t) __asm__("CameraAccessMoveInfo");
    extern int32_t sfCcOrbit(int32_t) __asm__("sub_8001E350");
    extern void sfCcWatch(SfCcVec *) __asm__("sub_8001E710");
    extern void sub_8001D9A4(void);
    extern void sub_8001E314(void);
    extern void sub_8001B51C(void);
    extern void sub_80020258(void);
    SfCcVec pos;
    SfCcVec look;
    SfCcVec angle;
    SfCcVec roll;
    SfCcVec watch;
    SfCcVec eye;
    SfCcVec ones;
    int32_t dist;
    int32_t fov;

    if (sfCcCamera->dist.mode == 0) {
        dist = sfCcCamera->dist.target.vx;
    } else {
        *(SfCcVec *)&dist = sfCcCamera->dist.target;
    }
    sfCcCamera->moveTarget.vx = dist;
    sfCcMoveInfo(sfCcCamera, 1, 5, 0);
    ones.vx = 1;
    ones.vy = 1;
    ones.vz = 1;
    if (sfCcCamera->roll.mode == 0) {
        roll.vx = sfCcCamera->roll.target.vx;
    } else {
        roll = sfCcCamera->roll.target;
    }
    sfCcCamera->moveTarget = roll;
    sfCcCamera->moveScale = ones;
    sfCcMoveInfo(sfCcCamera, 1, 7, 0);
    sub_8001D9A4();
    if (sfCcCamera->angle.mode == 0) {
        angle.vx = sfCcCamera->angle.target.vx;
    } else {
        angle = sfCcCamera->angle.target;
    }
    ones.vx = 1;
    ones.vy = 1;
    ones.vz = 1;
    sfCcCamera->moveTarget = angle;
    sfCcCamera->moveScale = ones;
    sfCcMoveInfo(sfCcCamera, 1, 6, 0);
    sub_8001E314();
    if (sfCcCamera->look.mode == 0) {
        look.vx = sfCcCamera->look.target.vx;
    } else {
        look = sfCcCamera->look.target;
    }
    ones.vx = 1;
    ones.vy = 1;
    ones.vz = 1;
    sfCcCamera->moveTarget = look;
    sfCcCamera->moveScale = ones;
    sfCcMoveInfo(sfCcCamera, 1, 1, 0);
    sub_8001B51C();
    sfCcOrbit(0);
    if (sfCcCamera->pos.mode == 0) {
        pos.vx = sfCcCamera->pos.target.vx;
    } else {
        pos = sfCcCamera->pos.target;
    }
    ones.vx = 1;
    ones.vy = 1;
    ones.vz = 1;
    sfCcCamera->moveTarget = pos;
    sfCcCamera->moveScale = ones;
    sfCcMoveInfo(sfCcCamera, 1, 0, 0);
    sfCcWatch(&watch);
    ones.vx = 1;
    ones.vy = 1;
    ones.vz = 1;
    sfCcCamera->moveTarget = watch;
    sfCcCamera->moveScale = ones;
    sfCcCamera->moveReset = 0;
    sfCcMoveInfo(sfCcCamera, 1, 2, 1);
    sfCcCamera->moveTarget = watch;
    sfCcCamera->moveScale = ones;
    sfCcMoveInfo(sfCcCamera, 1, 2, 0);
    SF_SPAD_CALL0(sub_80020258);
    if (sfCcCamera->eye.mode == 0) {
        eye.vx = sfCcCamera->eye.target.vx;
    } else {
        eye = sfCcCamera->eye.target;
    }
    ones.vx = 1;
    ones.vy = 1;
    ones.vz = 1;
    sfCcCamera->moveTarget = eye;
    sfCcCamera->moveScale = ones;
    sfCcMoveInfo(sfCcCamera, 1, 3, 0);
    if (sfCcCamera->fov.mode == 0) {
        fov = sfCcCamera->fov.target.vx;
    } else {
        *(SfCcVec *)&fov = sfCcCamera->fov.target;
    }
    sfCcCamera->moveTarget.vx = fov;
    sfCcMoveInfo(sfCcCamera, 1, 8, 0);
}
#endif

/* 0x8003E984: sub_8003E984 (placeholder name kept because src/xport host drafts reference it; the prototype counterpart func_8003EF48 (interface.c) is unnamed in the prototype SIPHON.MAP). Target cursor line layout: ages the trailing cursor lines (or clears the middle trail when not fresh), then sizes the reticle from the camera height over the target depth and the cursor scale and lays out the twelve crosshair and bracket lines around the screen point, setting their depth from the target depth clamped to at least 1. Hides the lines when the target is behind the view. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_8003E984(int32_t *scr, int32_t fresh)
{
    typedef struct SfTcLine { int32_t link; int32_t depth; uint32_t tag; int32_t color; int32_t xy0; int32_t xy1; } SfTcLine;
    typedef struct SfTcView { int32_t pad0; uint16_t h; } SfTcView;
    extern SfTcLine sfTcLines[36] __asm__("SfTargetCursorPolys");
    extern int32_t sfTcScale __asm__("SfTargetCursorActive");
    extern SfTcView **sfTcCamera __asm__("gCamera");
#define SF_TC_XY(x, y) ((uint16_t)(x) | ((uint16_t)(y) << 16))
    SfTcLine *lines = sfTcLines;
    int32_t i;
    int32_t size;
    int32_t len;
    int32_t half;
    int32_t prod;
    int32_t w;
    int32_t t;
    int32_t depth;

    for (i = 35; i >= 20; i--) {
        lines[i].xy0 = lines[i - 8].xy0;
        lines[i].xy1 = lines[i - 8].xy1;
        lines[i].depth = lines[i - 8].depth + 4;
    }
    if (fresh) {
        for (i = 20; i >= 12; i--) {
            lines[i].xy0 = lines[i - 8].xy0;
            lines[i].xy1 = lines[i - 8].xy1;
            lines[i].depth = lines[i - 8].depth + 4;
        }
    } else {
        for (i = 20; i >= 12; i--) {
            lines[i].xy1 = 0x04000400;
            lines[i].xy0 = 0x04000400;
        }
    }
    if (scr[2] > 0) {
        w = (*sfTcCamera)->h * 60 / scr[2];
        size = 4;
        if (w >= 4) {
            size = w;
        }
        w = size * sfTcScale / 4;
        half = w / 2;
        prod = w * sfTcScale;
        len = w;
        w = prod / 4;
        t = w / 3;
        lines[0].xy0 = SF_TC_XY(scr[0] - w * 2, scr[1]);
        lines[0].xy1 = SF_TC_XY(scr[0] - w, scr[1]);
        lines[1].xy0 = SF_TC_XY(scr[0] + w, scr[1]);
        lines[1].xy1 = SF_TC_XY(scr[0] + w * 2, scr[1]);
        lines[2].xy0 = SF_TC_XY(scr[0], scr[1] - len);
        lines[2].xy1 = SF_TC_XY(scr[0], scr[1] - half);
        lines[3].xy0 = SF_TC_XY(scr[0], scr[1] + half);
        lines[3].xy1 = SF_TC_XY(scr[0], scr[1] + len);
        lines[4].xy0 = SF_TC_XY(scr[0] - t, scr[1] - half);
        lines[4].xy1 = SF_TC_XY(scr[0] + t, scr[1] - half);
        lines[5].xy0 = SF_TC_XY(scr[0] - t, scr[1] + half);
        lines[5].xy1 = SF_TC_XY(scr[0] + t, scr[1] + half);
        lines[6].xy0 = SF_TC_XY(scr[0] - w, scr[1] - half);
        lines[6].xy1 = SF_TC_XY(scr[0] - w, scr[1] + half);
        lines[7].xy0 = SF_TC_XY(scr[0] + w, scr[1] - half);
        lines[7].xy1 = SF_TC_XY(scr[0] + w, scr[1] + half);
        lines[8].xy0 = SF_TC_XY(scr[0] - w, scr[1] - half);
        lines[8].xy1 = SF_TC_XY(scr[0] - (w - t), scr[1] - half);
        lines[9].xy0 = SF_TC_XY(scr[0] - w, scr[1] + half);
        lines[9].xy1 = SF_TC_XY(scr[0] - (w - t), scr[1] + half);
        lines[10].xy0 = SF_TC_XY(scr[0] + w, scr[1] - half);
        lines[10].xy1 = SF_TC_XY(scr[0] + (w - t), scr[1] - half);
        lines[11].xy0 = SF_TC_XY(scr[0] + w, scr[1] + half);
        lines[11].xy1 = SF_TC_XY(scr[0] + (w - t), scr[1] + half);
        depth = (scr[2] >> 3) - 10;
        if (depth <= 0) {
            depth = 1;
        }
        for (i = 11; i >= 0; i--) {
            lines[i].depth = depth;
        }
        return;
    }
    for (i = 0; i < 12; i++) {
        lines[i].xy1 = 0x04000400;
        lines[i].xy0 = 0x04000400;
    }
#undef SF_TC_XY
}
#endif

/* 0x8003DB64: HUD meters. Adapted from game_batch11.c and the permitted
 * MrSapps/UnfilteredSyphon 76bbd94 InterfaceMetersUpdate and iBlendColor.
 * FORCED: three empty pointer constraints on the armor edges, shared target
 * and edge pointer, duplicated clamp-arm setup and carry locals. sfBlendHud
 * also uses two shaping slots and an empty output-pointer constraint.
 * Each 36-byte polygon starts four words before its first coordinate. */
#ifdef SF_PS1_MATCHING
void sub_8003DB64(void)
{
    SfRdColor from, to;
    typedef struct { uint8_t reserved[6]; int16_t armor, health; } Vital;
    typedef struct { int16_t id; uint8_t reserved[86]; int16_t chance; } Target;
    typedef struct { uint8_t reserved[20]; Target *target; Vital *vital; } Player;
    extern int32_t SfInterfaceMode, SfWord_8011668C;
    extern uint32_t gSystemTick;
    extern uint8_t *gObjPlayer;
    extern uint8_t SfByte_80116B7C;
    extern uint16_t SfRadarTextIds[3];
    extern uint8_t SfCountdownColorB[3];
    extern SfRdPointW SfInterfaceSlideRows[32];
    extern const uint8_t SfInterfaceModeShown[];
    extern const uint32_t SfInterfaceBoxColors[4];
    extern long gHealthMsg[3], gArmorMsg[3], gTargetMsg, D_80116280;
    extern uint8_t SfRadarTextSprites[836];
    extern int32_t rcos(int32_t);
    extern uint16_t TextAddPersistentString(char *, void *, int16_t, int16_t);
    extern int32_t TextReplaceString(uint16_t, char *);
    extern void TextRemoveString(uint16_t);
    extern void TextSetStringIntensity(uint16_t, uint8_t, uint8_t, uint8_t);
    extern int32_t sub_8003D99C(int32_t, uint8_t);
    char *text = 0;
    int32_t health, armor, armorShown, healthShown, level;
    uint16_t str;
    int32_t step, targetShown, shown;
    SfRdPointW *edge, *adjacent;
    SfRdPointW *base;

#define SET_TINT(id) TextSetStringIntensity((id), SfCountdownColorB[0], \
    SfCountdownColorB[1], SfCountdownColorB[2])
#define PULSE_WEIGHT ((rcos(gSystemTick << 8) + 4096) >> 5)
#define DANGER_COST ((int32_t)(50u * (uint32_t)SfWord_8011668C))

    if (!SfInterfaceModeShown[SfInterfaceMode] && gObjPlayer) {
        Vital *vital = ((Player *)gObjPlayer)->vital;
        int32_t armorPoints = vital->armor;
        int32_t healthPoints = vital->health;
        armor = armorPoints / 12;
        health = healthPoints / 3;
        if (armor == 0) {
            uint32_t tint;
            from.w = 255;
            to.w = 0;
            tint = sfBlendHud(&from, &to, PULSE_WEIGHT);
            text = (char *)(uintptr_t)gHealthMsg[0];
            SfInterfaceSlideRows[8].w = tint | 0x28000000u;
        } else {
            SfInterfaceSlideRows[8].w = SfInterfaceBoxColors[1] | 0x28000000u;
            text = (char *)(uintptr_t)gArmorMsg[0];
            ((uint8_t *)&SfInterfaceSlideRows[8].w)[3] |= 2;
        }
    } else {
        health = 0;
        armor = 0;
    }
    armorShown = SfInterfaceSlideRows[1].p.vx - SfInterfaceSlideRows[0].p.vx;
    healthShown = SfInterfaceSlideRows[10].p.vx - SfInterfaceSlideRows[0].p.vx;
    if (text) {
        str = SfRadarTextIds[0];
        if (str != 0xffff) {
            if (armorShown > 0 && !armor) {
                SfRadarTextIds[0] = TextReplaceString(str, text);
            } else if (armorShown == 0 && armor > 0) {
                SfRadarTextIds[0] = TextReplaceString(SfRadarTextIds[0], text);
            }
        } else {
            SfRadarTextIds[0] = TextAddPersistentString(text, SfRadarTextSprites, -172, -102);
            if (SfRadarTextIds[0] != str)
                SET_TINT(SfRadarTextIds[0]);
        }
    } else if (SfRadarTextIds[0] != 0xffff) {
        TextRemoveString(SfRadarTextIds[0]);
        SfRadarTextIds[0] = 0xffff;
    }
    sub_8003D99C(0, SfInterfaceModeShown[SfInterfaceMode] == 0);
    if (armor != armorShown) {
        int32_t carry;
        step = armor < armorShown - 5 ? armorShown - 5 : armor;
        step = step < armorShown + 5 ? step : armorShown + 5;
        {
            int16_t top, bottom;
            base = SfInterfaceSlideRows;
            __asm__("" : "=r"(base) : "0"(base));
            edge = &base[1];
            adjacent = &base[9];
            __asm__("" : "=r"(adjacent) : "0"(adjacent));
            __asm__("" : "=r"(edge) : "0"(edge));
            carry = step;
            top = base[0].p.vx + carry;
            bottom = base[2].p.vx + carry;
            base[9].p.vx = top;
            base[1].p.vx = top;
            adjacent[2].p.vx = bottom;
            edge[2].p.vx = bottom;
        }
        if (health >= carry)
            carry = health;
        health = carry;
    } else {
        int32_t carry = armor;
        if (health >= carry)
            carry = health;
        health = carry;
    }
    if (health != healthShown) {
        int16_t top, bottom;
        health = health < healthShown - 5 ? healthShown - 5 : health;
        if (healthShown + 5 < health) {
            health = healthShown + 5;
            base = SfInterfaceSlideRows;
            edge = &base[10];
        } else {
            base = SfInterfaceSlideRows;
            edge = &base[10];
        }
        top = base[0].p.vx + health;
        bottom = base[2].p.vx + health;
        base[10].p.vx = top;
        edge[2].p.vx = bottom;
    }

    level = -1;
    if (!SfInterfaceModeShown[SfInterfaceMode] && gObjPlayer) {
        base = (SfRdPointW *)((Player *)gObjPlayer)->target;
        if (((Target *)base)->id >= 0 && SfByte_80116B7C) {
            level = ((Target *)base)->chance;
            if (level > 100)
                level = 100;
            level /= 2;
        }
    }
    SfInterfaceSlideRows[17].w = SfInterfaceBoxColors[2] | 0x28000000u;
    ((uint8_t *)&SfInterfaceSlideRows[17].w)[3] |= 2;
    targetShown = SfInterfaceSlideRows[19].p.vx - SfInterfaceSlideRows[18].p.vx;
    str = SfRadarTextIds[1];
    if (str == 0xffff) {
        if (level >= 0) {
            uint16_t id = TextAddPersistentString((char *)(uintptr_t)gTargetMsg, &SfRadarTextSprites[6 * 44], -172, -72);
            SfRadarTextIds[1] = id;
            if (id != 0xffff)
                SET_TINT(id);
        }
    } else if (level < 0) {
        TextRemoveString(str);
        SfRadarTextIds[1] = 0xffff;
    }
    sub_8003D99C(1, level != -1);
    if (level < 0)
        level = 0;
    if (level != targetShown) {
        int16_t top, bottom;
        level = level < targetShown - 5 ? targetShown - 5 : level;
        if (targetShown + 5 < level) {
            level = targetShown + 5;
            base = &SfInterfaceSlideRows[18];
            edge = &base[1];
        } else {
            base = &SfInterfaceSlideRows[18];
            edge = &base[1];
        }
        top = base[0].p.vx + level;
        bottom = base[2].p.vx + level;
        base[1].p.vx = top;
        edge[2].p.vx = bottom;
    }

    level = 0;
    if (!SfInterfaceModeShown[SfInterfaceMode]) {
        if (DANGER_COST >= 0)
            level = 50 - (DANGER_COST >> 12);
        else
            level = 50 + ((int32_t)(0u - (uint32_t)DANGER_COST) >> 12);
        if (level >= 3) {
            if (level > 50)
                level = 50;
        } else {
            level = 0;
        }
    }
    if (level >= 49) {
        uint32_t tint;
        from.w = 0;
        to.w = 255;
        tint = sfBlendHud(&from, &to, PULSE_WEIGHT);
        SfInterfaceSlideRows[26].w = tint | 0x28000000u;
    } else {
        SfInterfaceSlideRows[26].w = SfInterfaceBoxColors[3] | 0x28000000u;
        ((uint8_t *)&SfInterfaceSlideRows[26].w)[3] |= 2;
    }
    str = SfRadarTextIds[2];
    shown = SfInterfaceSlideRows[28].p.vx - SfInterfaceSlideRows[27].p.vx;
    if (str == 0xffff) {
        if (level > 0) {
            uint16_t id = TextAddPersistentString((char *)(uintptr_t)D_80116280, &SfRadarTextSprites[12 * 44], -172, -87);
            SfRadarTextIds[2] = id;
            if (id != 0xffff)
                SET_TINT(id);
        }
    } else if (!level) {
        TextRemoveString(str);
        SfRadarTextIds[2] = 0xffff;
    }
    sub_8003D99C(2, level);
    if (level != shown) {
        int16_t top, bottom;
        level = level < shown - 5 ? shown - 5 : level;
        if (shown + 5 < level) {
            level = shown + 5;
            base = &SfInterfaceSlideRows[27];
            edge = &base[1];
        } else {
            base = &SfInterfaceSlideRows[27];
            edge = &base[1];
        }
        top = base[0].p.vx + level;
        bottom = base[2].p.vx + level;
        base[1].p.vx = top;
        edge[2].p.vx = bottom;
    }
    SfWord_8011668C = 4096;
#undef DANGER_COST
#undef PULSE_WEIGHT
#undef SET_TINT
}
#endif

/* 0x80020A8C: sub_80020A8C (placeholder name kept because src/xport host drafts reference it; the prototype counterpart func_80022414 (gamecam.c) is unnamed in the prototype SIPHON.MAP). Game camera request add: looks for an existing request with the same mode in the camera request table; when none is found it takes the first free slot, copies the mode and the four-word position into it and links it into the request list. Returns whether a slot was used. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint8_t sub_80020A8C(int32_t mode, int32_t *pos, void *slot)
{
    typedef struct SfInvPos { int32_t w[4]; } SfInvPos;
    typedef struct SfInvSlot { int32_t mode; SfInvPos pos; } SfInvSlot;
    typedef struct SfInvTable { void *list; SfInvSlot slots[4]; } SfInvTable;
    extern SfInvTable sfInvTable __asm__("SfData_80119398");
    extern void *sfInvFind(int32_t, int32_t *, void *) __asm__("sub_800208F4");
    extern void *sfInvListAdd(void *, void *) __asm__("EGSListAdd");
    SfInvSlot *use = 0;
    SfInvSlot *s;
    int32_t i;
    int32_t free;

    if (pos != 0) {
        if (slot != 0) {
            use = slot;
        } else {
            i = 0;
            free = -1;
            s = sfInvTable.slots;
            for (; i < 4; i++, s++) {
                if (s->mode == free) {
                    use = s;
                    break;
                }
            }
        }
        if (use != 0 && sfInvFind(mode, pos, slot) == 0) {
            use->mode = mode;
            use->pos = *(SfInvPos *)pos;
            sfInvTable.list = sfInvListAdd(&sfInvTable.list, use);
            return 1;
        }
    }
    return 0;
}
#endif

/* 0x80020BC0: sub_80020BC0 (placeholder name kept because src/xport host drafts reference it; the prototype counterpart func_80022548 (gamecam.c) is unnamed in the prototype SIPHON.MAP). Game camera path follow: places the camera behind the joystick player from the active view (lead, offset, angle and distance), rotating the offset by the view angle plus the player's heading, clips the back vector against the level, and snaps the camera to the nearest point of the player's level path when the player has one. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_80020BC0(void *camArg)
{
    typedef struct SfGcVec { int32_t vx, vy, vz, pad; } SfGcVec;
    typedef struct SfGcSVec { int16_t vx, vy, vz, pad; } SfGcSVec;
    typedef struct SfGcMat { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfGcMat;
    typedef struct SfGcPoint { int16_t vx, vy, vz, pad; } SfGcPoint;
    typedef struct SfGcPath { int32_t count; SfGcPoint *points; } SfGcPath;
    typedef struct SfGcView { SfGcVec lead; int32_t pad10[4]; SfGcVec offset; SfGcVec angle; int32_t distance; } SfGcView;
    typedef struct SfGcFrame { int32_t pad00[5]; int32_t pos[3]; } SfGcFrame;
    typedef struct SfGcAnim { int32_t pad00[3]; SfGcFrame *frame; } SfGcAnim;
    typedef struct SfGcMove { int32_t pad00[32]; SfGcVec rot; } SfGcMove;
    typedef struct SfGcObj { int16_t pad00; int16_t id; int32_t pad04; SfGcAnim *anim; SfGcMove *move; } SfGcObj;
    typedef struct SfGcInfo { int32_t pad00[12]; int32_t refId; SfGcObj *runtime; int32_t pad38[5]; } SfGcInfo;
    extern SfGcInfo *sfGcInfo __asm__("gameObjectsInfo");
    extern int32_t sfGcJoystick __asm__("gCASJoystickGobjID");
    extern SfGcView *sfGcViews __asm__("SfGameCamViews");
    extern void sfGcFrameXform(SfGcVec *, SfGcFrame *, void *, SfGcVec *) __asm__("EGSFrameTransformVector");
    extern void sfGcRotYXZ(SfGcSVec *, SfGcMat *) __asm__("RotMatrixYXZ");
    extern void sfGcApply(SfGcMat *, SfGcVec *, SfGcVec *) __asm__("ApplyMatrixLV");
    extern void sfGcNormal(SfGcVec *, SfGcVec *) __asm__("GTEMath_VectorNormal");
    extern void sfGcClip(SfGcVec *, SfGcVec *, SfGcVec *, SfGcVec *) __asm__("sub_800959EC");
    extern void sfGcPathInfo(int32_t, int32_t *, SfGcPath **) __asm__("LevelGetPathInfo");
    auto inline void angleMatrix(SfGcSVec *sv, SfGcVec *a, SfGcMat *mm);
    auto inline void angleMatrix(SfGcSVec *sv, SfGcVec *a, SfGcMat *mm)
    {
        sv->vx = -a->vx;
        sv->vy = a->vy;
        sv->vz = -a->vz;
        sfGcRotYXZ(sv, mm);
        mm->m[0][1] = -mm->m[0][1];
        mm->m[1][0] = -mm->m[1][0];
        mm->m[1][2] = -mm->m[1][2];
        mm->m[2][1] = -mm->m[2][1];
    }
    SfGcObj *cam = camArg;
    SfGcVec eye;
    SfGcVec watch;
    SfGcVec pos;
    SfGcVec lead;
    SfGcVec rot;
    SfGcVec angle;
    SfGcVec offset;
    SfGcVec back;
    SfGcVec base;
    SfGcMat m;
    SfGcSVec svec;
    SfGcVec d;
    SfGcVec dir;
    int32_t start;
    SfGcPath *path;
    SfGcView *view;
    SfGcObj *player = sfGcInfo[sfGcJoystick].runtime;
    SfGcFrame *frame;
    int32_t ref;
    SfGcObj *obj;

    if (player != 0) {
        frame = player->anim->frame;
        view = sfGcViews;
        pos.vx = frame->pos[0];
        pos.vy = frame->pos[1];
        pos.vz = frame->pos[2];
        pos.vy = -pos.vy;
        sfGcFrameXform(&view->lead, frame, 0, &lead);
        rot = player->move->rot;
        angle = view->angle;
        angle.vy += rot.vy;
        angleMatrix(&svec, &angle, &m);
        sfGcApply(&m, &view->offset, &offset);
        back.vx = 0;
        back.vy = 0;
        back.vz = -view->distance;
        sfGcApply(&m, &back, &back);
        base.vx = pos.vx + lead.vx;
        base.vy = pos.vy + lead.vy;
        base.vz = pos.vz + lead.vz;
        watch.vx = base.vx + offset.vx;
        watch.vy = base.vy + offset.vy;
        watch.vz = base.vz + offset.vz;
        eye.vx = watch.vx + back.vx;
        eye.vy = watch.vy + back.vy;
        eye.vz = watch.vz + back.vz;
        {
            d.vx = eye.vx - base.vx;
            d.vy = eye.vy - base.vy;
            d.vz = eye.vz - base.vz;
            dir.vx = watch.vx - eye.vx;
            dir.vy = watch.vy - eye.vy;
            dir.vz = watch.vz - eye.vz;
            sfGcNormal(&dir, &dir);
            sfGcClip(&base, &d, &dir, &eye);
        }
        path = 0;
        sfGcPathInfo(cam->id, &start, &path);
        if (path != 0) {
            int32_t last = path->count - 1;

            if (last >= 0) {
                path->points[last].vx = eye.vx;
                path->points[last].vy = eye.vy;
                path->points[last].vz = eye.vz;
            }
        }
        ref = sfGcInfo[cam->id].refId;
        if (ref != -1) {
            obj = sfGcInfo[ref].runtime;
            if (obj != 0 && obj->move != 0) {
                sfGcPathInfo(obj->id, &start, &path);
                if (path != 0) {
                    int32_t last = path->count - 1;

                    if (last >= 0) {
                        path->points[last].vx = watch.vx;
                        path->points[last].vy = watch.vy;
                        path->points[last].vz = watch.vz;
                    }
                }
            }
        }
    }
}
#endif

/* 0x80020F48: sub_80020F48 (placeholder name kept because src/xport host drafts reference it; the prototype counterpart func_800228D0 (gamecam.c) is unnamed in the prototype SIPHON.MAP). Game camera path track: finds the eye object's current path segment, measures how far the eye has moved along it, and moves the watch object to the same fraction of its matching path segment through a pending move request. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_80020F48(void *eyeArg, void *watchArg)
{
    typedef struct SfGpVec { int32_t vx, vy, vz, pad; } SfGpVec;
    typedef struct SfGpFrame { int32_t pad00[5]; int32_t pos[3]; } SfGpFrame;
    typedef struct SfGpAnim { int32_t pad00[3]; SfGpFrame *frame; } SfGpAnim;
    typedef struct SfGpMove { uint8_t pad000[356]; int32_t point; int32_t pad168; int32_t reverse; uint8_t pad170[20]; SfGpVec pending; } SfGpMove;
    typedef struct SfGpObj { int32_t pad00[2]; SfGpAnim *anim; SfGpMove *move; } SfGpObj;
    extern int32_t sfGpNumPoints(SfGpObj *) __asm__("PathGetNumPoints");
    extern void sfGpPoint(SfGpObj *, int32_t, SfGpVec *) __asm__("PathGetPoint");
    extern int32_t sfGpDistance(SfGpVec *, SfGpVec *, int32_t *) __asm__("EGSGeometryINT_GetDistancePointToPoint");
    extern void sfGpRequestMove(SfGpObj *) __asm__("GameSysRequestMove");
    auto inline void pathSegment(SfGpObj *obj, int32_t *prev, int32_t *cur);
    auto inline void pathSegment(SfGpObj *obj, int32_t *prev, int32_t *cur)
    {
        SfGpMove *move;

        if (obj != 0 && (move = obj->move) != 0) {
            *cur = move->point;
            if (move->reverse == 0) {
                *prev = *cur - 1 >= 0 ? *cur - 1 : 0;
            } else {
                *prev = *cur + 1 < sfGpNumPoints(obj) - 1 ? *cur + 1 : sfGpNumPoints(obj) - 1;
            }
        } else {
            *cur = 0;
            *prev = 0;
        }
    }
    auto inline void objPos(SfGpObj *obj, SfGpVec *out);
    auto inline void objPos(SfGpObj *obj, SfGpVec *out)
    {
        out->vx = obj->anim->frame->pos[0];
        out->vy = obj->anim->frame->pos[1];
        out->vz = obj->anim->frame->pos[2];
        out->vy = -out->vy;
    }
    SfGpObj *eye = eyeArg;
    SfGpObj *watch = watchArg;
    SfGpVec a;
    SfGpVec b;
    SfGpVec pos;
    SfGpVec delta;
    SfGpVec diff;
    SfGpVec target;
    int32_t prev;
    int32_t cur;
    int32_t dist;
    int32_t length;

    pathSegment(eye, &prev, &cur);
    sfGpPoint(eye, prev, &a);
    sfGpPoint(eye, cur, &b);
    objPos(eye, &pos);
    pos.vx += eye->move->pending.vx;
    pos.vy += eye->move->pending.vy;
    pos.vz += eye->move->pending.vz;
    sfGpDistance(&a, &pos, &dist);
    sfGpDistance(&a, &b, &length);
    sfGpPoint(watch, prev, &a);
    sfGpPoint(watch, cur, &b);
    if (length != 0) {
        diff.vx = b.vx - a.vx;
        delta.vx = diff.vx * dist;
        diff.vy = b.vy - a.vy;
        delta.vy = diff.vy * dist;
        diff.vz = b.vz - a.vz;
        delta.vz = diff.vz * dist;
        delta.vx /= length;
        delta.vy /= length;
        delta.vz /= length;
    } else {
        delta.vx = 0;
        delta.vy = 0;
        delta.vz = 0;
    }
    target.vx = a.vx + delta.vx;
    target.vy = a.vy + delta.vy;
    target.vz = a.vz + delta.vz;
    objPos(watch, &pos);
    watch->move->pending.vx = target.vx - pos.vx;
    watch->move->pending.vy = target.vy - pos.vy;
    watch->move->pending.vz = target.vz - pos.vz;
    sfGpRequestMove(watch);
}
#endif

/* 0x8001B224: sub_8001B224 (placeholder name kept because src/xport host drafts reference it; the prototype counterpart func_8001ACA0 (gamecam.c) is unnamed in the prototype SIPHON.MAP). Game camera relative move: builds the camera's level forward vector (from the view matrix, or from the target angle while a cut is pending), derives the side vector and maps the input x/y/z move onto side, up and forward axes. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_8001B224(void *vArg, void *outArg)
{
    typedef struct SfGcrVec { int32_t vx, vy, vz, pad; } SfGcrVec;
    typedef struct SfGcrMat { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfGcrMat;
    typedef struct SfGcrFrame { SfGcrMat *matrix; } SfGcrFrame;
    typedef struct SfGcrCam { SfGcrFrame *frame; uint8_t pad004[2376]; int32_t angleMode; uint8_t pad950[52]; SfGcrVec angleTarget; } SfGcrCam;
    extern uint8_t sfGcrCut __asm__("SfByte_8011921A");
    extern SfGcrCam *sfGcrCamera __asm__("gCamera");
    extern void sfGcrAngleToVector(SfGcrVec *, SfGcrVec *) __asm__("EGSGeometry_AngleToVectorYX");
    extern void sfGcrNormal(SfGcrVec *, SfGcrVec *) __asm__("GTEMath_VectorNormal");
    extern int32_t sfGcrFixMul(int32_t, int32_t) __asm__("EGSMathFIXMul");
    SfGcrVec *v = vArg;
    SfGcrVec *out = outArg;
    SfGcrVec angle;
    SfGcrVec side;
    SfGcrVec fwd;
    SfGcrVec x;
    SfGcrMat m;
    int32_t *ps;
    int32_t *pf;
    int32_t up;

    if (sfGcrCut == 0) {
        m.m[0][0] = sfGcrCamera->frame->matrix->m[0][0];
        m.m[0][1] = -sfGcrCamera->frame->matrix->m[0][1];
        m.m[0][2] = sfGcrCamera->frame->matrix->m[0][2];
        m.m[1][0] = -sfGcrCamera->frame->matrix->m[1][0];
        m.m[1][1] = sfGcrCamera->frame->matrix->m[1][1];
        m.m[1][2] = -sfGcrCamera->frame->matrix->m[1][2];
        m.m[2][0] = sfGcrCamera->frame->matrix->m[2][0];
        m.m[2][1] = -sfGcrCamera->frame->matrix->m[2][1];
        m.m[2][2] = sfGcrCamera->frame->matrix->m[2][2];
        x.vx = m.m[0][0];
        x.vy = m.m[1][0];
        x.vz = m.m[2][0];
        fwd.vx = -x.vz;
        fwd.vy = 0;
        fwd.vz = x.vx;
    } else {
        if (sfGcrCamera->angleMode == 0) {
            angle.vx = sfGcrCamera->angleTarget.vx;
        } else {
            angle = sfGcrCamera->angleTarget;
        }
        sfGcrAngleToVector(&angle, &fwd);
    }
    if (fwd.vy != 0) {
        fwd.vy = 0;
        sfGcrNormal(&fwd, &fwd);
    }
    side.vx = fwd.vz;
    side.vy = 0;
    side.vz = -fwd.vx;
    ps = &side.vx;
    ps[0] = sfGcrFixMul(side.vx, v->vx);
    ps[1] = sfGcrFixMul(side.vy, v->vx);
    ps[2] = sfGcrFixMul(side.vz, v->vx);
    up = v->vy;
    pf = &fwd.vx;
    pf[0] = sfGcrFixMul(fwd.vx, v->vz);
    pf[1] = sfGcrFixMul(fwd.vy, v->vz);
    pf[2] = sfGcrFixMul(fwd.vz, v->vz);
    out->vx = 0;
    out->vy = 0;
    out->vz = 0;
    out->vx += side.vx;
    out->vy += side.vy;
    out->vz += side.vz;
    out->vy += up;
    out->vx += fwd.vx;
    out->vy += fwd.vy;
    out->vz += fwd.vz;
}
#endif

/* 0x80029924: SfCASNotify_80029924 (authored ledger name kept because main_a_retail.c binds it; the prototype counterpart func_8002AD98 (cas.c) is unnamed in the prototype SIPHON.MAP). CAS queue notify: when the object's action queue holds a current action, posts the finished sequence's done message (or runs its completion callback), advances to the next action of the set, starts the next sequence (posting its start message or running its start callback) and, when the set is exhausted, replays the first deferred request and clears the per-action pending flags of the queue list. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SfCASNotify_80029924(void *rtArg, void *list)
{
    typedef struct SfCqSeq { uint8_t pad00[6]; uint8_t actions[3]; uint8_t pad09[7]; void (*onStart)(int32_t, int32_t); uint8_t startMsg; } SfCqSeq;
    typedef struct SfCqSet { uint8_t pad00[4]; uint8_t unk04; uint8_t pad05[19]; void *sequences; void (*onDone)(int32_t, int32_t); int32_t doneMsg; uint8_t pad24[8]; } SfCqSet;
    typedef struct SfCqDeferred { int16_t id; uint8_t pad02[7]; uint8_t mode; uint8_t pad0a[2]; int32_t sub; SfCqSet *set; } SfCqDeferred;
    typedef struct SfCqSlots { int32_t current; int32_t action[3]; int32_t state[3]; uint8_t pad1c[72]; int16_t numDeferred; int16_t pad66; SfCqDeferred deferred[1]; } SfCqSlots;
    typedef struct SfCqQueue { uint8_t pad00[8]; SfCqSlots slots; } SfCqQueue;
    typedef struct SfCqCas { uint8_t pad00[8]; uint8_t active[4]; SfCqQueue *queue; SfCqSet *animSets; void *actionTable; } SfCqCas;
    typedef struct SfCqRt { int16_t pad00; int16_t id; uint8_t pad04[12]; SfCqCas *cas; } SfCqRt;
    typedef struct SfCqList { uint8_t count; uint8_t pad01[3]; int32_t *items; } SfCqList;
    extern uint8_t sfCqPending[] __asm__("SfByte_80119440");
    extern int32_t sfCqSelect(SfCqRt *, SfCqSet *, uint8_t *) __asm__("sub_800287AC");
    extern SfCqSeq *sfCqSequence(SfCqSet *, int32_t, int32_t) __asm__("CASGetAnimSequence");
    extern uint8_t sfCqReady(SfCqRt *, SfCqSet *, uint8_t *) __asm__("sub_800283E0");
    extern void sfCqStop(SfCqRt *, SfCqSet *, uint8_t *, int32_t) __asm__("sub_80029048");
    extern void sfCqStart(SfCqRt *, SfCqSet *, uint8_t *, int32_t) __asm__("sub_800284C8");
    extern void sfCqPost(uint8_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t) __asm__("SysPostMessage");
    SfCqRt *rt = rtArg;
    int32_t i;
    void *table;
    uint8_t again;
    SfCqSlots *t;
    SfCqSet *set;
    SfCqSeq *seq;
    SfCqDeferred *e;
    uint8_t *req;
    int32_t action;
    int32_t sub;
    int32_t j;

    t = &rt->cas->queue->slots;
    table = rt->cas->actionTable;
    do {
        again = 0;
        for (i = 0; i < ((SfCqList *)list)->count; i++) {
            uint8_t post;
            uint8_t call;

            call = 0;
            action = ((SfCqList *)list)->items[i];
            post = 0;
            if (action != 0) {
                sub = 0;
                set = &rt->cas->animSets[action];
                req = rt->cas->active;
                sfCqPending[action] = 0;
                if (set->sequences != 0) {
                    sub = sfCqSelect(rt, set, req);
                }
                t->current = -1;
                for (j = 0; j < 3; j++) {
                    if (t->action[j] != 0xFF
                        && (t->action[j] == sfCqSequence(set, req[1], sub)->actions[0]
                            || t->action[j] == sfCqSequence(set, req[1], sub)->actions[1]
                            || t->action[j] == sfCqSequence(set, req[1], sub)->actions[2])) {
                        t->current = j;
                        break;
                    }
                }
                if (sfCqReady(rt, set, req)) {
                    sfCqStop(rt, set, req, sub);
                    sfCqStart(rt, set, req, sub);
                    if (table == 0) {
                        call = 1;
                        post = 1;
                    } else if (t->current == -1) {
                        call = 1;
                        post = 1;
                    } else if (t->state[t->current] != 1) {
                        call = 1;
                        post = 1;
                    }
                    if (call && set->onDone != 0) {
                        set->onDone(rt->id, action);
                    }
                    if (post && set->doneMsg != 0) {
                        sfCqPost(set->doneMsg, 2, rt->id, rt->id, 0, 0, 0, 0);
                    }
                    again = 1;
                    ((SfCqList *)list)->items[i] = 0;
                }
                if (t->numDeferred != 0) {
                    for (j = 0; j < t->numDeferred; j++) {
                        e = &t->deferred[j];
                        seq = sfCqSequence(e->set, e->mode, e->sub);
                        if (seq->onStart != 0) {
                            seq->onStart(e->id, e->set->unk04);
                        }
                        if (seq->startMsg != 0) {
                            sfCqPost(seq->startMsg, 5, rt->id, rt->id, 0, 0, 0, 0);
                        }
                    }
                    t->numDeferred = 0;
                }
            }
        }
    } while (again);
    ((SfCqList *)list)->count = 0;
}
#endif

/* 0x80087B10: FriendlyInit (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Friendly collision box setup: builds the eight box corner vertices and the six box faces (vertex indices, face flags and face normals) used for friendly-fire tests, then hands the box to sub_80087DA0. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void FriendlyInit(void)
{
    typedef struct SfFiVertex { int16_t x, y, z, pad; } SfFiVertex;
    typedef struct SfFiFace {
        uint8_t head[8];
        int32_t count;
        uint8_t *flags;
        SfFiVertex *normalPtr;
        SfFiVertex normal;
        SfFiVertex *verts[4];
    } SfFiFace;
    extern SfFiVertex sfFiVerts[][2][2][2] __asm__("mCollisionBoxVertices");
    extern uint8_t sfFiFlags[][3][2] __asm__("mCollisionBoxFaceFlags");
    extern SfFiFace sfFiFaces[][3][2] __asm__("mCollisionBoxFaces");
    extern void sfFiFinish(void) __asm__("sub_80087DA0");
    SfFiVertex *quad[4];
    int32_t box;
    int32_t axis;
    int32_t side;

    for (box = 0; box < 10; box++) {
        for (axis = 0; axis < 3; axis++) {
            for (side = 0; side < 2; side++) {
                switch (axis) {
                case 0:
                    quad[0] = &sfFiVerts[box][side][0][0];
                    quad[1] = &sfFiVerts[box][side][0][1];
                    quad[2] = &sfFiVerts[box][side][1][1];
                    quad[3] = &sfFiVerts[box][side][1][0];
                    break;
                case 1:
                    quad[0] = &sfFiVerts[box][0][side][0];
                    quad[1] = &sfFiVerts[box][1][side][0];
                    quad[2] = &sfFiVerts[box][1][side][1];
                    quad[3] = &sfFiVerts[box][0][side][1];
                    break;
                case 2:
                    quad[0] = &sfFiVerts[box][0][0][side];
                    quad[1] = &sfFiVerts[box][0][1][side];
                    quad[2] = &sfFiVerts[box][1][1][side];
                    quad[3] = &sfFiVerts[box][1][0][side];
                    break;
                }
                sfFiFaces[box][axis][side].count = 4;
                switch (side) {
                case 0:
                    sfFiFaces[box][axis][side].verts[0] = quad[0];
                    sfFiFaces[box][axis][side].verts[1] = quad[1];
                    sfFiFaces[box][axis][side].verts[2] = quad[2];
                    sfFiFaces[box][axis][side].verts[3] = quad[3];
                    break;
                case 1:
                    sfFiFaces[box][axis][side].verts[0] = quad[0];
                    sfFiFaces[box][axis][side].verts[1] = quad[3];
                    sfFiFaces[box][axis][side].verts[2] = quad[2];
                    sfFiFaces[box][axis][side].verts[3] = quad[1];
                    break;
                }
                sfFiFaces[box][axis][side].flags = &sfFiFlags[box][axis][side];
                sfFiFaces[box][axis][side].normalPtr = &sfFiFaces[box][axis][side].normal;
            }
        }
    }
    sfFiFinish();
}
#endif

/* 0x800520B0: sub_800520B0 (placeholder name kept because ParticleGlassPaneWall and ParticleGlassPaneCeiling bind it by this name; the prototype SIPHON.MAP names the counterpart ParticleBuildGlass (particle.c)). Glass shard build: places a shard at the centroid-weighted point of the pane corner, edge and centre vectors, scales the third corner by a random 8..23/8 factor, optionally textures the shard polygon (particleGlassTexture), and stores each corner as angle (ratan2), radius (SquareRoot0) and depth in the XY plane (type 3) or ZY plane (type 6), clearing the spin. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_800520B0(void *shardArg, void *aArg, void *bArg, void *cArg, int32_t plane, int32_t textured)
{
    typedef struct SfPbgVec { int32_t vx, vy, vz, pad; } SfPbgVec;
    typedef struct SfPbgShard { int32_t pos[3]; uint8_t pad0c[28]; uint8_t poly[40]; int16_t corner[3][3]; int16_t spin; } SfPbgShard;
    extern int32_t sfPbgRand(void) __asm__("rand");
    extern void sfPbgTexture(void *, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t) __asm__("particleGlassTexture");
    extern int32_t sfPbgAtan2(int32_t, int32_t) __asm__("ratan2");
    extern int32_t sfPbgSqrt(int32_t) __asm__("SquareRoot0");
    SfPbgShard *shard = shardArg;
    SfPbgVec *a = aArg;
    SfPbgVec *b = bArg;
    SfPbgVec *c = cArg;
    int32_t tx, ty, tz;
    int32_t cx, cy, cz;
    int32_t x0, y0, z0;
    int32_t x1, y1, z1;
    int32_t x2, y2, z2;
    int32_t scale;

    tx = (a->vx + (b->vx >> 1) + c->vx) >> 1;
    ty = (a->vy + (b->vy >> 1) + c->vy) >> 1;
    tz = (a->vz + (b->vz >> 1) + c->vz) >> 1;
    shard->pos[0] = cx = (a->vx + (b->vx >> 1) + tx) >> 1;
    shard->pos[1] = cy = (a->vy + (b->vy >> 1) + ty) >> 1;
    shard->pos[2] = cz = (a->vz + (b->vz >> 1) + tz) >> 1;
    x0 = a->vx - cx;
    y0 = a->vy - cy;
    z0 = a->vz - cz;
    x1 = x0 + b->vx;
    y1 = y0 + b->vy;
    z1 = z0 + b->vz;
    scale = (sfPbgRand() & 0xF) + 8;
    x2 = (tx - cx) * scale >> 3;
    y2 = (ty - cy) * scale >> 3;
    z2 = (tz - cz) * scale >> 3;
    if (plane == 3) {
        if (textured) {
            sfPbgTexture(shard->poly, cx + x0, cy + y0, cx + x1, cy + y1, cx + x2, cy + y2);
        }
        shard->corner[0][0] = sfPbgAtan2(y0, x0);
        shard->corner[0][1] = sfPbgSqrt(y0 * y0 + x0 * x0);
        shard->corner[0][2] = z0;
        shard->corner[1][0] = sfPbgAtan2(y1, x1);
        shard->corner[1][1] = sfPbgSqrt(y1 * y1 + x1 * x1);
        shard->corner[1][2] = z1;
        shard->corner[2][0] = sfPbgAtan2(y2, x2);
        shard->corner[2][1] = sfPbgSqrt(y2 * y2 + x2 * x2);
        shard->corner[2][2] = z2;
    } else if (plane == 6) {
        if (textured) {
            sfPbgTexture(shard->poly, cz + z0, cy + y0, cz + z1, cy + y1, cz + z2, cy + y2);
        }
        shard->corner[0][0] = sfPbgAtan2(y0, z0);
        shard->corner[0][1] = sfPbgSqrt(y0 * y0 + z0 * z0);
        shard->corner[0][2] = x0;
        shard->corner[1][0] = sfPbgAtan2(y1, z1);
        shard->corner[1][1] = sfPbgSqrt(y1 * y1 + z1 * z1);
        shard->corner[1][2] = x1;
        shard->corner[2][0] = sfPbgAtan2(y2, z2);
        shard->corner[2][1] = sfPbgSqrt(y2 * y2 + z2 * z2);
        shard->corner[2][2] = x2;
    }
    shard->spin = 0;
}
#endif

/* 0x8009498C: sub_8009498C (placeholder name kept because CollisionGobjBasicUpdate_Human binds it by this name; the prototype SIPHON.MAP names the counterpart ShadowCalculateProjectionMatrix (shadow.c)). Shadow projection matrix: projects the X and Z unit axes (scaled down by 32) onto the ground plane through the given normal along Y, scales them back up, clamps each to length 0x7E66 when a component is out of range, and writes the X/Y/Z axes and a zero translation into the output matrix. Returns whether both projections succeeded. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint8_t sub_8009498C(void *normalArg, void *outArg)
{
    typedef struct SfScpVec { int32_t vx, vy, vz, pad; } SfScpVec;
    typedef struct SfScpPlane { SfScpVec point; SfScpVec normal; } SfScpPlane;
    typedef struct SfScpMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfScpMatrix;
    extern const SfScpVec sfScpAxisY __asm__("D_80013554");
    extern const SfScpVec sfScpAxisX __asm__("D_80013564");
    extern const SfScpVec sfScpAxisZ __asm__("D_80013574");
    extern const SfScpVec sfScpOrigin __asm__("D_80013584");
    extern const SfScpPlane sfScpGround __asm__("D_80013594");
    extern void EGSGeometryINT_PointProjectOnPlaneAlongY(SfScpVec *, SfScpPlane *, uint8_t *, int32_t *);
    SfScpVec *normal = normalArg;
    SfScpMatrix *out = outArg;
    SfScpVec ax = sfScpAxisX;
    SfScpVec ay = sfScpAxisY;
    SfScpVec az = sfScpAxisZ;
    SfScpVec t = sfScpOrigin;
    SfScpPlane plane;
    uint8_t ok;
    int32_t y0;
    int32_t y1;

    ax.vx /= 32;
    ax.vy /= 32;
    ax.vz /= 32;
    plane = sfScpGround;
    plane.normal = *normal;
    EGSGeometryINT_PointProjectOnPlaneAlongY(&ax, &plane, &ok, &y0);
    ax.vx = ax.vx;
    ax.vy = y0;
    ax.vz = ax.vz;
    ax.vx <<= 5;
    ax.vy <<= 5;
    ax.vz <<= 5;
    if (ok) {
        az.vx /= 32;
        az.vy /= 32;
        az.vz /= 32;
        plane = sfScpGround;
        plane.normal = *normal;
        EGSGeometryINT_PointProjectOnPlaneAlongY(&az, &plane, &ok, &y1);
        az.vx = az.vx;
        az.vy = y1;
        az.vz = az.vz;
        az.vx <<= 5;
        az.vy <<= 5;
        az.vz <<= 5;
        if (ok) {
            if (ax.vx < -0x7E66 || ax.vx > 0x7E66 || ax.vy < -0x7E66 || ax.vy > 0x7E66 || ax.vz < -0x7E66 || ax.vz > 0x7E66) {
                EGSMathFIX_VectorScaleToLength(&ax.vx, 0x7E66, &ax.vx);
            }
            if (az.vx < -0x7E66 || az.vx > 0x7E66 || az.vy < -0x7E66 || az.vy > 0x7E66 || az.vz < -0x7E66 || az.vz > 0x7E66) {
                EGSMathFIX_VectorScaleToLength(&az.vx, 0x7E66, &az.vx);
            }
            ((SfScpMatrix *)outArg)->m[0][0] = ax.vx;
            ((SfScpMatrix *)outArg)->m[1][0] = ax.vy;
            ((SfScpMatrix *)outArg)->m[2][0] = ax.vz;
            ((SfScpMatrix *)outArg)->m[0][1] = ay.vx;
            ((SfScpMatrix *)outArg)->m[1][1] = ay.vy;
            ((SfScpMatrix *)outArg)->m[2][1] = ay.vz;
            ((SfScpMatrix *)outArg)->m[0][2] = az.vx;
            ((SfScpMatrix *)outArg)->m[1][2] = az.vy;
            ((SfScpMatrix *)outArg)->m[2][2] = az.vz;
            ((SfScpMatrix *)outArg)->t[0] = t.vx;
            ((SfScpMatrix *)outArg)->t[1] = t.vy;
            ((SfScpMatrix *)outArg)->t[2] = t.vz;
        }
    }
    return ok;
}
#endif

/* 0x8007EFD0: sub_8007EFD0 (placeholder name kept because existing drafts bind it by this name; the prototype SIPHON.MAP names the counterpart AnimateGobjElectrocute (animate.c)). Electrocution animation: on first use saves the local matrices of three body frames, then each tick restores them, applies small random X/Y/Z rotation jitter to each frame (scaled by the effect intensity), rebuilds the frame matrices and updates the hierarchy; when the effect ends it restores the saved matrices and clears the active state. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_8007EFD0(void *gobjArg)
{
    typedef struct SfAeMat { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfAeMat;
    typedef struct SfAeVec { int32_t vx, vy, vz, pad; } SfAeVec;
    typedef struct SfAeMaster { uint8_t pad00[40]; int32_t flags; } SfAeMaster;
    typedef struct SfAeAnim {
        uint8_t pad00[8];
        uint8_t flags;
        uint8_t pad09[3];
        void *frame;
        SfAeMaster *master;
        uint8_t pad14[4];
        SfAeMat **bones;
        uint8_t pad1c[8];
        int16_t (*restRot)[4];
    } SfAeAnim;
    typedef struct SfAeGobj {
        uint8_t pad00[8];
        SfAeAnim *anim;
        void *runtime;
        uint8_t pad10[18];
        uint8_t state;
    } SfAeGobj;
    extern SfAeMat SfAnimateElecSaved0;
    extern SfAeMat SfAnimateElecSaved1;
    extern SfAeMat SfAnimateElecSaved2;
    extern SfAeMat SfAnimateElecCurrent0;
    extern SfAeMat SfAnimateElecCurrent1;
    extern SfAeMat SfAnimateElecCurrent2;
    SfAeGobj *gobj = gobjArg;
    SfAeVec rot;
    SfAeVec jitter;
    SfAeMat m1;
    SfAeMat m2;
    int32_t i;
    SfAeMat *bone;

    if ((gobj->state == 1 || gobj->state == 2) && (gobj->anim->master->flags & 0x400000) &&
        !(gobj->anim->flags & 0x10) && gobj->runtime) {
        i = 0;
        iAnimateFrameRestoreLocalMatrix((void *)gobj->anim->bones[14], (void *)&SfAnimateElecSaved0, (void *)&SfAnimateElecCurrent0);
        iAnimateFrameRestoreLocalMatrix((void *)gobj->anim->bones[6], (void *)&SfAnimateElecSaved1, (void *)&SfAnimateElecCurrent1);
        iAnimateFrameRestoreLocalMatrix((void *)gobj->anim->bones[12], (void *)&SfAnimateElecSaved2, (void *)&SfAnimateElecCurrent2);
        EGSFrameUpdateHierarchy(gobj->anim->frame);
        m1.m[0][0] = gobj->anim->bones[6]->m[0][0];
        m1.m[0][1] = -gobj->anim->bones[6]->m[0][1];
        m1.m[0][2] = gobj->anim->bones[6]->m[0][2];
        m1.m[1][0] = -gobj->anim->bones[6]->m[1][0];
        m1.m[1][1] = gobj->anim->bones[6]->m[1][1];
        m1.m[1][2] = -gobj->anim->bones[6]->m[1][2];
        m1.m[2][0] = gobj->anim->bones[6]->m[2][0];
        m1.m[2][1] = -gobj->anim->bones[6]->m[2][1];
        m1.m[2][2] = gobj->anim->bones[6]->m[2][2];
        m1.t[0] = gobj->anim->bones[6]->t[0];
        m1.t[1] = -gobj->anim->bones[6]->t[1];
        m1.t[2] = gobj->anim->bones[6]->t[2];
        m2.m[0][0] = gobj->anim->bones[12]->m[0][0];
        m2.m[0][1] = -gobj->anim->bones[12]->m[0][1];
        m2.m[0][2] = gobj->anim->bones[12]->m[0][2];
        m2.m[1][0] = -gobj->anim->bones[12]->m[1][0];
        m2.m[1][1] = gobj->anim->bones[12]->m[1][1];
        m2.m[1][2] = -gobj->anim->bones[12]->m[1][2];
        m2.m[2][0] = gobj->anim->bones[12]->m[2][0];
        m2.m[2][1] = -gobj->anim->bones[12]->m[2][1];
        m2.m[2][2] = gobj->anim->bones[12]->m[2][2];
        m2.t[0] = gobj->anim->bones[12]->t[0];
        m2.t[1] = -gobj->anim->bones[12]->t[1];
        m2.t[2] = gobj->anim->bones[12]->t[2];
        for (; i < 15; i++) {
            bone = gobj->anim->bones[i];
            jitter.vx = (rand() & 0xFF) - 0x80;
            jitter.vy = (rand() & 0xFF) - 0x80;
            jitter.vz = (rand() & 0xFF) - 0x80;
            if (i == 1 || i == 7 || i == 4 || i == 10 || i == 6 || i == 12) {
                continue;
            }
            rot.vx = -gobj->anim->restRot[i][0];
            rot.vy = gobj->anim->restRot[i][1];
            rot.vz = -gobj->anim->restRot[i][2];
            rot.vx += jitter.vx;
            rot.vy += jitter.vy;
            rot.vz += jitter.vz;
            EGSFrameSetRotationParentYXZ((void *)bone, &rot);
        }
        EGSFrameUpdateHierarchy(gobj->anim->frame);
        EGSFrameSetMatrix((void *)gobj->anim->bones[6], 0, (void *)&m1);
        EGSFrameSetMatrix((void *)gobj->anim->bones[12], 0, (void *)&m2);
        EGSFrameUpdateHierarchy(gobj->anim->frame);
        iAnimateFrameSaveOffLocalMatrix((void *)gobj->anim->bones[14], (void *)&SfAnimateElecSaved0);
        iAnimateFrameSaveOffLocalMatrix((void *)gobj->anim->bones[6], (void *)&SfAnimateElecSaved1);
        iAnimateFrameSaveOffLocalMatrix((void *)gobj->anim->bones[12], (void *)&SfAnimateElecSaved2);
    }
}
#endif

/* 0x800D0F08: EGSDisplayHAnimate (prototype SIPHON.MAP name (egshmd.c), at the aligned position). Hierarchical display animation step: reads the next packed keyframe record of the animation script (handling the 0xFC loop marker and the start callback), decodes per-bone rotation deltas in 2/3/4/6-byte forms and optional translation bytes, rebuilds each changed frame's local matrix with EGSRotMatYXZ, or in blend mode eases the rotations toward the target pose with Fooble; at script end it either loops (with loop callback) or stops the animation. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void EGSDisplayHAnimate(uint8_t *hmd, uint8_t *objArg, int32_t a2)
{
    typedef struct SfHaMat { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfHaMat;
    typedef struct SfHaRot { int16_t vx, vy, vz, pad; } SfHaRot;
    typedef struct SfHaNode { SfHaMat local; uint8_t pad20[12]; uint8_t dirty; } SfHaNode;
    typedef struct SfHaFrame { uint8_t pad00[32]; SfHaNode *node; } SfHaFrame;
    typedef struct SfHaSkel { uint8_t pad00[4]; int32_t boneCount; } SfHaSkel;
    typedef struct SfHaDamage { uint8_t pad00[32]; SfHaSkel *skeleton; } SfHaDamage;
    typedef struct SfHaHmd {
        uint8_t pad00[16];
        SfHaDamage *damage;
        uint8_t pad14[4];
        SfHaFrame **frames;
        uint8_t pad1c[8];
        SfHaRot *rotations;
    } SfHaHmd;
    typedef void (*SfHaCallback)(void *, int32_t, int32_t);
    typedef struct SfHaObj {
        uint8_t pad00[4];
        int16_t id;
        uint8_t pad06[2];
        union { uint32_t all; uint8_t steps; } flags;
        uint8_t *start;
        uint8_t *cur;
        int32_t code;
        uint8_t pad18[4];
        SfHaCallback callback;
        uint32_t callbackFlags;
        int32_t callbackArg;
        int32_t type;
        int32_t loops;
        uint8_t pad30[4];
        SfHaRot targets[1];
    } SfHaObj;
    extern int16_t sfHaFooble(int32_t, int32_t) __asm__("Fooble");
    extern void sfHaRotMat(SfHaRot *, SfHaMat *) __asm__("EGSRotMatYXZ");
    extern void sfHaStop(void *, int32_t) __asm__("EGSDisplayHAStop");
    uint8_t apply = a2;
#define SF_HA_OBJ ((SfHaObj *)objArg)
    SfHaMat mat;
    SfHaHmd *h;
    SfHaSkel *skel;
    uint8_t blend;
    int32_t code;
    uint16_t mask;
    uint16_t weight;
    SfHaFrame **frames;
    uint8_t *data;
    uint8_t *start;
    SfHaRot *rot;
    SfHaFrame *frame;
    SfHaNode *node;
    SfHaNode *cur;
    int32_t b;
    int32_t n;
    int32_t i;

    weight = 0x7FFF;
    data = SF_HA_OBJ->cur;
    blend = (SF_HA_OBJ->flags.all >> 29) & 1;
    h = (SfHaHmd *)hmd;
    frames = h->frames;
    skel = h->damage->skeleton;
    if ((data[0] & 0xF0) != 0xF0) {
        return;
    }
    code = data[1];
    SF_HA_OBJ->code = code;
    if (!blend) {
        if (code == 0xFC && (SF_HA_OBJ->flags.all & 0x10000000)) {
            data = SF_HA_OBJ->cur = SF_HA_OBJ->start;
            code = data[1];
            SF_HA_OBJ->code = code;
        }
        if ((SF_HA_OBJ->callbackFlags & 0x04000000) && (SF_HA_OBJ->callbackFlags & 0xFF) == code && SF_HA_OBJ->callback != 0) {
            start = SF_HA_OBJ->start;
            SF_HA_OBJ->callback(hmd, code | 0x04000000, SF_HA_OBJ->callbackArg);
            if (SF_HA_OBJ->start != start) {
                return;
            }
        }
    } else {
        n = SF_HA_OBJ->flags.steps;
        if (code == 0xFC) {
            data = SF_HA_OBJ->cur = SF_HA_OBJ->start;
            code = data[1];
        }
        if (SF_HA_OBJ->type == 0x8000) {
            weight = 0x2B2D;
        } else if (SF_HA_OBJ->type == 0x4000) {
            weight = 0x54D2;
        }
        if (--n == 0) {
            SF_HA_OBJ->flags.all &= 0xDFFFFF00;
        } else {
            SF_HA_OBJ->flags.all = (SF_HA_OBJ->flags.all & ~0xFF) | n;
        }
    }
    data += 2;
    mask = (data[0] << 8) | data[1];
    data += 2;
    for (i = 0; i < skel->boneCount; i++, mask >>= 1) {
        b = data[0];
        rot = &h->rotations[i];
        frame = frames[i];
        if (blend) {
            node = frame->node;
            if (weight & 1) {
                rot->vx = sfHaFooble(rot->vx, SF_HA_OBJ->targets[i].vx);
                rot->vy = sfHaFooble(rot->vy, SF_HA_OBJ->targets[i].vy);
                rot->vz = sfHaFooble(rot->vz, SF_HA_OBJ->targets[i].vz);
                sfHaRotMat(rot, &mat);
                mat.t[0] = node->local.t[0];
                mat.t[1] = node->local.t[1];
                mat.t[2] = node->local.t[2];
                frame->node->local = mat;
                frame->node->dirty = 1;
            }
            weight >>= 1;
        }
        if (mask & 1) {
            if (blend) {
                if (!(b & 0x80)) {
                    data += 2;
                } else if (b & 0x40) {
                    data += 4;
                } else if (!(b & 0x20)) {
                    data += 3;
                } else {
                    data += 6;
                }
                if (code == 1 || i == 0) {
                    data += 3;
                }
            } else {
                if (!(b & 0x80)) {
                    uint8_t b1 = data[1];
                    data += 2;
                    rot->vx += (int32_t)(b << 25) >> 27;
                    rot->vy += (int32_t)((b << 30) | ((b1 & 0xE0) << 22)) >> 27;
                    rot->vz += (int32_t)(b1 << 27) >> 27;
                } else if (b & 0x40) {
                    uint8_t b1 = data[1];
                    uint8_t b2 = data[2];
                    int32_t b3 = data[3];
                    data += 4;
                    rot->vx += (int32_t)((b << 26) | ((b1 & 0xF0) << 18)) >> 22;
                    rot->vy += (int32_t)((b1 << 28) | ((b2 & 0xFC) << 20)) >> 22;
                    rot->vz += ((int32_t)(b2 << 30) >> 22) | b3;
                } else if (!(b & 0x20)) {
                    uint8_t b1 = data[1];
                    uint8_t b2 = data[2];
                    data += 3;
                    rot->vx += (int32_t)((b << 27) | ((b1 & 0xC0) << 19)) >> 25;
                    rot->vy += (int32_t)((b1 << 26) | ((b2 & 0x80) << 18)) >> 25;
                    rot->vz += (int32_t)(b2 << 25) >> 25;
                } else {
                    if (b & 0x10) {
                        b |= 0xE0;
                    } else {
                        b &= 0x1F;
                    }
                    { int32_t t = ((uint8_t)b << 8) + data[1]; rot->vx = t; }
                    { int32_t t = (data[2] << 8) + data[3]; rot->vy = t; }
                    { int32_t t = (data[4] << 8) + data[5]; rot->vz = t; }
                    data += 6;
                }
                if (code == 1) {
                    mat.t[0] = (int8_t)data[0];
                    mat.t[1] = -(data[1] << 24) >> 24;
                    mat.t[2] = (int8_t)data[2];
                    data += 3;
                } else {
                    cur = frame->node;
                    if (i == 0) {
                        data += 3;
                    }
                    mat.t[0] = cur->local.t[0];
                    mat.t[1] = cur->local.t[1];
                    mat.t[2] = cur->local.t[2];
                }
                if (apply) {
                    sfHaRotMat(rot, &mat);
                    frame->node->local = mat;
                    frame->node->dirty = 1;
                }
            }
        }
    }
    SF_HA_OBJ->cur = data;
    if (!blend && data[1] == 0xFC) {
        if ((SF_HA_OBJ->flags.all & 0x10000000) && --SF_HA_OBJ->loops != 0) {
            if ((SF_HA_OBJ->callbackFlags & 0x10000000) && SF_HA_OBJ->callback != 0) {
                SF_HA_OBJ->callback(hmd, 0x10000000, SF_HA_OBJ->callbackArg);
            }
        } else {
            sfHaStop(hmd, SF_HA_OBJ->id);
        }
    }
#undef SF_HA_OBJ
}
#endif

/* 0x8001A0A4: sub_8001A0A4 (placeholder name kept; the prototype counterpart func_80019B20 (camera.c) is unnamed in the prototype SIPHON.MAP). Camera move step: when the move is active, runs the per-component spring integrator (sub_8001A7AC) on X only, on all three vector components through sub_8001ABE4 or sub_8001A924 (the latter followed by a Y spring), or on X/Y/Z separately, depending on the move mode, copying value/velocity/acceleration through the shared spring scratch blocks. Returns 0 for an unknown mode. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint8_t sub_8001A0A4(void *moveArg)
{
    typedef struct SfCamVec4 { int32_t vx, vy, vz, pad; } SfCamVec4;
    typedef struct SfCamSpringScalarT {
        int32_t value, vel, accel, target, targetVel, targetAccel, maxVel, maxAccel, gain;
    } SfCamSpringScalarT;
    typedef struct SfCamSpringVectorT {
        SfCamVec4 value, vel, accel, target, targetVel, targetAccel;
        int32_t maxVel, maxAccel, gain;
    } SfCamSpringVectorT;
    typedef struct SfCamMoveInfo {
        uint8_t active;
        uint8_t pad01[3];
        int32_t type;
        int32_t mode;
        SfCamVec4 value, vel, accel;
        uint8_t pad3c[32];
        SfCamVec4 motionValue, motionVel, motionAccel;
        uint8_t pad8c[80];
        SfCamVec4 limit[3];
    } SfCamMoveInfo;
    extern SfCamSpringScalarT SfCamSpringScalar;
    extern SfCamSpringVectorT SfCamSpringVector;
    void sub_8001A7AC(SfCamSpringScalarT *);
    void sub_8001ABE4(SfCamSpringVectorT *);
    void sub_8001A924(SfCamSpringVectorT *);
    SfCamMoveInfo *move = moveArg;
    uint8_t ret = 1;

    if (move->active == 1) {
        if (move->type == 0) {
            SfCamSpringScalar.value = move->value.vx;
            SfCamSpringScalar.vel = move->vel.vx;
            SfCamSpringScalar.accel = move->accel.vx;
            SfCamSpringScalar.target = move->motionValue.vx;
            SfCamSpringScalar.targetVel = move->motionVel.vx;
            SfCamSpringScalar.targetAccel = move->motionAccel.vx;
            SfCamSpringScalar.maxVel = move->limit[0].vx;
            SfCamSpringScalar.maxAccel = move->limit[1].vx;
            SfCamSpringScalar.gain = move->limit[2].vx;
            sub_8001A7AC(&SfCamSpringScalar);
            move->value.vx = SfCamSpringScalar.value;
            move->vel.vx = SfCamSpringScalar.vel;
            move->accel.vx = SfCamSpringScalar.accel;
        } else {
            switch (move->mode) {
            case 0:
                SfCamSpringVector.value = move->value;
                SfCamSpringVector.vel = move->vel;
                SfCamSpringVector.accel = move->accel;
                SfCamSpringVector.target = move->motionValue;
                SfCamSpringVector.targetVel = move->motionVel;
                SfCamSpringVector.targetAccel = move->motionAccel;
                SfCamSpringVector.maxVel = move->limit[0].vx;
                SfCamSpringVector.maxAccel = move->limit[1].vx;
                SfCamSpringVector.gain = move->limit[2].vx;
                sub_8001ABE4(&SfCamSpringVector);
                move->value = SfCamSpringVector.value;
                move->vel = SfCamSpringVector.vel;
                move->accel = SfCamSpringVector.accel;
                break;
            case 1:
                SfCamSpringVector.value = move->value;
                SfCamSpringVector.vel = move->vel;
                SfCamSpringVector.accel = move->accel;
                SfCamSpringVector.target = move->motionValue;
                SfCamSpringVector.targetVel = move->motionVel;
                SfCamSpringVector.targetAccel = move->motionAccel;
                SfCamSpringVector.maxVel = move->limit[0].vx;
                SfCamSpringVector.maxAccel = move->limit[1].vx;
                SfCamSpringVector.gain = move->limit[2].vx;
                sub_8001A924(&SfCamSpringVector);
                move->value = SfCamSpringVector.value;
                move->vel = SfCamSpringVector.vel;
                move->accel = SfCamSpringVector.accel;
                SfCamSpringScalar.value = move->value.vy;
                SfCamSpringScalar.vel = move->vel.vy;
                SfCamSpringScalar.accel = move->accel.vy;
                SfCamSpringScalar.target = move->motionValue.vy;
                SfCamSpringScalar.targetVel = move->motionVel.vy;
                SfCamSpringScalar.targetAccel = move->motionAccel.vy;
                SfCamSpringScalar.maxVel = move->limit[0].vy;
                SfCamSpringScalar.maxAccel = move->limit[1].vy;
                SfCamSpringScalar.gain = move->limit[2].vy;
                sub_8001A7AC(&SfCamSpringScalar);
                move->value.vy = SfCamSpringScalar.value;
                move->vel.vy = SfCamSpringScalar.vel;
                move->accel.vy = SfCamSpringScalar.accel;
                break;
            case 2:
                SfCamSpringScalar.value = move->value.vx;
                SfCamSpringScalar.vel = move->vel.vx;
                SfCamSpringScalar.accel = move->accel.vx;
                SfCamSpringScalar.target = move->motionValue.vx;
                SfCamSpringScalar.targetVel = move->motionVel.vx;
                SfCamSpringScalar.targetAccel = move->motionAccel.vx;
                SfCamSpringScalar.maxVel = move->limit[0].vx;
                SfCamSpringScalar.maxAccel = move->limit[1].vx;
                SfCamSpringScalar.gain = move->limit[2].vx;
                sub_8001A7AC(&SfCamSpringScalar);
                move->value.vx = SfCamSpringScalar.value;
                move->vel.vx = SfCamSpringScalar.vel;
                move->accel.vx = SfCamSpringScalar.accel;
                SfCamSpringScalar.value = move->value.vy;
                SfCamSpringScalar.vel = move->vel.vy;
                SfCamSpringScalar.accel = move->accel.vy;
                SfCamSpringScalar.target = move->motionValue.vy;
                SfCamSpringScalar.targetVel = move->motionVel.vy;
                SfCamSpringScalar.targetAccel = move->motionAccel.vy;
                SfCamSpringScalar.maxVel = move->limit[0].vy;
                SfCamSpringScalar.maxAccel = move->limit[1].vy;
                SfCamSpringScalar.gain = move->limit[2].vy;
                sub_8001A7AC(&SfCamSpringScalar);
                move->value.vy = SfCamSpringScalar.value;
                move->vel.vy = SfCamSpringScalar.vel;
                move->accel.vy = SfCamSpringScalar.accel;
                SfCamSpringScalar.value = move->value.vz;
                SfCamSpringScalar.vel = move->vel.vz;
                SfCamSpringScalar.accel = move->accel.vz;
                SfCamSpringScalar.target = move->motionValue.vz;
                SfCamSpringScalar.targetVel = move->motionVel.vz;
                SfCamSpringScalar.targetAccel = move->motionAccel.vz;
                SfCamSpringScalar.maxVel = move->limit[0].vz;
                SfCamSpringScalar.maxAccel = move->limit[1].vz;
                SfCamSpringScalar.gain = move->limit[2].vz;
                sub_8001A7AC(&SfCamSpringScalar);
                move->value.vz = SfCamSpringScalar.value;
                move->vel.vz = SfCamSpringScalar.vel;
                move->accel.vz = SfCamSpringScalar.accel;
                break;
            default:
                ret = 0;
                break;
            }
        }
    }
    return ret;
}
#endif

/* 0x80048F3C: MovementGobjUpdatePosition (prototype SIPHON.MAP name (movement.c), at the aligned position). Movement position commit: for translation and/or rotation, copies the pending delta into the current delta, adds the delta (12-bit fixed point, rounded toward zero) to the pending position (rotation components wrapped to -2048..2048), pushes a changed position or rotation to the object's root frame with EGSFrameSetPosition or EGSFrameSetRotationYXZ, then clears the pending delta from the zero template. Returns 1. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t MovementGobjUpdatePosition(uint8_t *gobj, uint8_t translation, uint8_t rotation)
{
    typedef struct SfMvVec { int32_t vx, vy, vz, pad; } SfMvVec;
    typedef struct SfMvAxis {
        SfMvVec pos;
        SfMvVec delta;
        uint8_t pad20[32];
        SfMvVec nextPos;
        SfMvVec nextDelta;
        uint8_t pad60[32];
    } SfMvAxis;
    typedef struct SfMvState { SfMvAxis move; SfMvAxis turn; } SfMvState;
    extern const SfMvVec sfMvZero __asm__("SfVelocityResetTemplate");
    extern int32_t EGSFrameSetRotationYXZ(void *frame, void *reference, void *angles);
#define SF_MV (*(SfMvState **)(gobj + 12))
#define SF_FRAME (*(void **)(*(uint8_t **)(gobj + 8) + 12))
    SfMvState *mv = SF_MV;
    SfMvVec delta;
    SfMvVec pos;
    SfMvVec zero = sfMvZero;

    if (translation) {
        pos = mv->move.nextPos;
        delta = mv->move.nextDelta;
        mv->move.delta = delta;
        if (delta.vx != 0 || delta.vy != 0 || delta.vz != 0) {
            delta.vx = delta.vx < 0 ? -(-delta.vx >> 12) : delta.vx >> 12;
            delta.vy = delta.vy >= 0 ? delta.vy >> 12 : -(-delta.vy >> 12);
            delta.vz = delta.vz >= 0 ? delta.vz >> 12 : -(-delta.vz >> 12);
            pos.vx += delta.vx;
            pos.vy += delta.vy;
            pos.vz += delta.vz;
            mv->move.nextPos = pos;
        }
        if (pos.vx != mv->move.pos.vx || pos.vy != mv->move.pos.vy || pos.vz != mv->move.pos.vz) {
            EGSFrameSetPosition(SF_FRAME, 0, (const SfVector3 *)&pos);
            mv->move.pos = pos;
        }
        mv->move.nextDelta = zero;
    }
    if (rotation) {
        pos = mv->turn.nextPos;
        delta = mv->turn.nextDelta;
        mv->turn.delta = delta;
        if (delta.vx != 0 || delta.vy != 0 || delta.vz != 0) {
            delta.vx = delta.vx < 0 ? -(-delta.vx >> 12) : delta.vx >> 12;
            delta.vy = delta.vy >= 0 ? delta.vy >> 12 : -(-delta.vy >> 12);
            delta.vz = delta.vz >= 0 ? delta.vz >> 12 : -(-delta.vz >> 12);
            pos.vx += delta.vx;
            if (pos.vx > 2048) {
                pos.vx -= 4096;
            } else if (pos.vx < -2048) {
                pos.vx += 4096;
            }
            pos.vy += delta.vy;
            if (pos.vy > 2048) {
                pos.vy -= 4096;
            } else if (pos.vy < -2048) {
                pos.vy += 4096;
            }
            pos.vz += delta.vz;
            if (pos.vz > 2048) {
                pos.vz -= 4096;
            } else if (pos.vz < -2048) {
                pos.vz += 4096;
            }
            mv->turn.nextPos = pos;
        }
        pos = mv->turn.nextPos;
        if (pos.vx != mv->turn.pos.vx || pos.vy != mv->turn.pos.vy || pos.vz != mv->turn.pos.vz) {
            EGSFrameSetRotationYXZ(SF_FRAME, 0, &pos);
            mv->turn.pos = pos;
        }
        mv->turn.nextDelta = zero;
    }
    return 1;
#undef SF_MV
#undef SF_FRAME
}
#endif

/* 0x80088ACC: FriendlyGobjGetReferenceY (prototype SIPHON.MAP name (friendly.c), at the aligned position). Friendly reference height: for an object in CAS state 8 returns the negated Y of the ridden target bone (bone 8 or 2, when riding type 1 with the 0x400000 model flag) or of bone 8, less 212; otherwise returns the movement floor Y, or the stored reference Y less 9 (or the position Y less 105) when the object is jumping, climbing, off the floor by more than 64 or riding. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t FriendlyGobjGetReferenceY(uint8_t *gobj, uint8_t useMove)
{
    typedef struct SfFrVec { int32_t vx, vy, vz, pad; } SfFrVec;
    typedef struct SfFrFrame { uint8_t pad00[20]; int32_t t[3]; } SfFrFrame;
    typedef struct SfFrModel { uint8_t pad00[40]; uint32_t flags; } SfFrModel;
    typedef struct SfFrAnim {
        uint8_t pad00[8];
        uint8_t flags;
        uint8_t pad09[7];
        SfFrModel *model;
        uint8_t pad14[4];
        SfFrFrame **frames;
    } SfFrAnim;
    typedef struct SfFrTarget { uint8_t pad00[60]; int32_t bone; } SfFrTarget;
    typedef struct SfFrRide { int32_t type; uint8_t pad04[4]; SfFrTarget *target; } SfFrRide;
    typedef struct SfFrMove {
        SfFrVec pos;
        uint8_t pad10[252];
        SfFrVec ref;
        uint8_t pad11c[16];
        int32_t floorY;
        uint8_t pad130[100];
        uint32_t flags;
        uint8_t pad198[8];
        SfFrRide *ride;
    } SfFrMove;
    typedef struct SfFrCas { uint32_t flags; uint8_t pad04[4]; uint8_t active; } SfFrCas;
    typedef struct SfFrGobj {
        uint8_t pad00[8];
        SfFrAnim *anim;
        SfFrMove *move;
        SfFrCas *cas;
        uint8_t pad14[14];
        uint8_t npcState;
    } SfFrGobj;
#define SF_G ((SfFrGobj *)gobj)
    SfFrVec a;
    SfFrVec b;
    SfFrVec c;
    SfFrRide *ride;
    SfFrAnim *anim;
    int32_t floorY;

    ride = 0;
    if (SF_G != 0 && SF_G->move != 0) {
        if (SF_G->move->ride != 0) {
            ride = SF_G->move->ride;
        }
    }
    if (SF_G->cas->active == 8) {
        if ((uint8_t)(SF_G->npcState - 1) < 2 && ((anim = SF_G->anim)->model->flags & 0x400000) &&
            !(anim->flags & 0x10) && SF_G->move != 0 && ride != 0 && ride->type == 1 &&
            ride->target != 0 && (ride->target->bone == 8 || ride->target->bone == 2)) {
            a.vx = anim->frames[ride->target->bone]->t[0];
            a.vy = SF_G->anim->frames[ride->target->bone]->t[1];
            a.vz = SF_G->anim->frames[ride->target->bone]->t[2];
            a.vy = -a.vy;
            return a.vy - 212;
        }
        b.vx = SF_G->anim->frames[8]->t[0];
        b.vy = SF_G->anim->frames[8]->t[1];
        b.vz = SF_G->anim->frames[8]->t[2];
        b.vy = -b.vy;
        c.vx = SF_G->anim->frames[8]->t[0];
        c.vy = SF_G->anim->frames[8]->t[1];
        c.vz = SF_G->anim->frames[8]->t[2];
        c.vy = -c.vy;
        if (b.vy < c.vy) {
            return c.vy - 212;
        }
        return b.vy - 212;
    }
    floorY = SF_G->move->floorY;
    a = SF_G->move->ref;
    a.vy -= 9;
    if ((SF_G->cas->flags & 0x9000) || SF_G->cas->active == 4 || SF_G->cas->active == 10 ||
        (SF_G->cas->flags & 0x800000) || (SF_G->move->flags & 0x100) ||
        floorY == (int32_t)0x80000001 || a.vy - floorY > 64 || (ride != 0 && ride->type == 1)) {
        if (useMove) {
            return a.vy;
        }
        b = SF_G->move->pos;
        return b.vy - 105;
    }
    return floorY;
#undef SF_G
}
#endif

/* US 0x8002833C. CAS sequence eligibility, called by sub_80029048.
 * The November routine at 0x80029794 is unnamed in the MAP. See
 * func_80029794 in MrSapps/UnfilteredSyphon 8950f27, src/main/cas.c.
 * A completed slot blocks lookup. The sequence's block mask applies
 * only when at least one bit of its required mask is present. */
#ifdef SF_PS1_MATCHING
uint8_t sub_8002833C(void *context, void *setArg, const uint8_t *req, int32_t sub)
{
    typedef struct { int32_t current; int32_t action[3]; int32_t state[3]; } Slots;
    typedef struct { int32_t pad00[2]; Slots slots; } Queue;
    typedef struct { uint32_t flags; uint32_t flags2; uint8_t pad08[4]; Queue *queue; } Cas;
    typedef struct { uint8_t pad00[16]; Cas *cas; } Runtime;
    typedef struct { int16_t action; int16_t sub; uint8_t needFlags2; uint8_t blockFlags2; } Seq;
    extern Seq *sfCasFindSequence(uint8_t *, int32_t, int32_t) __asm__("CASGetAnimSequence");
    Runtime *rt = context;
    Slots *slots = &rt->cas->queue->slots;
    uint8_t *set = setArg;
    Seq *seq;

    if (slots->current != -1 && slots->state[slots->current] == 2)
        return 0;
    seq = sfCasFindSequence(set, req[1], sub);
    if ((rt->cas->flags2 & seq->needFlags2) && (rt->cas->flags2 & seq->blockFlags2))
        return 0;
    return 1;
}
#endif

/* 0x800283E0: sub_800283E0 (prototype counterpart func_80029838 (cas.c), unnamed in both MAPs). CAS rule gate: returns 1 when the queue's current slot is already in state 2; otherwise returns 0 when the rule's state mask excludes the requested state, when the rule forbids every flag (-1) and any CAS flag is set, when a required flag is missing, or when a forbidden flag is set, and 1 otherwise. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint8_t sub_800283E0(uint8_t *gobj, uint8_t *rule, uint8_t *req)
{
    typedef struct SfCrSlots { int32_t current; int32_t action[3]; int32_t state[3]; } SfCrSlots;
    typedef struct SfCrQueue { int32_t pad00[2]; SfCrSlots slots; } SfCrQueue;
    typedef struct SfCrCas { uint32_t flags; int32_t pad04[2]; SfCrQueue *queue; } SfCrCas;
    typedef struct SfCrRule { uint32_t stateMask; int32_t pad04; uint32_t require; int32_t forbid; } SfCrRule;
#define SF_CR_CAS (*(SfCrCas **)(gobj + 16))
#define SF_CR_RULE ((SfCrRule *)rule)
    SfCrSlots *slots;
    uint32_t flags;
    uint32_t have;
    int32_t result;

    slots = &SF_CR_CAS->queue->slots;
    if (slots->current != -1 && slots->state[slots->current] == 2) {
        return 1;
    }
    if (SF_CR_RULE->stateMask != 0 && !(SF_CR_RULE->stateMask & (1 << *req))) {
        return 0;
    }
    if (SF_CR_RULE->forbid == -1 && SF_CR_CAS->flags != 0) {
        return 0;
    }
    result = 0;
    flags = SF_CR_CAS->flags;
    have = flags & SF_CR_RULE->require;
    if (have != SF_CR_RULE->require) {
        return result;
    }
    if (SF_CR_RULE->forbid == -1 && flags != have) {
        return result;
    }
    if (SF_CR_CAS->flags & SF_CR_RULE->forbid) {
        return result;
    }
    return 1;
#undef SF_CR_CAS
#undef SF_CR_RULE
}
#endif

/* 0x8006FC48: sub_8006FC48 (prototype counterpart func_8006F810 (collision.c), unnamed in both MAPs). Collision bounce response: for NPC states 1 and 2 adds the negated current Y velocity to the pending acceleration; otherwise, when collision flag 4 is set, scales the pending velocity plus acceleration by the damping factor (0x1000 = none, 0 = stop) and the boost factor (0x1000 = double), then subtracts it from the pending acceleration. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_8006FC48(uint8_t *gobj)
{
    typedef struct SfCbVec { int32_t vx, vy, vz, pad; } SfCbVec;
    typedef struct SfCbMove {
        uint8_t pad000[160];
        SfCbVec curVel;
        uint8_t pad0B0[48];
        SfCbVec nextVel;
        SfCbVec nextAccel;
        uint8_t pad100[56];
        int32_t boost;
        int32_t damp;
        uint8_t pad140[84];
        uint32_t collFlags;
    } SfCbMove;
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
#define SF_CB_MOVE (*(SfCbMove **)(gobj + 12))
    SfCbVec v;
    SfCbVec w;
    int32_t f;

    if (gobj[34] == 1 || gobj[34] == 2) {
        v = SF_CB_MOVE->curVel;
        v.vx = 0;
        v.vz = 0;
        v.vy = -v.vy;
        SF_CB_MOVE->nextAccel.vx += v.vx;
        SF_CB_MOVE->nextAccel.vy += v.vy;
        SF_CB_MOVE->nextAccel.vz += v.vz;
    } else if (SF_CB_MOVE->collFlags & 4) {
        v.vx = SF_CB_MOVE->nextVel.vx + SF_CB_MOVE->nextAccel.vx;
        v.vy = SF_CB_MOVE->nextVel.vy + SF_CB_MOVE->nextAccel.vy;
        v.vz = SF_CB_MOVE->nextVel.vz + SF_CB_MOVE->nextAccel.vz;
        w = v;
        f = SF_CB_MOVE->damp;
        if (f != 0x1000) {
            if (f != 0) {
                w.vx = EGSMathFIXMul(w.vx, f);
                w.vy = EGSMathFIXMul(w.vy, f);
                w.vz = EGSMathFIXMul(w.vz, f);
            } else {
                w.vx = 0;
                w.vy = 0;
                w.vz = 0;
            }
        }
        f = SF_CB_MOVE->boost;
        if (f != 0) {
            if (f != 0x1000) {
                f += 0x1000;
                w.vx = EGSMathFIXMul(w.vx, f);
                w.vy = EGSMathFIXMul(w.vy, f);
                w.vz = EGSMathFIXMul(w.vz, f);
            } else {
                w.vx *= 2;
                w.vy *= 2;
                w.vz *= 2;
            }
        }
        w.vx = -w.vx;
        w.vy = -w.vy;
        w.vz = -w.vz;
        SF_CB_MOVE->nextAccel.vx += w.vx;
        SF_CB_MOVE->nextAccel.vy += w.vy;
        SF_CB_MOVE->nextAccel.vz += w.vz;
    }
#undef SF_CB_MOVE
}
#endif

/* 0x800CBF44: sub_800CBF44 (prototype SIPHON.MAP EGSAnimHMDLink (egsdisp.c); the name stays sub_ because existing callers declare it). HMD model link: binds the HMD data to the animation's model (flag 0x400000) and, for a single instance or an uncached multi-copy model, allocates the cache list and per-copy frame and rotation tables, creates one frame per HMD block from the block's rotation and translation, then links each frame to its parent block's frame or to the animation root. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_800CBF44(uint8_t *anim, uint8_t *hmdData, void *anims, int32_t copies)
{
    typedef struct SfHlMtx { int16_t r[3][3]; int16_t pad; int32_t t[3]; } SfHlMtx;
    typedef struct SfHlCache { int32_t count; uint8_t *slots; } SfHlCache;
    typedef struct SfHlSlot { void *owner; void **frames; void *rot; int32_t pad0C[12]; } SfHlSlot;
    typedef struct SfHlHmd { int32_t pad00; int32_t blockCount; int32_t primWords; int32_t pad0C; SfHlCache *cache; } SfHlHmd;
    typedef struct SfHlBlock {
        int32_t size;
        int32_t pad04[3];
        uint16_t r[9];
        int16_t t[3];
        uint8_t pad28[16];
        int16_t parent;
        int16_t pad3A;
        void *frame;
    } SfHlBlock;
    typedef struct SfHlModel { uint8_t pad00[32]; void *info; uint8_t pad24[4]; uint32_t flags; void *anims; } SfHlModel;
    typedef struct SfHlAnim {
        uint8_t pad00[12];
        void *frame;
        SfHlModel *model;
        int32_t pad14;
        void **frames;
        int32_t pad1C;
        void *haList;
        void *rot;
    } SfHlAnim;
    extern void *SfHlAlloc(int32_t size) __asm__("sf_hog_open_malloc");
    extern void SfHlFrameCreate(void **out, void *node) __asm__("EGSFrameCreateWithNode");
    extern void SfHlFrameSetMatrix(void *frame, SfHlMtx *m) __asm__("EGSFrameSetMatrixParent");
    extern void SfHlFrameLink(void *frame, void *parent) __asm__("EGSFrameLinkParent");
    void *root = ((SfHlAnim *)anim)->frame;
    SfHlHmd *hmd = (SfHlHmd *)hmdData;
#define a ((SfHlAnim *)anim)
    SfHlMtx m;
    SfHlCache *cache;
    SfHlSlot *slots;
    SfHlSlot *slot;
    void **frames;
    SfHlBlock *blk;
    void *parent;
    int32_t i;
    int32_t j;

    a->model->info = hmd;
    a->model->flags |= 0x400000;
    a->frames = 0;
    a->rot = 0;
    if (copies == 0 || hmd->cache == 0) {
        cache = SfHlAlloc(8);
        slots = SfHlAlloc(copies * sizeof(SfHlSlot));
        if (copies != 0) {
            cache->count = copies;
            cache->slots = (uint8_t *)slots;
            hmd->cache = cache;
        }
        for (i = 0; copies != 0 ? i < copies : i <= 0; i++) {
            frames = SfHlAlloc(hmd->blockCount * 4);
            if (copies != 0) {
                slot = &slots[i];
                slot->owner = 0;
                slot->frames = frames;
                slot->rot = SfHlAlloc(hmd->blockCount * 8);
            } else {
                a->frames = frames;
                a->rot = SfHlAlloc(hmd->blockCount * 8);
            }
            blk = (SfHlBlock *)(hmd->primWords * 4 + (int32_t)hmd + 36);
            for (j = 0; j < hmd->blockCount; j++) {
                m.r[0][0] = blk->r[0];
                m.r[1][0] = blk->r[1];
                m.r[2][0] = blk->r[2];
                m.r[0][1] = blk->r[3];
                m.r[1][1] = blk->r[4];
                m.r[2][1] = blk->r[5];
                m.r[0][2] = blk->r[6];
                m.r[1][2] = blk->r[7];
                m.r[2][2] = blk->r[8];
                m.t[0] = blk->t[0];
                m.t[1] = blk->t[1];
                m.t[2] = blk->t[2];
                SfHlFrameCreate(&frames[j], 0);
                blk->frame = frames[j];
                SfHlFrameSetMatrix(frames[j], &m);
                blk = (SfHlBlock *)((int32_t)blk + blk->size);
            }
            blk = (SfHlBlock *)(hmd->primWords * 4 + (int32_t)hmd + 36);
            for (j = 0; j < hmd->blockCount; j++) {
                if (blk->parent >= 0) {
                    parent = frames[blk->parent];
                } else {
                    parent = root;
                }
                SfHlFrameLink(frames[j], parent);
                blk = (SfHlBlock *)((int32_t)blk + blk->size);
            }
        }
    } else {
        a->frames = 0;
        a->rot = 0;
    }
    a->model->anims = anims;
    a->haList = 0;
#undef a
}
#endif

/* 0x800938CC: sub_800938CC (prototype counterpart func_800916CC (shadow.c), unnamed in both MAPs). Shadow texture poly build: loads the shadow texture record, then for each active shadow-packet entry transforms its corner vertices to screen space through the camera, builds a flat textured quad with the entry's depth and adds it to the display list, deleting the poly when the entry is flagged hidden. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_800938CC(uint8_t *shadow, int32_t *center, int32_t *points, int32_t count, uint8_t *rgb)
{
    typedef struct SfShTexImage {
        uint32_t *tim;
        void *slot;
        uint8_t animated;
        uint8_t loaded;
        uint32_t pmode;
        int16_t px;
        int16_t py;
        uint16_t pw;
        uint16_t ph;
        uint32_t *pixel;
        int16_t cx;
        int16_t cy;
        uint16_t cw;
        uint16_t ch;
        uint16_t *clut;
        int32_t extra;
    } SfShTexImage;
    typedef struct SfShPoly {
        uint32_t data;
        int32_t z;
        uint8_t pad08[7];
        uint8_t flags;
        uint8_t pad10[32];
    } SfShPoly;
    extern void SfShBuild(void *prim, uint32_t xy0, uint32_t xy1, uint32_t xy2, uint32_t xy3, uint32_t color, SfShTexImage *tex, int32_t abr) __asm__("EGSDisplayBuildPoly4FT");
    extern int32_t SfShAdd(void *view, SfShPoly *poly) __asm__("EGSDisplayAddPoly");
    extern int32_t SfShDelete(void *view, SfShPoly *poly) __asm__("EGSDisplayDeletePoly");
    extern void **SfShCamera __asm__("gCamera");
#define SH ((SfShPoly *)shadow)
    SfShTexImage tex;
    int32_t z;
    int32_t i;

    if (count == 4) {
        i = 0;
        if (points[2] > 0 && points[6] > 0 && points[10] > 0 && points[14] > 0) {
            tex.pmode = 2;
            tex.px = 768;
            tex.py = 160;
            tex.pw = 16;
            tex.ph = 32;
            tex.cx = 768;
            tex.cy = 483;
            SfShBuild(shadow, points[0] - (points[1] << 16), points[4] - (points[5] << 16),
                      points[12] - (points[13] << 16), points[8] - (points[9] << 16),
                      ((rgb[2] >> 2) << 16) + ((rgb[1] >> 2) << 8) + (rgb[0] >> 2), &tex, 2);
            SH[0].flags |= 2;
            z = (center[2] - 128) * 3 / 16;
            if (z < 0) {
                z = 0;
            }
            SH[0].z = z;
            if (SH[0].data == 0) {
                SfShAdd(*SfShCamera, &SH[0]);
            }
            i = 1;
        }
        for (; i < 4; i++) {
            if (SH[i].data != 0) {
                SfShDelete(*SfShCamera, &SH[i]);
            }
        }
    }
#undef SH
}
#endif

/* 0x80094668: sub_80094668 (prototype counterpart func_80092468 (shadow.c), unnamed in both MAPs; the name stays sub_ because existing callers declare it). Shadow packet update for one object: rejects objects outside the camera (or sniper camera when sniper mode is active) range, computes the object's ground shadow placement and corners through sub_80093AC0 and sub_800937DC, then emits the textured shadow polys through sub_800938CC; returns nonzero when a shadow was produced. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint8_t sub_80094668(uint32_t object, SfShadowPacket *packet, int32_t mode)
{
    typedef struct SfSdVec {
        int32_t vx;
        int32_t vy;
        int32_t vz;
        int32_t pad;
    } SfSdVec;
    typedef struct SfSdCaster {
        uint8_t pad000[312];
        uint8_t matrix[20];
        int32_t pos[3];
    } SfSdCaster;
    typedef struct SfSdState {
        SfSdVec pos;
        uint8_t pad010[284];
        int32_t groundY;
        uint8_t pad130[104];
        SfSdCaster *caster;
    } SfSdState;
    typedef struct SfSdObj {
        uint8_t pad00[12];
        SfSdState *state;
    } SfSdObj;
    extern uint8_t SfSdOutline(SfSdObj *obj, SfSdVec *center, SfSdVec *points, int32_t count) __asm__("sub_80093AC0");
    extern uint8_t SfSdColour(SfSdObj *obj, uint8_t *rgb) __asm__("sub_800937DC");
    extern void SfSdDraw(SfShadowPacket *shadow, SfSdVec *center, SfSdVec *points, int32_t count, uint8_t *rgb) __asm__("sub_800938CC");
    extern void SfSdSetup(void *camera, void *matrix) __asm__("EGSDisplaySetupTransformLocalToScreen");
    extern void SfSdProject(SfSdVec *in, SfSdVec *out) __asm__("EGSDisplayTransformWorldToScreen");
    extern int32_t SfSdSniperMode __asm__("gSniperMode");
    extern void *SfSdSniperCam __asm__("gSniperCam");
    extern void **SfSdCamera __asm__("gCamera");
    SfSdObj *obj = (SfSdObj *)object;
    SfSdVec center;
    SfSdVec pos;
    SfSdVec screenCenter;
    SfSdVec points[8];
    SfSdVec screenPoints[8];
    uint8_t rgb[4];
    SfSdCaster *caster;
    void *camera;
    int32_t i;

    if (obj != 0 && obj->state != 0 && obj->state->caster != 0 && SfSdOutline(obj, &center, points, mode)) {
        if (!SfSdColour(obj, rgb)) {
            return 0;
        }
        pos = obj->state->pos;
        pos.vy = obj->state->groundY;
        caster = obj->state->caster;
        caster->pos[0] = pos.vx;
        caster->pos[1] = pos.vy;
        caster->pos[2] = pos.vz;
        if (SfSdSniperMode != 2 || (camera = SfSdSniperCam) == 0) {
            camera = *SfSdCamera;
        }
        SfSdSetup(camera, caster->matrix);
        SfSdProject(&center, &screenCenter);
        if (screenCenter.vz > 0) {
            for (i = 0; i < mode; i++) {
                SfSdProject(&points[i], &screenPoints[i]);
            }
            SfSdDraw(packet, &screenCenter, screenPoints, mode, rgb);
            return 1;
        }
    }
    return 0;
}
#endif

/* 0x80055F5C: ParticleUpdate (prototype SIPHON.MAP name ParticleUpdate at 0x80057A90 (particle.c); retail adds the overlay breath puff, the taser sniper-mode tip and the camera-height tracking). Per-frame particle manager update: clears the pending song request, triggers the player's breath puff overlay effect every 32 ticks when particleBreathFlag is set and the player is eligible, updates damage packets and fire lights, detonates pending grenade-launcher groups and advances in-flight ones, positions the taser tip light, refreshes the default particle floor from the player's ground height, sets up the world-to-screen transform from the active camera, runs every live group's update and draw on the scratchpad stack, plays any requested song and finally posts message 16. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void ParticleUpdate(void)
{
    typedef struct SfPuVec {
        int32_t vx;
        int32_t vy;
        int32_t vz;
        int32_t pad;
    } SfPuVec;
    typedef struct SfPuGroup {
        uint8_t pad00[8];
        int16_t x;
        int16_t y;
        int16_t z;
        uint8_t pad0e[8];
        int16_t pending;
        int16_t owner;
        uint8_t pad1a[4];
        int16_t head;
        uint8_t pad20[7];
        uint8_t delay;
        uint8_t pad28[4];
        int32_t updateType;
        uint8_t pad30[4];
    } SfPuGroup;
    typedef struct SfPuParticle {
        uint8_t pad[104];
    } SfPuParticle;
    typedef struct SfPuLight {
        int32_t on;
        uint8_t pad04[40];
        void *frame;
    } SfPuLight;
    typedef struct SfPuBone {
        uint8_t pad00[20];
        int32_t vx;
        int32_t vy;
        int32_t vz;
    } SfPuBone;
    typedef struct SfPuAnim {
        uint8_t pad00[24];
        SfPuBone **bones;
    } SfPuAnim;
    typedef struct SfPuHealth {
        uint8_t pad00[8];
        int16_t health;
    } SfPuHealth;
    typedef struct SfPuPlayer {
        uint8_t pad00[8];
        SfPuAnim *anim;
        uint8_t pad0c[12];
        SfPuHealth *health;
    } SfPuPlayer;
    typedef struct SfPuMove {
        uint8_t pad000[300];
        int32_t floor;
    } SfPuMove;
    typedef struct SfPuRuntime {
        uint8_t pad00[12];
        SfPuMove *move;
    } SfPuRuntime;
    typedef struct SfPuInfo {
        uint8_t pad00[52];
        SfPuRuntime *runtime;
        uint8_t pad38[20];
    } SfPuInfo;
    typedef struct SfPuFrame {
        int16_t m[3][3];
    } SfPuFrame;
    typedef struct SfPuDisplay {
        uint8_t pad00[6];
        uint16_t flags;
    } SfPuDisplay;
    extern int abs(int);
    extern void SfPuBreathA(int32_t player) __asm__("SfOvlEntry_8014AB64");
    extern void SfPuBreathB(int32_t player) __asm__("SfOvlEntry_8014AC70");
    extern void SfPuDamageUpdate(void) __asm__("DamagePacketUpdate");
    extern void SfPuFireLight(void) __asm__("ParticleUpdateFireLight");
    extern void SfPuFree(SfPuGroup *g, SfPuParticle *p, int32_t flag, int32_t index) __asm__("ParticleFree");
    extern void SfPuLightOff(SfPuLight *light) __asm__("EGSDisplayPointSourceOff");
    extern void SfPuExplode(int32_t id, void *pos, uint8_t kind) __asm__("DamageExplosion");
    extern void SfPuGrenade(SfPuGroup *g) __asm__("ParticleUpdateGrenadeLauncher");
    extern void SfPuTip(SfPuPlayer *player, SfPuVec *tip) __asm__("WeaponGetTip");
    extern void SfPuFramePos(void *frame, int32_t mode, SfPuVec *pos) __asm__("EGSFrameSetPosition");
    extern void SfPuGetDisplay(void *camera, void **out) __asm__("CameraGetDisplay");
    extern void SfPuSetupView(void *view) __asm__("EGSDisplaySetupTransformWorldToScreen");
    extern void SfPuSong(int32_t a, int32_t b, int32_t c, int32_t d) __asm__("SysPlaySong");
    extern void SfPuPost(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h) __asm__("SysPostMessage");
    extern SfPuPlayer *SfPuObjPlayer __asm__("gObjPlayer");
    extern int32_t SfPuSniperMode __asm__("gSniperMode");
    extern int32_t SfPuWeapon __asm__("gCurrentWeapon");
    extern int32_t SfPuPlayerOffset __asm__("gPlayerOffset");
    extern int32_t SfPuExeTick __asm__("gExeTick");
    extern int16_t SfPuSysInfo __asm__("gSysInfo");
    extern SfPuInfo *SfPuObjects __asm__("gameObjectsInfo");
    extern SfPuDisplay *SfPuSniperCam __asm__("gSniperCam");
    extern void **SfPuCamera __asm__("gCamera");
    extern int32_t SfPuSongArg __asm__("SfWord_801166F4");
    extern int16_t SfPuCount __asm__("numActiveGroups");
    extern uint8_t *SfPuList __asm__("groupUpdateList");
    extern SfPuGroup *SfPuGroups __asm__("group");
    extern int16_t SfPuTaser __asm__("particleTaserState");
    extern int16_t SfPuFloor __asm__("SfParticleDefaultFloor");
    extern int16_t SfPuHeight __asm__("SfCameraHeightAbs");
    extern void *SfPuView __asm__("SfParticleViewMatrixRef");
    extern SfPuParticle SfPuPool[64] __asm__("SfParticlePool");
    extern SfPuLight SfPuLauncherLight __asm__("SfGrenadeLauncherLight");
    extern SfPuVec SfPuTaserTip __asm__("SfTaserTip");
    extern SfPuVec SfPuTaserStart __asm__("SfTaserTipStart");
    SfPuVec pos;
    SfPuVec base;
    extern int16_t particleBreathFlag;
    int32_t i;
    int32_t index;
    int32_t id;
    int32_t floor;
    SfPuGroup *g;
    void *camera;
    SfPuFrame *frame;

    SfPuSongArg = 0;
    if (particleBreathFlag && SfPuObjPlayer->health->health > 0 &&
        (!SfPuSniperMode || (SfPuWeapon != 12 && SfPuWeapon != 13 && SfPuWeapon != 18)) &&
        !((SfPuExeTick + SfPuPlayerOffset * 4) & 0x1F)) {
        if (SfPuSysInfo != 9) {
            SfPuBreathA(SfPuPlayerOffset);
        } else {
            SfPuBreathB(SfPuPlayerOffset);
        }
    }
    SfPuDamageUpdate();
    SfPuFireLight();
    if (SfPuCount > 0) {
        for (i = 0; SfPuList[i] != 0xFF; i++) {
            g = &SfPuGroups[SfPuList[i]];
            if (g->head >= 0) {
                if (g->delay == 0) {
                    if (g->pending != 0) {
                        if (g->updateType == 8) {
                            id = g->owner;
                            pos.vx = g->x;
                            pos.vy = g->y;
                            pos.vz = g->z;
                            SfPuFree(g, &SfPuPool[g->head], 0, g->head);
                            i--;
                            if (SfPuLauncherLight.on) {
                                SfPuLightOff(&SfPuLauncherLight);
                            }
                            SfPuExplode(id, &pos, 1);
                        }
                        g->pending = 0;
                    }
                } else if (g->updateType == 8) {
                    SfPuGrenade(g);
                }
            }
        }
        if (SfPuTaser) {
            if (!SfPuSniperMode) {
                SfPuTip(SfPuObjPlayer, &SfPuTaserTip);
            } else {
                SfPuTaserTip.vx = SfPuObjPlayer->anim->bones[11]->vx;
                SfPuTaserTip.vy = SfPuObjPlayer->anim->bones[11]->vy;
                SfPuTaserTip.vz = SfPuObjPlayer->anim->bones[11]->vz;
                SfPuTaserTip.vy = -SfPuTaserTip.vy;
                base.vx = SfPuObjPlayer->anim->bones[5]->vx;
                base.vy = SfPuObjPlayer->anim->bones[5]->vy;
                base.vz = SfPuObjPlayer->anim->bones[5]->vz;
                base.vy = -base.vy;
                SfPuTaserTip.vx += SfPuTaserTip.vx - base.vx;
                SfPuTaserTip.vz += SfPuTaserTip.vz - base.vz;
                SfPuTaserTip.vy -= 0x40;
            }
            SfPuFramePos(SfPuLauncherLight.frame, 0, &SfPuTaserStart);
        }
        floor = SfPuObjects[SfPuPlayerOffset].runtime->move->floor;
        if (floor > -0x7D00) {
            SfPuFloor = floor;
        }
        if (SfPuSniperCam->flags & 1) {
            camera = &SfPuSniperCam;
        } else {
            camera = SfPuCamera;
        }
        i = 0;
        SfPuGetDisplay(camera, &SfPuView);
        base.vx = (*(SfPuFrame **)*SfPuCamera)->m[0][2];
        base.vy = (*(SfPuFrame **)*SfPuCamera)->m[1][2];
        base.vz = (*(SfPuFrame **)*SfPuCamera)->m[2][2];
        base.vy = -base.vy;
        SfPuHeight = abs(base.vy);
        SfPuSetupView(SfPuView);
        for (; SfPuList[i] != 0xFF;) {
            index = SfPuList[i];
            g = &SfPuGroups[index];
            if (g->head >= 0) {
                if (g->delay) {
                    g->delay--;
                } else {
                    SF_SPAD_CALL1(ssUpdateAndDisplay, g);
                }
            }
            if (index == SfPuList[i]) {
                i++;
            }
        }
        if (SfPuSongArg) {
            SfPuSong(2, 0x17, 0, SfPuSongArg);
        }
    }
    SfPuPost(0x10, 4, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
}
#endif

/* 0x80093AC0: sub_80093AC0 (prototype counterpart func_800918C0 (shadow.c), unnamed in both MAPs; the name stays sub_ because existing callers declare it). Character shadow footprint: for character objects with a shadow-casting model, builds a ground-aligned basis from the object's facing, measures the extent of five key bones in that basis to get a bounding rectangle, then writes the footprint centre and 4, 6 or 8 corner points (mirrored through the centre) in world space; returns 1, or 0 for non-characters, hidden models or an unsupported corner count. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint8_t sub_80093AC0(void *objArg, void *centerArg, void *pointsArg, int32_t count)
{
    typedef struct SfOlVec {
        int32_t vx;
        int32_t vy;
        int32_t vz;
        int32_t pad;
    } SfOlVec;
    typedef struct SfOlSVec {
        int16_t vx;
        int16_t vy;
        int16_t vz;
        int16_t pad;
    } SfOlSVec;
    typedef struct SfOlMat {
        int16_t m[3][3];
        int16_t pad;
        int32_t t[3];
    } SfOlMat;
    typedef struct SfOlModel {
        uint8_t pad00[40];
        uint32_t flags;
    } SfOlModel;
    typedef struct SfOlAnim {
        uint8_t pad00[8];
        uint8_t flags;
        uint8_t pad09[3];
        SfOlMat *frame;
        SfOlModel *model;
        uint8_t pad14[4];
        SfOlMat **bones;
    } SfOlAnim;
    typedef struct SfOlObj {
        uint8_t pad00[8];
        SfOlAnim *anim;
        SfOlVec *pos;
        uint8_t pad10[18];
        uint8_t kind;
    } SfOlObj;
    extern const SfOlVec SfOlUp __asm__("D_80013554");
    extern void SfOlNormal(SfOlVec *in, SfOlVec *out) __asm__("GTEMath_VectorNormal");
    extern void SfOlTranspose(SfOlMat *in, SfOlMat *out) __asm__("TransposeMatrix");
    extern void SfOlSetRot(SfOlMat *m) __asm__("SetRotMatrix");
    extern void SfOlSetTrans(SfOlMat *m) __asm__("SetTransMatrix");
    extern void SfOlApply(SfOlSVec *in, SfOlVec *out) __asm__("ApplyRotMatrix");
#define SF_OL_FIX(x) ((x) >= 0 ? (x) >> 12 : -(-(x) >> 12))
#define SF_OL_HALF(x) ((x) >= 0 ? (x) >> 1 : -(-(x) >> 1))
#define SF_OL_MIRROR(d, s) ((d)->vx = -(s)->vx, (d)->vy = (s)->vy, (d)->vz = -(s)->vz)
#define obj ((SfOlObj *)objArg)
#define center ((SfOlVec *)centerArg)
#define points ((SfOlVec *)pointsArg)
    int32_t i;

    if ((uint32_t)(obj->kind - 1) < 2) {
        if ((obj->anim->model->flags & 0x400000) && !(obj->anim->flags & 0x10) && obj->pos != 0) {
            SfOlVec box[2] = { { -32, 0, -16 }, { 32, 0, 16 } };
            SfOlMat basis;

            {
                int32_t joints[5] = { 0, 7, 1, 9, 3 };
                SfOlVec reach[5] = { { 32, 0, 16 }, { 12, 0, 16 }, { 12, 0, 16 }, { 3, 0, 3 }, { 3, 0, 3 } };
                SfOlVec origin;
                SfOlMat local = { 0 };
                SfOlVec ahead;

                origin = *obj->pos;
                {
                    SfOlVec across;
                    SfOlVec up = SfOlUp;

                    ahead.vx = obj->anim->frame->m[0][2];
                    ahead.vy = obj->anim->frame->m[1][2];
                    ahead.vz = obj->anim->frame->m[2][2];
                    ahead.vy = -ahead.vy;
                    if (ahead.vy != 0) {
                        ahead.vy = 0;
                        SfOlNormal(&ahead, &ahead);
                    }
                    across.vx = ahead.vz;
                    across.vy = 0;
                    across.vz = -ahead.vx;
                    basis.m[0][0] = across.vx;
                    basis.m[1][0] = across.vy;
                    basis.m[2][0] = across.vz;
                    basis.m[0][1] = up.vx;
                    basis.m[1][1] = up.vy;
                    basis.m[2][1] = up.vz;
                    basis.m[0][2] = ahead.vx;
                    basis.m[1][2] = ahead.vy;
                    basis.m[2][2] = ahead.vz;
                }
                SfOlTranspose(&basis, &local);
                local.t[0] = basis.t[0];
                local.t[1] = basis.t[1];
                local.t[2] = basis.t[2];
                SfOlSetRot(&local);
                SfOlSetTrans(&local);
                {
                    for (i = 0; i < 5; i++) {
                        SfOlVec v;
                        SfOlSVec s;
                        SfOlVec lo;
                        SfOlVec hi;
                        int32_t j = joints[i];

                        v.vx = obj->anim->bones[j]->t[0];
                        v.vy = obj->anim->bones[j]->t[1];
                        v.vz = obj->anim->bones[j]->t[2];
                        v.vy = -v.vy;
                        v.vx -= origin.vx;
                        v.vy -= origin.vy;
                        v.vz -= origin.vz;
                        s.vx = v.vx;
                        s.vy = v.vy;
                        s.vz = v.vz;
                        SfOlApply(&s, &v);
                        {
                            int32_t vx = v.vx;
                            int32_t rx = (reach + i)->vx;
                            int32_t vz = v.vz;
                            int32_t rz = (reach + i)->vz;

                            hi.vx = vx + rx;
                            hi.vz = vz + rz;
                            lo.vx = vx - rx;
                            lo.vz = vz - rz;
                        }
                        if (box[1].vx < hi.vx) {
                            box[1].vx = hi.vx;
                        }
                        if (lo.vx < box[0].vx) {
                            box[0].vx = lo.vx;
                        }
                        if (box[1].vz < hi.vz) {
                            box[1].vz = hi.vz;
                        }
                        if (lo.vz < box[0].vz) {
                            box[0].vz = lo.vz;
                        }
                    }
                }
            }
            {
                SfOlVec ax;
                SfOlVec az;
                SfOlVec ex;
                SfOlVec ez;
                SfOlVec hx;
                SfOlVec hz;
                SfOlVec cx;
                SfOlVec cz;

                {
                    ax.vx = basis.m[0][0];
                    ax.vy = basis.m[1][0];
                    ax.vz = basis.m[2][0];
                    az.vx = basis.m[0][2];
                    az.vy = basis.m[1][2];
                    az.vz = basis.m[2][2];
                    ex.vx = ax.vx * ((box[1].vx - box[0].vx) / 2);
                    ex.vy = ax.vy;
                    ex.vz = ax.vz * ((box[1].vx - box[0].vx) / 2);
                    ex.vx = SF_OL_FIX(ex.vx);
                    ex.vy = SF_OL_FIX(ex.vy);
                    ex.vz = SF_OL_FIX(ex.vz);
                    ez.vx = az.vx * ((box[1].vz - box[0].vz) / 2);
                    ez.vy = az.vy;
                    ez.vz = az.vz * ((box[1].vz - box[0].vz) / 2);
                    ez.vx = SF_OL_FIX(ez.vx);
                    ez.vy = SF_OL_FIX(ez.vy);
                    ez.vz = SF_OL_FIX(ez.vz);
                    cx.vx = ax.vx * ((box[1].vx + box[0].vx) / 2);
                    cx.vy = ax.vy;
                    cx.vz = ax.vz * ((box[1].vx + box[0].vx) / 2);
                    cx.vx = SF_OL_FIX(cx.vx);
                    cx.vy = SF_OL_FIX(cx.vy);
                    cx.vz = SF_OL_FIX(cx.vz);
                    cz.vx = az.vx * ((box[1].vz + box[0].vz) / 2);
                    cz.vy = az.vy;
                    cz.vz = az.vz * ((box[1].vz + box[0].vz) / 2);
                    cz.vx = SF_OL_FIX(cz.vx);
                    cz.vy = SF_OL_FIX(cz.vy);
                    cz.vz = SF_OL_FIX(cz.vz);
                }
                center->vx = cx.vx + cz.vx;
                center->vy = cx.vy + cz.vy;
                center->vz = cx.vz + cz.vz;
                hx.vx = SF_OL_HALF(ex.vx);
                hx.vy = ex.vy;
                hx.vz = SF_OL_HALF(ex.vz);
                hz.vx = SF_OL_HALF(ez.vx);
                hz.vy = ez.vy;
                hz.vz = SF_OL_HALF(ez.vz);
                switch (count) {
                case 4:
                    points[0].vx = ez.vx - ex.vx;
                    points[0].vy = ez.vy - ex.vy;
                    points[0].vz = ez.vz - ex.vz;
                    points[1].vx = ez.vx + ex.vx;
                    points[1].vy = ez.vy + ex.vy;
                    points[1].vz = ez.vz + ex.vz;
                    SF_OL_MIRROR(&points[2], &points[0]);
                    SF_OL_MIRROR(&points[3], &points[1]);
                    break;
                case 6:
                    points[0].vx = ez.vx - hx.vx;
                    points[0].vy = ez.vy - hx.vy;
                    points[0].vz = ez.vz - hx.vz;
                    points[1].vx = ez.vx + hx.vx;
                    points[1].vy = ez.vy + hx.vy;
                    points[1].vz = ez.vz + hx.vz;
                    points[2] = ex;
                    SF_OL_MIRROR(&points[3], &points[0]);
                    SF_OL_MIRROR(&points[4], &points[1]);
                    SF_OL_MIRROR(&points[5], &points[2]);
                    break;
                case 8:
                    points[0].vx = ez.vx - hx.vx;
                    points[0].vy = ez.vy - hx.vy;
                    points[0].vz = ez.vz - hx.vz;
                    points[1].vx = ez.vx + hx.vx;
                    points[1].vy = ez.vy + hx.vy;
                    points[1].vz = ez.vz + hx.vz;
                    points[2].vx = ex.vx + hz.vx;
                    points[2].vy = ex.vy + hz.vy;
                    points[2].vz = ex.vz + hz.vz;
                    points[3].vx = ex.vx - hz.vx;
                    points[3].vy = ex.vy - hz.vy;
                    points[3].vz = ex.vz - hz.vz;
                    SF_OL_MIRROR(&points[4], &points[0]);
                    SF_OL_MIRROR(&points[5], &points[1]);
                    SF_OL_MIRROR(&points[6], &points[2]);
                    SF_OL_MIRROR(&points[7], &points[3]);
                    break;
                default:
                    return 0;
                }
                for (i = 0; i < count; i++) {
                    points[i].vx += center->vx;
                    points[i].vy += center->vy;
                    points[i].vz += center->vz;
                }
                return 1;
            }
        }
    }
    return 0;
#undef SF_OL_FIX
#undef SF_OL_HALF
#undef SF_OL_MIRROR
#undef obj
#undef center
#undef points
}
#endif

/* US 0x8003FB0C. Dispatch slot 14 corresponds to InterfaceUpdate at
 * 0x8003FF00 in the November MAP. See MrSapps/UnfilteredSyphon 8950f27,
 * src/main/interface.c. Retail drops the prototype's extra interface
 * check before drawing the radar. The mode can change during the update. */
#ifdef SF_PS1_MATCHING
void InterfaceUpdate(void)
{
    extern uint8_t gInEOLState __asm__("SfByte_801168D8");
    extern uint8_t sf_lower_radar_enabled_byte;
    extern int32_t SfInterfaceMode;
    extern uint32_t SfRadarFramePolys[2][9];
    extern uint8_t SfInterfaceAnimating;
    extern void NPCLosCheck(void);
    extern void NPCAim(void);
    extern void SniperUpdate(void);
    extern void sub_8003F634(void);
    extern void sub_8003D100(void);
    extern void WeaponUpdate(void);
    extern uint8_t InterfaceAnimate(void);
    extern void sub_80044870(void);
    extern void iInterfaceDoSniffer(void);
    extern void sub_80044900(void);
    extern void sub_8003DB64(void);
    extern void SysPostMessage(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);

    if (!gInEOLState) {
        NPCLosCheck();
        NPCAim();
    }
    SniperUpdate();
    if (SfInterfaceMode == 1) {
        SF_SPAD_CALL0(sub_8003F634);
    }
    if (sf_lower_radar_enabled_byte && SfRadarFramePolys[0][0])
        sub_8003D100();
    WeaponUpdate();
    if (SfInterfaceAnimating) {
        InterfaceAnimate();
    } else {
        switch (SfInterfaceMode) {
        case 0:
        case 1:
        case 4:
        case 6:
        case 7:
        case 8:
        case 9:
            break;
        case 2:
        case 3:
            sub_80044870();
            break;
        case 5:
            iInterfaceDoSniffer();
            sub_80044900();
            break;
        }
        sub_8003DB64();
    }
    SysPostMessage(14, 4, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
}
#endif

/* 0x80044870: sub_80044870 (prototype counterpart func_800454B8 (interface.c), unnamed in both MAPs). Interface idle flicker: while the interface mode is 2 or 3, a 1-in-16 random roll sets the flicker counter at 0x80116670 to a random value 0..5, otherwise the counter counts down to zero. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_80044870(void)
{
    extern int rand(void);
    extern int32_t SfInterfaceMode;
    extern int32_t SfWord_80116670;

    if (SfInterfaceMode != 2) {
        if (SfInterfaceMode != 3)
            return;
    }
    if ((rand() & 0xF) == 15) {
        SfWord_80116670 = rand() % 6;
    } else if (SfWord_80116670 > 0) {
        SfWord_80116670--;
    }
}
#endif

/* 0x800734E4: CollisionPhysicsGobj_DetectorMotion (prototype and demo SIPHON.MAP name CollisionPhysicsGobj_DetectorMotion (cobj.c), at the aligned position). Collision detector motion response: combines the object's momentum exchange and its own drive with the detector, projects them onto the contact faces, decides static or kinetic contact from the projected speed (with hysteresis on the previous state), sets each contact's friction coefficient from the detector's floor or wall coefficients, sums the friction and registers the resulting force on the object and the negated force on the other object; returns 1. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t CollisionPhysicsGobj_DetectorMotion(void *self, void *other, void *physArg, void *contactsArg, int32_t count, uint8_t *kineticOut)
{
    typedef struct { int32_t x, y, z, w; } SfDmVec;
    typedef struct {
        uint8_t pad0[0x24];
        int32_t floorMinY, floorMaxY;
        int32_t wallStatic, wallKinetic, floorStatic, floorKinetic;
    } SfDmPhys;
    typedef struct {
        uint8_t pad0[0x44];
        SfDmVec normal;
        int32_t pad54;
        SfDmVec motion;
        uint8_t pad68[0x14];
        int32_t staticCoef, kineticCoef, coef;
    } SfDmContact;
    typedef struct { uint8_t pad0[0x10]; int32_t noProject; uint8_t pad14[0x18]; void *hold; } SfDmColl;
    typedef struct { uint8_t pad0[0x1A0]; SfDmColl *coll; } SfDmMove;
    typedef struct { uint8_t pad0[12]; SfDmMove *move; } SfDmGobj;
    extern void sub_80072274(void *self, void *other, SfDmVec *a, SfDmVec *b);
    extern void sub_8007265C(void *self, void *phys, SfDmVec *a, SfDmVec *b);
    extern void sub_8007159C(SfDmVec *v, SfDmVec *proj, SfDmVec *axis, int32_t *limit, SfDmContact **hits, int32_t *count);
    extern void iCollisionPhysicsVectorProjectOnFaces(SfDmVec *v, SfDmContact **hits, int32_t count, SfDmVec *axis, SfDmVec *out, int32_t *len);
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern int32_t iCollisionPhysicsFaceGetFrictionForceValue(uint8_t *contact, int32_t *out);
    extern int32_t iCollisionPhysicsGetKineticFrictionForce(SfDmVec *v, int32_t force, SfDmVec *out);
    extern void sub_800732D8(SfDmPhys *phys, SfDmContact **hits, int32_t count, SfDmVec *force);
    extern void PhysicsGobjRegisterForce(void *gobj, SfDmVec *force);
#define phys ((SfDmPhys *)physArg)
#define hits ((SfDmContact **)contactsArg)
#define SF_DM_COEF(hit, a, b)                       \
    if ((a) == 0x1000) {                            \
        (hit)->coef = (b);                          \
    } else if ((b) == 0x1000) {                     \
        (hit)->coef = (a);                          \
    } else {                                        \
        (hit)->coef = EGSMathFIXMul((a), (b));      \
    }
    SfDmVec a, b, c, d, e, f, axis, force;
    int32_t limit[2];
    SfDmVec h, fr, kin;
    int32_t len, friction;
    SfDmColl *coll;
    uint8_t prev, kinetic;
    int32_t staticSum, i;

    prev = *kineticOut;
    *kineticOut = 0;
    coll = ((SfDmGobj *)self)->move->coll;
    if (count == 0)
        return 1;
    sub_80072274(self, other, &a, &b);
    sub_8007265C(self, phys, &c, &d);
    if (coll->hold == NULL) {
        a.x += c.x; a.y += c.y; a.z += c.z;
        b.x += d.x; b.y += d.y; b.z += d.z;
    } else {
        a.y += c.y;
        b.y += d.y;
    }
    sub_8007159C(&b, &f, &axis, limit, hits, &count);
    e.x = b.x - f.x;
    e.y = b.y - f.y;
    e.z = b.z - f.z;
    if (count == 0)
        return 1;
    if (coll->hold != NULL && count != 3) {
        c.y = 0;
        d.y = 0;
        iCollisionPhysicsVectorProjectOnFaces(&c, hits, count, &axis, &c, NULL);
        iCollisionPhysicsVectorProjectOnFaces(&d, hits, count, &axis, &d, NULL);
        a.x += c.x; a.y += c.y; a.z += c.z;
        b.x += d.x; b.y += d.y; b.z += d.z;
    }
    force.x = 0;
    force.y = 0;
    force.z = 0;
    iCollisionPhysicsVectorProjectOnFaces(&a, hits, count, &axis, &h, &len);
    for (i = 0; i < count; i++)
        hits[i]->motion = h;
    if (prev == 0 ? len >= 0x3321 : len >= 0x1981) {
        kinetic = 1;
    } else {
        kinetic = 0;
    }
    staticSum = 0;
    fr.x = 0;
    fr.y = 0;
    fr.z = 0;
    for (i = 0; i < count; i++) {
        if (hits[i]->normal.y >= phys->floorMinY && hits[i]->normal.y <= phys->floorMaxY) {
            if (kinetic == 0) {
                SF_DM_COEF(hits[i], hits[i]->staticCoef, phys->floorStatic)
            } else {
                SF_DM_COEF(hits[i], hits[i]->kineticCoef, phys->floorKinetic)
            }
        } else if (kinetic == 0) {
            SF_DM_COEF(hits[i], hits[i]->staticCoef, phys->wallStatic)
        } else {
            SF_DM_COEF(hits[i], hits[i]->kineticCoef, phys->wallKinetic)
        }
        iCollisionPhysicsFaceGetFrictionForceValue((uint8_t *)hits[i], &friction);
        if (kinetic == 1) {
            iCollisionPhysicsGetKineticFrictionForce(&hits[i]->motion, friction, &kin);
            fr.x += kin.x;
            fr.y += kin.y;
            fr.z += kin.z;
        } else {
            staticSum += friction;
        }
    }
    if (kinetic == 1) {
        force.x = -e.x; force.y = -e.y; force.z = -e.z;
        force.x += fr.x; force.y += fr.y; force.z += fr.z;
    } else if (limit[0] < staticSum) {
        force.x = -b.x; force.y = -b.y; force.z = -b.z;
    } else {
        kinetic = 1;
        force.x = -e.x; force.y = -e.y; force.z = -e.z;
    }
    if (coll->noProject == 0)
        sub_800732D8(phys, hits, count, &force);
    PhysicsGobjRegisterForce(self, &force);
    if (other != NULL) {
        force.x = -force.x; force.y = -force.y; force.z = -force.z;
        PhysicsGobjRegisterForce(other, &force);
    }
    *kineticOut = kinetic;
    return 1;
#undef SF_DM_COEF
#undef phys
#undef hits
}
#endif

/* 0x800340AC: sub_800340AC (prototype counterpart func_80034D24 (target.c), unnamed in both MAPs). Target surface sampler: picks a random polygon from the object's animation polygon list; when an eye point is given, walks the list from there until it finds a sized polygon (data word-aligned, flag byte bit 0x40 clear) facing the eye. For the chosen polygon it returns a random point (vertex 0 plus random 12-bit fractions of each edge toward the other vertices, Y negated) and its Y-negated normal. Returns 1 when a polygon was chosen, else 0. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint8_t sub_800340AC(void *objArg, int32_t *eye, int32_t *point, int32_t *normal)
{
    typedef struct { int16_t x, y, z, w; } SfTpSVec;
    typedef struct {
        int32_t numVerts;
        uint32_t *data;
        SfTpSVec *normal;
        int32_t pad0C[2];
        SfTpSVec *verts[4];
    } SfTpPoly;
    typedef struct SfTpNode { int32_t pad0; struct SfTpNode *next; SfTpPoly poly; } SfTpNode;
    typedef struct { uint8_t pad0[40]; SfTpNode *polys; } SfTpAnim;
    typedef struct { uint8_t pad0[8]; SfTpAnim *anim; } SfTpObj;
    extern int rand(void);
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
#define obj ((SfTpObj *)objArg)
    int32_t step[3];
    SfTpNode *node;
    SfTpNode *pick;
    SfTpPoly *poly;
    int32_t count;
    int32_t r;
    int32_t t;
    uint32_t size;
    uint8_t found;

    count = 0;
    for (node = obj->anim->polys; node != NULL; node = node->next)
        count++;
    if (count == 0)
        return 0;
    r = rand() % count;
    node = obj->anim->polys;
    for (count = 0; count < r;) {
        count++;
        node = node->next;
    }
    pick = node;
    if (eye != NULL) {
        found = 0;
        do {
            int32_t d[3];
            SfTpPoly *p;
            SfTpSVec *v;
            SfTpSVec *n;
            uint8_t *flags;
            uint32_t *data;

            p = &node->poly;
            data = p->data;
            if ((uint32_t)data & 3) {
                size = 0;
            } else {
                if (p->numVerts == 4)
                    flags = (uint8_t *)data - 1;
                else
                    flags = (uint8_t *)data - 12;
                if (*flags & 0x40)
                    size = 0;
                else
                    size = data[-1] & 0x7FFFFFFF;
            }
            if (size != 0) {
                v = p->verts[0];
                n = p->normal;
                d[0] = v->x - eye[0];
                d[1] = -v->y - eye[1];
                d[2] = v->z - eye[2];
                if (n->x * d[0] - n->y * d[1] + n->z * d[2] <= 0) {
                    found = 1;
                    pick = node;
                }
            }
            node = node->next;
            if (node == NULL)
                node = obj->anim->polys;
        } while (!found && node != NULL && node != pick);
    } else {
        found = 1;
    }
    if (found == 1) {
        poly = &pick->poly;
        point[0] = poly->verts[0]->x;
        point[1] = poly->verts[0]->y;
        point[2] = poly->verts[0]->z;
        for (count = 1; count < poly->numVerts; count++) {
            step[0] = poly->verts[count]->x - point[0];
            step[1] = poly->verts[count]->y - point[1];
            step[2] = poly->verts[count]->z - point[2];
            t = rand() & 0xFFF;
            step[0] = EGSMathFIXMul(step[0], t);
            step[1] = EGSMathFIXMul(step[1], t);
            step[2] = EGSMathFIXMul(step[2], t);
            point[0] += step[0];
            point[1] += step[1];
            point[2] += step[2];
        }
        point[1] = -point[1];
        normal[0] = poly->normal->x;
        normal[1] = -poly->normal->y;
        normal[2] = poly->normal->z;
    }
    return found;
#undef obj
}
#endif

/* 0x800830AC: HotboxCallback (prototype and demo SIPHON.MAP name HotboxCallback (hotbox.c), at the aligned position). Hotbox trigger callback for the player: ignores events until the level is ready or while the player is dead. Type 0x14 is an electric fence (levels 14 and 15: throttled sparks on two random player frames and damage from the box data; elsewhere a message to set the player on fire). Types 0x11/0x18 toggle climb up/down actions, type 0x12 toggles the fixed camera with the box data, and type 0x10 toggles NPC generator messages (or enables a generator directly for a negative id on entry). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t HotboxCallback(void *eventArg)
{
    typedef struct { int32_t flags; uint8_t pad04[64]; int32_t data; } SfHbBox;
    typedef struct { uint8_t pad00[20]; int32_t x; int32_t y; int32_t z; } SfHbFrame;
    typedef struct { uint8_t pad00[24]; SfHbFrame **frames; } SfHbAnim;
    typedef struct { uint8_t pad00[8]; int16_t health; } SfHbHealth;
    typedef struct { uint8_t pad00[2]; int16_t id; uint8_t pad04[4]; SfHbAnim *anim; uint8_t pad0C[12]; SfHbHealth *healthInfo; } SfHbRuntime;
    typedef struct { uint8_t pad00[52]; SfHbRuntime *runtime; uint8_t pad38[20]; } SfHbObjInfo;
    typedef struct { int32_t x; int32_t y; int32_t z; } SfHbVec;
    extern SfHbObjInfo *sfHbInfos __asm__("gameObjectsInfo");
    extern int32_t sfHbPlayerOff __asm__("gPlayerOffset");
    extern uint8_t sfHbReady __asm__("gLevelReady");
    extern uint16_t sfHbLevel __asm__("gSysInfo");
    extern SfHbRuntime *sfHbObjPlayer __asm__("gObjPlayer");
    extern uint8_t sfHbOnFire __asm__("gPlayerOnFireFlag");
    extern uint8_t sfHbFence __asm__("gElectricFenceFlag");
    extern int32_t sfHbTick __asm__("gSystemTick");
    extern int rand(void);
    extern void SfHbParticleSparkFence(SfHbVec *pos, int32_t color) __asm__("ParticleSparkFence");
    extern void SfHbDamageGOBJ(int32_t a, int32_t b, int32_t id, uint8_t amount, int32_t kind) __asm__("DamageGOBJ");
    extern void SfHbCASRequestAction(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern void SfHbGameCameraSetModeFixed(int32_t on, int32_t a, int32_t data, int32_t b, int32_t c) __asm__("GameCameraSetModeFixed");
    extern void SfHbNPCEnableGenerator(int32_t id) __asm__("NPCEnableGenerator");
    extern void SfHbSysPostMessage(int32_t msg, int32_t a, int32_t b, int32_t c, void *d, int32_t e, int32_t f, int32_t g) __asm__("SysPostMessage");
#define event ((SfHbBox **)eventArg)
    SfHbRuntime *player;
    SfHbBox *box;
    uint32_t flags;
    uint32_t type;
    int32_t spark;
    int32_t spark2;
    SfHbVec pos;

    player = sfHbInfos[sfHbPlayerOff].runtime;
    if (!sfHbReady)
        return 0;
    if (player->healthInfo->health <= 0)
        return 0;
    box = *event;
    flags = box->flags;
    type = flags & 0xFF;
    if (type == 0x14) {
        if (sfHbLevel != 0xE && sfHbLevel != 0xF) {
            if (sfHbObjPlayer->healthInfo->health > 0 && !sfHbOnFire)
                SfHbSysPostMessage(0xD, 4, 0x29A, sfHbPlayerOff, 0, 0, 0, 0);
            return 1;
        }
        if (!sfHbFence)
            return 1;
        if (sfHbTick & 3)
            return 1;
        spark = rand() % 15;
        pos.x = player->anim->frames[spark]->x;
        pos.y = player->anim->frames[spark]->y;
        pos.z = player->anim->frames[spark]->z;
        pos.y = -pos.y;
        SfHbParticleSparkFence(&pos, 0xFF8080);
        spark2 = rand() % 15;
        if (spark != spark2) {
            pos.x = player->anim->frames[spark2]->x;
            pos.y = player->anim->frames[spark2]->y;
            pos.z = player->anim->frames[spark2]->z;
            pos.y = -pos.y;
            SfHbParticleSparkFence(&pos, 0xFF8080);
        }
        SfHbDamageGOBJ(-1, -1, player->id, box->data, 0x10);
        return 1;
    }
    if (type == 0x11 || type == 0x18) {
        if (flags & 0x200) {
            box->flags = flags & ~0x200;
            if (type == 0x11) {
                SfHbCASRequestAction(player->id, 0x37);
                return 1;
            }
            SfHbCASRequestAction(player->id, 0x38);
            return 1;
        }
        box->flags = flags | 0x200;
        if (type == 0x11) {
            SfHbCASRequestAction(player->id, 0x35);
            return 1;
        }
        SfHbCASRequestAction(player->id, 0x36);
        return 1;
    }
    if (type == 0x12) {
        if (flags & 0x200) {
            box->flags = flags & ~0x200;
            SfHbGameCameraSetModeFixed(0, 0, box->data, 0, 1);
        } else {
            box->flags = flags | 0x200;
            SfHbGameCameraSetModeFixed(1, 0, box->data, 0, 1);
        }
        return 1;
    }
    if (type == 0x10) {
        if (flags & 0x200) {
            box->flags = flags & ~0x200;
            if (box->data >= 0)
                SfHbSysPostMessage(0x13, 4, 0xFFFE, box->data, box, 0, 0, 0);
        } else {
            box->flags = flags | 0x200;
            if (box->data < 0) {
                SfHbNPCEnableGenerator(box->data & 0x7FFFFFFF);
                return 1;
            }
            SfHbSysPostMessage(0x12, 4, 0xFFFE, box->data, box, 0, 0, 0);
        }
    }
    return 1;
#undef event
}
#endif

/* 0x8008836C: sub_8008836C (prototype counterpart func_80087088 (friendly.c, static), unnamed in both MAPs). Friendly ground probe: from the object's position plus its ride box offset (lowered by the box height) walks the animation face list, skips faces whose normal Y is at most 0x800, keeps faces with a vertex at or below 64 units above the probe, tests the probe against each such polygon (sub_80088290) and projects it onto the face along Y; the nearest hit no more than 63 units above becomes the floor (written to the move's floor Y and the out pointers). Returns 1. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t sub_8008836C(void *gobjArg, uint8_t *found, void **face, int32_t *floorY, int32_t *dist)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfFgVec;
    typedef struct { int16_t x, y, z; } SfFgVert;
    typedef struct { int32_t count; int32_t pad04; int16_t *normal; int32_t pad0C[2]; SfFgVert *verts[4]; } SfFgFace;
    typedef struct SfFgFaceNode { int32_t pad00; struct SfFgFaceNode *next; SfFgFace face; } SfFgFaceNode;
    typedef struct { int32_t count; SfFgVec v[4]; int32_t nx, ny, nz; int32_t pad50; } SfFgPoly;
    typedef struct { uint8_t pad00[20]; int32_t height; uint8_t pad18[36]; int32_t ox, oy, oz; } SfFgBox;
    typedef struct { uint8_t pad00[44]; SfFgBox *box; } SfFgRide;
    typedef struct { SfFgVec pos; uint8_t pad10[252]; SfFgVec prev; uint8_t pad11C[16]; int32_t floorY; uint8_t pad130[112]; SfFgRide *ride; } SfFgMove;
    typedef struct { uint8_t pad00[40]; SfFgFaceNode *faces; } SfFgAnim;
    typedef struct { uint8_t pad00[8]; SfFgAnim *anim; SfFgMove *move; } SfFgGobj;
    extern void sub_80088290(SfFgVec *pos, SfFgPoly *poly, uint8_t *near);
    extern void EGSGeometryINT_PointProjectOnFacePlaneAlongY(SfFgVec *pos, SfFgPoly *poly, uint8_t *hit, int32_t *y);
#define gobj ((SfFgGobj *)gobjArg)
    SfFgVec pos;
    SfFgPoly poly;
    uint8_t near;
    uint8_t hit;
    int32_t y;
    SfFgFaceNode *f;
    SfFgFace *cf;
    int32_t top;
    int32_t d;
    int32_t i;
    SfFgPoly *pp;

    f = gobj->anim->faces;
    pos = gobj->move->prev;
    pos.vy -= 9;
    pos = gobj->move->pos;
    pos.vx += gobj->move->ride->box->ox;
    pos.vy += gobj->move->ride->box->oy;
    pos.vz += gobj->move->ride->box->oz;
    pos.vy -= gobj->move->ride->box->height;
    gobj->move->floorY = 0x80000001;
    top = pos.vy + 0x40;
    *found = 0;
    *face = NULL;
    *dist = 0x7FFFFFFF;
    for (; f != NULL; f = f->next) {
        cf = &f->face;
        if (cf->normal[1] <= 0x800)
            continue;
        switch (cf->count) {
        case 3:
            near = 0;
            if (!(top < cf->verts[0]->y && top < cf->verts[1]->y && top < cf->verts[2]->y))
                near = 1;
            break;
        case 4:
            near = 0;
            if (!(top < cf->verts[0]->y && top < cf->verts[1]->y && top < cf->verts[2]->y &&
                  top < cf->verts[3]->y))
                near = 1;
            break;
        default:
            near = 0;
            for (i = 0; i < cf->count; i++) {
                if (top >= cf->verts[i]->y) {
                    near = 1;
                    break;
                }
            }
            break;
        }
        if (near) {
            poly.count = cf->count;
            for (i = 0; i < poly.count; i++) {
                (&poly.v[i])->vx = cf->verts[i]->x;
                (&poly.v[i])->vy = cf->verts[i]->y;
                (&poly.v[i])->vz = cf->verts[i]->z;
            }
            pp = &poly;
            sub_80088290(&pos, pp, &near);
            if (near) {
                EGSGeometryINT_PointProjectOnFacePlaneAlongY(&pos, pp, &hit, &y);
                d = pos.vy - y;
                if (hit && d >= -0x3F && d < *dist) {
                    gobj->move->floorY = y;
                    *found = 1;
                    *face = cf;
                    *floorY = y;
                    *dist = d;
                }
            }
        }
    }
    return 1;
#undef gobj
}
#endif

/* 0x80076630: InitBxv2 (prototype SIPHON.MAP name InitBxv2 (cobj.c), at the aligned position). Builds an eight-vertex bounding box from a model's min/max bounds. A positive pad grows every axis; a negative pad grows only the smallest axis (optionally raising max Y by 160 first, and choosing Y when max Y is 166). A zero or 666 pad keeps the bounds and stores a radius (half or all of the largest extent, plus 160) in vertex 0's spare field. Sets the box flags to 0x80 and clears the trailing word. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void InitBxv2(void *bxvArg, void *modelArg, int32_t pad, uint8_t raise)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfBxVec;
    typedef struct { SfBxVec min; SfBxVec max; } SfBxBounds;
    typedef struct { int32_t vx, vy, vz; } SfBxSize;
    typedef struct { int16_t vx, vy, vz, pad; } SfBxVert;
    typedef struct { int32_t unk00; SfBxVert verts[8]; int32_t unk44; } SfBxBxv;
#define bxv ((SfBxBxv *)bxvArg)
#define model ((SfBxBounds *)modelArg)
    SfBxBounds b;
    SfBxSize size;
    SfBxVert *v = bxv->verts;
    int32_t small;
    uint8_t all;
    int32_t m;

    b = *model;
    small = 0;
    if (pad != 0 && pad != 666) {
        all = pad > 0;
        if (!all) {
            size.vx = b.max.vx - b.min.vx;
            size.vy = b.max.vy - b.min.vy;
            size.vz = b.max.vz - b.min.vz;
            pad = -pad;
            if (raise)
                b.max.vy += 0xA0;
            if (b.max.vy == 166) {
                small = size.vy;
            } else {
                m = size.vy;
                if (size.vz < m)
                    m = size.vz;
                small = size.vx;
                if (m < size.vx)
                    small = m;
            }
        }
        if (all || small == size.vx) {
            b.max.vx += pad;
            b.min.vx -= pad;
        }
        if (all || small == size.vy) {
            b.max.vy += pad;
            b.min.vy -= pad;
        }
        if (all || small == size.vz) {
            b.max.vz += pad;
            b.min.vz -= pad;
        }
    } else {
        size.vx = b.max.vx - b.min.vx;
        size.vy = b.max.vy - b.min.vy;
        size.vz = b.max.vz - b.min.vz;
        if (size.vy >= size.vz ? size.vx < size.vy : size.vx < size.vz)
            small = size.vy < size.vz ? size.vz : size.vy;
        else
            small = size.vx;
        if (pad == 0)
            v[0].pad = (small >> 1) + 0xA0;
        else
            v[0].pad = small + 0xA0;
    }
    bxv->unk00 = 0x80;
    bxv->unk44 = 0;
    v[4].vx = b.min.vx;
    v[4].vy = b.min.vy;
    v[4].vz = b.min.vz;
    v[5].vx = b.max.vx;
    v[5].vy = b.min.vy;
    v[5].vz = b.min.vz;
    v[6].vx = b.min.vx;
    v[6].vy = b.min.vy;
    v[6].vz = b.max.vz;
    v[7].vx = b.max.vx;
    v[7].vy = b.min.vy;
    v[7].vz = b.max.vz;
    v[0].vx = b.min.vx;
    v[0].vy = b.max.vy;
    v[0].vz = b.min.vz;
    v[1].vx = b.max.vx;
    v[1].vy = b.max.vy;
    v[1].vz = b.min.vz;
    v[2].vx = b.min.vx;
    v[2].vy = b.max.vy;
    v[2].vz = b.max.vz;
    v[3].vx = b.max.vx;
    v[3].vy = b.max.vy;
    v[3].vz = b.max.vz;
#undef bxv
#undef model
}
#endif

/* 0x8002E6F4: sub_8002E6F4 (prototype counterpart func_8002D328 (object.c, static), unnamed in both MAPs). Object explosion kick: when a two-part breakable object (main object plus its refId-linked part, message type 0x2C selecting which half was hit) blows up, copies the hit half's health to the other half and flags both, hides any fire on the main object, puts both halves in state 3 (sub_8002E390), spawns two ParticleExplosion bursts 0xC0 units either side of the object's forward axis, applies DamageExplosion from the attacker at the object position, hands the main object to MovementAddGobj, flags it, removes and ignores bullet holes on the main, part and linked objects, then adds a random entry from a static eight-entry {upward velocity, spin} table (retail rodata 0x80010F34) to its velocity and rotational velocity and posts message 10 subtype 4. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_8002E6F4(void *gobjArg, int16_t type, int32_t from)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfOkVec;
    typedef struct { int16_t m[3][3]; int16_t pad12; int32_t pos[3]; } SfOkFrame;
    typedef struct { uint8_t pad00[12]; SfOkFrame *frame; } SfOkAnim;
    typedef struct { uint8_t pad00[8]; int16_t health; } SfOkHealth;
    typedef struct { uint8_t pad00[112]; int32_t vel[3]; uint8_t pad7C[116]; int32_t rotVel[3]; } SfOkMove;
    typedef struct { uint8_t flags0; uint8_t pad01; int16_t id; int32_t state; SfOkAnim *anim; SfOkMove *move; uint8_t pad10[8]; SfOkHealth *healthInfo; } SfOkGobj;
    typedef struct { uint8_t pad00[48]; int32_t refId; SfOkGobj *runtime; uint8_t pad38[20]; } SfOkInfo;
    typedef struct { int32_t up; int32_t spin; } SfOkKick;
    extern SfOkInfo *sfOkInfos __asm__("gameObjectsInfo");
    extern SfOkVec sfOkExploDir __asm__("gExploDir");
    extern SfOkGobj *SfOkObjectMatchToRefID(int32_t id, int32_t ref) __asm__("ObjectMatchToRefID");
    extern void SfOkParticleFireHide(int32_t id) __asm__("ParticleFireHide");
    extern void SfOkSetState(SfOkGobj *gobj, int32_t state) __asm__("sub_8002E390");
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern void SfOkParticleExplosion(int32_t id, SfOkVec *at, SfOkVec *dir, int32_t scale, int32_t flags) __asm__("ParticleExplosion");
    extern void SfOkDamageExplosion(int32_t from, void *pos, uint8_t flags) __asm__("DamageExplosion");
    extern void SfOkMovementAddGobj(SfOkGobj *gobj) __asm__("MovementAddGobj");
    extern void SfOkRemoveHoles(SfOkGobj *gobj) __asm__("ObjectRemoveAndIgnoreBulletHoles");
    extern int rand(void);
    extern void SfOkSysPostMessage(int32_t msg, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g) __asm__("SysPostMessage");
    static const SfOkKick kicks[8] = {
        { 0x1EB80, 0x8B000 }, { 0x1EB80, -0x8B000 }, { 0x33320, 0x57000 }, { 0x33320, -0x57000 },
        { 0x33320, 0xAE000 }, { 0x33320, -0xAE000 }, { 0x33320, 0x105000 }, { 0x33320, -0x105000 },
    };
#define gobj ((SfOkGobj *)gobjArg)
    SfOkVec v;
    SfOkVec pos;
    SfOkVec at;
    SfOkVec dir;
    SfOkGobj *main;
    SfOkGobj *part;
    int32_t i;
    int16_t ref;

    pos.vx = gobj->anim->frame->pos[0];
    pos.vy = gobj->anim->frame->pos[1];
    pos.vz = gobj->anim->frame->pos[2];
    pos.vy = -pos.vy;
    if (type == 0x2C) {
        main = gobj;
        part = SfOkObjectMatchToRefID(main->id, 0x38);
        part->healthInfo->health = main->healthInfo->health;
        part->flags0 |= 0x80;
    } else {
        part = gobj;
        main = sfOkInfos[sfOkInfos[part->id].refId].runtime;
        main->healthInfo->health = part->healthInfo->health;
        main->flags0 |= 0x80;
    }
    if (main->state != 0)
        SfOkParticleFireHide(main->id);
    part->state = 3;
    SfOkSetState(main, 3);
    dir.vx = main->anim->frame->m[0][2];
    dir.vy = main->anim->frame->m[1][2];
    dir.vz = main->anim->frame->m[2][2];
    dir.vy = -dir.vy;
    v.vx = EGSMathFIXMul(dir.vx, 0xC0);
    v.vy = EGSMathFIXMul(dir.vy, 0xC0);
    v.vz = EGSMathFIXMul(dir.vz, 0xC0);
    at.vx = pos.vx + v.vx;
    at.vy = pos.vy + v.vy;
    at.vz = pos.vz + v.vz;
    SfOkParticleExplosion(-1, &at, &sfOkExploDir, 0x1000, 0);
    at.vx = pos.vx - v.vx;
    at.vy = pos.vy - v.vy;
    at.vz = pos.vz - v.vz;
    SfOkParticleExplosion(-1, &at, &sfOkExploDir, 0x1000, 0);
    SfOkDamageExplosion(from, &pos, 0);
    SfOkMovementAddGobj(main);
    main->flags0 |= 8;
    SfOkRemoveHoles(main);
    SfOkRemoveHoles(part);
    ref = sfOkInfos[main->id].refId;
    if (ref != -1)
        SfOkRemoveHoles(sfOkInfos[ref].runtime);
    i = rand() & 7;
    v.vz = 0;
    v.vx = 0;
    v.vy = kicks[i].up;
    main->move->vel[0] += v.vx;
    main->move->vel[1] += v.vy;
    main->move->vel[2] += v.vz;
    v.vx = 0;
    v.vy = 0;
    v.vz = kicks[i].spin;
    main->move->rotVel[0] += v.vx;
    main->move->rotVel[1] += v.vy;
    main->move->rotVel[2] += v.vz;
    SfOkSysPostMessage(10, 4, main->id, main->id, 0, 0, 0, 0);
#undef gobj
}
#endif

/* 0x80038AB4: sub_80038AB4 (prototype counterpart func_8003915C (joystick.c, static), unnamed in both MAPs). Joystick controller update: latches button A from the pad bit array, refreshes the pad state (sub_800357CC), clears the four stick outputs, converts the d-pad (and, when analog is present, both analog sticks) into the four direction sources, maps each source's X/Z bit masks onto the stick outputs (a source with both bits set claims both axes), normalises each stick and clamps its length to 0x1000, then runs the six per-controller update passes. Retail drops the prototype's button-B latch. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_80038AB4(void *joyArg, uint8_t *pad)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfJpVec;
    typedef struct { uint32_t xbits; uint32_t zbits; int32_t x; int32_t y; int32_t z; uint8_t pad14[8]; } SfJpDir;
    typedef struct { SfJpVec dir; SfJpVec unit; int32_t len; int32_t srcX; int32_t srcZ; uint8_t pad2C[16]; } SfJpStick;
    typedef struct { uint8_t pad00[20]; uint8_t downA; uint8_t pad15[3]; int32_t mode; int32_t bitA; uint8_t pad20[64]; SfJpDir *dirs; SfJpStick sticks[4]; } SfJpJoy;
    extern void SfJp_sub_800357CC(void *joy, void *pad) __asm__("sub_800357CC");
    extern void SfJp_sub_800358DC(void *src, int32_t flag, void *dst) __asm__("sub_800358DC");
    extern void SfJp_sub_80035B24(void *joy) __asm__("sub_80035B24");
    extern void SfJp_sub_80035C04(void *joy) __asm__("sub_80035C04");
    extern void SfJp_EGSMath_VectorModulus(SfJpVec *v, int32_t *len) __asm__("EGSMath_VectorModulus");
    extern void SfJp_GTEMath_VectorNormal(SfJpVec *v, SfJpVec *out) __asm__("GTEMath_VectorNormal");
    extern void SfJp_sub_80035D58(void *joy) __asm__("sub_80035D58");
    extern void SfJp_sub_80035F44(void *joy) __asm__("sub_80035F44");
    extern void SfJp_sub_80038098(void *joy) __asm__("sub_80038098");
    extern void SfJp_sub_800362C4(void *joy) __asm__("sub_800362C4");
    extern void SfJp_sub_80036A1C(void *joy) __asm__("sub_80036A1C");
    extern void SfJp_sub_800382B0(void *joy) __asm__("sub_800382B0");
#define joy ((SfJpJoy *)joyArg)
    SfJpDir *dirs = joy->dirs;
    SfJpStick *sticks = joy->sticks;
    int32_t i;
    int32_t j;
    uint32_t xbit;
    uint32_t zbit;
    uint8_t both;
    auto inline uint8_t sfJpTest(uint8_t *bits, int32_t n);
    auto inline uint32_t sfJpMask(uint8_t *bits, int32_t n);
    inline uint8_t sfJpTest(uint8_t *bits, int32_t n)
    {
        uint32_t misalign = (uint32_t)bits & 3;
        int32_t word;
        int32_t bit;
        if (misalign != 0) {
            n += misalign * 8;
            bits = (uint8_t *)((uint32_t)bits & ~3);
        }
        word = n >> 5;
        bit = 1 << (n & 0x1F);
        return (((uint32_t *)bits)[word] & bit) != 0;
    }
    inline uint32_t sfJpMask(uint8_t *bits, int32_t n)
    {
        uint32_t misalign = (uint32_t)bits & 3;
        int32_t word;
        int32_t bit;
        if (misalign != 0) {
            n += misalign * 8;
            bits = (uint8_t *)((uint32_t)bits & ~3);
        }
        word = n >> 5;
        bit = 1 << (n & 0x1F);
        return ((uint32_t *)bits)[word] & bit;
    }

    joy->downA = sfJpTest(pad + 4, joy->bitA);
    SfJp_sub_800357CC(joy, pad);
    for (i = 0; i < 4; i++) {
        sticks[i].dir.vx = 0;
        sticks[i].dir.vy = 0;
        sticks[i].dir.vz = 0;
        sticks[i].srcZ = -1;
        sticks[i].srcX = -1;
    }
    SfJp_sub_800358DC(pad + 0xC, 0, &dirs[2].x);
    if (joy->mode == 1) {
        dirs[3].x = 0x1000;
    } else if (joy->mode == 2) {
        dirs[3].x = -0x1000;
    } else {
        dirs[3].x = 0;
    }
    dirs[3].y = 0;
    dirs[3].z = 0;
    if (pad[2]) {
        SfJp_sub_800358DC(pad + 0x1C, 1, &dirs[1].x);
        SfJp_sub_800358DC(pad + 0x2C, 1, &dirs[0].x);
    } else {
        dirs[1].x = 0;
        dirs[1].y = 0;
        dirs[1].z = 0;
        dirs[0].x = 0;
        dirs[0].y = 0;
        dirs[0].z = 0;
    }
    SfJp_sub_80035B24(joy);
    SfJp_sub_80035C04(joy);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            xbit = sfJpMask((uint8_t *)&dirs[i].xbits, j);
            zbit = sfJpMask((uint8_t *)&dirs[i].zbits, j);
            both = 0;
            if (xbit && zbit && (dirs[i].x != 0 || dirs[i].z != 0)) {
                both = 1;
            }
            if (both || (xbit && dirs[i].x != 0)) {
                sticks[j].dir.vx = dirs[i].x;
                sticks[j].srcX = i;
            }
            if (both || (zbit && dirs[i].z != 0)) {
                sticks[j].dir.vz = dirs[i].z;
                sticks[j].srcZ = i;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        SfJp_EGSMath_VectorModulus(&sticks[i].dir, &sticks[i].len);
        if (sticks[i].len != 0) {
            SfJp_GTEMath_VectorNormal(&sticks[i].dir, &sticks[i].unit);
        } else {
            sticks[i].unit.vx = 0;
            sticks[i].unit.vy = 0;
            sticks[i].unit.vz = 0;
        }
        if (sticks[i].len > 0x1000) {
            sticks[i].dir = sticks[i].unit;
        }
    }
    SfJp_sub_80035D58(joy);
    SfJp_sub_80035F44(joy);
    SfJp_sub_80038098(joy);
    SfJp_sub_800362C4(joy);
    SfJp_sub_80036A1C(joy);
    SfJp_sub_800382B0(joy);
#undef joy
}
#endif

/* 0x80027E50: sub_80027E50 (prototype counterpart func_80029298 (cas.c, static), unnamed in both MAPs). CAS animation event callback: clears the event bit in the action's animation header, runs the start hook on animation start, walks the action's event list for a matching frame event (0x04xxxxxx) or end event, re-arms the next frame event (or the first, when the sequence's terminal entry for the current blend mode is -1) and calls the event handler; then, if the action occupies a pending queue slot whose done-event matches, marks that slot done, records its set/request/sub, and on animation start requests the sequence's next action and queues a deferred start record, requesting CAS action 0x5B (0x5A in the prototype). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_80027E50(int32_t unused, uint32_t event, void *infoArg)
{
    typedef struct { uint8_t pad00[4]; uint8_t setId; } SfCeSet;
    typedef struct { int32_t id; int32_t action; uint8_t req0; uint8_t mode; uint8_t pad0A[2]; int32_t sub; SfCeSet *set; } SfCeInfo;
    typedef struct { uint8_t pad00[9]; int8_t ends[3]; uint8_t pad0C[3]; uint8_t nextAction; void *onStart; uint8_t startMsg; } SfCeSeq;
    typedef struct { uint8_t pad00[32]; uint32_t eventMask; uint8_t pad24[4]; int32_t unk28; } SfCeHA;
    typedef struct { int32_t code; void (*fn)(int32_t id, int32_t set, int32_t i); } SfCeEvent;
    typedef struct { uint8_t pad00[4]; uint32_t event; } SfCeDone;
    typedef struct { uint8_t hasEvents; uint8_t pad01[19]; SfCeDone done; SfCeEvent *events; } SfCeAction;
    typedef struct { int32_t id; uint8_t pad04[4]; uint8_t req0; uint8_t mode; uint8_t pad0A[2]; int32_t sub; SfCeSet *set; } SfCeDeferred;
    typedef struct { uint8_t pad00[4]; int32_t action[3]; int32_t state[3]; int32_t set[3]; uint8_t req[3][2]; uint8_t pad2E[2]; int32_t sub[3]; uint8_t pad3C[40]; int16_t numDeferred; uint8_t pad66[2]; SfCeDeferred deferred[1]; } SfCeSlots;
    typedef struct { uint8_t pad00[8]; SfCeSlots slots; } SfCeQueue;
    typedef struct { uint8_t pad00[12]; SfCeQueue *queue; uint8_t pad10[4]; SfCeAction *actionTable; } SfCeCas;
    typedef struct { uint8_t pad00[2]; int16_t id; uint8_t pad04[4]; void *anim; uint8_t pad0C[4]; SfCeCas *cas; } SfCeRt;
    typedef struct { uint8_t pad00[52]; SfCeRt *runtime; uint8_t pad38[20]; } SfCeObjInfo;
    extern SfCeObjInfo *sfCeInfos __asm__("gameObjectsInfo");
    extern SfCeHA *SfCeGetHA(void *anim, int32_t action) __asm__("EGSDisplayGetHA");
    extern void SfCeStart(SfCeRt *rt, int32_t action, int32_t flag) __asm__("sub_80028720");
    extern SfCeSeq *SfCeGetSeq(SfCeSet *set, int32_t mode, int32_t sub) __asm__("CASGetAnimSequence");
    extern void SfCeRequest(int32_t id, int32_t action) __asm__("CASRequestAction");
#define info ((SfCeInfo *)infoArg)
    int32_t slot;
    SfCeRt *rt;
    SfCeHA *ha;
    SfCeSlots *t;
    SfCeAction *action;
    SfCeDone *done;
    SfCeEvent *events;
    SfCeSeq *seq;
    int32_t i;
    int32_t j;
    int32_t hit;
    uint8_t found;

    rt = sfCeInfos[info->id].runtime;
    ha = SfCeGetHA(rt->anim, info->action);
    ha->eventMask &= ~event;
    slot = -1;
    t = &rt->cas->queue->slots;
    action = rt->cas->actionTable;
    if (action == NULL) {
        return;
    }
    action = &action[info->action];
    done = &action->done;
    events = action->events;
    if (action->hasEvents) {
        if (event == 0x80000000) {
            SfCeStart(rt, info->action, -1);
        }
        if (events != NULL) {
            i = 0;
            hit = -1;
            found = 0;
            if (events->code != -1) {
                do {
                    uint32_t kind = event & 0xFFFF0000;
                    int32_t code = event & 0xFF;

                    if ((event & 0xFFFF0000) == 0x04000000 && (event & 0xFF) == events[i].code) {
                        found = 1;
                        if (events[i + 1].code != -1) {
                            hit = i + 1;
                        } else {
                            SfCeSeq *s = SfCeGetSeq(info->set, info->mode, info->sub);
                            if ((ha->unk28 == 0x8000 && s->ends[0] == -1)
                                || (ha->unk28 == 0x4000 && s->ends[1] == -1) || s->ends[2] == -1) {
                                hit = 0;
                            }
                        }
                        if (hit != -1) {
                            uint32_t m = ha->eventMask & ~0xFF;
                            int32_t c = events[hit].code | 0x04000000;
                            ha->eventMask = m | c;
                        }
                    } else if ((event & 0xFFFF0000) == 0x80000000 && events[i].code == -1) {
                        found = 1;
                    }
                    if (found) {
                        events[i].fn(rt->id, info->set->setId, i);
                        break;
                    }
                    i++;
                } while (events[i].code != -1);
            }
        }
    }
    for (j = 0; j < 3; j++) {
        if (t->action[j] != 0xFF && t->action[j] == info->action) {
            slot = j;
            break;
        }
    }
    if (slot != -1 && t->state[slot] == 1 && (event & 0xFFFF0000) == done->event) {
        t->state[slot] = 2;
        t->set[slot] = info->set->setId;
        t->req[slot][0] = info->req0;
        t->req[slot][1] = info->mode;
        t->sub[slot] = info->sub;
        SfCeRequest(rt->id, 0x5B);
    }
    if (event == 0x80000000) {
        seq = SfCeGetSeq(info->set, info->mode, info->sub);
        if (seq->nextAction != 0) {
            SfCeRequest(rt->id, seq->nextAction);
        }
        if (seq->onStart != NULL || seq->startMsg != 0) {
            int32_t n = t->numDeferred;

            t->deferred[n].id = info->id;
            t->deferred[n].req0 = info->req0;
            t->deferred[n].mode = info->mode;
            t->deferred[n].sub = info->sub;
            t->deferred[n].set = info->set;
            t->numDeferred++;
            SfCeRequest(rt->id, 0x5B);
        }
    }
#undef info
}
#endif

/* 0x8001D5AC: GameCameraUpdateLeadAndWatchOffsets (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Refreshes the game camera's lead and watch offsets: for the primary and target objects whose frame is the camera's lead or watch frame and whose NPC state is 1 or 2, starts from the current mode's default lead/watch offset and, unless camera modes 6, 7 or 8 are active, the object is in a type-1 collision volume or it does not track height, lowers the offset by the object's height above its ground reference (inline frame-height helpers; FriendlyGobjGetReferenceY when the object has a collision volume) when under 234 units, with retail's 32-unit drops for mode 5 objects in health state 2 or flagged 0x100000 and for the primary in mode 12 outside submode 9. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void GameCameraUpdateLeadAndWatchOffsets(void)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfGlVec;
    typedef struct { uint8_t pad00[20]; int32_t x, y, z; } SfGlFrame;
    typedef struct { uint8_t pad00[12]; SfGlFrame *frame; } SfGlAnim;
    typedef struct { uint8_t pad00[264]; uint8_t tracksHeight; uint8_t pad109[35]; int32_t groundY; uint8_t pad130[112]; int32_t *coll; } SfGlMove;
    typedef struct { uint32_t flags; uint8_t pad04[4]; uint8_t state; } SfGlHealth;
    typedef struct { uint8_t pad00[8]; SfGlAnim *anim; SfGlMove *move; SfGlHealth *health; uint8_t pad14[14]; uint8_t npcState; } SfGlGobj;
    typedef struct { uint8_t pad000[268]; SfGlVec leadOffset; uint8_t pad11C[124]; SfGlVec watchOffset; uint8_t pad1A8[2924]; SfGlFrame *accessFrame; } SfGlCam;
    typedef struct { SfGlGobj *primary; SfGlGobj *target; uint8_t pad08[80]; int32_t mode; int32_t submode; } SfGlCtl;
    extern SfGlCam *sfGlCam __asm__("gCamera");
    extern SfGlCtl sfGlCtl __asm__("sf_game_camera_control");
    extern void SfGlAccess(SfGlCam *cam, int32_t a, int32_t b, int32_t c) __asm__("CameraAccessFrameInfo");
    extern void SfGlLead(int32_t mode, SfGlVec *out) __asm__("GameCameraModeGetDefaultLeadOffset");
    extern void SfGlWatch(int32_t mode, SfGlVec *out) __asm__("GameCameraModeGetDefaultWatchOffset");
    extern uint8_t SfGlCheck(int32_t mode) __asm__("GameCameraCheckMode");
    extern int32_t SfGlRefY(SfGlGobj *gobj, int32_t flag) __asm__("FriendlyGobjGetReferenceY");
    SfGlVec pos;
    SfGlVec offset;
    SfGlFrame *frames[2];
    SfGlGobj *gobj;
    SfGlFrame *frame;
    int32_t i;
    int32_t height;
    auto inline void sfGlPos(SfGlFrame *f, SfGlVec *out);
    auto inline int32_t sfGlHeight(SfGlFrame *f, int32_t ground, SfGlVec *out);
    inline void sfGlPos(SfGlFrame *f, SfGlVec *out)
    {
        out->vx = f->x;
        out->vy = f->y;
        out->vz = f->z;
        out->vy = -out->vy;
    }
    inline int32_t sfGlHeight(SfGlFrame *f, int32_t ground, SfGlVec *out)
    {
        sfGlPos(f, out);
        return out->vy - ground;
    }

    frames[0] = NULL;
    frames[1] = NULL;
    SfGlAccess(sfGlCam, 0, 1, 0);
    frames[0] = sfGlCam->accessFrame;
    SfGlAccess(sfGlCam, 0, 2, 0);
    gobj = NULL;
    frames[1] = sfGlCam->accessFrame;
    for (i = 0; i < 2; i++) {
        switch (i) {
        case 0:
            gobj = sfGlCtl.primary;
            break;
        case 1:
            gobj = sfGlCtl.target;
            break;
        }
        if (gobj == NULL) {
            continue;
        }
        frame = gobj->anim->frame;
        if (frame != frames[0] && frame != frames[1]) {
            continue;
        }
        if (gobj->move == NULL || (uint8_t)(gobj->npcState - 1) >= 2) {
            continue;
        }
        if (frame == frames[0]) {
            SfGlLead(sfGlCtl.mode, &offset);
        } else {
            SfGlWatch(sfGlCtl.mode, &offset);
        }
        if (!SfGlCheck(6) && !SfGlCheck(7) && !SfGlCheck(8) &&
            !(gobj != NULL && gobj->move != NULL && gobj->move->coll != NULL && *gobj->move->coll == 1) &&
            gobj->move->tracksHeight) {
            if (gobj == NULL || gobj->move == NULL || gobj->move->coll == NULL) {
                height = sfGlHeight(frame, gobj->move->groundY, &pos);
                if (height < 0xEA) {
                    offset.vy = offset.vy - (height - 0x69);
                }
                if (sfGlCtl.mode == 5 && (gobj->health->state == 2 || (gobj->health->flags & 0x100000))) {
                    offset.vy -= 0x20;
                }
            } else {
                sfGlPos(frame, &pos);
                height = pos.vy - SfGlRefY(gobj, 1);
                if (i == 0 && sfGlCtl.mode == 0xC && sfGlCtl.submode != 9) {
                    offset.vy -= 0x20;
                } else if (height < 0xEA) {
                    offset.vy = offset.vy - (height - 0x69);
                }
            }
        }
        if (frame == frames[0]) {
            sfGlCam->leadOffset = offset;
        } else {
            sfGlCam->watchOffset = offset;
        }
    }
}
#endif

/* 0x8001FCC4: GameCameraInit (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Game camera initialisation: clears the script-camera busy flag, initialises the camera (position and angle from a 32 B rodata initialiser, field of view rcos(0x19D)*192/rsin(0x19D), far plane 2400), clears the 600 B camera control block, seeds its two matrices from gEGSIdentityMatrix, installs the mode, view and joystick tables, resets the 13 mode slots, the five shakes and the four transition slots, and configures the camera's two move channels (215 and 827). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void GameCameraInit(void)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfGiVec;
    typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfGiMatrix;
    typedef struct { uint8_t pad00[4]; int32_t leadFrame; int32_t watchFrame; int32_t scriptType; int32_t primary; int32_t target; int32_t lead[3]; uint8_t pad24[4]; int32_t watch[3]; uint8_t pad34[4]; uint8_t cut; uint8_t pad39[3]; } SfGiMode;
    typedef struct { uint8_t active; uint8_t pad01[67]; } SfGiShake;
    typedef struct { int32_t mode; uint8_t pad04[16]; } SfGiSlot;
    typedef struct {
        void *primary; void *target; uint8_t pad08[8];
        SfGiMatrix base; int32_t baseFlag; SfGiMatrix current;
        int32_t action; int32_t mode; int32_t submode; int32_t modeMask; int32_t joystickMask;
        int32_t joystickMode; int32_t joystickRequests;
        void *views; SfGiMode *modes; void *modeData; void *modeJoystick; void *joystickModes;
        uint8_t collision; uint8_t locked; uint8_t cut; uint8_t pad87[17];
        void *scrimAnim; uint8_t pad9C[8]; void *shakeList; SfGiShake shakes[5];
        uint8_t shakeSign[3]; uint8_t pad1FF;
        int32_t transitionTime; void *slotList; SfGiSlot slots[4];
    } SfGiCtl;
    typedef struct { uint8_t pad000[3356]; int32_t moveX; uint8_t padD20[32]; uint8_t moveFlag; } SfGiCam;
    extern SfGiCam *sfGiCam __asm__("gCamera");
    extern int32_t sfGiBusy __asm__("SfScriptCamBusy");
    extern SfGiCtl sfGiCtl __asm__("sf_game_camera_control");
    extern SfGiMatrix sfGiIdentity __asm__("gEGSIdentityMatrix");
    extern uint8_t SfGcData_80115D88[];
    extern uint8_t SfGcData_80103B78[];
    extern uint8_t SfGcData_80103C80[];
    extern uint8_t SfGcData_80102F48[];
    extern uint8_t SfGcData_801037D0[];
    extern uint8_t SfGcData_80103ADC[];
    extern uint8_t SfGcData_80103B10[];
    extern uint8_t SfGcData_80103B44[];
    extern int32_t SfGiCos(int32_t a) __asm__("rcos");
    extern int32_t SfGiSin(int32_t a) __asm__("rsin");
    extern void SfGiCameraInit(SfGiCam *cam, int32_t a, SfGiVec *pos, SfGiVec *angle, int32_t fov, void *info, int32_t b, int32_t far, void *c, void *d, int32_t e, int32_t f) __asm__("CameraInit");
    extern void *SfGiMemset(void *p, int32_t v, uint32_t n) __asm__("memset");
    extern void SfGiMoveInfo(SfGiCam *cam, int32_t a, int32_t b, int32_t c) __asm__("CameraAccessMoveInfo");
    SfGiVec pos = { 0, 0x180, 0, 0 };
    SfGiVec angle = { 0, 0x800, 0, 0 };
    int32_t i;
    int32_t j;
    int32_t k;
    int32_t none;
    SfGiCam *cam;

    sfGiBusy = 0;
    SfGiCameraInit(sfGiCam, 0, &pos, &angle, SfGiCos(0x19D) * 192 / SfGiSin(0x19D), SfGcData_80115D88, 0, 2400,
                   SfGcData_80103B78, SfGcData_80103C80, 0, 0);
    SfGiMemset(&sfGiCtl, 0, sizeof(SfGiCtl));
    sfGiCtl.base = sfGiIdentity;
    sfGiCtl.baseFlag = 0;
    sfGiCtl.current = sfGiIdentity;
    sfGiCtl.mode = -1;
    sfGiCtl.joystickMode = 5;
    sfGiCtl.views = SfGcData_80102F48;
    sfGiCtl.modes = (SfGiMode *)SfGcData_801037D0;
    sfGiCtl.modeData = SfGcData_80103ADC;
    sfGiCtl.modeJoystick = SfGcData_80103B10;
    sfGiCtl.joystickModes = SfGcData_80103B44;
    sfGiCtl.action = 0;
    sfGiCtl.submode = 0;
    sfGiCtl.modeMask = 0;
    sfGiCtl.joystickMask = 0;
    sfGiCtl.joystickRequests = 0;
    sfGiCtl.collision = 1;
    sfGiCtl.locked = 0;
    sfGiCtl.cut = 1;
    for (i = 0; i < 13; i++) {
        sfGiCtl.modes[i].leadFrame = 0;
        sfGiCtl.modes[i].watchFrame = 0;
        sfGiCtl.modes[i].scriptType = 0;
        sfGiCtl.modes[i].primary = 0;
        sfGiCtl.modes[i].target = 0;
        sfGiCtl.modes[i].lead[0] = 0;
        sfGiCtl.modes[i].lead[1] = 0;
        sfGiCtl.modes[i].lead[2] = 0;
        sfGiCtl.modes[i].watch[0] = 0;
        sfGiCtl.modes[i].watch[1] = 0;
        sfGiCtl.modes[i].watch[2] = 0;
        sfGiCtl.modes[i].cut = 0;
    }
    sfGiCtl.scrimAnim = NULL;
    for (j = 4 * sizeof(SfGiShake); j >= 0; j -= sizeof(SfGiShake)) {
        ((SfGiShake *)((uint8_t *)sfGiCtl.shakes + j))->active = 0;
    }
    sfGiCtl.shakeList = NULL;
    sfGiCtl.shakeSign[0] = 1;
    sfGiCtl.shakeSign[1] = 1;
    sfGiCtl.shakeSign[2] = 1;
    sfGiCtl.transitionTime = 0;
    none = -1;
    for (k = 3 * sizeof(SfGiSlot); k >= 0; k -= sizeof(SfGiSlot)) {
        ((SfGiSlot *)((uint8_t *)sfGiCtl.slots + k))->mode = none;
    }
    sfGiCtl.slotList = NULL;
    cam = sfGiCam;
    cam->moveFlag = 1;
    cam->moveX = 215;
    SfGiMoveInfo(sfGiCam, 1, 8, 2);
    cam = sfGiCam;
    cam->moveFlag = 1;
    cam->moveX = 827;
    SfGiMoveInfo(sfGiCam, 1, 8, 3);
}
#endif

/* 0x80088770: sub_80088770 (prototype counterpart func_800874C0 (friendly.c, static), unnamed in both MAPs). Friendly ground snap: clears the snapped/airborne flag pair for ride kind 1 (or as flags 4 and 0x100000 dictate), probes the floor (sub_8008836C), stores the found face on the ride, sets or clears bit 7 of the animation byte at +11 for face kind 3, copies the face point and normal into the movement and rebuilds the shadow projection matrix (sub_8009498C), then marks the object grounded when the face is within 64 units and flatter than 0xB50 (or flag 4 is set) for non-kind-1 rides outside flag 0x100000, and airborne when no face is within 64 units. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_80088770(void *gobjArg)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfFgVec;
    typedef struct { int32_t kind; uint8_t pad04[4]; int16_t *normal; uint8_t pad0C[2]; int16_t slope; uint8_t pad10[4]; int16_t *point; } SfFgFace;
    typedef struct { int32_t kind; uint8_t pad04[56]; SfFgFace *ground; } SfFgRide;
    typedef struct { uint8_t pad00[308]; uint8_t shadowOk; uint8_t pad135[3]; uint8_t shadowMatrix[32]; } SfFgEdge;
    typedef struct { uint8_t pad00[320]; SfFgVec groundPoint; SfFgVec groundNormal; uint8_t pad160[52]; uint32_t flags; SfFgEdge *edge; uint8_t pad19C[4]; SfFgRide *ride; } SfFgMove;
    typedef struct { uint8_t pad00[11]; uint8_t flagB; } SfFgAnim;
    typedef struct { uint8_t pad00[8]; SfFgAnim *anim; SfFgMove *move; } SfFgObj;
    extern int32_t SfFgProbe(void *gobj, uint8_t *found, SfFgFace **face, int32_t *floorY, int32_t *dist) __asm__("sub_8008836C");
    extern uint8_t SfFgShadowMatrix(SfFgVec *normal, void *matrix) __asm__("sub_8009498C");
#define gobj ((SfFgObj *)gobjArg)
    uint8_t found;
    SfFgFace *face;
    int32_t floorY;
    int32_t dist;

    if (gobj == 0 || gobj->move == 0 || gobj->move->ride == 0) {
        return;
    }
    if (gobj->move->ride->kind == 1) {
        gobj->move->flags &= ~0x100;
        gobj->move->flags &= ~0x80000;
    } else {
        if (gobj->move->flags & 4) {
            gobj->move->flags &= ~0x100;
        }
        if (gobj->move->flags & 0x100000) {
            gobj->move->flags &= ~0x80000;
        }
    }
    SfFgProbe(gobj, &found, &face, &floorY, &dist);
    gobj->move->ride->ground = face;
    if (face != 0 && face->kind == 3) {
        gobj->anim->flagB |= 0x80;
    } else {
        gobj->anim->flagB &= 0x7F;
    }
    if (face != 0) {
        SfFgVec point;
        SfFgVec normal;
        SfFgMove *move;

        point.vx = face->point[0];
        point.vy = face->point[1];
        point.vz = face->point[2];
        normal.vx = face->normal[0];
        normal.vy = face->normal[1];
        normal.vz = face->normal[2];
        move = gobj->move;
        move->groundPoint = point;
        move->groundNormal = normal;
        gobj->move->edge->shadowOk = SfFgShadowMatrix(&normal, gobj->move->edge->shadowMatrix);
    } else {
        gobj->move->edge->shadowOk = 0;
    }
    if (((found && dist <= 0x40 && face->slope < 0xB50) || (gobj->move->flags & 4)) &&
        gobj->move->ride->kind != 1 && !(gobj->move->flags & 0x100000)) {
        gobj->move->flags &= ~0x100;
        gobj->move->flags |= 0x80000;
    } else if (!found || dist > 0x40) {
        if (gobj->move->ride->kind != 1 && !(gobj->move->flags & 4)) {
            gobj->move->flags |= 0x100;
            gobj->move->flags &= ~0x80000;
        }
    }
#undef gobj
}
#endif

/* 0x80029048: sub_80029048 (prototype counterpart func_8002A4A0 (cas.c, static), unnamed in both MAPs). CAS sequence start: looks up the requested animation sequence, applies its active/mode bytes, and for an empty sequence requests its follow-on action and queues a deferred start record; otherwise, once the action table and sub_8002833C allow it (and the object has an animation or is the player), walks the base, upper (0x4000) and lower (0x8000) layers, stopping a mismatched hierarchical animation, starting the new one with a 20-frame blend, carrying the other layer's animation across, claiming a free event slot for done events, and installing sub_80027E50 as the layer's event handler with the combined event mask; finally re-animates and refreshes the hierarchy when bit 0x10 of the animation flags asks for it. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_80029048(void *rtArg, void *set, uint8_t *req, int32_t sub)
{
    typedef struct { uint8_t pad00[4]; uint8_t needFlags2; uint8_t blockFlags2; uint8_t actions[3]; int8_t frames[3]; uint8_t pad0C; uint8_t active; uint8_t mode; uint8_t nextAction; void *onStart; uint8_t startMsg; } SfCsSeq;
    typedef struct { int32_t id; int32_t action; uint8_t req0; uint8_t mode; uint8_t pad0A[2]; int32_t sub; void *set; } SfCsEvt;
    typedef struct { int32_t id; uint8_t pad04[4]; uint8_t req0; uint8_t mode; uint8_t pad0A[2]; int32_t sub; void *set; } SfCsDef;
    typedef struct { int32_t current; int32_t action[3]; int32_t state[3]; uint8_t pad1C[32]; SfCsEvt events[2]; int16_t numDeferred; uint8_t pad66[2]; SfCsDef deferred[1]; } SfCsSlots;
    typedef struct { uint8_t pad00[8]; SfCsSlots slots; } SfCsQueue;
    typedef struct { uint8_t hasEvents; uint8_t pad01[23]; uint32_t doneEvent; uint8_t *events; } SfCsAction;
    typedef struct { uint8_t pad00[4]; uint32_t flags2; uint8_t active; uint8_t mode; uint8_t pad0A[2]; SfCsQueue *queue; uint8_t pad10[4]; SfCsAction *table; } SfCsCas;
    typedef struct { uint8_t pad00[4]; int16_t anim; uint8_t pad06[22]; void *handler; uint32_t eventMask; void *handlerArg; uint8_t pad28[4]; int32_t frame; } SfCsHa;
    typedef struct { void *first; uint8_t pad04[4]; uint8_t flags; uint8_t pad09[3]; void *frame; } SfCsAnim;
    typedef struct { uint8_t pad00[2]; int16_t id; uint8_t pad04[4]; SfCsAnim *anim; uint8_t pad0C[4]; SfCsCas *cas; } SfCsRt;
    extern int32_t sfCsPlayer __asm__("gPlayerOffset");
    extern SfCsSeq *sfCsSequence(void *, int32_t, int32_t) __asm__("CASGetAnimSequence");
    extern void sfCsRequest(int32_t, int32_t) __asm__("CASRequestAction");
    extern uint8_t sfCsPrepare(SfCsRt *, void *, uint8_t *, int32_t) __asm__("sub_8002833C");
    extern void sfCsEvents(SfCsRt *, int32_t, int32_t) __asm__("sub_80028720");
    extern SfCsHa *sfCsGetHa(SfCsAnim *, int32_t) __asm__("EGSDisplayGetHAWithType");
    extern void sfCsHaStop(SfCsAnim *, int32_t) __asm__("EGSDisplayHAStop");
    extern void sfCsHaStart(SfCsAnim *, int32_t, int32_t, int32_t, int32_t) __asm__("EGSDisplayHAStart3");
    extern void sfCsAnimate(SfCsAnim *) __asm__("EGSDisplayAnimateHMD");
    extern void sfCsHierarchy(void *) __asm__("EGSFrameUpdateHierarchy");
    extern void sfCsCallback(void) __asm__("sub_80027E50");
#define rt ((SfCsRt *)rtArg)
    uint8_t r[2];
    int16_t idx;
    int16_t lower;
    SfCsAction *table;
    uint8_t keep;
    uint8_t started;
    SfCsQueue *queue;
    SfCsSlots *t;
    SfCsSeq *seq;
    SfCsHa *ha;
    int32_t layer;
    uint32_t mask;
    int16_t action;
    int32_t frame;
    int16_t upper;
    int32_t i;

    idx = 0;
    lower = 0xFF;
    table = rt->cas->table;
    queue = rt->cas->queue;
    frame = 0;
    r[0] = req[0];
    action = 0xFF;
    r[1] = req[1];
    upper = 0xFF;
    keep = 0;
    started = 0;
    seq = sfCsSequence(set, req[1], sub);
    t = &queue->slots;
    if (seq->active != 0) {
        rt->cas->active = seq->active;
        rt->cas->mode = seq->mode;
    }
    if (seq->actions[0] == 0xFF && seq->actions[1] == 0xFF && seq->actions[2] == 0xFF) {
        if (seq->nextAction != 0) {
            sfCsRequest(rt->id, seq->nextAction);
        }
        if (seq->onStart != 0 || seq->startMsg != 0) {
            i = queue->slots.numDeferred;
            t->deferred[i].id = rt->id;
            t->deferred[i].req0 = r[0];
            t->deferred[i].mode = r[1];
            t->deferred[i].sub = sub;
            t->deferred[i].set = set;
            queue->slots.numDeferred++;
        }
    } else if (table != 0 && sfCsPrepare(rt, set, r, sub)
               && (rt->anim->first != 0 || rt->id == sfCsPlayer)) {
        layer = 0;
        do {
            mask = 0;
            if (layer == 0) {
                idx = 0;
                action = seq->actions[2];
                frame = seq->frames[2];
            } else if (layer == 0x4000) {
                if (upper != 0xFF && upper != -666) {
                    action = upper;
                    keep = 1;
                } else {
                    action = seq->actions[1];
                    frame = seq->frames[1];
                }
                idx = 1;
            } else if (layer == 0x8000) {
                if (lower != 0xFF && lower != -666) {
                    action = lower;
                    keep = 1;
                } else {
                    action = seq->actions[0];
                    frame = seq->frames[0];
                }
                idx = 0;
            }
            if (((layer == 0 || layer == 0x8000) && (rt->cas->flags2 & seq->needFlags2))
                || (layer == 0x4000 && (rt->cas->flags2 & seq->blockFlags2))) {
                action = 0xFF;
            }
            if (action != 0xFF) {
                ha = sfCsGetHa(rt->anim, layer);
                if (ha == 0 || ha->anim != action || frame == -2 || lower != 0xFF || upper != 0xFF
                    || frame == -3) {
                    if (frame == -3) {
                        frame = 0;
                    }
                    if (ha != 0) {
                        if (keep) {
                            frame = ha->frame;
                        }
                        sfCsHaStop(rt->anim, ha->anim);
                    }
                    if (frame != -2) {
                        sfCsHaStart(rt->anim, action, frame, layer, 20);
                        started = 1;
                        if (layer == 0x8000 && lower == 0xFF) {
                            if (seq->actions[1] == 0xFF) {
                                ha = sfCsGetHa(rt->anim, 0x4000);
                                if (ha != 0) {
                                    upper = ha->anim;
                                }
                            } else {
                                upper = -666;
                            }
                        } else if (layer == 0x4000 && upper == 0xFF) {
                            if (seq->actions[0] == 0xFF) {
                                ha = sfCsGetHa(rt->anim, 0x8000);
                                if (ha != 0) {
                                    lower = ha->anim;
                                }
                            } else {
                                lower = -666;
                            }
                        }
                        if (table[action].hasEvents) {
                            sfCsEvents(rt, -1, action);
                            if (table[action].doneEvent != 0) {
                                if (t->current == -1) {
                                    int32_t j;

                                    for (j = 0; j < 3; j++) {
                                        if (t->state[j] == 0) {
                                            t->current = j;
                                            break;
                                        }
                                    }
                                }
                                t->state[t->current] = 1;
                                t->action[t->current] = action;
                                mask |= table[action].doneEvent;
                            }
                            if (table[action].events != 0) {
                                mask |= 0x04000000 | table[action].events[0];
                            }
                        }
                        mask |= 0x80000000;
                        if (!keep) {
                            t->events[idx].id = rt->id;
                            t->events[idx].action = action;
                            t->events[idx].set = set;
                            t->events[idx].req0 = r[0];
                            t->events[idx].mode = r[1];
                            t->events[idx].sub = sub;
                        }
                        ha = sfCsGetHa(rt->anim, layer);
                        ha->handler = sfCsCallback;
                        ha->eventMask = mask;
                        ha->handlerArg = &t->events[idx];
                    }
                }
            }
            if (keep || (layer == 0x8000 && lower == -666) || (layer == 0x4000 && upper == -666)) {
                layer = -1;
            } else if (layer == 0) {
                layer = 0x4000;
            } else if (layer == 0x4000 || lower != 0xFF) {
                layer = 0x8000;
            } else if (upper != lower) {
                layer = 0x4000;
            } else {
                layer = -1;
            }
        } while (layer != -1);
        if (started && (rt->anim->flags & 0x10)) {
            sfCsAnimate(rt->anim);
            sfCsHierarchy(rt->anim->frame);
            rt->anim->flags |= 4;
            rt->anim->flags &= ~0x10;
        }
    }
#undef rt
}
#endif

/* 0x80044008: sub_80044008 (prototype counterpart func_80044AC0 (interface.c), unnamed in both MAPs). Sniffer/infrared targeting overlay step: returns whether the interface mode is 5 when the zoom level (gMultiTextures word 78) is negative and the cursor lines are already linked; otherwise steps the level through sub_80040B50 and, on change, opens or closes the spare text window (three strings from SfSnifferSpareStrings), switches infrared, radar colours and the cue song when entering level 0 or leaving below it, adding or removing the 28 cursor lines, then lays out the cross-hair, bracket and corner lines in SfTargetCursorPolys for the new level; returns 1. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint8_t sub_80044008(uint8_t active)
{
    typedef struct SfCursorLine { uint32_t tag; uint32_t w4; uint32_t w8; uint32_t w12; uint32_t xy0; uint32_t xy1; } SfCursorLine;
    extern long gMultiTextures[];
    extern SfCursorLine SfTargetCursorPolys[];
    extern char *SfSnifferSpareStrings[];
    extern uint8_t gSpareTextWindow;
    extern int32_t SfInterfaceMode;
    extern void *gInterfaceWindow;
    extern SfInfraredPacket **sfIfCamera __asm__("gCamera");
    extern uint8_t sub_80040B50(uint8_t up, long *value);
    extern void SysPlaySong(int32_t song, int32_t channel, int32_t first, int32_t second);
    extern void TextRemoveWindowNow(uint8_t index);
    extern uint16_t TextAddString(uint8_t window, char *text, int32_t time, int32_t flags);
    extern void InterfaceRadarSetColors(uint32_t a, uint32_t b, uint32_t c);
    extern int32_t EGSDisplayBuildLineF(uint32_t a1, int32_t a2, int32_t a3, int32_t a4);
#define SF_MIN(a, b) ((a) < (b) ? (a) : (b))
#define XY(x, y) (((x) & 0xFFFF) | ((y) << 16))
    long *level;
    int32_t lvl, i, y, x, bx, by, by2, ox, oy, ix, iy;
    inline int32_t sfMax(int32_t a, int32_t b) { return a < b ? b : a; }

    if (gMultiTextures[78] < 0 && SfTargetCursorPolys[0].tag != 0) {
        return SfInterfaceMode == 5;
    }
    level = &gMultiTextures[78];
    if (!sub_80040B50(active, level)) {
        return 0;
    }
    lvl = *level;
    if (!active) {
        if (gSpareTextWindow != 0xFF) {
            SysPlaySong(2, 36, 0, 0);
            TextRemoveWindowNow(gSpareTextWindow);
            gSpareTextWindow = 0xFF;
        }
    } else if (lvl >= 9 && gSpareTextWindow == 0xFF) {
        gSpareTextWindow = TextAddWindow(-132, 36, 100, 100);
        TextSetWindowMini(gSpareTextWindow, 1);
        TextSetWindowColor(gSpareTextWindow, 0x7F, 0x52, 0x27);
        TextSetWindowJustification(gSpareTextWindow, 1);
        TextAddString(gSpareTextWindow, SfSnifferSpareStrings[0], 45, 0);
        TextAddString(gSpareTextWindow, SfSnifferSpareStrings[1], 45, 0);
        TextAddString(gSpareTextWindow, SfSnifferSpareStrings[2], 30, 0);
    }
    if (lvl == 0 && active) {
        EGSDisplayInfraredOn(*sfIfCamera, 1);
        InterfaceRadarSetColors(0x1E5080, 0x4DAEFF, 0x20D0D0);
        SysPlaySong(2, 35, 0, 0);
        for (i = 0; i < 28; i++) {
            EGSDisplayBuildLineF((uint32_t)&SfTargetCursorPolys[i], 0x4DAEFF, 0, 0);
            EGSDisplayAddPoly((SfDisplayView *)gInterfaceWindow, (uint32_t *)&SfTargetCursorPolys[i]);
        }
        SfTargetCursorPolys[0].xy0 = XY(0, 120);
        SfTargetCursorPolys[1].xy0 = XY(0, -120);
        SfTargetCursorPolys[6].xy0 = XY(192, 0);
        SfTargetCursorPolys[7].xy0 = XY(-192, 0);
    } else if (lvl < 0 && !active) {
        EGSDisplayInfraredOff(*sfIfCamera);
        InterfaceRadarSetColors(0x503028, 0xE77E6B, 0xD0D0D0);
        for (i = 0; i < 28; i++) {
            EGSDisplayDeletePoly((SfDisplayView *)gInterfaceWindow, (uint32_t *)&SfTargetCursorPolys[i]);
        }
    }

    y = sfMax(120 - lvl * 10, 26);
    SfTargetCursorPolys[0].xy1 = XY(0, y);
    SfTargetCursorPolys[1].xy1 = XY(0, -y);
    SfTargetCursorPolys[2].xy0 = XY(-42, y);
    SfTargetCursorPolys[2].xy1 = XY(42, y);
    SfTargetCursorPolys[3].xy0 = XY(-42, -y);
    SfTargetCursorPolys[3].xy1 = XY(42, -y);
    SfTargetCursorPolys[4].xy0 = XY(-42, y);
    SfTargetCursorPolys[4].xy1 = XY(-42, y + 8);
    SfTargetCursorPolys[5].xy0 = XY(-42, y + 8);
    SfTargetCursorPolys[5].xy1 = XY(-32, y + 8);

    x = sfMax(192 - lvl * 16, 36);
    SfTargetCursorPolys[6].xy1 = XY(x, 0);
    SfTargetCursorPolys[7].xy1 = XY(-x, 0);
    SfTargetCursorPolys[8].xy0 = XY(x, 10);
    SfTargetCursorPolys[8].xy1 = XY(x, -10);
    SfTargetCursorPolys[9].xy0 = XY(-x, 10);
    SfTargetCursorPolys[9].xy1 = XY(-x, -10);

    bx = lvl * 58 / 12 - 29;
    if (bx < 0) {
        bx = 0;
    }
    by = lvl * 40 / 12 - 20;
    if (by < 0) {
        by = 0;
    }
    by2 = by - 7;
    if (bx != 0 || by != 0) {
        SfTargetCursorPolys[10].xy0 = XY(-bx, -by2);
        SfTargetCursorPolys[10].xy1 = SfTargetCursorPolys[11].xy0 = XY(-bx, -by);
        SfTargetCursorPolys[11].xy1 = SfTargetCursorPolys[12].xy0 = XY(bx, -by);
        SfTargetCursorPolys[12].xy1 = SfTargetCursorPolys[13].xy0 = XY(bx, by);
        SfTargetCursorPolys[13].xy1 = SfTargetCursorPolys[14].xy0 = XY(-bx, by);
        SfTargetCursorPolys[14].xy1 = XY(-bx, by2);
        SfTargetCursorPolys[15].xy0 = XY(bx, -by2);
        SfTargetCursorPolys[15].xy1 = SfTargetCursorPolys[16].xy0 = XY(bx, -by);
        SfTargetCursorPolys[16].xy1 = SfTargetCursorPolys[17].xy0 = XY(-bx, -by);
        SfTargetCursorPolys[17].xy1 = SfTargetCursorPolys[18].xy0 = XY(-bx, by);
        SfTargetCursorPolys[18].xy1 = SfTargetCursorPolys[19].xy0 = XY(bx, by);
        SfTargetCursorPolys[19].xy1 = XY(bx, by2);
    } else {
        SfTargetCursorPolys[10].xy0 = SfTargetCursorPolys[10].xy1 = SfTargetCursorPolys[11].xy0 =
        SfTargetCursorPolys[11].xy1 = SfTargetCursorPolys[12].xy0 = SfTargetCursorPolys[12].xy1 =
        SfTargetCursorPolys[13].xy0 = SfTargetCursorPolys[13].xy1 = SfTargetCursorPolys[14].xy0 =
        SfTargetCursorPolys[14].xy1 = SfTargetCursorPolys[15].xy0 = SfTargetCursorPolys[15].xy1 =
        SfTargetCursorPolys[16].xy0 = SfTargetCursorPolys[16].xy1 = SfTargetCursorPolys[17].xy0 =
        SfTargetCursorPolys[17].xy1 = SfTargetCursorPolys[18].xy0 = SfTargetCursorPolys[18].xy1 =
        SfTargetCursorPolys[19].xy0 = SfTargetCursorPolys[19].xy1 = 0x04000400;
    }

    ox = lvl * 11;
    oy = lvl * 41 / 12;
    ix = ox - SF_MIN(lvl * 32 / 12, 16);
    if (ox - SF_MIN(lvl * 32 / 12, 16) < 0) {
        ix = 0;
    }
    iy = oy - SF_MIN(lvl * 16 / 12, 8);
    if (oy - SF_MIN(lvl * 16 / 12, 8) < 0) {
        iy = 0;
    }
    SfTargetCursorPolys[20].xy0 = SfTargetCursorPolys[21].xy0 = XY(-ox, -oy);
    SfTargetCursorPolys[20].xy1 = XY(-ox, -iy);
    SfTargetCursorPolys[21].xy1 = XY(-ix, -oy);
    SfTargetCursorPolys[22].xy0 = SfTargetCursorPolys[23].xy0 = XY(ox, -oy);
    SfTargetCursorPolys[22].xy1 = XY(ox, -iy);
    SfTargetCursorPolys[23].xy1 = XY(ix, -oy);
    SfTargetCursorPolys[24].xy0 = SfTargetCursorPolys[25].xy0 = XY(ox, oy);
    SfTargetCursorPolys[24].xy1 = XY(ox, iy);
    SfTargetCursorPolys[25].xy1 = XY(ix, oy);
    SfTargetCursorPolys[26].xy0 = SfTargetCursorPolys[27].xy0 = XY(-ox, oy);
    SfTargetCursorPolys[26].xy1 = XY(-ox, iy);
    SfTargetCursorPolys[27].xy1 = XY(-ix, oy);
    return 1;
#undef XY
#undef SF_MIN
}
#endif

/* 0x8006F8C0: sub_8006F8C0 (prototype counterpart func_8006F4BC (collision.c), unnamed in both MAPs). Post-collision fall classifier called by CollisionGobjBasicUpdate_Human: clears collision flags 0x200, 0x400, 0x800 and 0x200000, then from the previous flags, the drop below the character ground height (zero while grabbing or with no ground) and the vertical velocity marks a landing (0x400 when bit 0x100000 is set, otherwise 0x200000 plus 0x200 for drops over 0x510) when bit 9 was set or a drop over 704 follows a fall without bit 19; otherwise, for a fall or a vertical speed below -0x11F9A, sets 0x800 for drops over 0x120 while supported or grabbing, or 0x200000 when not; finally resets the ground height to the lowest point when supported, grabbing or without ground. Returns 1. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t sub_8006F8C0(void *objArg)
{
    typedef struct SfCcVec { int32_t vx, vy, vz, pad; } SfCcVec;
    typedef struct SfCcGrab { int32_t state; } SfCcGrab;
    typedef struct SfCcChar { uint8_t pad0[304]; int32_t groundY; } SfCcChar;
    typedef struct SfCcMove { uint8_t pad0[32]; SfCcVec vel; uint8_t pad48[220]; SfCcVec lowest; uint8_t pad284[120]; uint32_t collFlags; SfCcChar *charMove; uint8_t pad412[4]; SfCcGrab *grab; } SfCcMove;
    typedef struct SfCcObj { uint8_t pad0[12]; SfCcMove *move; } SfCcObj;
#define obj ((SfCcObj *)objArg)
#define SF_GRABBING(o) ((o) && (o)->move && (o)->move->grab && (o)->move->grab->state == 1)
    SfCcVec vel;
    SfCcVec low;
    uint32_t flags;
    uint8_t b9;
    uint8_t b19;
    uint8_t b21;
    int32_t groundY;
    int32_t drop;

    flags = obj->move->collFlags;
    obj->move->collFlags &= ~0x200;
    obj->move->collFlags &= ~0x400;
    obj->move->collFlags &= ~0x800;
    obj->move->collFlags &= ~0x200000;
    b9 = (flags >> 9) & 1;
    b19 = (flags >> 19) & 1;
    vel = obj->move->vel;
    b21 = (flags >> 21) & 1;
    groundY = obj->move->charMove->groundY;
    low = obj->move->lowest;
    if (SF_GRABBING(obj) || groundY == 0x80000001) {
        drop = 0;
    } else {
        drop = groundY - low.vy;
    }
    if (b9 || (drop > 704 && b21 && !b19)) {
        if (obj->move->collFlags & 0x100000) {
            obj->move->collFlags |= 0x400;
        } else {
            obj->move->collFlags |= 0x200000;
            if (drop > 0x510) {
                obj->move->collFlags |= 0x200;
            }
        }
    } else if (b21 || vel.vy < -0x11F9A) {
        if ((obj->move->collFlags & 0x100000) || SF_GRABBING(obj)) {
            if (drop > 0x120) {
                obj->move->collFlags |= 0x800;
            }
        } else {
            obj->move->collFlags |= 0x200000;
        }
    }
    if ((obj->move->collFlags & 0x100000) || SF_GRABBING(obj) || groundY == 0x80000001) {
        obj->move->charMove->groundY = low.vy;
    }
    return 1;
#undef SF_GRABBING
#undef obj
}
#endif

/* 0x800362C4: sub_800362C4 (prototype counterpart func_80036D24 (joystick.c), unnamed in both MAPs). Joystick movement step for the CAS joystick object: inlines the next-angle step (rounded rotation deltas added to the current rotation, wrapped to +/-2048) and the angle-to-matrix conversion to get the facing vector; with direction input disabled registers a zero movement of type 5. Otherwise maps the stick vector to world space through sub_80035F4C, handles the look modes (3, or 4 without input) by zeroing movement for types 5, 8 and 9 or steering from the animation frame, and then picks movement type 5, 6 or 7 from camera mode 8, the collision mode, the CAS action, the facing dot product, the first-person camera window and the aim-state transitions, demoting to 5 on edge flag 8. Registers the movement, requests CAS action 4, stores speed and input and updates the run counter. Returns 1, or 0 without a runtime object, movement or controller. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t sub_800362C4(void *joyArg)
{
    typedef struct SfJtVec { int32_t x, y, z, w; } SfJtVec;
    typedef struct SfJtRot { int16_t x, y, z, w; } SfJtRot;
    typedef struct SfJtMat { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfJtMat;
    typedef struct SfJtStick { uint8_t pad0[16]; SfJtVec unit; int32_t len; } SfJtStick;
    typedef struct SfJtJoy { uint8_t pad0[100]; SfJtStick stick; uint8_t pad136[208]; uint32_t prevAim; uint32_t aim; uint8_t pad352[4]; int32_t lookLock; int32_t mode; uint8_t pad364[16]; int32_t runTicks; } SfJtJoy;
    typedef struct SfJtCtl { uint8_t pad0[8]; SfJtVec input; uint8_t pad24[16]; int32_t speed; uint8_t pad44[16]; int32_t type; } SfJtCtl;
    typedef struct SfJtColl { int32_t mode; } SfJtColl;
    typedef struct SfJtMove { uint8_t pad0[192]; SfJtVec rot; SfJtVec rotStep; uint8_t pad224[180]; uint32_t edge; SfJtCtl *ctl; uint8_t pad412[4]; SfJtColl *coll; } SfJtMove;
    typedef struct SfJtFrame { uint8_t pad0[12]; SfJtMat *mat; } SfJtFrame;
    typedef struct SfJtCas { uint32_t flags; uint8_t pad4[4]; uint8_t active; } SfJtCas;
    typedef struct SfJtObj { int16_t pad0; int16_t id; uint8_t pad4[4]; SfJtFrame *anim; SfJtMove *move; SfJtCas *cas; } SfJtObj;
    typedef struct SfJtInfo { uint8_t pad0[52]; SfJtObj *runtime; uint8_t pad56[20]; } SfJtInfo;
    extern SfJtInfo *sfJtInfos __asm__("gameObjectsInfo");
    extern int32_t gCASJoystickGobjID;
    extern const SfJtVec sfJtZero __asm__("SfJoyZeroVector");
    extern void sfJtRotMatrixYXZ(SfJtRot *r, SfJtMat *m) __asm__("RotMatrixYXZ");
    extern uint8_t sfJtCamMode(int32_t mode) __asm__("GameCameraCheckMode");
    extern uint8_t sfJtNoDir(void) __asm__("JoystickIsDirInputDeactivated");
    extern int32_t sfJtRegister(SfJtObj *gobj, SfJtVec *world, int32_t type) __asm__("MovementGobjRegisterCharacterMovement");
    extern void sub_80035F4C(SfJtVec *in, SfJtVec *out, int32_t mode);
#define joy ((SfJtJoy *)joyArg)
#define SF_FIX_INT(v) ((v) >= 0 ? (v) >> 12 : -(-(v) >> 12))
#define SF_WRAP(a) if ((a) > 2048) (a) -= 4096; else if ((a) < -2048) (a) += 4096
    SfJtVec world = sfJtZero;
    SfJtObj *gobj = sfJtInfos[gCASJoystickGobjID].runtime;
    SfJtStick *stick = &joy->stick;
    SfJtCtl *ctl;
    int32_t type;
    SfJtVec fwd;
    SfJtVec local;
    SfJtVec angle;
    int32_t speed;
    int32_t kind;
    uint8_t fps;
    uint8_t behind;
    int32_t dot;
    inline void dot3(SfJtVec *a, SfJtVec *b, int32_t *out)
    {
        *out = EGSMathFIXMul(a->x, b->x) + EGSMathFIXMul(a->y, b->y) + EGSMathFIXMul(a->z, b->z);
    }

    if (gobj == 0 || gobj->move == 0 || gobj->move->ctl == 0) {
        return 0;
    }
    ctl = gobj->move->ctl;
    type = ctl->type;
    {
        SfJtVec d;

        d.x = SF_FIX_INT(gobj->move->rotStep.x);
        d.y = SF_FIX_INT(gobj->move->rotStep.y);
        d.z = SF_FIX_INT(gobj->move->rotStep.z);
        angle.x = gobj->move->rot.x + d.x;
        SF_WRAP(angle.x);
        angle.y = gobj->move->rot.y + d.y;
        SF_WRAP(angle.y);
        angle.z = gobj->move->rot.z + d.z;
        SF_WRAP(angle.z);
    }
    {
        SfJtRot r;
        SfJtMat m;

        r.x = -angle.x;
        r.y = angle.y;
        r.z = -angle.z;
        sfJtRotMatrixYXZ(&r, &m);
        m.m[0][1] = -m.m[0][1];
        m.m[1][0] = -m.m[1][0];
        m.m[1][2] = -m.m[1][2];
        m.m[2][1] = -m.m[2][1];
        fwd.x = m.m[0][2];
        fwd.y = m.m[1][2];
        fwd.z = m.m[2][2];
    }
    fps = sfJtCamMode(0);
    if (sfJtNoDir()) {
        world.x = 0;
        world.y = 0;
        world.z = 0;
        sfJtRegister(gobj, &world, 5);
        local.x = 0;
        local.y = 0;
        local.z = 0;
        ctl->input = local;
        CASRequestAction(gobj->id, 4);
        return 1;
    }
    local = stick->unit;
    if (stick->unit.x != 0 || stick->unit.y != 0 || stick->unit.z != 0) {
        sub_80035F4C(&stick->unit, &world, 1);
        speed = stick->len;
    } else {
        speed = 0;
        world.x = 0;
        world.y = 0;
        world.z = 0;
    }
    if (joy->mode == 3 || (joy->mode == 4 && local.x == 0 && local.y == 0 && local.z == 0)) {
        if (type == 5 || type == 8 || type == 9) {
            speed = 0;
            world.x = 0;
            world.y = 0;
            world.z = 0;
            local.x = 0;
            local.y = 0;
            local.z = 0;
        } else {
            speed = 0x1000;
            world.x = gobj->anim->mat->m[0][2];
            world.y = gobj->anim->mat->m[1][2];
            world.z = gobj->anim->mat->m[2][2];
            world.y = -world.y;
            sub_80035F4C(&local, &world, 0);
        }
        kind = type;
    } else if (sfJtCamMode(8)) {
        kind = 5;
    } else if (gobj->move->coll->mode == 1 && gobj->cas->active != 8) {
        kind = 5;
    } else if (!(gobj->cas->active == 4 || gobj->cas->active == 10 || gobj->cas->active == 12) &&
               (world.x != 0 || world.y != 0 || world.z != 0)) {
        if (gobj->cas->active == 8) {
            if ((local.z >= 0 ? local.z : -local.z) < 0xF0A) {
                kind = 6;
            } else {
                kind = 5;
            }
        } else if (!(gobj->cas->active == 1 || gobj->cas->active == 2 || gobj->cas->active == 9)) {
            kind = 5;
        } else {
            dot3(&fwd, &world, &dot);
            if (joy->aim >= 2) {
                dot = -dot;
            }
            behind = dot < 0xDDC;
            if ((type == 5 || type == 8 || type == 9) &&
                (fps ? (joy->lookLock == 0 && local.z >= -0xA49 && local.z <= 0xA49) : behind)) {
                kind = 5;
            } else if (joy->prevAim >= 2 && joy->aim < 2) {
                kind = 5;
            } else if (joy->prevAim < 2 && joy->aim >= 2) {
                kind = 5;
            } else if (joy->aim >= 2) {
                kind = 6;
            } else {
                kind = 7;
            }
        }
    } else {
        kind = 5;
    }
    if ((kind == 6 && joy->aim < 2) || (kind == 7 && (gobj->cas->active == 2 || (gobj->cas->flags & 0x100000)))) {
        if (gobj->move->edge & 8) {
            kind = 5;
        }
    }
    sfJtRegister(gobj, &world, kind);
    CASRequestAction(gobj->id, 4);
    ctl->speed = speed;
    ctl->input = local;
    if (kind == 7) {
        joy->runTicks = 10;
    } else if (joy->runTicks > 0) {
        joy->runTicks--;
    } else {
        joy->runTicks = 0;
    }
    return 1;
#undef SF_WRAP
#undef SF_FIX_INT
#undef joy
}
#endif

/* 0x8004308C: sub_8004308C (prototype counterpart func_80043B04 (interface menu code), unnamed in both MAPs). Menu sweep and tick lines for interface mode 4. With the level word (gMultiTextures[77]) negative it returns early while any of the six cursor lines is linked; without the sweep quads it unlinks all 36 cursor lines once and returns. Otherwise it steps the level through sub_80040B50 and rescales the old and new level to sweep (30/12), tick (26/12) and mark (2x) positions. Clamped levels build the reset cursor lines or return early. The active path links and colours the sweep quads with their edge lines, a highlighted leading quad and edges, the per-range cursor lines through a fall-through switch on the new sweep position, the horizontal progress line and the tick, rule and mark lines; the inactive path unlinks the same sets in reverse and repositions the remaining cursor lines. Calls sub_8003D100 when the radar frame is linked. Returns 1, or the early-exit results above. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint8_t sub_8004308C(uint8_t active)
{
    typedef struct SfMnLine { uint32_t tag; int32_t depth; uint32_t w8; union { uint32_t w; uint8_t c[4]; } color; int32_t xy0; int32_t xy1; } SfMnLine;
    typedef struct SfMnQuad { uint32_t tag; int32_t depth; uint32_t w8; union { uint32_t w; uint8_t c[4]; } color; int32_t xy[4]; uint32_t w32; } SfMnQuad;
    extern long gMultiTextures[];
    extern SfMnLine sfMnCursor[] __asm__("SfTargetCursorPolys");
    extern uint32_t SfRadarFramePolys[];
    extern SfMnQuad *SfMenuSweepPolys;
    extern SfMnLine *SfMenuSweepLines;
    extern const int32_t SfMenuSweepQuads[];
    extern int32_t SfInterfaceMode;
    extern void *gInterfaceWindow;
    extern uint8_t sub_80040B50(uint8_t up, long *value);
    extern void sub_8003D100(void);
    extern int32_t sfMnAdd(void *win, void *prim) __asm__("EGSDisplayAddPoly");
    extern int32_t sfMnDelete(void *win, void *prim) __asm__("EGSDisplayDeletePoly");
    extern void sfMnLineF(SfMnLine *l, int32_t color, int32_t xy0, int32_t xy1) __asm__("EGSDisplayBuildLineF");
    extern void sfMnQuadF(SfMnQuad *q, int32_t color, int32_t xy0, int32_t xy1, int32_t xy2, int32_t xy3) __asm__("EGSDisplayBuildPoly4F");
    auto inline void sfMnHide(SfMnLine *l)
    {
        if (l->tag != 0) {
            sfMnDelete(gInterfaceWindow, l);
        }
    }
#define SF_MN_XY(x, y) (((x) & 0xFFFF) | ((y) << 16))
    long *level;
    int32_t lvl;
    int32_t i;
    int32_t k;
    int32_t from;
    int32_t to;
    int32_t tick0;
    int32_t tick1;
    int32_t rule0;
    int32_t rule1;
    int32_t mark0;
    int32_t mark1;

    if (gMultiTextures[77] < 0) {
        SfMnLine *l;

        for (k = 0, l = sfMnCursor; k < 6; k++, l++) {
            if (l->tag != 0) {
                return SfInterfaceMode == 4;
            }
        }
    }
    if (SfMenuSweepPolys == 0) {
        if (gMultiTextures[77] != -1) {
            SfMnLine *l;

            gMultiTextures[77] = -1;
            for (k = 0, l = sfMnCursor; k < 36; k++, l++) {
                if (l->tag != 0) {
                    sfMnDelete(gInterfaceWindow, l);
                }
            }
        }
        return active;
    }
    level = &gMultiTextures[77];
    lvl = *level;
    if (!sub_80040B50(active, level)) {
        return 0;
    }
    from = lvl * 30 / 12;
    tick0 = lvl * 26 / 12;
    rule0 = tick0;
    mark0 = lvl * 2;
    lvl = *level;
    to = lvl * 30 / 12;
    tick1 = lvl * 26 / 12;
    rule1 = tick1;
    mark1 = lvl * 2;
    if (lvl <= 0) {
        if (active) {
            SfMnLine *l = sfMnCursor;

            sfMnLineF(l, 0xF060F0, 0x04000400, 0x04000400);
            for (k = 1, l++; k < 36; k++, l++) {
                sfMnLineF(l, 0xB4645A, 0x04000400, 0x04000400);
            }
            if (sfMnCursor[0].tag == 0) {
                sfMnAdd(gInterfaceWindow, &sfMnCursor[0]);
            }
            return active;
        }
        if (lvl < 0) {
            return 0;
        }
    } else if (lvl >= 12 && (!active || lvl >= 13)) {
        return !active;
    }
    if (SfRadarFramePolys[0] != 0) {
        sub_8003D100();
    }

    if (active) {
        int32_t j;
        int32_t y;
        int32_t a;
        int32_t b;
        const int32_t *v;
        SfMnQuad *quad;
        SfMnLine *line;

        v = &SfMenuSweepQuads[from * 2];
        quad = &SfMenuSweepPolys[from];
        line = &SfMenuSweepLines[from * 2];
        if (SfMenuSweepPolys[30].tag == 0) {
            sfMnAdd(gInterfaceWindow, &SfMenuSweepPolys[30]);
            SfMenuSweepPolys[30].color.w = 0x28B46450;
            SfMenuSweepPolys[30].color.c[3] |= 2;
        }
        for (j = from; j < to; v += 2, j++) {
            sfMnQuadF(quad, 0xA0463C, v[0], v[1], v[2], v[3]);
            quad->color.c[3] |= 2;
            quad->depth = 6;
            if (quad->tag == 0) {
                sfMnAdd(gInterfaceWindow, quad);
            }
            quad++;
            if (j != 14) {
                sfMnLineF(line, 0xB4645A, v[0], v[2]);
                line->depth = 5;
                if (line->tag == 0) {
                    sfMnAdd(gInterfaceWindow, line);
                }
            }
            line++;
            if (j != 16) {
                sfMnLineF(line, 0xB4645A, v[1], v[3]);
                line->depth = 5;
                if (line->tag == 0) {
                    sfMnAdd(gInterfaceWindow, line);
                }
            }
            line++;
        }
        if (to < 30) {
            sfMnQuadF(quad, 0xFFB478, v[0], v[1], v[2], v[3]);
            quad->depth = 6;
            sfMnAdd(gInterfaceWindow, quad);
            sfMnLineF(line, 0xFFB478, v[1], v[3]);
            line->depth = 5;
            sfMnAdd(gInterfaceWindow, line);
            line++;
            sfMnLineF(line, 0xFFB478, v[1], v[3]);
            line->depth = 5;
            sfMnAdd(gInterfaceWindow, line);
        }
        switch (to) {
        case 26: case 27: case 28: case 29: case 30:
            if (sfMnCursor[1].tag == 0) {
                sfMnAdd(gInterfaceWindow, &sfMnCursor[1]);
            }
            sfMnCursor[1].xy0 = SF_MN_XY(115, 4);
            sfMnCursor[1].xy1 = SF_MN_XY(-((to - 26) * 56) / 4 + 115, 4);
        case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17:
        case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25:
            if (sfMnCursor[3].tag == 0) {
                sfMnAdd(gInterfaceWindow, &sfMnCursor[3]);
            }
            sfMnCursor[3].xy0 = SF_MN_XY(-54, 98);
            sfMnCursor[3].xy1 = SF_MN_XY((to - 10) * -115 / 20 - 54, 98);
        case 8: case 9:
            if (sfMnCursor[4].tag == 0) {
                sfMnAdd(gInterfaceWindow, &sfMnCursor[4]);
            }
            sfMnCursor[4].xy0 = SF_MN_XY(-169, 90);
            sfMnCursor[4].xy1 = SF_MN_XY(-169, (to - 8) * 8 / 22 + 90);
        case 6: case 7:
            if (sfMnCursor[5].tag == 0) {
                sfMnAdd(gInterfaceWindow, &sfMnCursor[5]);
            }
            sfMnCursor[5].xy0 = SF_MN_XY(-169, 51);
            sfMnCursor[5].xy1 = SF_MN_XY(-169, -((to - 6) * 81) / 24 + 51);
            break;
        }
        if (sfMnCursor[2].tag == 0) {
            sfMnAdd(gInterfaceWindow, &sfMnCursor[2]);
        }
        sfMnCursor[2].xy0 = SF_MN_XY(35, -94);
        sfMnCursor[2].xy1 = SF_MN_XY(to * 78 / 30 + 35, -94);

        for (j = tick0, line = &SfMenuSweepLines[60 + tick0]; j <= tick1; line++, j++) {
            y = j < 18 ? j * 10 - 89 : -10 - (j - 18) * 10;
            if (j == 0) {
                b = 31;
            } else if (j < 18) {
                b = 34;
            } else {
                b = j == 18 ? 154 : 156;
            }
            a = -156;
            if (j >= 7) {
                if (j == 7) {
                    a = -151;
                } else {
                    a = -147;
                    if (j >= 18) {
                        if (j == 18) {
                            a = 43;
                        } else {
                            a = 43;
                            if (j < 25) {
                                a = 42;
                            }
                        }
                    }
                }
            }
            if (j == tick1) {
                if (tick1 < 26) {
                    sfMnLineF(line, 0xF0B478, SF_MN_XY(a, y), SF_MN_XY(b, y));
                    line->depth = 5;
                    sfMnAdd(gInterfaceWindow, line);
                }
            } else {
                sfMnLineF(line, 0x8C3C46, SF_MN_XY(a, y), SF_MN_XY(b, y));
                line->color.c[3] |= 2;
                line->depth = 5;
                if (line->tag == 0) {
                    sfMnAdd(gInterfaceWindow, line);
                }
            }
        }
        for (j = rule0, line = &SfMenuSweepLines[86 + rule0]; j <= rule1; line++, j++) {
            y = j < 16 ? j * 12 - 151 : (j - 16) * 12 + 44;
            if (j == 0) {
                a = -20;
            } else {
                a = 88;
                if (j >= 15) {
                    a = 86;
                    if (j != 15) {
                        if (j == 16) {
                            a = -10;
                        } else {
                            a = -9;
                            if (j < 25) {
                                a = -5;
                            }
                        }
                    }
                }
            }
            if (j == 0) {
                b = -94;
            } else {
                b = -95;
                if (j >= 15) {
                    b = -91;
                    if (j != 15) {
                        if (j == 16) {
                            b = -82;
                        } else {
                            b = -84;
                            if (j < 25) {
                                b = -85;
                            }
                        }
                    }
                }
            }
            if (j == rule1) {
                if (rule1 < 26) {
                    uint16_t x = y;

                    sfMnLineF(line, 0xF0B478, SF_MN_XY(x, a), SF_MN_XY(x, b));
                    line->depth = 5;
                    sfMnAdd(gInterfaceWindow, line);
                }
            } else {
                uint16_t x = y;

                sfMnLineF(line, 0x8C3C46, SF_MN_XY(x, a), SF_MN_XY(x, b));
                line->color.c[3] |= 2;
                line->depth = 5;
                if (line->tag == 0) {
                    sfMnAdd(gInterfaceWindow, line);
                }
            }
        }
        line = &SfMenuSweepLines[112];
        for (j = mark0; j < mark1; j++) {
            sfMnAdd(gInterfaceWindow, &line[j]);
        }
        if (j < 12) {
            sfMnCursor[0].xy0 = line[j].xy0;
            sfMnCursor[0].xy1 = line[j].xy1;
        } else {
            sfMnDelete(gInterfaceWindow, &sfMnCursor[0]);
        }
        return 1;
    }

    {
    SfMnQuad *quad;
    SfMnLine *line;

    quad = &SfMenuSweepPolys[to];
    line = &SfMenuSweepLines[to * 2];
    if (SfMenuSweepPolys[30].tag != 0) {
        sfMnDelete(gInterfaceWindow, &SfMenuSweepPolys[30]);
    }
    for (i = to; i < from; i++, quad++) {
        if (quad->tag != 0) {
            sfMnDelete(gInterfaceWindow, quad);
        }
        if (line->tag != 0) {
            sfMnDelete(gInterfaceWindow, line);
        }
        line++;
        if (line->tag != 0) {
            sfMnDelete(gInterfaceWindow, line);
        }
        line++;
    }
    switch (to) {
    case 26: case 27: case 28: case 29: case 30:
        i = -((to - 26) * 56) / 4;
        sfMnCursor[1].xy0 = SF_MN_XY(115, 4);
        sfMnCursor[1].xy1 = SF_MN_XY(i + 115, 4);
        goto tail3;
    case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17:
    case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25:
        if (sfMnCursor[1].tag != 0) {
            sfMnDelete(gInterfaceWindow, &sfMnCursor[1]);
        }
    tail3:
        i = (to - 10) * -115 / 20;
        sfMnCursor[3].xy0 = SF_MN_XY(-54, 98);
        sfMnCursor[3].xy1 = SF_MN_XY(i - 54, 98);
    case 8: case 9:
        i = (to - 8) * 8 / 22;
        sfMnCursor[4].xy0 = SF_MN_XY(-169, 90);
        sfMnCursor[4].xy1 = SF_MN_XY(-169, i + 90);
    case 6: case 7:
        i = -((to - 6) * 81) / 24;
        sfMnCursor[5].xy0 = SF_MN_XY(-169, 51);
        sfMnCursor[5].xy1 = SF_MN_XY(-169, i + 51);
        break;
    default:
        line = &sfMnCursor[3];
        sfMnHide(line);
        sfMnHide(&line[1]);
        sfMnHide(&line[2]);
        break;
    }
    i = to * 78 / 30;
    if (i <= 0) {
        if (sfMnCursor[2].tag != 0) {
            sfMnDelete(gInterfaceWindow, &sfMnCursor[2]);
        }
    } else {
        sfMnCursor[2].xy0 = SF_MN_XY(35, -94);
        sfMnCursor[2].xy1 = SF_MN_XY(i + 35, -94);
    }
    for (i = tick1, line = &SfMenuSweepLines[60 + tick1]; i < tick0; i++, line++) {
        sfMnDelete(gInterfaceWindow, line);
    }
    for (i = rule1, line = &SfMenuSweepLines[86 + rule1]; i < rule0; i++, line++) {
        sfMnDelete(gInterfaceWindow, line);
    }
    line = &SfMenuSweepLines[112];
    for (i = mark1; i < mark0; i++) {
        sfMnDelete(gInterfaceWindow, &line[i]);
    }
    if (sfMnCursor[0].tag != 0) {
        sfMnDelete(gInterfaceWindow, &sfMnCursor[0]);
    }
    return 1;
    }
#undef SF_MN_XY
}
#endif

/* 0x8003320C: TargetAcquire (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Acquire or drop a target for a game object. NPC-controlled objects (state 2) with control flag 0x1000000 take their reference object when it still has health and is either the special object 666 or not of model class 55; otherwise sub_80032340 picks one. Player objects keep, re-validate (sub_80031F2C), pick (mode 0 or no target), cycle (mode 1, sub_800329A4, sets target flag 8) or drop (mode 2) the target. Weapons 18 and 21 (without the flashlight) request CAS action 45; otherwise, unless the CAS flags hold 0x2000000 or the flashlight is on, a valid target requests action 43 and an invalid one clears the target, requests action 45 (except mode 2) and clears the targeting-mode byte. Player objects then update the target camera (sub_80031E7C); any change of target id calls sub_80031918. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void TargetAcquire(void *rtArg, int32_t mode)
{
    typedef struct SfTaTarget { int16_t targetId; int16_t pad2; uint32_t flags; } SfTaTarget;
    typedef struct SfTaHealth { uint8_t pad0[8]; int16_t health; } SfTaHealth;
    typedef struct SfTaNpc { uint8_t pad0[32]; uint32_t flags; } SfTaNpc;
    typedef struct SfTaCas { uint32_t flags; } SfTaCas;
    typedef struct SfTaRt { uint8_t pad0[2]; int16_t id; uint8_t pad4[12]; SfTaCas *cas; SfTaTarget *target; SfTaHealth *health; SfTaNpc *npc; uint8_t pad32[2]; uint8_t npcState; } SfTaRt;
    typedef struct SfTaInfo { int32_t model; uint8_t pad4[44]; int32_t refId; SfTaRt *runtime; uint8_t pad56[20]; } SfTaInfo;
    typedef struct SfTaModel { int16_t type; uint8_t pad2[18]; } SfTaModel;
    extern SfTaInfo *taObjects __asm__("gameObjectsInfo");
    extern SfTaModel *taModels __asm__("gameObjectsModelInfo");
    extern int32_t gCurrentWeapon;
    extern int32_t gPlayerFlashlight;
    extern uint8_t SfByte_80116B7C;
    extern int32_t taPickTarget(SfTaRt *rt) __asm__("sub_80032340");
    extern uint8_t taStillValid(SfTaRt *rt, int32_t id, int32_t arg) __asm__("sub_80031F2C");
    extern int32_t taNextTarget(SfTaRt *rt) __asm__("sub_800329A4");
    extern void taCasRequest(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern void taCameraUpdate(void) __asm__("sub_80031E7C");
    extern void taTargetChanged(SfTaTarget *target) __asm__("sub_80031918");
#define rt ((SfTaRt *)rtArg)
    SfTaTarget *target;
    int32_t prev;
    int32_t id;
    uint8_t targeting;

    target = rt->target;
    prev = target->targetId;
    if (rt->npcState == 2) {
        id = -1;
        if (rt->npc->flags & 0x1000000) {
            int32_t ref = taObjects[rt->id].refId;
            SfTaRt *other = taObjects[ref].runtime;
            if (other->health->health > 0) {
                if (other->id == 666 || taModels[taObjects[other->id].model].type != 55) {
                    id = ref;
                }
            }
        }
        if (id < 0) {
            id = taPickTarget(rt);
        }
        target->targetId = id;
    } else {
        targeting = SfByte_80116B7C;
        if (mode == 0 || (prev < 0 && mode != 2)) {
            if (targeting && prev >= 0) {
                if (!taStillValid(rt, prev, 0)) {
                    target->targetId = -1;
                }
            } else {
                target->targetId = taPickTarget(rt);
            }
        } else if (mode == 1) {
            target->targetId = taNextTarget(rt);
            target->flags |= 8;
        } else if (mode == 2) {
            target->targetId = -1;
            SfByte_80116B7C = 0;
        }
        if (gCurrentWeapon == 18 || (gCurrentWeapon == 21 && !gPlayerFlashlight)) {
            taCasRequest(rt->id, 45);
        } else if (!(rt->cas->flags & 0x2000000) && !gPlayerFlashlight) {
            if (rt->target->targetId >= 0 && taStillValid(rt, target->targetId, 0)) {
                taCasRequest(rt->id, 43);
            } else {
                target->targetId = -1;
                if (mode != 2) {
                    taCasRequest(rt->id, 45);
                }
                SfByte_80116B7C = 0;
            }
        }
        taCameraUpdate();
    }
    if (target->targetId != prev) {
        taTargetChanged(target);
    }
#undef rt
}
#endif

/* 0x800654F4: NPCInitSlot (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Bind an NPC object to slot `slot`: target, movement and path-control records from the per-slot arrays, movement and CAS parameters (0x75C0, 0x18500, 0x1000, 0x333, 0x333), physics and collision defaults and a 160-frame slot timer. Loads the object's path (LevelGetPathInfo) and copies its next and current path points into the path controller. Retail adds a facing step: with NPC flag 0x20 at path point 0 it faces away from the first linked point (EGSFrameSetOrientation). Clears NPC flag 0x400, the NPC byte at +69 and the slot's flag byte. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void NPCInitSlot(void *objArg, int32_t slot)
{
    typedef struct SfNiVec { int32_t vx, vy, vz, pad; } SfNiVec;
    typedef struct SfNiPoint { int16_t x, y, z; uint8_t pad6[2]; int8_t links[4]; } SfNiPoint;
    typedef struct SfNiTarget { uint8_t pad0[2]; int16_t unk02; uint8_t pad4[176]; int32_t unkB4; int32_t unkB8; uint8_t pad188[28]; } SfNiTarget;
    typedef struct SfNiPathCtrl { uint8_t pad0[68]; uint8_t active; uint8_t pad69[3]; SfNiVec from; SfNiVec to; uint8_t pad104[240]; } SfNiPathCtrl;
    typedef struct SfNiMove { uint8_t pad0[408]; SfNiPathCtrl *pathCtrl; uint8_t pad412[12]; } SfNiMove;
    typedef struct SfNiNpc { uint8_t pad0[32]; uint32_t flags; uint8_t pad36[31]; uint8_t curPoint; uint8_t nextPoint; uint8_t unk45; uint8_t pad70[7]; int8_t slot; } SfNiNpc;
    typedef struct SfNiAnim { uint8_t pad0[12]; void *frame; } SfNiAnim;
    typedef struct SfNiObj { uint8_t pad0[2]; int16_t id; uint8_t pad4[4]; SfNiAnim *anim; SfNiMove *move; uint8_t pad16[4]; SfNiTarget *target; uint8_t pad24[4]; SfNiNpc *npc; } SfNiObj;
    extern SfNiTarget SfNpcTargetSlots[];
    extern SfNiMove SfNpcMoveSlots[];
    extern SfNiPathCtrl SfNpcPathCtrlSlots[];
    extern int32_t SfNpcSlotTimers[];
    extern uint8_t niSlotFlags[] __asm__("SfBytes_8011678C");
    extern SfNiPoint *niPath __asm__("pathInfo");
    extern void niTargetInit(void *obj, SfNiTarget *target, int32_t a, int32_t b) __asm__("sub_80032784");
    extern void niMoveInit(void *obj, int32_t a, int32_t b, int32_t c, int32_t d) __asm__("MovementGobjInit");
    extern void niMoveInitCas(void *obj, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f) __asm__("MovementGobjInitCAS");
    extern void niPhysicsInit(void *obj, int32_t a, int32_t b) __asm__("PhysicsGobjBasicInit");
    extern void niCollisionInit(void *obj, uint32_t a, int32_t b, int32_t c, int32_t d, int32_t e) __asm__("CollisionGobjBasicInit");
    extern void niGetPathInfo(int32_t id, int32_t *start, SfNiPoint **path) __asm__("LevelGetPathInfo");
    extern void niSetOrientation(void *frame, void *a, SfNiVec *dir, void *b) __asm__("EGSFrameSetOrientation");
#define obj ((SfNiObj *)objArg)
    SfNiVec from;
    SfNiVec to;
    int32_t start;

    obj->npc->slot = slot;
    niTargetInit(obj, &SfNpcTargetSlots[slot], 2, 2);
    obj->target->unk02 = 1;
    obj->target->unkB4 = 0;
    obj->target->unkB8 = 0;
    obj->move = &SfNpcMoveSlots[slot];
    niMoveInit(obj, 0, 0, 0, 0);
    obj->move->pathCtrl = &SfNpcPathCtrlSlots[slot];
    niMoveInitCas(obj, 0x75C0, 0x18500, 0x1000, 0x333, 0x333, 0);
    niPhysicsInit(obj, -1, 1);
    niCollisionInit(obj, 0x80000001, 0, 0, -1, -1);
    SfNpcSlotTimers[slot] = 160;
    niGetPathInfo(obj->id, &start, &niPath);
    from.vx = niPath[obj->npc->nextPoint].x;
    from.vy = niPath[obj->npc->nextPoint].y;
    from.vz = niPath[obj->npc->nextPoint].z;
    to.vx = niPath[obj->npc->curPoint].x;
    to.vy = niPath[obj->npc->curPoint].y;
    to.vz = niPath[obj->npc->curPoint].z;
    obj->move->pathCtrl->active = 1;
    obj->move->pathCtrl->from = from;
    obj->move->pathCtrl->to = to;
    if ((obj->npc->flags & 0x20) && obj->npc->curPoint == 0) {
        SfNiVec here;
        SfNiVec dir;
        int32_t i;

        here.vx = niPath[0].x;
        here.vy = niPath[0].y;
        here.vz = niPath[0].z;
        for (i = 0; i < 3; i++) {
            int32_t link = ((int8_t *)niPath)[i + 8];
            if (link > 0) {
                dir.vx = niPath[link].x;
                dir.vy = niPath[link].y;
                dir.vz = niPath[link].z;
                break;
            }
        }
        dir.vx = here.vx - dir.vx;
        dir.vy = 0;
        dir.vz = here.vz - dir.vz;
        niSetOrientation(obj->anim->frame, NULL, &dir, NULL);
    }
    obj->npc->flags &= ~0x400;
    obj->npc->unk45 = 0;
    niSlotFlags[slot] = 0;
#undef obj
}
#endif

/* 0x80075E80: sub_80075E80 (authored name; retail-only routine with no prototype counterpart). Hotbox sweep for the player's current sector (gGabeSector, skipped for sector 0): builds a collision node bound to HotboxCallback, fetches the sector's rotated boxes and invokes the node callback with kind 4 for every box carrying flag 0x10 and hot bit 9, recording that bit in the node. Retail-only, with no prototype counterpart. Returns 1. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
int32_t sub_80075E80(void)
{
    typedef struct SfHbNode { void *gobj; uint8_t type; uint8_t unk05; uint8_t flags; uint8_t pooled; uint8_t unk08; uint8_t pad9[3]; int32_t (*callback)(struct SfHbNode *node, int32_t kind, int32_t arg); struct SfHbNode *next; } SfHbNode;
    typedef struct SfHbSector { void *model; uint8_t pad4[56]; } SfHbSector;
    extern int16_t gGabeSector;
    extern SfHbSector *hbSectors __asm__("gTerrSector");
    extern int32_t gTerrSectorCount;
    extern int32_t hbHotboxCallback(SfHbNode *node, int32_t kind, int32_t arg) __asm__("HotboxCallback");
    extern void hbGetRotBoxes(void *model, uint32_t *count, uint32_t **boxes) __asm__("EGSDisplayGetSectorRotBoxList");
    SfHbNode node;
    SfHbSector *ts;
    uint32_t count;
    uint32_t *boxes;
    uint32_t i;
    int32_t sector;

    sector = gGabeSector;
    if (sector != 0) {
        node.gobj = NULL;
        node.type = 1;
        node.unk05 = 1;
        node.flags = 0;
        node.pooled = 0;
        node.callback = hbHotboxCallback;
        node.unk08 = 0;
        node.next = NULL;
        if (sector < gTerrSectorCount && sector >= 0) {
            ts = &hbSectors[sector];
        } else {
            ts = NULL;
        }
        hbGetRotBoxes(ts->model, &count, &boxes);
        for (i = 0; i < count; i++) {
            uint32_t *box = (uint32_t *)((uint8_t *)boxes + i * 72);

            node.gobj = box;
            if (*box & 0x10) {
                int32_t hot = (*box >> 9) & 1;

                node.unk08 = hot;
                if (hot) {
                    node.callback(&node, 4, 0);
                }
            }
        }
    }
    return 1;
}
#endif

/* 0x80025204: PlayerUseCAS (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). CAS action handler for the player's use button. Action 0x22 starts a use: a queued XA radio call (without the edge flag) clears the queue, drops the contact message, enters letterbox mode, disables the joystick and requests actions 0x23 and 0x5C; otherwise the use-info type picks the door, switch, pickup (sub_8008CDE4), console or terminal action, posting a use message to the target where needed. With nothing started and the sniper idle it falls back to the edge-grab (0x17) or idle (0x4F) action. Completion actions post the use message, take pickups (PickupObjectTake, sub_80090CDC) or simply finish. On completion for the joystick-controlled object it hands control to the used object's camera, teleporting through intermediate objects (16-bit id) and calling sub_80024FFC, or restores the normal camera (GameCameraSetModeSnapToWall). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void PlayerUseCAS(int16_t id, int32_t action)
{
    typedef struct SfUcCas { uint32_t flags; uint8_t unknown_04[4]; uint8_t active; } SfUcCas;
    typedef struct SfUcCharMove { uint8_t unknown_00[60]; int32_t stance; } SfUcCharMove;
    typedef struct SfUcMove { uint8_t unknown_00[404]; uint32_t edgeFlags; SfUcCharMove *charMove; } SfUcMove;
    typedef struct SfUcObj { uint8_t unknown_00[2]; int16_t id; int32_t ref; uint8_t unknown_08[4]; SfUcMove *move; SfUcCas *cas; uint8_t unknown_14[14]; uint8_t npcState; } SfUcObj;
    typedef struct SfUcInfo { int32_t model; uint8_t unknown_04[44]; int32_t refId; SfUcObj *runtime; uint8_t unknown_38[20]; } SfUcInfo;
    typedef struct SfUcModel { int16_t type; uint8_t unknown_02[18]; } SfUcModel;
    extern SfUcInfo *sfUcInfos __asm__("gameObjectsInfo");
    extern SfUcModel *sfUcModels __asm__("gameObjectsModelInfo");
    extern int16_t sfUcTarget __asm__("SfUseInfoTarget");
    extern int16_t sfUcTaser __asm__("particleTaserState");
    extern uint16_t sfUcUseInfo __asm__("mUseInfo");
    extern int32_t sfUcSniper __asm__("gSniperMode");
    extern int32_t sfUcJoyId __asm__("gCASJoystickGobjID");
    extern uint8_t SfData_801193F0[];
    extern void sfUcRequest(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern uint8_t sfUcXAQueued(void) __asm__("SysSoundIsXAQueued");
    extern void sfUcClearXA(void) __asm__("SysSoundClearQueuedInterrupt");
    extern void sfUcDropRadio(void) __asm__("LevelRemoveContactMeiXingMsgForRadio");
    extern void sfUcLetterBox(int32_t on) __asm__("GameSysSetLetterBoxMode");
    extern void sfUcJoyOff(void) __asm__("JoystickDeactivate");
    extern void sfUcPost(int32_t msg, int32_t kind, int32_t from, int32_t to, int32_t a, int32_t b, int32_t c, int32_t d) __asm__("SysPostMessage");
    extern uint8_t sub_8008CDE4(int32_t id);
    extern uint8_t sfUcTake(int32_t mode) __asm__("PickupObjectTake");
    extern void sub_80090CDC(int32_t action);
    extern uint8_t sfUcEdge(void *gobj, int32_t edge, uint8_t take) __asm__("sub_8008B164");
    extern void sfUcTeleport(int16_t id, int32_t mode) __asm__("ObjectTeleportPlayer");
    extern int32_t sfUcMatchRef(int32_t id, int32_t type) __asm__("ObjectInvisibleMatchToRefID");
    extern void sub_80024FFC(void *object, void *used, void *slot, int32_t camera);
    extern void sfUcDirOff(int32_t id, int32_t mode) __asm__("JoystickDirInputDeactivate");
    extern uint8_t sfUcCamMode(int32_t mode) __asm__("GameCameraCheckMode");
    extern void sfUcBehind(void) __asm__("GameCameraRequestGetBehind");
    extern int32_t sfUcFixed(int32_t enabled, int32_t object, void *position, void *extra, int32_t option) __asm__("GameCameraSetModeSnapToWall");
    uint8_t started = 0;
    SfUcObj *gobj = sfUcInfos[id].runtime;
    uint8_t done = 0;
    SfUcObj *used;
    int32_t camera;

    switch (action) {
    case 0x22:
        if (!(gobj->cas->flags & 0x200) && sfUcTaser == 0) {
            if (sfUcXAQueued() && !(gobj->move->edgeFlags & 0x100)) {
                sfUcClearXA();
                sfUcDropRadio();
                sfUcLetterBox(1);
                sfUcJoyOff();
                sfUcRequest(id, 0x23);
                sfUcRequest(id, 0x5C);
                started = 1;
            } else {
                switch (sfUcUseInfo) {
                case 0x14:
                    if (!(gobj->cas->flags & 0x100000) && gobj->cas->active != 2) {
                        sfUcRequest(id, 0x2F);
                        started = 1;
                        done = 1;
                    }
                    break;
                case 0x15:
                    if (!(gobj->cas->flags & 0x100000) && gobj->cas->active != 2) {
                        sfUcRequest(id, 0x32);
                        started = 1;
                        done = 1;
                    }
                    break;
                case 0x16:
                    if (sub_8008CDE4(sfUcTarget)) {
                        sfUcRequest(id, 0x24);
                        started = 1;
                        done = 1;
                    }
                    break;
                case 0x17:
                    if (sub_8008CDE4(sfUcTarget)) {
                        if ((gobj->cas->flags & 0x100000) || gobj->cas->active == 2) {
                            sfUcRequest(id, 0x24);
                        } else {
                            sfUcRequest(id, 0x41);
                        }
                        started = 1;
                        done = 1;
                    }
                    break;
                case 0x18:
                    if (!(gobj->cas->flags & 0x100000) && gobj->cas->active != 2) {
                        sfUcRequest(id, 0x30);
                        started = 1;
                        done = 1;
                    }
                    break;
                case 0x23:
                    sfUcRequest(id, 0x23);
                    if (sfUcTarget != -1) {
                        sfUcPost((uint8_t)sfUcUseInfo, 4, id, sfUcTarget, 0, 0, 0, 0);
                    }
                    started = 1;
                    break;
                case 0x24:
                    sfUcRequest(id, 0x40);
                    started = 1;
                    done = 1;
                    break;
                }
            }
        }
        if (!started && sfUcSniper != 2 && sfUcSniper != 3) {
            sfUcRequest(id, 0x23);
            if (sfUcTaser == 0) {
                if ((sfUcEdge(gobj, 5, 0) || sfUcEdge(gobj, 6, 0) || sfUcEdge(gobj, 7, 0)) && sfUcSniper == 0) {
                    sfUcRequest(id, 0x17);
                } else {
                    if (gobj->move->charMove->stance == 5) {
                        sfUcRequest(id, 5);
                    }
                    sfUcRequest(id, 0x4F);
                }
            }
        } else if (sfUcSniper != 0) {
            sfUcRequest(id, 0x23);
        }
        break;
    case 0x2F:
    case 0x32:
    case 0x40:
        done = 1;
        if (sfUcUseInfo != 0 && sfUcTarget != -1) {
            sfUcPost((uint8_t)sfUcUseInfo, 4, id, sfUcTarget, 0, 0, 0, 0);
        }
        sfUcRequest(id, 0x23);
        break;
    case 0x24:
    case 0x41:
        done = 1;
        if (sfUcTake(1)) {
            sub_80090CDC(action);
        }
        sfUcRequest(id, 0x23);
        break;
    case 0x31:
        done = 1;
        sfUcRequest(id, 0x23);
        break;
    case 0x23:
        done = 1;
        break;
    default:
        sfUcRequest(id, 0x23);
        break;
    }
    if (done && id >= 0 && id == sfUcJoyId) {
        if (action == 0x22 && sfUcTarget != -1) {
            used = sfUcInfos[sfUcTarget].runtime;
            camera = used->ref;
            if (camera != -1) {
                if (camera != 666 && sfUcModels[sfUcInfos[camera].model].type == 0x22) {
                    sfUcTeleport(camera, used->npcState != 9 ? -2 : -1);
                    camera = sfUcInfos[camera].refId;
                }
                if (camera != 666 && sfUcModels[sfUcInfos[camera].model].type == 0x77) {
                    sub_80024FFC(gobj, used, SfData_801193F0, camera);
                }
            } else if (used->npcState == 2) {
                sub_80024FFC(gobj, used, SfData_801193F0, sfUcMatchRef(used->id, 0x77));
            }
            sfUcDirOff(-1, 0);
        } else {
            sfUcDirOff(0, 0);
            if (sfUcCamMode(4)) {
                sfUcBehind();
            }
            sfUcFixed(0, 0, 0, SfData_801193F0, 1);
        }
    }
}
#endif

/* 0x80030684: SniperShoot (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Resolve one sniper-weapon shot at the stored hit point. Damages every queued window object, hands weapon 16 to ParticleGrenadeLauncher, and with a recorded hit fires the explosive (19) or gas (20) effect or resolves the hit: object hits pick near, far, doubled-head or negated damage from the weapon table bitfields by bone mask (0x7FFF-health targets take the negated near damage), call the hit callback and apply DamageGOBJ (action 0x59 above near damage); terrain hits register a bullet mark and terrain effect. Misses draw the tracer. Updates the signed hit/miss streak. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SniperShoot(void)
{
    typedef struct SfSsVec { int32_t x, y, z, pad; } SfSsVec;
    typedef struct SfSsTarget { uint8_t unknown_00[96]; int16_t fx; uint8_t unknown_62[2]; SfSsVec hitPos; uint8_t unknown_74[16]; SfSsVec hitNormal; } SfSsTarget;
    typedef struct SfSsMove { SfSsVec pos; } SfSsMove;
    typedef struct SfSsPlayer { uint8_t unknown_00[2]; int16_t id; uint8_t unknown_04[8]; SfSsMove *move; uint8_t unknown_10[4]; SfSsTarget *target; } SfSsPlayer;
    typedef struct SfSsFrame { uint8_t unknown_00[20]; int32_t t[3]; } SfSsFrame;
    typedef struct SfSsAnim { uint8_t unknown_00[12]; SfSsFrame *frame; } SfSsAnim;
    typedef struct SfSsHealth { uint8_t unknown_00[8]; int16_t health; } SfSsHealth;
    typedef struct SfSsObj { uint8_t unknown_00[2]; int16_t id; uint8_t unknown_04[4]; SfSsAnim *anim; void *move; uint8_t unknown_10[8]; SfSsHealth *healthInfo; uint8_t unknown_1C[6]; uint8_t npcState; } SfSsObj;
    typedef struct SfSsInfo { uint8_t unknown_00[36]; uint32_t flags; uint8_t unknown_28[12]; SfSsObj *runtime; uint8_t unknown_38[20]; } SfSsInfo;
    typedef struct SfSsHitObj { uint8_t unknown_00[20]; uint16_t id; } SfSsHitObj;
    typedef struct SfSsHit { uint8_t unknown_00[8]; int32_t kind; uint8_t unknown_0C[60]; SfSsHitObj *obj; uint8_t unknown_4C[4]; } SfSsHit;
    typedef struct SfSsDamage { uint32_t accuracy : 6; uint32_t nearDamage : 10; uint32_t farDamage : 10; uint32_t unknown_26 : 6; uint8_t unknown_04[28]; } SfSsDamage;
    extern SfSsPlayer *sfSsPlayer __asm__("gObjPlayer");
    extern int32_t sfSsWeapon __asm__("gCurrentWeapon");
    extern int32_t sfSsPlayerId __asm__("gPlayerOffset");
    extern SfSsInfo *sfSsInfos __asm__("gameObjectsInfo");
    extern SfSsVec sfSsHitPos __asm__("SfSniperData");
    extern SfSsVec sfSsHitNormal __asm__("SfSniperHitNormal");
    extern SfSsHit sfSsLastHit __asm__("SfSniperLastHit");
    extern uint32_t sfSsWindowCount __asm__("SfWord_80115EA4");
    extern SfSsObj *sfSsWindows[] __asm__("sWindowArray");
    extern SfSsDamage sfSsDamage[] __asm__("SfWord_8010C398");
    extern int32_t sfSsFx __asm__("SfWord_80116658");
    extern uint8_t sfSsNoHit __asm__("SfSniperNoHit");
    extern int32_t sfSsBones __asm__("gSniperBonesHit");
    extern int16_t sfSsBoxHit __asm__("gSniperGobjBoxHit");
    extern void (*sfSsHitCallback)(int16_t id, int32_t bones) __asm__("SfWord_80116B0C");
    extern int32_t sfSsStreak __asm__("SfWord_80116938");
    extern int16_t sfSsDefaultFx __asm__("SfHalf_80116A20");
    extern void sfSsDamageGobj(int16_t from, int16_t owner, int16_t id, int16_t damage, int16_t action) __asm__("DamageGOBJ");
    extern void sfSsGrenade(int32_t id, SfSsVec *at) __asm__("ParticleGrenadeLauncher");
    extern void sfSsTracer(void *gobj, SfSsVec *at, int32_t mode) __asm__("ParticleTracer");
    extern void sfSsExplode(int32_t id, void *at, uint8_t mode) __asm__("DamageExplosion");
    extern void sfSsGas(int32_t id, void *at, uint8_t mode) __asm__("sub_8006AE14");
    extern void sfSsHitWall(int32_t id, SfSsVec *at, SfSsVec *normal, int32_t color) __asm__("ParticleHitWall");
    extern void sfSsSound(int32_t kind, int32_t id, void *move, int32_t range) __asm__("NPCSoundGobj");
    extern void sfSsDistance(SfSsVec *a, SfSsVec *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern int16_t sfSsDeathAction(int32_t weapon) __asm__("WeaponGetDeathAction");
    extern int32_t sfSsBulletTexture(int32_t fx) __asm__("BulletTextureGet");
    extern void sfSsRegister(SfSsVec *at, SfSsVec *normal, SfSsVec *dir, int32_t texture, int32_t extra) __asm__("EGSDisplayRegisterDamage");
    extern void sfSsTerrain(int32_t id, SfSsVec *at, SfSsVec *normal, SfSsVec *dir, int32_t fx) __asm__("DamageTerrain");
    SfSsVec from;
    SfSsVec at;
    int32_t dist;
    int32_t weapon;
    int32_t damage = 0;
    uint32_t i;
    SfSsObj *rt;
    int32_t bones;

    from = sfSsPlayer->move->pos;
    weapon = sfSsWeapon;
    sfSsPlayer->target->hitPos = sfSsHitPos;
    sfSsPlayer->target->hitNormal = sfSsHitNormal;
    if (sfSsWindowCount != 0) {
        for (i = 0; i < sfSsWindowCount; i++) {
            sfSsDamageGobj(sfSsPlayerId, sfSsPlayerId, sfSsWindows[i]->id, sfSsDamage[weapon].nearDamage, 0x892);
        }
    }
    if (weapon == 16) {
        sfSsGrenade(sfSsPlayerId, &sfSsHitPos);
        return;
    }
    if (sfSsNoHit == 0) {
        if (weapon == 19) {
            sfSsExplode(sfSsPlayerId, &sfSsHitPos, 1);
            return;
        }
        if (weapon == 20) {
            sfSsGas(sfSsPlayerId, &sfSsHitPos, 1);
            return;
        }
        if (sfSsLastHit.kind == 1) {
            rt = sfSsInfos[(&sfSsLastHit != 0 && sfSsLastHit.kind == 1) ? (sfSsLastHit.obj->id & 0x3FF) : -1].runtime;
            if (rt->npcState == 2) {
                if (sfSsBones) {
                    if (rt->healthInfo->health != 0x7FFF) {
                        if (sfSsHitCallback != 0) {
                            sfSsHitCallback(rt->id, sfSsBones);
                        }
                        bones = sfSsBones;
                        if (bones & 1) {
                            damage = sfSsDamage[weapon].nearDamage * 32;
                        } else if (bones & 0x6000) {
                            damage = sfSsDamage[weapon].nearDamage;
                            if (rt->id == sfSsPlayerId || (sfSsInfos[rt->id].flags & 0x4000)) {
                                damage = -damage;
                            }
                        } else if (bones & 0x8000) {
                            damage = 0;
                            sfSsHitWall(sfSsPlayerId, &sfSsHitPos, &sfSsHitNormal, 0xC0FFFF);
                        } else {
                            damage = sfSsDamage[weapon].farDamage;
                        }
                    } else {
                        damage = -sfSsDamage[weapon].nearDamage;
                    }
                } else if (sfSsBoxHit >= 0) {
                    sfSsSound(1, sfSsPlayerId, sfSsInfos[sfSsBoxHit].runtime->move, 480);
                }
            } else {
                at.x = rt->anim->frame->t[0];
                at.y = rt->anim->frame->t[1];
                at.z = rt->anim->frame->t[2];
                at.y = -at.y;
                sfSsDistance(&from, &at, &dist);
                if (dist < 961) {
                    damage = sfSsDamage[weapon].nearDamage;
                } else {
                    damage = sfSsDamage[weapon].farDamage;
                }
            }
            if (damage == 0) {
                return;
            }
            if (sfSsDamage[weapon].nearDamage < damage) {
                sfSsDamageGobj(sfSsPlayerId, sfSsPlayerId, rt->id, 0x7FFF, 0x59);
            } else {
                sfSsDamageGobj(sfSsPlayerId, sfSsPlayerId, rt->id, damage, sfSsDeathAction(weapon));
            }
            if (rt->npcState != 2) {
                return;
            }
            sfSsStreak = sfSsStreak < 0 ? 1 : sfSsStreak + 1;
            return;
        } else {
            SfSsVec dir;
            int32_t fx;
            int32_t who;
            int32_t texture;

            dir.x = from.x - sfSsHitPos.x;
            dir.y = from.y - sfSsHitPos.y;
            dir.z = from.z - sfSsHitPos.z;
            if (sfSsFx == 0) {
                sfSsFx = sfSsDefaultFx;
            }
            fx = sfSsFx;
            who = sfSsPlayerId;
            sfSsPlayer->target->fx = fx;
            texture = sfSsBulletTexture(fx);
            if (texture != 0) {
                sfSsRegister(&sfSsHitPos, &sfSsHitNormal, &dir, texture, 0);
            }
            sfSsTerrain(who, &sfSsHitPos, &sfSsHitNormal, &dir, fx);
            sfSsStreak = sfSsStreak > 0 ? -1 : sfSsStreak - 1;
            return;
        }
    } else {
        sfSsPlayer->target->fx = 25;
        sfSsTracer(sfSsPlayer, &sfSsHitPos, 0);
    }
    sfSsStreak = sfSsStreak > 0 ? -1 : sfSsStreak - 1;
}
#endif

/* 0x8008582C: TextAddString (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Add one string to text window `window` (0-6): fetch the window's pen offsets, build the string through sub_8008507C, append its record to the window's string list and, for centred (flag 4) or right-aligned (flag 8) windows, shift it by half or all of the window width before refreshing it. Returns the string handle, or 0xFFFF on failure. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint16_t TextAddString(uint8_t window, char *text, int32_t ticks, void *glyphs)
{
    typedef struct SfTaWindow { uint32_t flags; uint8_t rgb[4]; int16_t x, y, w, h; void *strings; } SfTaWindow;
    typedef struct SfTaString { void *chars; uint32_t start, end; uint16_t length; uint16_t xOffset; uint8_t rgb[3]; uint8_t lineHeight; uint8_t flags; uint8_t serial; uint16_t speed; struct SfTaString *next; } SfTaString;
    extern SfTaWindow sfTaWindows[7] __asm__("SfTextWindows");
    extern void sfTaOffsets(SfTaWindow *w, int16_t *x, int16_t *y) __asm__("iTextGetWindowOffsets");
    extern uint16_t sfTaBuild(SfTaWindow *w, char *text, int32_t ticks, void *glyphs, int16_t *x, int16_t *y) __asm__("sub_8008507C");
    extern SfTaString *sfTaLookup(uint16_t id) __asm__("SfTextLookupStringHandle");
    extern void sfTaAppend(void *list, void *after, void *node) __asm__("EGSListAddToEnd");
    extern void sfTaRefresh(SfTaString *s) __asm__("sub_800835C8");
    extern void sfTaCommit(void) __asm__("sub_800834D8");
    SfTaWindow *w;
    SfTaString *s;
    int16_t x;
    int16_t y;
    uint16_t id;

    if (window >= 7) {
        w = 0;
    } else {
        w = &sfTaWindows[window];
    }
    if (w == 0) {
        return 0xFFFF;
    }
    sfTaOffsets(w, &x, &y);
    id = sfTaBuild(w, text, ticks, glyphs, &x, &y);
    if (id != 0xFFFF) {
        s = sfTaLookup(id);
        s->next = 0;
        sfTaAppend(&w->strings, 0, s);
        if (w->flags & 4) {
            s->flags |= 8;
            s->xOffset += w->w / 2;
            sfTaRefresh(s);
        } else if (w->flags & 8) {
            s->flags |= 0x40;
            s->xOffset += w->w;
            sfTaRefresh(s);
        }
        sfTaCommit();
    }
    return id;
}
#endif

/* 0x800859A0: TextAddStringMulti (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Add `count` strings to text window `window` as one linked block: each string is built at the running pen position with the glyph buffer advanced by the previous string's length; later strings chain onto the first and grow its line height. A failed build removes the strings already added and fills `ids` with 0xFFFF. Centred windows re-centre every line against the block's right edge; right-aligned windows shift the block to the window edge. Returns the first handle, or 0xFFFF. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint16_t TextAddStringMulti(uint8_t window, int32_t count, char **texts, int32_t ticks, void *glyphs, uint16_t *ids)
{
    typedef struct SfTmGlyph { uint32_t attribute; int16_t x, y; uint16_t w, h; uint8_t unknown_0C[32]; } SfTmGlyph;
    typedef struct SfTmWindow { uint32_t flags; uint8_t rgb[4]; int16_t x, y, w, h; void *strings; } SfTmWindow;
    typedef struct SfTmString { SfTmGlyph *chars; uint32_t start, end; uint16_t length; uint16_t xOffset; uint8_t rgb[3]; uint8_t lineHeight; uint8_t flags; uint8_t serial; uint16_t speed; struct SfTmString *next; } SfTmString;
    extern SfTmWindow sfTmWindows[7] __asm__("SfTextWindows");
    extern void sfTmOffsets(SfTmWindow *w, int16_t *x, int16_t *y) __asm__("iTextGetWindowOffsets");
    extern uint16_t sfTmBuild(SfTmWindow *w, char *text, int32_t ticks, SfTmGlyph *glyphs, int16_t *x, int16_t *y) __asm__("sub_8008507C");
    extern SfTmString *sfTmLookup(uint16_t id) __asm__("SfTextLookupStringHandle");
    extern void sfTmAppend(void *list, void *after, void *node) __asm__("EGSListAddToEnd");
    extern void sfTmRefresh(SfTmString *s) __asm__("sub_800835C8");
    extern void sfTmRemove(SfTmString *s) __asm__("sub_80086050");
    SfTmWindow *w;
    SfTmString *s;
    SfTmString *t;
    SfTmGlyph *last_glyph;
    int16_t x;
    int16_t y;
    uint16_t id;
    uint16_t first;
    uint16_t last;
    int32_t i;
    int32_t shift;
    int32_t edge;
    int32_t right;
    char *text;

    last = 0xFFFF;
    first = 0xFFFF;
    if (window >= 7) {
        w = 0;
    } else {
        w = &sfTmWindows[window];
    }
    if (w == 0) {
        return 0xFFFF;
    }
    sfTmOffsets(w, &x, &y);
    for (i = 0; i < count; i++) {
        text = texts[i];
        id = sfTmBuild(w, text, ticks, glyphs, &x, &y);
        if (id == 0xFFFF) {
            while (i-- > 0) {
                sfTmRemove(sfTmLookup(ids[i]));
            }
            for (i = 0; i < count; i++) {
                ids[i] = 0xFFFF;
            }
            return 0xFFFF;
        }
        s = sfTmLookup(id);
        if (last != 0xFFFF) {
            sfTmLookup(last)->next = s;
            sfTmLookup(first)->lineHeight += s->lineHeight - 1;
        } else {
            sfTmAppend(&w->strings, 0, s);
            first = id;
        }
        if (ids != 0) {
            ids[i] = id;
        }
        last = id;
        glyphs = (SfTmGlyph *)glyphs + s->length;
    }
    if (w->flags & 4) {
        right = w->x + w->w;
        t = sfTmLookup(last);
        last_glyph = &t->chars[t->length - 1];
        shift = last_glyph->x + last_glyph->w;
        right -= shift;
        shift = right / 2;
        for (t = sfTmLookup(first); t != 0; t = t->next) {
            last_glyph = &t->chars[t->length - 1];
            t->xOffset = ((int16_t)t->xOffset + last_glyph->x + last_glyph->w) / 2 + shift;
            t->flags |= 8;
            sfTmRefresh(t);
        }
    }
    if (w->flags & 8) {
        s = sfTmLookup(first);
        edge = w->x + w->w;
        edge -= (int16_t)sfTmLookup(last)->xOffset;
        for (; s != 0; s = s->next) {
            s->xOffset += edge;
            s->flags |= 0x40;
            sfTmRefresh(s);
        }
    }
    return first;
}
#endif

/* 0x8008507C: iTextAddStringCommon (demo SIPHON.MAP name at Textstrlen+0x58, the same offset as in US retail; not in the prototype MAP, whose counterpart 0x80083F1C is unnamed). Common string builder behind TextAddString, TextAddStringMulti and TextAddPersistentString. Rejects zero-sized windows and in-use caller glyph sets, claims the next free string record (40 slots, wrapping) and a run of glyph slots (120, scanning back for live nodes and retrying once from 0), stamps start/end ticks, then lays out each character: spaces, tabs (25-pixel stops), carriage returns and newlines move the pen, `%` escapes go through sub_8008798C, other characters through sub_800876F0 with per-word wrapping against the window width and a height check that drops the string. Records length, line count, checksum-based flags and returns the record index, or 0xFFFF. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint16_t iTextAddStringCommon(void *w, char *text, int32_t ticks, void *sprites, int16_t *x, int16_t *y)
{
    typedef struct SfTbGlyph {
        uint32_t attribute; int16_t x, y; uint16_t w, h; uint16_t tpage; uint8_t u, v; int16_t cx, cy;
        uint8_t r, g, b, pad; uint8_t unknown_18[16]; void *node;
    } SfTbGlyph;
    typedef struct SfTbString { SfTbGlyph *chars; uint32_t start, end; uint16_t length; uint16_t xOffset; uint8_t r, g, b; uint8_t lineHeight; uint8_t flags; uint8_t serial; uint16_t speed; struct SfTbString *next; } SfTbString;
    typedef struct SfTbWindow { uint32_t flags; uint8_t r, g, b; int8_t yAdjust; int16_t x, y, w, h; void *strings; } SfTbWindow;
    extern uint16_t sfTbStringIndex __asm__("SfHalf_801160D4");
    extern int32_t sfTbGlyphIndex __asm__("SfWord_801160D0");
    extern SfTbString sfTbStrings[40] __asm__("sf_text_string_records");
    extern SfTbGlyph sfTbGlyphs[120] __asm__("SfTextSprites");
    extern uint32_t sfTbLastTick __asm__("SfWord_80116828");
    extern uint32_t sfTbTick __asm__("gSystemTick");
    extern uint8_t *sfTbCamera __asm__("gTextCamera");
    extern int32_t sfTbStrlen(char *text) __asm__("Textstrlen");
    extern void *sfTbListAdd(void *list, void *data) __asm__("EGSListAdd");
    extern int32_t sfTbEscape(char *text, SfTbGlyph *glyph) __asm__("sub_8008798C");
    extern uint8_t sfTbGlyph(uint8_t c, SfTbGlyph *glyph, uint8_t mini) __asm__("sub_800876F0");
    extern void sfTbDelete(SfTbString *s) __asm__("iTextDeleteString");
    SfTbString *s;
    SfTbGlyph *ch;
    SfTbGlyph *wordStart;
    SfTbGlyph *p;
    int32_t len;
    int32_t i;
    int32_t lines;
    int32_t startX;
    int32_t sum;
    int32_t dx;
    int32_t rows;
    int32_t dy;
    uint32_t tick;
    uint32_t end;
    int32_t late;
    int32_t n;
    int32_t old;
    int32_t next;
    int32_t total;
    int32_t wrapped;
    uint8_t code;

    wordStart = 0;
    sum = 0;
    startX = *x;
    lines = 1;
    if ((w != 0 && (((SfTbWindow *)w)->w == 0 || ((SfTbWindow *)w)->h == 0)) || (sprites != 0 && ((SfTbGlyph *)sprites)->node != 0)) {
        return 0xFFFF;
    }
    n = sfTbStringIndex;
    s = &sfTbStrings[n];
    while (s->flags & 1) {
        if (++sfTbStringIndex >= 40) {
            sfTbStringIndex = 0;
        }
        if (n == sfTbStringIndex) {
            return 0xFFFF;
        }
        s = &sfTbStrings[sfTbStringIndex];
    }
    len = sfTbStrlen(text);
    wrapped = 0;
    n = sfTbGlyphIndex;
    s->chars = sprites;
    if (sprites == 0) {
        old = n;
        do {
            if (len + n >= 120) {
                if (wrapped) {
                    return 0xFFFF;
                }
                wrapped = 1;
                n = 0;
            }
            s->chars = &sfTbGlyphs[n];
            for (i = len - 1; i >= 0; i--) {
                if (s->chars[i].node != 0) {
                    next = n + i + 1;
                    total = next + len;
                    if ((n < old && next >= old) || (total >= 120 && old < len)) {
                        return 0xFFFF;
                    }
                    n = next;
                    s->chars = 0;
                    break;
                }
            }
        } while (s->chars == 0);
    }
    sfTbGlyphIndex = n;
    if (w != 0) {
        ((SfTbWindow *)w)->flags |= 3;
    }
    late = sfTbLastTick != sfTbTick;
    tick = sfTbTick;
    s->start = tick + late;
    end = tick + ticks;
    {
        int16_t xOffset = *x;

        s->end = end;
        s->xOffset = xOffset;
    }
    if (end < tick) {
        s->end = -1;
    }
    ch = s->chars;
    n = 0;
    for (; *text != 0; text++) {
        code = *text;
        sum += code;
        switch (code) {
        case ' ':
            wordStart = 0;
            *x += 4;
            break;
        case '\r':
            break;
        case '\t':
            if (w != 0) {
                *x = ((SfTbWindow *)w)->x + ((*x - ((SfTbWindow *)w)->x) / 25 + 1) * 25;
            } else {
                *x = ((SfTbGlyph *)sprites)->x + ((*x - ((SfTbGlyph *)sprites)->x) / 25 + 1) * 25;
            }
            wordStart = 0;
            break;
        case '\n':
            *x = startX;
            *y += (w != 0 && (((SfTbWindow *)w)->flags & 0x10)) ? 6 : 8;
            wordStart = 0;
            lines++;
            break;
        default:
            if (w != 0 && ((SfTbWindow *)w)->y + ((SfTbWindow *)w)->h < *y) {
                s->length = n;
                sfTbDelete(s);
                return 0xFFFF;
            }
            if (w == 0 || *x < ((SfTbWindow *)w)->x + ((SfTbWindow *)w)->w) {
                if (wordStart == 0) {
                    wordStart = ch;
                }
                ch->x = *x;
                ch->y = *y;
                ch->b = 0;
                ch->g = 0;
                ch->r = 0;
                ch->tpage = 13;
                if (ch->node == 0) {
                    ch->node = sfTbListAdd(sfTbCamera + 144, ch);
                }
                if (*text == '%') {
                    text++;
                    *x += sfTbEscape(text, ch);
                    if (*text == 'r' || *text == 'l' || *text == 's') {
                        text++;
                    }
                } else {
                    *x += sfTbGlyph(*text, ch, w != 0 && (((SfTbWindow *)w)->flags & 0x10));
                }
                ch++;
                n++;
            } else {
                if (wordStart != 0) {
                    dx = wordStart->x - startX;
                    for (p = wordStart; p != ch; p++) {
                        p->x -= dx;
                        p->y += (w != 0 && (((SfTbWindow *)w)->flags & 0x10)) ? 6 : 8;
                    }
                    wordStart = 0;
                    *x -= dx;
                } else {
                    *x = startX;
                }
                *y += (w != 0 && (((SfTbWindow *)w)->flags & 0x10)) ? 6 : 8;
                lines++;
                text--;
            }
            break;
        }
    }
    s->length = n;
    sum &= 0xFF;
    s->lineHeight = lines;
    s->serial = sum;
    if (s->length != 0) {
        dy = s->chars[n - 1].y - s->chars[0].y;
        if (w != 0 && (((SfTbWindow *)w)->flags & 0x10)) {
            rows = dy / 6;
        } else {
            rows = dy / 8;
        }
        if (rows < 15) {
            s->speed = (rows + 1) << 12;
        } else {
            s->speed = 0xFFFF;
        }
    } else {
        s->speed = 0x1000;
    }
    s->r = ((SfTbWindow *)w)->r;
    s->g = ((SfTbWindow *)w)->g;
    s->b = ((SfTbWindow *)w)->b;
    if (w != 0 && (((SfTbWindow *)w)->flags & 0x10)) {
        s->flags |= 0x80;
    }
    if (sprites == 0) {
        sfTbGlyphIndex += n;
    }
    s->flags |= 1;
    return sfTbStringIndex | (sum << 8);
}
#endif

/* 0x800489F8: MovementAddGobj (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Adds a game object to the movement list headed by SfMovementInitWord: rejects a null object or one without a movement block (+12), starts the list when it is empty, otherwise returns 0 if the object is already linked (walking the next pointers at movement block +420) and pushes it on the head. Returns 1 when added. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t MovementAddGobj(uint8_t *gobj)
{
    extern uint8_t *SfMovementInitWord;
    uint8_t *walk;
    uint8_t *old;
    uint8_t *move;
    if (gobj == 0 || *(uint8_t **)(gobj + 12) == 0)
        return 0;
    if (SfMovementInitWord == 0) {
        SfMovementInitWord = gobj;
    } else {
        for (walk = SfMovementInitWord; walk != 0; walk = *(uint8_t **)(*(uint8_t **)(walk + 12) + 420)) {
            if (walk == gobj)
                return 0;
        }
        move = *(uint8_t **)(gobj + 12);
        old = SfMovementInitWord;
        SfMovementInitWord = gobj;
        *(uint8_t **)(move + 420) = old;
    }
    return 1;
}
#endif

/* 0x80032A1C: TargetAcquireCAS (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). CAS sequence callback for auto-target acquisition. Message 2: if a re-acquire is pending, reacquires (TargetAcquire mode 1) and clears the request; otherwise releases the target (mode 0) and, if targeting was active, extends or removes the showing status text depending on whether the target id is negative, or posts the no-target status message when it is not showing and no target is held. Message 3: clears the none-pending flag, defers to a pending re-acquire if targeting is already active, requests CAS action 13 in sniper mode, then enables targeting and clears the target id. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void TargetAcquireCAS(int16_t id, int32_t message)
{
    extern uint8_t SfTargetAcquireNonePending;
    extern uint8_t SfByte_80115EAD;
    extern uint16_t SfHalf_80115EAA;
    extern uint8_t SfByte_80116B7C;
    extern uint32_t gSniperMode;
    extern char *D_80116314[2];
    extern void TargetAcquire(void *gobj, int32_t mode);
    extern int32_t TextIsStringShowing(uint16_t id);
    extern uint32_t sub_80086540(uint16_t marker, int32_t ticks);
    extern void TextRemoveString(int32_t id);
    extern uint16_t TextStatusMessage(char *text, int32_t mode);
    extern void CASRequestAction(int32_t id, int32_t action);
    struct SfAcqTarget { int16_t id; };
    struct SfAcqGobj { uint8_t pad[20]; struct SfAcqTarget *target; } *gobj;
    uint8_t wasTargeting;

    gobj = *(struct SfAcqGobj **)((uint8_t *)&gameObjectsInfo[id] + 52);
    if (message == 2) {
        if (SfByte_80115EAD) {
            SfByte_80116B7C = 1;
            TargetAcquire(gobj, 1);
            SfByte_80115EAD = 0;
            return;
        }
        wasTargeting = SfByte_80116B7C;
        TargetAcquire(gobj, 0);
        if (wasTargeting) {
            if (TextIsStringShowing(SfHalf_80115EAA)) {
                if (gobj->target->id < 0)
                    sub_80086540(SfHalf_80115EAA, 40);
                else
                    TextRemoveString(SfHalf_80115EAA);
            } else if (gobj->target->id < 0) {
                SfHalf_80115EAA = TextStatusMessage(D_80116314[0], 0);
            }
        }
    } else if (message == 3) {
        SfTargetAcquireNonePending = 0;
        if (SfByte_80116B7C) {
            SfByte_80115EAD = 1;
            return;
        }
        if (gSniperMode)
            CASRequestAction(id, 13);
        SfByte_80116B7C = 1;
        gobj->target->id = -1;
    }
}
#endif

/* 0x80034A58: GameSysJoystickInit (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Initialises the joystick controller block at 0x8010BB3C: enables flight controls on first use, marks it initialised, clears D_80115EB4, runs the six joystick sub-initialisers, selects joystick mode 0, points the button table at mJoyBtnInfo, builds the button-index map from gJoyMap, and resets the movement state, stick records, direction tables (D_8010BF48, D_8010BFB8) and deactivation flags. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void GameSysJoystickInit(void)
{
typedef struct SfJoyStickView {
    int32_t a;
    int32_t b;
    int32_t c;
    uint8_t rest[48];
} SfJoyStickView;

typedef struct SfJoyMoveView {
    uint8_t walk;
    uint8_t b1;
    uint8_t b2;
    uint8_t pad03;
    int32_t w4;
    int32_t button[9];
    uint8_t pad2C[0x48 - 0x2C];
    int32_t w48;
    void *dirs;
    uint8_t pad50[0x7C - 0x50];
    SfJoyStickView sticks[3];
    uint8_t pad130[0x140 - 0x130];
    void *dirDefaults;
    int32_t w144;
    int32_t w148;
    int32_t w14C;
    int32_t w150;
    int32_t w154;
    int32_t w158;
    uint8_t b15C;
    uint8_t pad15D[3];
    int32_t w160;
    int32_t w164;
    int32_t w168;
} SfJoyMoveView;

typedef struct SfJoyControllerView {
    uint8_t initialized;
    uint8_t pad01[3];
    int32_t mode;
    int32_t prevMode;
    void *btns;
    uint8_t deactivated;
    uint8_t menuDeactivated;
    int16_t h12;
    SfJoyMoveView move;
} SfJoyControllerView;

    extern SfJoyControllerView SfJoyController_8010BB3C;
    extern uint8_t SfJoystickFlightControls;
    extern int32_t D_80115EB4;
    extern int32_t gJoyMap[9];
    extern int32_t D_8010BF48[];
    extern int32_t D_8010BFB8[];
    extern void sub_8003477C(void);
    extern void sub_80034810(void);
    extern void sub_80034870(void);
    extern void sub_800348D0(void);
    extern void sub_80034964(void);
    extern void sub_800349F8(void);
    extern int32_t GameSysJoystickSetMode(int32_t mode);
    SfJoyControllerView *ctl = &SfJoyController_8010BB3C;
    SfJoyMoveView *move;
    SfJoyStickView *st;
    int32_t *btn;
    int32_t i;

    if (ctl->initialized == 0) {
        SfJoystickFlightControls = 1;
    }
    ctl->initialized = 1;
    D_80115EB4 = -1;
    sub_8003477C();
    sub_80034810();
    sub_80034870();
    sub_800348D0();
    sub_80034964();
    sub_800349F8();
    GameSysJoystickSetMode(0);
    SfJoyController_8010BB3C.btns = mJoyBtnInfo;
    for (i = 0, btn = ctl->move.button; i < 9; i++) {
        btn[gJoyMap[i]] = i;
    }
    move = &SfJoyController_8010BB3C.move;
    move->walk = 0;
    SfJoyController_8010BB3C.move.w48 = 4055;
    SfJoyController_8010BB3C.move.b1 = 0;
    SfJoyController_8010BB3C.move.b2 = 0;
    SfJoyController_8010BB3C.move.w4 = 0;
    SfJoyController_8010BB3C.move.dirs = D_8010BF48;
    st = move->sticks;
    for (i = 0; i < 4; i++) {
        st[i].a = 0;
        st[i].b = 0;
        st[i].c = 0;
    }
    SfJoyController_8010BB3C.move.dirDefaults = D_8010BFB8;
    SfJoyController_8010BB3C.move.w144 = 0;
    SfJoyController_8010BB3C.move.w148 = 0;
    SfJoyController_8010BB3C.move.w14C = 0;
    SfJoyController_8010BB3C.move.w150 = 0;
    SfJoyController_8010BB3C.move.w154 = 0;
    SfJoyController_8010BB3C.move.w158 = 0;
    SfJoyController_8010BB3C.move.b15C = 0;
    SfJoyController_8010BB3C.deactivated = 0;
    SfJoyController_8010BB3C.menuDeactivated = 0;
    SfJoyController_8010BB3C.move.w160 = 0;
    SfJoyController_8010BB3C.move.w164 = 0;
    SfJoyController_8010BB3C.move.w168 = 0;
    SfJoyController_8010BB3C.h12 = 0;
}
#endif

/* 0x8006A330: sub_8006A330 (authored name; retail-only helper with no counterpart in either MAP). Retail-only kill helper used by DamageKillAllPeople and other kill paths: stores the damage kind in the object's health block, clears its +4 halfword, records the attacker id, sums the two health halfwords into +12 and requests CAS action 14 through DamageGobjCAS. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void sub_8006A330(void *object, void *by, int16_t kind)
{
    typedef struct SfDkHealth { uint8_t pad00[4]; int16_t h04; uint16_t h06; uint16_t h08; uint16_t h0A; uint16_t h0C; int16_t kind; } SfDkHealth;
    typedef struct SfDkObj { uint8_t pad00[2]; int16_t id; uint8_t pad04[20]; SfDkHealth *health; } SfDkObj;
    extern void sfDkCas(int32_t id, int32_t action) __asm__("DamageGobjCAS");
    SfDkObj *obj = object;

    obj->health->kind = kind;
    obj->health->h04 = -1;
    obj->health->h0A = ((SfDkObj *)by)->id;
    obj->health->h0C = obj->health->h06 + obj->health->h08;
    sfDkCas(obj->id, 14);
}
#endif

/* 0x8006A398: DamageKillAllPeople (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Kills every active object in the level: for each game-object runtime in state 1 or 2, destroys it immediately when it is a state-2 object whose NPC byte +77 is -1, otherwise kills it through sub_8006A330 with the attacker runtime and damage kind; then sets NPCEndActivationFlag. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void DamageKillAllPeople(int32_t by, int16_t kind)
{
    typedef struct SfDkNpc { uint8_t pad00[77]; int8_t b4D; } SfDkNpc;
    typedef struct SfDkObj { uint8_t pad00[28]; SfDkNpc *npc; uint8_t pad20[2]; uint8_t state; } SfDkObj;
    typedef struct SfDkInfo { uint8_t pad00[52]; SfDkObj *runtime; uint8_t pad38[20]; } SfDkInfo;
    extern SfDkInfo *sfDkInfos __asm__("gameObjectsInfo");
    extern int32_t sfDkCount __asm__("gLevelGameObjCount");
    extern uint8_t sfDkEnd __asm__("NPCEndActivationFlag");
    extern uint32_t DamageDestroyImmediately(int32_t reason, int32_t index);
    extern void sub_8006A330(void *object, void *by, int16_t kind);
    SfDkObj *obj;
    int32_t i;

    for (i = 0; i < sfDkCount; i++) {
        obj = sfDkInfos[i].runtime;
        if (obj != 0 && (obj->state == 1 || obj->state == 2)) {
            if (obj->state == 2 && obj->npc->b4D == -1) {
                DamageDestroyImmediately(by, i);
            } else {
                sub_8006A330(obj, sfDkInfos[by].runtime, kind);
            }
        }
    }
    sfDkEnd = 1;
}
#endif

/* 0x8003E6E0: sub_8003E6E0 (authored name; counterpart unnamed in both MAPs). Builds the target-cursor line polygons once (returns 0 if already built): adds the 36 (large) or 30 (small) line primitives to the camera display list, colours the four line groups green (0x40FF40, 0x1EC01E, 0x19A019, 0x148014) through sub_80040FDC and records the cursor size (1 or 2) in the halfword at 0x801169EE. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t sub_8003E6E0(uint8_t big)
{
    typedef struct SfTcAddLine { uint32_t tag; uint32_t rest[5]; } SfTcAddLine;
    extern SfTcAddLine sfTcAddLines[36] __asm__("SfTargetCursorPolys");
    extern void **sfTcAddCamera __asm__("gCamera");
    extern int16_t SfHalf_801169EE;
    extern uint8_t *sub_80040FDC(uint8_t *lines, int32_t count, uint32_t color, int32_t semi);
    void *cam = *sfTcAddCamera;
    SfTcAddLine *line;
    int32_t i;

    if (sfTcAddLines[0].tag != 0) {
        return 0;
    }
    if (big) {
        for (i = 0, line = sfTcAddLines; i < 36; i++, line++) {
            if (line->tag == 0) {
                EGSDisplayAddPoly(cam, (uint32_t *)line);
            }
        }
        sub_80040FDC((uint8_t *)&sfTcAddLines[0], 12, 0x40FF40, 0);
        sub_80040FDC((uint8_t *)&sfTcAddLines[12], 8, 0x1EC01E, 0);
        sub_80040FDC((uint8_t *)&sfTcAddLines[20], 8, 0x19A019, 0);
        sub_80040FDC((uint8_t *)&sfTcAddLines[28], 8, 0x148014, 0);
        SfHalf_801169EE = 1;
    } else {
        for (i = 0, line = sfTcAddLines; i < 30; i++, line++) {
            if (line->tag == 0) {
                EGSDisplayAddPoly(cam, (uint32_t *)line);
            }
        }
        sub_80040FDC((uint8_t *)&sfTcAddLines[0], 12, 0x40FF40, 0);
        sub_80040FDC((uint8_t *)&sfTcAddLines[12], 6, 0x1EC01E, 0);
        sub_80040FDC((uint8_t *)&sfTcAddLines[18], 6, 0x19A019, 0);
        sub_80040FDC((uint8_t *)&sfTcAddLines[24], 6, 0x148014, 0);
        SfHalf_801169EE = 2;
    }
    return 1;
}
#endif

/* 0x8008C6A4: sub_8008C6A4 (authored name; unnamed static between PickupRemoveUseMsg and UseMsgUpdate4FlashlightChange). Posts message 18/5 for each pending pickup id in the two-entry table at 0x80116830, stopping at the first -1. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void sub_8008C6A4(void)
{
    extern int16_t sfPkPostIds[2] __asm__("SfData_80116830");
    int32_t i;

    for (i = 0; i < 2; i++) {
        if (sfPkPostIds[i] == -1) {
            break;
        }
        SysPostMessage(18, 5, sfPkPostIds[i], sfPkPostIds[i], 0, 0, 0, 0);
    }
}
#endif

/* 0x8008C720: UseMsgUpdate4FlashlightChange (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Refreshes the use messages after a flashlight change: for each use-message record (textId, objId, msgId) whose object model type is a flashlight-dependent pickup (79, 87, 120-124; object 666 is treated as type 666), removes its text string when present and re-issues the message through sub_8008C10C. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void UseMsgUpdate4FlashlightChange(void)
{
    typedef struct SfUmUse { uint16_t textId; int16_t objId; int16_t msgId; } SfUmUse;
    typedef struct SfUmInfo { int32_t model; uint8_t pad04[72]; } SfUmInfo;
    typedef struct SfUmModel { int16_t type; uint8_t pad02[18]; } SfUmModel;
    extern SfUmUse sfUmUses[] __asm__("SfHalf_80121758");
    extern int32_t sfUmCount __asm__("SfWord_8011683C");
    extern SfUmInfo *sfUmInfos __asm__("gameObjectsInfo");
    extern SfUmModel *sfUmModels __asm__("gameObjectsModelInfo");
    extern void sfUmRemove(uint16_t id) __asm__("TextRemoveString");
    extern void sub_8008C10C(int32_t objId, int32_t msgId, int32_t index);
    int32_t i;
    int32_t type;

    for (i = 0; i < sfUmCount; i++) {
        if (sfUmUses[i].objId != 666) {
            type = sfUmModels[sfUmInfos[sfUmUses[i].objId].model].type;
        } else {
            type = 666;
        }
        if (type == 79 || type == 120 || type == 87 || type == 121 || type == 122 || type == 123 || type == 124) {
            if (sfUmUses[i].textId != 0xFFFF) {
                sfUmRemove(sfUmUses[i].textId);
            }
            sub_8008C10C(sfUmUses[i].objId, sfUmUses[i].msgId, i);
        }
    }
}
#endif

/* 0x8006C440: iSndXACB (prototype SIPHON.MAP name; static, so absent from the demo SIPHON.MAP). XA playback tick callback. While the current XA request is active (-1): when playback has finished, posts the completion message, unprepares XA, resumes the terrain stream and clears the request; while still playing, refreshes the XA volume and pan for the source object and re-arms itself every tick. A pending request (-2) is started through SysPlayXA. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void iSndXACB(void)
{
    typedef struct SfXaRequest {
        int32_t state;
        int16_t msg;
        int16_t id;
        int16_t track;
    } SfXaRequest;
    typedef struct SfXqObj {
        uint8_t pad[52];
        void *runtime;
        uint8_t pad2[20];
    } SfXqObj;
    extern SfXaRequest SfXaRequest_80128DA0;
    extern SfXqObj *sfXqObjs __asm__("gameObjectsInfo");
    extern int32_t SfWord_801167F8;
    extern void UnprepareXA(void);
    extern void UnpauseTerrainStream(void);
    extern void iSndCalcVolPan(int32_t type, int32_t song, void *source, void *position, int16_t *vol, int16_t *pan);
    extern void sub_800C1234(int32_t handle, int32_t track, int32_t vol, int32_t pan);
    extern void SysPlayXA(int32_t track, void *source, int32_t queue);
    SfXaRequest *req = &SfXaRequest_80128DA0;
    void *src;
    int16_t vol;
    int16_t pan;

    if (req->state == -1) {
        if (!PlayingXA()) {
            if (SfXaRequest_80128DA0.msg != -1 && SfXaRequest_80128DA0.id != -1) {
                SysPostMessage((uint8_t)SfXaRequest_80128DA0.msg, 4, 0xFFFF, SfXaRequest_80128DA0.id, 0, 0, 0, 0);
            }
            UnprepareXA();
            UnpauseTerrainStream();
            req->msg = -1;
            req->id = -1;
            req->track = -1;
        } else {
            if (SfXaRequest_80128DA0.id != -1 && SfXaRequest_80128DA0.track != -1) {
                iSndCalcVolPan(4, -1, sfXqObjs[SfXaRequest_80128DA0.id].runtime, 0, &vol, &pan);
                sub_800C1234(SfWord_801167F8, SfXaRequest_80128DA0.track, vol, pan);
            }
            req->state = -1;
            EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)iSndXACB, 1, 0xE0C00000);
        }
    } else if (req->state == -2) {
        src = 0;
        if (SfXaRequest_80128DA0.id != -1) {
            src = sfXqObjs[SfXaRequest_80128DA0.id].runtime;
        }
        SysPlayXA(SfXaRequest_80128DA0.track, src, 1);
    }
}
#endif

/* 0x8006C620: SysPlayXA (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Starts an XA track for an optional source object. When the stream is locked, or XA is already playing and queueing is allowed, plays it directly with the computed volume and pan (marking the player as the source when appropriate), records the current request and promotes a waiting queued request (-4); otherwise, if queueing is allowed, records a pending request (-2). Schedules iSndXACB after 5 ticks. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SysPlayXA(int32_t track, void *source, int32_t queue)
{
    typedef struct SfXaRequest {
        int32_t state;
        int16_t msg;
        int16_t id;
        int16_t track;
    } SfXaRequest;
    typedef struct SfXaSource {
        int16_t kind;
        int16_t id;
    } SfXaSource;
    extern SfXaRequest SfXaRequest_80128DA0;
    extern int32_t gPlayerOffset;
    extern int32_t SfWord_801167F8;
    extern int16_t SfQueuedXaFieldB0;
    extern int16_t SfQueuedXaFieldB2;
    extern int16_t SfQueuedXaFieldB4;
    extern int32_t sfXaQueueState[] __asm__("sf_engine_xa_queue_word");
    extern uint8_t sfStreamLock(void) __asm__("StreamLock");
    extern void iSndCalcVolPan(int32_t type, int32_t song, void *source, void *position, int16_t *vol, int16_t *pan);
    extern int32_t sfPlayXADirect(int32_t handle, int16_t track, int32_t vol, int32_t pan, int32_t a4, int32_t a5, int32_t player) __asm__("PlayXADirect");
    extern void iSndXACB(void);
    SfXaRequest *req = &SfXaRequest_80128DA0;
    int32_t *pending;
    int16_t msg;
    int16_t id;
    int16_t vol;
    int16_t pan;
    int32_t player;

    if (sfStreamLock() || (PlayingXA() && queue)) {
        iSndCalcVolPan(4, -1, source, 0, &vol, &pan);
        if (source == 0 || ((SfXaSource *)source)->id == gPlayerOffset) {
            player = 1;
        } else {
            player = 0;
        }
        if (!sfPlayXADirect(SfWord_801167F8, track, vol, pan, 1, 1, player)) {
            return;
        }
        req->state = -1;
        req->track = track;
        req->msg = -1;
        req->id = (source != 0) ? ((SfXaSource *)source)->id : -1;
        pending = sfXaQueueState;
        if (*pending == -4) {
            *pending = -1;
            msg = SfQueuedXaFieldB0;
            id = SfQueuedXaFieldB2;
            SfQueuedXaFieldB4 = -1;
            SfQueuedXaFieldB0 = -1;
            SfQueuedXaFieldB2 = -1;
            req->msg = msg;
            req->id = id;
        }
    } else {
        if (!queue) {
            return;
        }
        req->state = -2;
        SfXaRequest_80128DA0.track = track;
        SfXaRequest_80128DA0.msg = -1;
        SfXaRequest_80128DA0.id = -1;
        if (source != 0) {
            SfXaRequest_80128DA0.id = ((SfXaSource *)source)->id;
        }
    }
    EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)iSndXACB, 5, 0xE0C00000);
}
#endif

/* 0x80014B3C: iSysDisplayWindows (demo SIPHON.MAP name at the aligned position before iSysCloseWindows; not in the prototype MAP). Retail demo-mode overlay text: while the demo flag (0x80116AF0) is set, re-creates the DEMO string every 64 ticks with a random colour and toggles its blink state, deleting it again on the alternate phase; once the flag clears, removes any remaining string and resets the window. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void iSysDisplayWindows(void)
{
    extern uint8_t SfDemoWindowId;
    extern uint16_t sfDemoTextId __asm__("SfHalf_80116628");
    extern uint8_t sfDemoBlink __asm__("SfByte_8011662C");
    extern uint8_t sfDemoShow __asm__("SfByte_80116AF0");
    extern uint32_t sfDemoTick __asm__("gSystemTick");
    extern char sfDemoBlank[] __asm__("SfData_80115C70");
    extern char sfDemoText[] __asm__("SfData_80115C8C");
    extern uint8_t sfDemoSprites[] __asm__("SfData_80118250");
    extern void sub_800848D4(uint8_t *sprites, int32_t count);
    extern int32_t TextAddString(uint8_t window, char *text, int32_t slot, uint8_t *sprites);
    extern int32_t rand(void);

    if (sfDemoShow != 0) {
        char *text = sfDemoText;

        if (SfDemoWindowId == 255) {
            SfDemoWindowId = TextAddWindow(-20, -90, 50, 45);
            sub_800848D4(sfDemoSprites, 5);
            sfDemoTextId = TextAddString(SfDemoWindowId, text, -1, sfDemoSprites);
            TextSetStringIntensity(sfDemoTextId, 255, 96, 160);
        } else {
            int32_t r;
            int32_t g;
            int32_t b;
            if (sfDemoTick & 7) {
                return;
            }
            if (sfDemoBlink != 0) {
                sfDemoBlink = 0;
                sfDemoTextId = TextReplaceString(sfDemoTextId, sfDemoBlank);
                return;
            }
            sfDemoTextId = TextReplaceString(sfDemoTextId, text);
            r = rand() % 255 & 0xFF;
            g = rand() % 255 & 0xFF;
            b = rand() % 255 & 0xFF;
            TextSetStringIntensity(sfDemoTextId, r, g, b);
        }
        sfDemoBlink = 1;
    }
}
#endif

/* 0x80086830: TextUpdate (prototype and demo SIPHON.MAP name at the aligned position). Per-tick text-window update: refreshes each of the seven active text windows through sub_800869EC (closing panels through sub_800865EC when a window reports done), drops the backdrop polygon when no window remains, posts the text-idle message while the game is playing, and re-arms itself as a display interrupt for the next tick interval. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void TextUpdate(void)
{
    typedef struct SfTuWindow {
        uint32_t flags;
        uint8_t pad4[12];
        uint32_t panel;
    } SfTuWindow;
    extern uint32_t sfTuTick __asm__("gSystemTick");
    extern uint32_t sfTuLastTick __asm__("SfWord_80116130");
    extern uint32_t sfTuNext __asm__("SfWord_80116828");
    extern SfDisplayView *sfTuCamera __asm__("gTextCamera");
    extern SfTuWindow sfTuWindows[7] __asm__("sf_upstream_text_windows");
    extern uint32_t sfTuBackdrop[] __asm__("SfTextBackdropPoly");
    extern uint32_t sub_800869EC(SfTuWindow *window);
    extern void sub_800865EC(uint32_t panel);
    uint32_t next;
    uint32_t t;
    uint8_t i;
    SfTuWindow *w;

    next = -1;
    if (sfTuTick == 0 || sfTuLastTick != sfTuTick) {
        sfTuLastTick = sfTuTick;
        w = sfTuWindows;
        for (i = 0; i < 7; i++, w++) {
            if (w->flags != 0) {
                t = sub_800869EC(w);
                if (t < next) {
                    next = t;
                }
            }
        }
        t = sub_800869EC(0);
        if (t < next) {
            next = t;
        }
        if ((sfTuWindows[6].flags & 2) && sfTuWindows[6].panel != 0) {
            sub_800865EC(sfTuWindows[6].panel);
        } else if (sfTuBackdrop[0] != 0) {
            EGSDisplayDeletePoly(sfTuCamera, sfTuBackdrop);
        }
        if ((uint8_t)SfSysStateIsPlaying_80016160() == 0) {
            if (next == 0) {
                SysPostMessage(31, 4, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
                sfTuNext = sfTuTick + 1;
            } else if (next != sfTuNext) {
                if (next != (uint32_t)-1) {
                    EGSDisplayQueueInterrupt((uint32_t)TextUpdate, next - sfTuTick + 1, 0);
                }
                sfTuNext = next;
            }
        } else {
            sfTuNext++;
        }
    }
}
#endif

/* 0x800952A4: sub_800952A4 (authored name; retail-only routine with no counterpart in either MAP). Retail-only polygon edge test: walks the polygon edges and returns 0 as soon as the point lies outside an edge by more than the scaled margin (dot product against the octagonal-approximated edge length), otherwise 1. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
int32_t sub_800952A4(int32_t *pos, void *edges, int32_t margin)
{
    typedef struct SfEdgePoint {
        int32_t count;
        int32_t x;
        int32_t y;
        int32_t z;
    } SfEdgePoint;
    typedef struct SfEdgeVec {
        int32_t vx;
        int32_t vy;
        int32_t vz;
        int32_t pad;
    } SfEdgeVec;
#define SF_EDGE_OCTAGON_LENGTH(v)                      \
    ({                                                 \
        int32_t sf_ax = (v).vx >= 0 ? (v).vx : -(v).vx; \
        int32_t sf_az = (v).vz >= 0 ? (v).vz : -(v).vz; \
        int32_t sf_sum = sf_ax + sf_az;                \
        int32_t sf_gap = sf_ax - sf_az;                \
        int32_t sf_half = sf_sum >> 1;                 \
        int32_t sf_quarter = sf_sum >> 2;              \
        if (sf_gap < 0)                                \
            sf_gap = sf_az - sf_ax;                    \
        if (sf_gap < sf_half)                          \
            sf_sum -= sf_quarter;                      \
        else if (sf_gap <= sf_half + sf_quarter)       \
            sf_sum -= sf_sum >> 3;                     \
        sf_sum;                                        \
    })
    SfEdgePoint *poly = (SfEdgePoint *)edges;
    SfEdgePoint *p;
    SfEdgePoint *q;
    SfEdgeVec normal;
    SfEdgeVec offset;
    struct {
        int32_t vx;
        int32_t vz;
    } dot;
    int32_t length;
    int32_t i;
    int32_t j;

    if (margin >= 0)
        margin >>= 12;
    else
        margin = -(-margin >> 12);
    for (i = 0; i < poly->count; i++) {
        p = &poly[i];
        j = i + 1;
        if (j == poly->count)
            j = 0;
        q = poly + j;
        normal.vx = p->z - q->z;
        normal.vz = q->x - p->x;
        length = SF_EDGE_OCTAGON_LENGTH(normal) < 2 ? 1 : SF_EDGE_OCTAGON_LENGTH(normal);
        offset.vx = pos[0] - p->x;
        offset.vz = pos[2] - p->z;
        dot.vx = offset.vx * normal.vx + offset.vz * normal.vz;
        if (dot.vx > margin * length)
            return 0;
    }
    return 1;
#undef SF_EDGE_OCTAGON_LENGTH
}
#endif

/* 0x80056D40: NPCPickHostageTarget (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Picks a hostage target for an NPC holding a hostage: when the NPC is flagged or in hostage state 0x1000/0x2000, records it as the strafe object, requests CAS action 43 unless already in it, and walks the linked object chain for the first live NPC; with release set and no target, clears the hostage flags, targets the player, raises awareness and records the sighting. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t NPCPickHostageTarget(int32_t id, int32_t release)
{
    typedef struct SfHtNpc { uint8_t pad00[32]; uint32_t flags; } SfHtNpc;
    typedef struct SfHtHealth { uint8_t pad00[8]; int16_t health; } SfHtHealth;
    typedef struct SfHtCas { uint32_t flags; } SfHtCas;
    typedef struct SfHtObj {
        uint8_t pad00[2];
        int16_t id;
        uint8_t pad04[12];
        SfHtCas *cas;
        uint8_t pad14[4];
        SfHtHealth *health;
        SfHtNpc *npc;
    } SfHtObj;
    typedef struct SfHtInfo {
        uint8_t pad00[36];
        uint32_t flags;
        uint8_t pad28[8];
        int32_t link;
        SfHtObj *runtime;
        uint8_t pad38[20];
    } SfHtInfo;
    extern SfHtInfo *sfHtInfos __asm__("gameObjectsInfo");
    extern int16_t sfHtStrafeId __asm__("SfNpcStrafeGobjId");
    extern int32_t sfHtPlayer __asm__("gPlayerOffset");
    extern void CASRequestAction(int32_t id, int32_t action);
    extern void NPCSetAwarenessLevel(uint8_t *npc, int32_t level, int32_t mode, int32_t force);
    extern void NPCRecordPlayerSighting(uint8_t *gobj);
    SfHtObj *obj = sfHtInfos[id].runtime;
    SfHtObj *hostage;
    int32_t target = -1;
    int32_t ref;
    SfHtInfo *infos;
    uint32_t flags;

    if (*(uint8_t *)&sfHtInfos[obj->id].flags != 0
        || ((flags = sfHtInfos[obj->id].flags) & 0x3000) == 0x1000 || (flags & 0x3000) == 0x2000) {
        ref = id;
        sfHtStrafeId = ref;
        hostage = obj;
        if (!(obj->cas->flags & 0x100))
            CASRequestAction(ref, 43);
        infos = sfHtInfos;
    next:
        ref = infos[hostage->id].link;
        if (ref >= 0) {
            hostage = infos[ref].runtime;
            if (hostage->npc != 0 && hostage->health->health > 0)
                target = ref;
            else
                goto next;
        }
        if (target < 0 && release) {
            obj->npc->flags &= ~1;
            obj->npc->flags &= ~0x10;
            obj->npc->flags &= ~0x80000;
            target = sfHtPlayer;
            NPCSetAwarenessLevel((uint8_t *)obj, 2, 1, 1);
            NPCRecordPlayerSighting((uint8_t *)obj);
        }
    }
    return target;
}
#endif

/* 0x80094DEC: sub_80094DEC (authored name; retail-only routine with no counterpart in either MAP). Retail-only movement bounding box: builds the min/max corners from the start position, the movement vector (clamped to 0 on each side) and the XZ/Y spreads, using round-toward-zero 12-bit fixed-point scaling, offset by the radius on X/Z and by the low/high Y bounds. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void sub_80094DEC(int32_t *pos, int32_t radius, int32_t low_y, int32_t high_y,
                  int32_t *move, int32_t spread_xz, int32_t spread_y, int32_t *box)
{
#define SF_BOX_FIX12(x) ((x) >= 0 ? (x) >> 12 : -(-(x) >> 12))
#define SF_BOX_LO(a, s) ((a) <= 0 ? (a) - (s) : -(s))
#define SF_BOX_MAX0(a) ((a) < 0 ? 0 : (a))
    box[0] = pos[0] + SF_BOX_FIX12(SF_BOX_LO(move[0], spread_xz)) - radius;
    box[1] = low_y + SF_BOX_FIX12(SF_BOX_LO(move[1], spread_y));
    box[2] = pos[2] + SF_BOX_FIX12(SF_BOX_LO(move[2], spread_xz)) - radius;
    box[4] = pos[0] + SF_BOX_FIX12(SF_BOX_MAX0(move[0]) + spread_xz) + radius;
    box[5] = high_y + SF_BOX_FIX12(SF_BOX_MAX0(move[1]) + spread_y);
    box[6] = pos[2] + SF_BOX_FIX12(SF_BOX_MAX0(move[2]) + spread_xz) + radius;
}
#endif

/* 0x8003129C: sub_8003129C (authored name; retail-only routine with no counterpart in either MAP). Retail-only aim/sway timer update: for the player, re-arms the start tick when the aim mode bit changes and ramps the aim by rate times elapsed ticks (capped); for other objects, sets the sway from the runtime flags or decays it with the level sway rate. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void sub_8003129C(void *arg)
{
    typedef struct SfAmLimits { uint8_t pad00[20]; int16_t rate; int16_t max; uint8_t pad18[8]; int16_t low; int16_t high; } SfAmLimits;
    typedef struct SfAmMove {
        int16_t id;
        uint8_t pad02[46];
        SfAmLimits *limits;
        uint8_t pad34[12];
        int16_t aim;
        uint8_t pad42[2];
        int16_t sway;
        uint8_t pad46[134];
        int32_t start;
    } SfAmMove;
    typedef struct SfAmRt { uint8_t pad00[16]; uint32_t *flags; } SfAmRt;
    typedef struct SfAmInfo { uint8_t pad00[52]; SfAmRt *runtime; uint8_t pad38[20]; } SfAmInfo;
    typedef struct SfAmObj { uint8_t pad00[2]; int16_t id; uint8_t pad04[12]; uint32_t *flags; SfAmMove *move; } SfAmObj;
    typedef struct SfAmLev { uint8_t pad00[76]; int16_t sway; } SfAmLev;
    extern SfAmInfo *sfAmInfos __asm__("gameObjectsInfo");
    extern int32_t sfAmPlayer __asm__("gPlayerOffset");
    extern uint32_t sfAmTick __asm__("gExeTick");
    extern SfAmLev *sfAmLev __asm__("gLevData");
    extern uint32_t sfAmMode __asm__("SfWord_80116668");
    SfAmObj *obj = (SfAmObj *)arg;
    SfAmMove *move = obj->move;
    SfAmRt *rt = sfAmInfos[move->id].runtime;

    if (obj->id == sfAmPlayer) {
        uint32_t flags = *obj->flags;
        uint32_t mode = (flags & 0x100000) != 0;
        uint32_t elapsed;

        if (!(flags & 2) || mode != sfAmMode || (flags & 0x1001400)) {
            sfAmMode = mode;
            move->start = sfAmTick;
        }
        elapsed = (sfAmTick - move->start) >> 2;
        if (elapsed > 100) {
            elapsed = 100;
        }
        move->aim = move->limits->rate * elapsed;
        if (move->limits->max < move->aim) {
            move->aim = move->limits->max;
        }
    } else if (rt->flags != 0) {
        uint32_t flags = *rt->flags;

        if (flags & 0x400) {
            move->start = -sfAmTick;
            move->sway = move->limits->high;
        } else if (flags & 8) {
            move->start = sfAmTick;
            move->sway = move->limits->low;
        } else {
            int32_t start = move->start;
            int32_t limit = move->limits->low;
            int32_t elapsed;

            if (start < 0) {
                start = -start;
                limit = move->limits->high;
            }
            elapsed = (sfAmTick - start) >> 2;
            if (elapsed > 100) {
                elapsed = 100;
            }
            elapsed = -elapsed * sfAmLev->sway;
            if (limit < elapsed) {
                move->sway = limit - elapsed;
            }
        }
    } else {
        move->sway = 0;
    }
}
#endif

/* 0x8006D408: sub_8006D408 (authored name; retail-only routine with no counterpart in either MAP). Retail-only excite-song random scheduler: stops or plays the excite song, may queue SfSoundPlayExciteSong in the title state after tick 150, then picks the next random delay and toggles the scheduler state byte. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void sub_8006D408(void)
{
    extern uint8_t SfByte_80116818;
    extern int32_t SfSoundExciteSongChannel;
    extern int32_t SfSoundExciteSongId;
    extern int32_t SfWord_8011680C;
    extern int32_t SfWord_80116808;
    extern uint8_t SfSoundExciteRequest;
    extern int16_t gSysInfo;
    extern uint32_t gExeTick;
    extern int32_t gSystemTick;
    extern int rand(void);
    extern uint32_t sf_lower_stop_song_request(uint32_t kind, uint32_t channel);
    extern int32_t SysPlaySong(int32_t channel, int32_t song, void *gobj, int32_t flags);
    extern void EGSDisplayQueueInterrupt(uint32_t callback, int32_t delay, uint32_t argument);
    extern void SfSoundPlayExciteSong(void);
    int32_t delay;
    int32_t extra;

    if (SfByte_80116818) {
        extra = rand() % 360;
    } else {
        extra = rand() % 40;
    }
    if (SfByte_80116818) {
        delay = extra + 180;
    } else {
        delay = extra + 60;
    }
    if (SfByte_80116818 == 1) {
        sf_lower_stop_song_request(SfSoundExciteSongChannel, SfSoundExciteSongId);
    } else {
        if (gSysInfo == 3 && gExeTick > 150) {
            SfSoundExciteRequest = 1;
            rand();
            EGSDisplayQueueInterrupt((uint32_t)SfSoundPlayExciteSong, rand() % 40 + 2, 0);
        } else {
            SysPlaySong(SfSoundExciteSongChannel, SfSoundExciteSongId, 0, 0);
        }
        if (rand() % 10 >= 6) {
            delay = rand() % 20 + 5;
            SfByte_80116818 = 1;
        }
    }
    SfWord_8011680C = delay;
    SfWord_80116808 = gSystemTick;
    SfByte_80116818 ^= 1;
}
#endif

/* 0x80084E18: TextActivateAllWindows (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Shows or hides the sprites of all text windows and the marker list, then either resets the ten line endpoints or, when activating, calls sub_800834D8. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void TextActivateAllWindows(uint8_t active)
{
    typedef struct SfTaChar { uint8_t pad00[40]; uint32_t attr; } SfTaChar;
    typedef struct SfTaString { SfTaChar *chars; uint8_t pad04[8]; uint16_t length; uint8_t pad0E[6]; uint8_t flags; } SfTaString;
    typedef struct SfTaNode { SfTaString *data; uint8_t pad04[4]; struct SfTaNode *next; } SfTaNode;
    typedef struct SfTaWindow { uint32_t flags; uint8_t pad04[12]; SfTaNode *strings; } SfTaWindow;
    typedef struct SfTaLine { uint8_t pad00[16]; int32_t xy0; int32_t xy1; } SfTaLine;
    extern SfTaWindow SfTextWindows[7];
    extern SfTaNode *SfTextMarkerListAddr;
    extern SfDisplayView *gTextCamera;
    extern SfTaLine SfTextLines[10];
    extern void sub_800834D8(void);
    SfTaWindow *w;
    SfTaNode *node;
    SfTaString *s;
    SfTaChar *ch;
    SfTaLine *line;
    int32_t i;

    for (w = SfTextWindows, i = 0; i < 8; i++, w++) {
        if (i < 7) {
            if (!(w->flags & 1)) {
                continue;
            }
            node = w->strings;
            if (active) {
                w->flags |= 2;
            } else {
                w->flags &= ~2;
            }
        } else {
            node = SfTextMarkerListAddr;
        }
        for (; node != 0; node = node->next) {
            s = node->data;
            ch = &s->chars[s->length];
            if (active) {
                s->flags &= ~0x10;
                while (s->chars < ch--) {
                    EGSDisplayAddSprite(gTextCamera, (SfDisplaySprite *)ch);
                }
            } else {
                s->flags |= 0x10;
                while (s->chars < ch--) {
                    EGSDisplayDeleteSprite(gTextCamera, (SfDisplaySprite *)ch);
                    ch->attr = 0x80000000;
                }
            }
        }
    }
    if (!active) {
        for (i = 0; i < 10; i++) {
            line = &SfTextLines[i];
            line->xy1 = 0x4000400;
            SfTextLines[i].xy0 = 0x4000400;
        }
    } else {
        sub_800834D8();
    }
}
#endif

/* 0x8001629C: SysStopMovie (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Shuts down movie playback: closes the movie through the MOVIE overlay entry, restores the saved volume and video mode, streams the VRAM pages back, fades, dispatches the done message and runs the cleared done callback. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SysStopMovie(void)
{
    typedef struct SfSmInfo { uint8_t pad00[9]; uint8_t doneMsg; uint8_t pad0A[2]; int32_t doneFrom; int32_t doneTo; } SfSmInfo;
    extern int32_t *sfSmCamera __asm__("gCamera");
    extern uint8_t gLevelReady;
    extern int32_t gSystemState;
    extern uint8_t SfMovieStatus;
    extern SfSmInfo sfSmInfo __asm__("gMovieInfo");
    extern uint8_t sfSmPages[] __asm__("SfData_80102AE8");
    extern uint8_t sfSmPageMap[] __asm__("gTexturePageMap");
    extern void (*sfSmDoneCallback)(void) __asm__("SfWord_80115C80");
    extern void SfOvlEntry_8013E8F4(void);
    extern int32_t SysSoundGetMasterVolume(int32_t channel);
    extern void SysSoundSetMasterVolume(int32_t channel, int32_t volume);
    extern void SysStatePop(void);
    extern void sub_800CA618(void);
    extern void StreamVramPage(int32_t page, int32_t mode);
    extern void sub_80082724(void);
    extern void GameSysSetLetterBoxMode(int32_t mode);
    extern void EGSDisplayFadeFull(void);
    extern void sub_800CA780(int32_t a, int32_t b, void (*cb)(void));
    extern void sub_8001625C(void);
    extern void GameSysEOL(void);
    int32_t volume;
    int32_t i;
    int32_t camera;

    volume = SysSoundGetMasterVolume(2);
    SysSoundSetMasterVolume(2, 0);
    camera = *sfSmCamera;
    gLevelReady = 1;
    EGSDisplayDeleteMovie(camera);
    EGSDeviceGraphicsSetResolution(384, 240);
    EGSDeviceGraphicsSetColorMode(0);
    EGSDisplayMovieMalloc(0, 0);
    SfOvlEntry_8013E8F4();
    UnpauseTerrainStream();
    UnpauseTerrainStream();
    if (gSystemState == 3) {
        SysStatePop();
    }
    if (SfMovieStatus) {
        sub_800CA618();
        if (gSystemState != 4 && sfSmInfo.doneMsg != 33) {
            for (i = 0; i < 12; i++) {
                if (sfSmPageMap[sfSmPages[i]]) {
                    StreamVramPage(sfSmPages[i], 0);
                }
            }
            sub_80082724();
        }
    }
    if (gSystemState != 4) {
        GameSysSetLetterBoxMode(2);
        DrawSync(0);
        EGSDisplayFadeFull();
        DrawSync(0);
        sub_800CA780(-1, 7, sub_8001625C);
    }
    SfMovieStatus = 0;
    if (sfSmInfo.doneMsg != 0) {
        if (sfSmInfo.doneMsg == 33) {
            EGSDisplayQueueInterrupt((uint32_t)GameSysEOL, 2, 0);
        } else {
            SysPostMessage(sfSmInfo.doneMsg, 3, sfSmInfo.doneFrom, sfSmInfo.doneTo, 0, 0, 0, 0);
        }
    }
    SysSoundSetMasterVolume(2, volume);
    sub_800CA618();
    if (sfSmDoneCallback != 0) {
        void (*cb)(void) = sfSmDoneCallback;

        sfSmDoneCallback = 0;
        cb();
    }
}
#endif

/* 0x80071384: sub_80071384 (authored name; retail-only routine with no counterpart in either MAP). Retail-only physics step for a moving object: clears the transient move flags, runs the mode-1 or mode-3 integrator, resets the state accumulators, applies any pending push vector (12-bit scaled) to the position, then updates movement and collision. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
int32_t sub_80071384(void *arg)
{
    typedef struct SfPhState {
        int32_t mode;
        uint8_t pad04[8];
        int32_t a;
        int32_t b;
        int32_t c;
        uint8_t pad18[4];
        uint8_t on0;
        uint8_t on1;
        uint8_t on2;
        uint8_t on3;
    } SfPhState;
    typedef struct SfPhMove {
        uint8_t pad00[80];
        int32_t pos[3];
        uint8_t pad5C[296];
        int32_t push[3];
        uint8_t pad190[4];
        uint32_t flags;
        uint8_t pad198[8];
        SfPhState *state;
    } SfPhMove;
    typedef struct SfPhInfo { uint8_t pad00[10]; uint8_t flags; } SfPhInfo;
    typedef struct SfPhObj { uint8_t pad00[8]; SfPhInfo *info; SfPhMove *move; } SfPhObj;
    extern void sub_8006ED44(SfPhObj *obj);
    extern void sub_8006F8A0(SfPhObj *obj);
    extern void sub_8006F8C0(SfPhObj *obj);
    extern int32_t MovementGobjUpdatePosition(SfPhObj *obj, int32_t a, int32_t b);
    extern void sub_8006FC48(SfPhObj *obj);
    SfPhObj *obj = (SfPhObj *)arg;
    SfPhState *state;
    int32_t *push;

    if (obj == 0 || obj->move == 0 || obj->move->state == 0) {
        return 0;
    }
    obj->move->flags &= ~0x100000;
    obj->move->flags &= ~4;
    obj->move->flags &= ~2;
    switch (obj->move->state->mode) {
    case 1:
        sub_8006ED44(obj);
        break;
    case 3:
        sub_8006F8A0(obj);
        break;
    default:
        return 0;
    }
    sub_8006F8C0(obj);
    state = obj->move->state;
    state->a = 0;
    state->b = 0;
    state->c = 0;
    state->on0 = 1;
    state->on1 = 1;
    state->on2 = 1;
    state->on3 = 1;
    push = obj->move->push;
    if (push[0] != 0 || push[1] != 0 || push[2] != 0) {
        push[0] <<= 12;
        push[1] <<= 12;
        push[2] <<= 12;
        obj->move->pos[0] += push[0];
        obj->move->pos[1] += push[1];
        obj->move->pos[2] += push[2];
        push[0] = 0;
        push[1] = 0;
        push[2] = 0;
    }
    if ((obj->info->flags & 2) || obj->move->state->mode == 1) {
        MovementGobjUpdatePosition(obj, 1, 0);
    }
    sub_8006FC48(obj);
    return 1;
}
#endif

/* 0x80066F90: sub_80066F90 (authored name; the prototype counterpart func_800664F8 (npc.c) is unnamed in the prototype SIPHON.MAP). NPC use-message proximity update: for an NPC with a use message, compares the fuzzy distance to the player with the message range, adds or removes the pickup use message, toggles the in-range flag bit and posts the entered, exited or other callback message. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_80066F90(void *arg)
{
    typedef struct SfNpVec { int32_t x, y, z, pad; } SfNpVec;
    typedef struct SfNpFrame { uint8_t pad00[20]; int32_t x, y, z; } SfNpFrame;
    typedef struct SfNpAnim { uint8_t pad00[12]; SfNpFrame *frame; } SfNpAnim;
    typedef struct SfNpMove { uint8_t pad00[268]; SfNpVec pos; } SfNpMove;
    typedef struct SfNpPlayer { uint8_t pad00[12]; SfNpMove *move; } SfNpPlayer;
    typedef struct SfNpState { uint8_t pad00[32]; uint32_t flags; uint8_t pad24[41]; int8_t slot; } SfNpState;
    typedef struct SfNpObj { uint8_t flags0; uint8_t pad01; int16_t id; uint8_t pad04[4]; SfNpAnim *anim; uint8_t pad0C[16]; SfNpState *npc; } SfNpObj;
    extern SfNpPlayer *sfNpPlayer __asm__("gObjPlayer");
    extern uint8_t SfBytes_8011678C[];
    extern void (*sfNpEntered)(int32_t id) __asm__("sf_npc_entered_callback_word");
    extern void (*sfNpExited)(int32_t id) __asm__("sf_npc_exited_callback_word");
    extern void (*sfNpOther)(int32_t id) __asm__("sf_npc_other_callback_word");
    extern void PickupRemoveUseMsg(int32_t id);
    SfNpObj *obj = (SfNpObj *)arg;
    SfNpVec pos;
    SfNpVec pc;
    int32_t dist;
    uint8_t was;

    if (!(obj->flags0 & 0x20)) {
        pc = sfNpPlayer->move->pos;
        pos.x = obj->anim->frame->x;
        pos.y = obj->anim->frame->y;
        pos.z = obj->anim->frame->z;
        pos.y = -pos.y;
        EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)&pos, (uint32_t)&pc, (uint32_t)&dist);
        was = SfBytes_8011678C[obj->npc->slot];
        SfBytes_8011678C[obj->npc->slot] = dist < 160;
        if (dist < 320) {
            obj->npc->flags |= 0x80000;
        } else {
            obj->npc->flags &= ~0x80000;
        }
        if (was != SfBytes_8011678C[obj->npc->slot]) {
            if (was) {
                if (sfNpExited != 0) {
                    sfNpExited(obj->id);
                }
                PickupRemoveUseMsg(obj->id);
                SysPostMessage(25, 3, obj->id, gPlayerOffset, 0, 0, 0, 0);
            } else {
                if (sfNpEntered != 0) {
                    sfNpEntered(obj->id);
                }
                PickupAddUseMsg(obj->id, 3);
                SysPostMessage(20, 4, obj->id, gPlayerOffset, 0, 0, 0, 0);
            }
        } else if (sfNpOther != 0) {
            sfNpOther(obj->id);
        }
    }
}
#endif

/* 0x8004AC64: MovementCharacterRelative (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Character-relative movement input: maps the directional request onto the object's facing and edge state (retail queries the edge bits through sub_8008B164) and requests the matching walk, turn or step action through CASRequestAction. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t MovementCharacterRelative(int16_t id, int32_t arg1)
{
    typedef struct SfMcVec { int32_t x, y, z, pad; } SfMcVec;
    typedef struct SfMcChar { uint8_t pad00[8]; SfMcVec input; uint8_t pad18[36]; int32_t type; } SfMcChar;
    typedef struct SfMcMove { uint8_t pad00[408]; SfMcChar *charMove; } SfMcMove;
    typedef struct SfMcCas { uint32_t flags; uint8_t pad04[4]; uint8_t active; } SfMcCas;
    typedef struct SfMcObj { uint8_t pad00[2]; int16_t id; uint8_t pad04[8]; SfMcMove *move; SfMcCas *cas; } SfMcObj;
    typedef struct SfMcInfo { uint8_t pad00[52]; SfMcObj *runtime; uint8_t pad38[20]; } SfMcInfo;
    extern SfMcInfo *sfMcInfo __asm__("gameObjectsInfo");
    extern uint8_t sub_8008B164(void *gobj, int32_t edge, uint8_t take);
    SfMcObj *gobj = sfMcInfo[id].runtime;
    SfMcChar *cm;
    SfMcVec input;

    if (gobj == 0 || gobj->move == 0 || gobj->move->charMove == 0) {
        return 0;
    }
    cm = gobj->move->charMove;
    input = cm->input;
    if (input.x == 0 && input.y == 0 && input.z == 0) {
        if (gobj->cas->active == 8) {
            CASRequestAction(gobj->id, 31);
        }
    } else if (cm->type == 5 || cm->type == 8 || cm->type == 9) {
        if (input.z > 0) {
            if (!(gobj->cas->flags & 0x200000)) {
                CASRequestAction(gobj->id, 26);
            }
        } else if (input.z < 0) {
            if (!(gobj->cas->flags & 0x400000)) {
                CASRequestAction(gobj->id, 69);
            }
        }
    } else if (input.x < 0) {
        if (gobj->cas->active == 8) {
            if (sub_8008B164(gobj, 15, 1)) {
                CASRequestAction(gobj->id, 29);
            } else {
                CASRequestAction(gobj->id, 31);
            }
        }
    } else if (input.x > 0) {
        if (gobj->cas->active == 8) {
            if (sub_8008B164(gobj, 14, 1)) {
                CASRequestAction(gobj->id, 30);
            } else {
                CASRequestAction(gobj->id, 31);
            }
        }
    }
    return 1;
}
#endif

/* 0x8002AD54: sub_8002AD54 (authored name kept because the routine is referenced from the object dispatch data table; its prototype and demo SIPHON.MAP counterpart at the aligned position is EFFECTS2ObjDispatch). Effects object message dispatcher (switch on the message id through a 41-entry jump table): spark shower with a random colour from the spark table, start and stop of the object song, get and set of the object value and the overlay call for message 2. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_8002AD54(void *arg)
{
    typedef struct SfE2Vec { int32_t x, y, z, pad; } SfE2Vec;
    typedef struct SfE2Frame { uint8_t pad00[20]; int32_t x, y, z; } SfE2Frame;
    typedef struct SfE2Anim { uint8_t pad00[12]; SfE2Frame *frame; } SfE2Anim;
    typedef struct SfE2Obj { uint8_t flags0; uint8_t flags1; int16_t id; int32_t value; SfE2Anim *anim; } SfE2Obj;
    typedef struct SfE2Info { int32_t type; uint8_t pad04[48]; SfE2Obj *runtime; uint8_t pad38[20]; } SfE2Info;
    typedef struct SfE2Model { int16_t kind; uint8_t pad02[18]; } SfE2Model;
    typedef struct SfE2Msg { uint16_t id; uint8_t pad02[6]; int32_t to; int32_t *data; } SfE2Msg;
    extern SfE2Info *sfE2Infos __asm__("gameObjectsInfo");
    extern SfE2Model *sfE2Models __asm__("gameObjectsModelInfo");
    extern uint32_t gExeTick;
    extern int32_t SfData_8010B754[2];
    extern void ParticleSparkShower(SfE2Vec *pos, int32_t count, int32_t color);
    extern void sfE2Ovl(SfE2Obj *gobj) __asm__("SfOvlEntry_8014F400");
    SfE2Msg *msg = (SfE2Msg *)arg;
    SfE2Obj *gobj = sfE2Infos[msg->to].runtime;
    int32_t type = gobj->id == 666 ? 666 : sfE2Models[sfE2Infos[gobj->id].type].kind;
    SfE2Vec pos;

    switch (msg->id) {
    case 10:
        if (gobj->flags0 & 0x40) {
            pos.x = gobj->anim->frame->x;
            pos.y = gobj->anim->frame->y;
            pos.z = gobj->anim->frame->z;
            pos.y = -pos.y;
            if (rand() & 1) {
                ParticleSparkShower(&pos, 16, SfData_8010B754[(gExeTick ^ 1) & 1]);
            }
            SysPostMessage(10, 4, gobj->id, gobj->id, 0, 0, 0, 0);
        }
        break;
    case 6:
        gobj->flags0 |= 0x40;
        SfObjectStartSong(1, type == 47 ? 38 : 24, (uint8_t *)gobj);
        SysPostMessage(10, 4, gobj->id, gobj->id, 0, 0, 0, 0);
        break;
    case 5:
        gobj->flags0 &= ~0x40;
        SfObjectStopSong(1, (uint8_t *)gobj);
        break;
    case 41:
        *msg->data = gobj->value;
        break;
    case 42:
        gobj->value = *msg->data;
        break;
    case 2:
        sfE2Ovl(gobj);
        break;
    }
}
#endif

/* 0x80022120: sub_80022120 (authored name; the prototype counterpart func_80023D70 (gamecam.c) is unnamed in the prototype SIPHON.MAP and the demo MAP has no symbol at the aligned position). Scrim update: while the scrim is on, places the scrim frame 32 units along the camera's view axis from the camera position; when a scroll rate is pending, adds (negative rate) or deletes (positive rate) the 13 scrim polys on the camera display and flips the rate sign. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_80022120(void)
{
    typedef struct SfScAnim { uint8_t pad00[12]; uint32_t frame; } SfScAnim;
    typedef struct SfScView { SfScAnim *anim; int32_t rate; uint8_t on; } SfScView;
    typedef struct SfScFrame { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfScFrame;
    typedef struct SfScPoly { uint32_t w[8]; } SfScPoly;
    extern SfScView SfScrimState;
    extern SfScPoly mPMI[13];
    extern SfScFrame ***sfScCamera __asm__("gCamera");
    extern int32_t EGSMathFIXMul(int32_t first, int32_t second);
    extern int32_t sfScFrameSetPosition(uint32_t frame, uint32_t relative, int32_t *position) __asm__("EGSFrameSetPosition");
    extern int32_t sfScGetDisplay(void *camera, uint32_t *display) __asm__("CameraGetDisplay");
    extern int32_t sfScAddPoly(uint32_t view, SfScPoly *poly) __asm__("EGSDisplayAddPoly");
    extern int32_t sfScDeletePoly(uint32_t view, SfScPoly *poly) __asm__("EGSDisplayDeletePoly");
    int32_t pos[3];
    int32_t dir[3];
    uint32_t display;
    int32_t i;

    if ((uint8_t)(SfScrimState.on + 1) >= 2) {
        pos[0] = (**sfScCamera)->t[0];
        pos[1] = (**sfScCamera)->t[1];
        pos[2] = (**sfScCamera)->t[2];
        pos[1] = -pos[1];
        dir[0] = (**sfScCamera)->m[0][2];
        dir[1] = (**sfScCamera)->m[1][2];
        dir[2] = (**sfScCamera)->m[2][2];
        dir[1] = -dir[1];
        dir[0] = EGSMathFIXMul(dir[0], 32);
        dir[1] = EGSMathFIXMul(dir[1], 32);
        dir[2] = EGSMathFIXMul(dir[2], 32);
        pos[0] += dir[0];
        pos[1] += dir[1];
        pos[2] += dir[2];
        sfScFrameSetPosition(SfScrimState.anim->frame, 0, pos);
    }
    if (SfScrimState.rate != 0) {
        sfScGetDisplay(sfScCamera, &display);
        if (SfScrimState.rate < 0) {
            for (i = 0; i < 13; i++) {
                sfScAddPoly(display, &mPMI[i]);
            }
            SfScrimState.rate = SfScrimState.rate >= 0 ? SfScrimState.rate : -SfScrimState.rate;
        } else if (SfScrimState.rate > 0) {
            for (i = 0; i < 13; i++) {
                sfScDeletePoly(display, &mPMI[i]);
            }
            SfScrimState.rate = -SfScrimState.rate;
        }
    }
}
#endif

/* Retail 0x8008CD00, 228 bytes. Prototype MAP counterpart iPickupObjectTakenMsg at 0x8008B12C. Keep the address name used by existing callers. Reuses an active pickup message when its byte checksum agrees, extends its duration, and replaces it otherwise. The original returns before the separate prologue at 0x8008CDE4. Array names are authored address views. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_8008CD00(char *message, int32_t index)
{
    extern uint16_t SfHalf_80121764[];
    extern uint8_t SfByte_8012179C[];
    extern int32_t TextIsStringShowing(uint16_t handle);
    extern void sub_80086540(uint16_t handle, int32_t duration);
    extern void TextRemoveString(uint16_t handle);
    extern uint16_t TextStatusMessage(char *text, int32_t mode);
    extern uint32_t strlen(const char *text);
    uint8_t show;

    if (TextIsStringShowing(SfHalf_80121764[index])) {
        if (SfByte_8012179C[index] == (uint8_t)TextComputeChecksum((const uint8_t *)message)) {
            sub_80086540(SfHalf_80121764[index], strlen(message) * 2 + 24);
            show = 0;
        } else {
            TextRemoveString(SfHalf_80121764[index]);
            show = 1;
        }
    } else {
        show = 1;
    }
    if (show) {
        SfHalf_80121764[index] = TextStatusMessage(message, 0);
        SfByte_8012179C[index] = TextComputeChecksum((const uint8_t *)message);
    }
}
#endif

/* Retail 0x8008CDE4. Prototype SIPHON.MAP names PickupObjectIsNotMaxed at 0x8008B210. Tests player health, ammunition capacity and armor capacity, showing the existing maximum-capacity messages. The local record types describe reviewed offsets, with authored field names. Existing callers retain the sub_8008CDE4 address alias and byte return view. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t PickupObjectIsNotMaxed(int32_t object_id)
{
    typedef struct SfPickupHealth { uint8_t pad00[6]; int16_t armor; int16_t health; } SfPickupHealth;
    typedef struct SfPickupObject { uint8_t flags0, flags1; uint8_t pad02[22]; SfPickupHealth *health; } SfPickupObject;
    typedef struct SfPickupInfo { uint8_t pad00[52]; SfPickupObject *runtime; uint8_t pad38[20]; } SfPickupInfo;
    typedef struct SfPickupWeapon { uint8_t pad00[24]; int16_t description; uint8_t pad1a[6]; } SfPickupWeapon;
    extern SfPickupInfo *sfPickupInfo __asm__("gameObjectsInfo");
    extern SfPickupObject *sfPickupPlayer __asm__("gObjPlayer");
    extern SfPickupWeapon sfPickupWeapons[] __asm__("gWeaponInfo");
    extern uint8_t sub_800454C4(int32_t ammo_type);
    extern void StringMaxedAmmoMsg(char *out, int32_t description, int32_t plural, int32_t bullets);
    extern void sub_8008B8B0(char *out);
    extern void sub_8008CD00(char *text, int32_t index);
    char armor_message[64];
    char ammo_message[64];
    int16_t armor;
    int16_t weapon;
    int32_t ammo_type;
    int32_t not_maxed = 1;
    SfPickupObject *object = sfPickupInfo[object_id].runtime;

    if (sfPickupPlayer->health->health <= 0)
        return 0;
    PickupSetDataIDs(object->flags1, (uint16_t *)&armor, (uint16_t *)&weapon);
    ammo_type = 1;
    if (weapon != 2)
        ammo_type = weapon;
    if (ammo_type != 0 && sub_800454C4(ammo_type)) {
        StringMaxedAmmoMsg(ammo_message, sfPickupWeapons[weapon].description,
                          ammo_type != 19 && ammo_type != 20,
                          ammo_type != 6 && ammo_type != 7);
        not_maxed = 0;
        sub_8008CD00(ammo_message, weapon);
    }
    if (armor == 1 && sfPickupPlayer->health->armor >= 600) {
        sub_8008B8B0(armor_message);
        sub_8008CD00(armor_message, 26);
        not_maxed = 0;
    }
    return not_maxed;
}
#endif

/* Retail 0x8004B57C. Prototype SIPHON.MAP names MovementWorldRelative at 0x8004BFE0. Updates facing through sub_8004B20C, handles transitions between moving and stationary character states, and requests the resulting CAS actions. The retail secondary CAS flags and player forward-input check are recovered from retail instructions. Local record types describe reviewed offsets with authored field names. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t MovementWorldRelative(int16_t id, int32_t argument)
{
    typedef struct SfMwVec { int32_t x, y, z, pad; } SfMwVec;
    typedef struct SfMwChar { uint8_t pad00[8]; SfMwVec input; uint8_t pad18[36]; int32_t type, previous_type; } SfMwChar;
    typedef struct SfMwMove { uint8_t pad00[408]; SfMwChar *character; } SfMwMove;
    typedef struct SfMwCas { uint32_t flags, secondary_flags; } SfMwCas;
    typedef struct SfMwObject { uint8_t pad00[2]; int16_t id; uint8_t pad04[8]; SfMwMove *move; SfMwCas *cas; } SfMwObject;
    typedef struct SfMwInfo { uint8_t pad00[52]; SfMwObject *runtime; uint8_t pad38[20]; } SfMwInfo;
    extern SfMwInfo *sfMwInfo __asm__("gameObjectsInfo");
    extern int32_t sfMwPlayer __asm__("gPlayerOffset");
    extern int32_t sfMwJoystick __asm__("gCASJoystickGobjID");
    extern void sfMwTurn(SfMwObject *object, SfMwVec *direction) __asm__("sub_8004B20C");
    SfMwObject *object = sfMwInfo[id].runtime;
    SfMwChar *character;
    SfMwVec direction;

    if (object == 0)
        return 0;
    if (object->move == 0 || object->move->character == 0)
        return 0;
    character = object->move->character;
    sfMwTurn(object, &direction);
    if ((character->previous_type == 6 || character->previous_type == 7) &&
        (character->type == 5 || character->type == 8 || character->type == 9)) {
        if (object->cas->flags & 0x100000)
            CASRequestAction(object->id, 57);
        if (object->cas->secondary_flags & 0x30) {
            CASRequestAction(object->id, character->type);
            CASRequestAction(object->id, 5);
            CASRequestAction(object->id, 100);
        }
    } else if ((character->previous_type == 5 || character->previous_type == 8 || character->previous_type == 9) &&
               (character->type == 6 || character->type == 7)) {
        if ((object->cas->flags & 0x100000) &&
            (object->id != sfMwPlayer || character->input.z >= 0))
            CASRequestAction(object->id, 58);
        if (object->cas->secondary_flags & 0x30) {
            CASRequestAction(object->id, character->type);
            CASRequestAction(object->id, 7);
            CASRequestAction(object->id, 100);
        }
    } else if ((character->type == 5 || character->type == 8 || character->type == 9) &&
               object->id != sfMwJoystick) {
        CASRequestAction(object->id, 5);
    } else {
        CASRequestAction(object->id, character->type);
    }
    return 1;
}
#endif

/* Retail 0x8002F5D8. Enters a requested aiming mode, configures its camera and
 * interface, and updates the active-mode bitset. Retail additionally loads the
 * texture-cache overlay for weapon 13 and restores the player animation for
 * out-of-range modes. The prototype counterpart is the unnamed helper at
 * 0x8003041C in UnfilteredSyphon sniper.c, whose AIM_NONE state is -1.
 * Local record fields and SF_AIM_NONE are authored views of reviewed accesses.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_8002F5D8(int32_t mode)
{
    enum { SF_AIM_NONE = -1 };
    typedef struct SfAimCamera { uint32_t display; uint8_t pad004[3352]; uint32_t saved_view; uint8_t padD20[32]; uint8_t pending; } SfAimCamera;
    typedef struct SfAimAnimation { uint8_t pad00[8]; uint8_t flags; } SfAimAnimation;
    typedef struct SfAimPlayer { uint8_t pad00[8]; SfAimAnimation *animation; } SfAimPlayer;
    typedef struct SfAimWeapon { uint8_t pad00; uint8_t aiming; uint8_t pad02[30]; } SfAimWeapon;
    extern SfAimCamera *sfAimCamera __asm__("gCamera");
    extern SfAimCamera sfAimSniper __asm__("gSniperCam");
    extern SfAimPlayer *sfAimPlayer __asm__("gObjPlayer");
    extern SfAimWeapon sfAimWeapons[] __asm__("sf_ui_weapon_view");
    extern int32_t sfAimWeapon __asm__("gCurrentWeapon");
    extern uint32_t sfAimSavedView __asm__("SfSniperViewFov");
    extern uint32_t sfAimSavedCameraView __asm__("SfSniperViewFovTarget");
    extern uint32_t SfWord_80116654;
    extern int32_t sub_8002F598(void);
    extern void sfAimTarget(int32_t on, int32_t object, int32_t flags) __asm__("GameCameraSetModeTarget");
    extern void sfAimHead(int32_t on, int32_t object, int32_t flags) __asm__("GameCameraSetModeHead");
    extern void sfAimStrafe(int32_t on, int32_t object, int32_t flags) __asm__("GameCameraSetModeStrafe");
    extern void sfAimDelete(uint32_t display, SfAimAnimation *animation) __asm__("EGSDisplayDeleteAnim");
    extern void sfAimAdd(uint32_t display, SfAimAnimation *animation) __asm__("EGSDisplayAddAnim");
    extern void sfAimMove(SfAimCamera *camera, int32_t a, int32_t b, int32_t c) __asm__("CameraAccessMoveInfo");
    extern void sfAimLoad(int32_t unused, int32_t buffered) __asm__("SysLoadTextureCacheOverlay");
    extern void InterfaceSetMode(int32_t mode);

    if (sub_8002F598() < mode) {
        switch (mode) {
        case 0:
            sfAimTarget(1, 0, 0);
            gSniperMode = 1;
            break;
        case 1:
            sfAimHead(1, 0, 0);
            gSniperMode = sfAimWeapons[sfAimWeapon].aiming ? 1 : 5;
            sfAimDelete(sfAimCamera->display, sfAimPlayer->animation);
            break;
        case 2:
            sfAimStrafe(1, 0, 0);
            if (sfAimWeapon == 12) {
                gSniperMode = 3;
                InterfaceSetMode(3);
                sfAimCamera->saved_view = sfAimSavedCameraView;
                sfAimCamera->pending = 1;
                sfAimMove(sfAimCamera, 1, 8, 1);
            } else if (sfAimWeapon == 13) {
                gSniperMode = mode;
                sfAimLoad(0, 0);
                InterfaceSetMode(2);
                sfAimSniper.saved_view = sfAimSavedView;
                sfAimSniper.pending = 1;
                sfAimMove(&sfAimSniper, 1, 8, 1);
            } else if (sfAimWeapon == 18) {
                gSniperMode = 4;
                InterfaceSetMode(5);
            }
            sfAimDelete(sfAimCamera->display, sfAimPlayer->animation);
            break;
        case SF_AIM_NONE:
        default:
            return;
        }
    }
    if ((uint32_t)mode < 3) {
        SfWord_80116654 |= 1u << mode;
    } else {
        sfAimAdd(sfAimCamera->display, sfAimPlayer->animation);
        sfAimPlayer->animation->flags &= 0xef;
    }
}
#endif

/* Retail 0x8002F804. Exits the active aiming mode, saves its camera view,
 * restores player animation and interface state, then resumes the remaining
 * active mode. The prototype counterpart is the unnamed helper at 0x800305C4
 * in UnfilteredSyphon sniper.c. Retail restores animation even in the no-mode
 * case and checks camera mode 8. The four-word saves preserve the original
 * 16-byte stores starting at the saved-view words; complete allocation extents
 * and original local field names remain unknown. --absolute-la reproduces the
 * absolute addresses used for these block saves while scalar stores use GP.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_8002F804(void)
{
    enum { SF_AIM_NONE = -1 };
    typedef struct SfAimQuad { int32_t word[4]; } SfAimQuad;
    typedef struct SfAimExitCamera { uint32_t display; uint8_t pad004[3024]; int32_t view_mode; uint8_t padBD8[52]; SfAimQuad view; } SfAimExitCamera;
    typedef struct SfAimExitAnimation { uint8_t pad00[8]; uint8_t flags; } SfAimExitAnimation;
    typedef struct SfAimExitPlayer { uint8_t pad00[8]; SfAimExitAnimation *animation; } SfAimExitPlayer;
    extern SfAimExitCamera *sfAimCamera __asm__("gCamera");
    extern SfAimExitCamera sfAimSniper __asm__("gSniperCam");
    extern SfAimExitPlayer *sfAimPlayer __asm__("gObjPlayer");
    extern int32_t sfAimWeapon __asm__("gCurrentWeapon");
    extern int32_t sfAimInterface __asm__("gInterfaceCurrentMode");
    extern int32_t sfAimSavedView __asm__("SfSniperViewFov");
    extern int32_t sfAimSavedCameraView __asm__("SfSniperViewFovTarget");
    extern uint32_t SfWord_80116654;
    extern int32_t sub_8002F598(void);
    extern void sub_8002F5D8(int32_t mode);
    extern void sfAimTarget(int32_t on, int32_t object, int32_t flags) __asm__("GameCameraSetModeTarget");
    extern void sfAimHead(int32_t on, int32_t object, int32_t flags) __asm__("GameCameraSetModeHead");
    extern void sfAimStrafe(int32_t on, int32_t object, int32_t flags) __asm__("GameCameraSetModeStrafe");
    extern uint8_t sfAimCheck(int32_t mode) __asm__("GameCameraCheckMode");
    extern void sfAimAdd(uint32_t display, SfAimExitAnimation *animation) __asm__("EGSDisplayAddAnim");
    extern void InterfaceSetMode(int32_t mode);
    int32_t mode = sub_8002F598();
    uint8_t changed = 0;

    switch (mode) {
    case 0:
        sfAimTarget(0, 0, 0);
        changed = 1;
        break;
    case 1:
        sfAimHead(0, 0, 0);
        changed = 1;
        break;
    case 2:
        if (sfAimCheck(8)) {
            if (sfAimWeapon == 12) {
                if (sfAimCamera->view_mode == 0)
                    sfAimSavedCameraView = sfAimCamera->view.word[0];
                else
                    *(SfAimQuad *)&sfAimSavedCameraView = sfAimCamera->view;
            } else if (sfAimWeapon == 13) {
                if (sfAimSniper.view_mode == 0)
                    sfAimSavedView = sfAimSniper.view.word[0];
                else
                    *(SfAimQuad *)&sfAimSavedView = sfAimSniper.view;
            }
        }
        sfAimStrafe(0, 0, 0);
        changed = 1;
        break;
    case SF_AIM_NONE:
    default:
        break;
    }
    gSniperMode = 0;
    sfAimAdd(sfAimCamera->display, sfAimPlayer->animation);
    sfAimPlayer->animation->flags &= 0xef;
    if (sfAimInterface)
        InterfaceSetMode(1);
    if (changed)
        SfWord_80116654 &= ~(1u << mode);
    mode = sub_8002F598();
    if (mode >= 0) {
        SfWord_80116654 &= ~(1u << mode);
        sub_8002F5D8(mode);
    }
}
#endif

/* Retail 0x80017904, 56 bytes. Calls the existing game-over handler only while both message latches are clear. The function name remains authored.
 * Reconstructed from US retail. */
#ifdef SF_PS1_MATCHING
void sub_80017904(void)
{
    extern uint8_t SfByte_80115CC8;
    extern uint8_t SfByte_80115CC9;
    extern void sub_80017890(void);
    if (!SfByte_80115CC9 && !SfByte_80115CC8)
        sub_80017890();
}
#endif

/* Retail 0x8001793C, 52 bytes. Timer callback that disables menu input and forwards its argument to the existing restart request. The argument is forwarded unchanged and its original name is unknown.
 * Reconstructed from US retail. */
#ifdef SF_PS1_MATCHING
void sub_8001793C(int32_t argument)
{
    extern void sub_80017844(int32_t argument);
    JoystickDeactivateMenu(1);
    sub_80017844(argument);
}
#endif

/* Retail 0x80017970, 456 bytes. Prototype SIPHON.MAP names LevelMissionFailed. Records the appropriate objective-failure bit, handles XA interruption and level-specific failure speech, displays the message and queues the restart callback. Retail uses track 269 and 200-tick message and timer intervals.
 * Reconstructed from US retail. MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) supplied prototype orientation.
 * Record fields are authored access views. Original allocation extents remain unknown. */
#ifdef SF_PS1_MATCHING
void LevelMissionFailed(int16_t reason, int32_t xa, uint8_t secondary)
{
    typedef struct SfMissionHealth { uint8_t pad00[8]; int16_t health; } SfMissionHealth;
    typedef struct SfMissionPlayer { uint8_t pad00[24]; SfMissionHealth *health; } SfMissionPlayer;
    typedef struct SfMissionObjectives { uint8_t pad00[20]; uint32_t secondary_failures; uint8_t pad18[8]; uint32_t primary_failures; } SfMissionObjectives;
    extern SfMissionPlayer *sfMissionPlayer __asm__("gObjPlayer");
    extern SfMissionObjectives *sfMissionObjectives __asm__("SfNpcObjectiveState");
    extern uint8_t gMissionFailed __asm__("SfByte_80116B24");
    extern uint8_t mMissionFailedMsgFlag __asm__("SfByte_80115CC8");
    extern uint16_t sfMissionLevel __asm__("gSysInfo");
    extern uint32_t sfMissionTick __asm__("gExeTick");
    extern uint32_t mNextTickAllowMsgMissionFailed;
    extern void SysStopXA(void);
    extern void sfMissionPlayXA(int32_t track, int32_t entity, int32_t force) __asm__("SysPlayXA");
    extern void StringObjectiveMsg(char *buffer, int16_t reason, uint8_t secondary, int32_t complete);
    extern int32_t LevelMissionCtrMsg(char *message, int32_t ticks);
    extern void sub_8001793C(int32_t argument);
    char message[32];

    if (sfMissionPlayer->health->health <= 0)
        return;
    if (!secondary) {
        if (sfMissionObjectives) {
            if (sfMissionObjectives->primary_failures & (1u << reason))
                return;
            sfMissionObjectives->primary_failures |= 1u << reason;
        }
    } else if (sfMissionObjectives) {
        if (sfMissionObjectives->secondary_failures & (1u << reason))
            return;
        sfMissionObjectives->secondary_failures |= 1u << reason;
    }
    if (!gMissionFailed)
        gMissionFailed = 1;
    if (!mMissionFailedMsgFlag)
        mMissionFailedMsgFlag = 1;
    if (xa != -1) {
        if ((uint8_t)SysSoundIsXAPlaying())
            SysStopXA();
        if (xa == -2) {
            if (sfMissionLevel == 10 || sfMissionLevel == 11 || sfMissionLevel == 12 || sfMissionLevel == 13)
                PlayerFailMission();
            else
                sfMissionPlayXA(269, 0, 1);
        } else {
            sfMissionPlayXA(xa, 0, 1);
        }
    }
    StringObjectiveMsg(message, (int16_t)reason, secondary, 0);
    if (sfMissionTick > mNextTickAllowMsgMissionFailed) {
        mNextTickAllowMsgMissionFailed = sfMissionTick + LevelMissionCtrMsg(message, 200) + 16;
        SetNextTickAllowMsgLongText(mNextTickAllowMsgMissionFailed);
    }
    SysExeTickQueueTimer((void *)(uintptr_t)sub_8001793C, 200, 0);
}
#endif

/* Retail 0x8008C10C, 588 bytes. Builds or refreshes one use-message record:
 * selects the use or locked-object callback, suppresses flashlight-dependent
 * prompts with the existing empty text, and stores TextAddMarker's handle or
 * the empty-text sentinel. The prototype embeds this logic in PickupAddUseMsg
 * in pickup.c. Retail has a separate helper with an explicit record index.
 * Callback argument views follow the prototype and the observed retail
 * object, message and runtime-pointer argument registers. Record fields and
 * the helper name remain authored. Complete allocation extents are unknown.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_8008C10C(int32_t object_id, int32_t message_id, int32_t index)
{
    typedef union SfUseFlags { uint32_t word; struct { uint8_t flags0, flags1; int16_t id; } bytes; } SfUseFlags;
    typedef struct SfUseObject { SfUseFlags flags; uint8_t pad04[30]; uint8_t state; } SfUseObject;
    typedef struct SfUseInfo { int32_t model; uint8_t pad04[48]; SfUseObject *runtime; uint8_t pad38[20]; } SfUseInfo;
    typedef struct SfUseModel { int16_t type; uint8_t pad02[18]; } SfUseModel;
    typedef struct SfUseRecord { uint16_t text_id; int16_t object_id, message_id; } SfUseRecord;
    typedef char *(*SfUseString)(int16_t object_id, int16_t message_id, SfUseObject *object);
    extern SfUseInfo *sfUseInfo __asm__("gameObjectsInfo");
    extern SfUseModel *sfUseModels __asm__("gameObjectsModelInfo");
    extern SfUseRecord sfUseRecords[] __asm__("SfHalf_80121758");
    extern SfUseString sfUseString __asm__("SfUseStringCallback");
    extern SfUseString sfLockedString __asm__("SfLockedStringCallback");
    extern int32_t gPlayerFlashlight;
    extern char SfPickupEmptyUseText[];
    extern char *sub_8008B5BC(int16_t message_id);
    extern uint32_t strlen(const char *text);
    extern uint16_t TextAddMarker(uint16_t object_id, char *text, int32_t ticks, void *sprites);
    char *text = 0;
    SfUseObject *object;
    int32_t type;
    uint8_t state;

    object = sfUseInfo[object_id].runtime;
    type = object_id == 666 ? 666 : sfUseModels[sfUseInfo[object_id].model].type;
    state = object->state;
    if (state != 11) {
        if ((state != 13 || (object->flags.word & 10) != 10) &&
            (gPlayerFlashlight ||
             (type != 120 && type != 87 && type != 121 && type != 122 && type != 123 && type != 124))) {
            if (state != 9 || !(object->flags.bytes.flags0 & 16)) {
                if (sfUseString)
                    text = sfUseString((int16_t)object_id, (int16_t)message_id, object);
            } else if (sfLockedString) {
                text = sfLockedString((int16_t)object_id,
                         object_id == 666 ? 666 : sfUseModels[sfUseInfo[object_id].model].type, object);
            }
        } else {
            text = SfPickupEmptyUseText;
        }
    } else if (!gPlayerFlashlight && type == 79) {
        text = SfPickupEmptyUseText;
    }
    if (!text)
        text = sub_8008B5BC((int16_t)message_id);
    sfUseRecords[index].text_id = strlen(text) ? TextAddMarker((uint16_t)object_id, text, -1, 0) : 65535;
}
#endif

/* Retail 0x80048B0C, 588 bytes. Computes character lower and upper heights
 * from fifteen bone frames when the animation and movement state permit it.
 * Retail excludes bones 10 and 4 in addition to the prototype's upper-height
 * exclusions. The fallback copies the complete four-word movement position.
 * The counterpart is the unnamed helper at prototype 0x8004966C in movement.c.
 * Local record fields are authored minimum access views with unknown full
 * allocation extents. Reconstructed from US retail with MrSapps/UnfilteredSyphon
 * (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t sub_80048B0C(void *argument)
{
    typedef struct SfHeightVector { int32_t x, y, z, pad; } SfHeightVector;
    typedef struct SfHeightFrame { uint8_t pad00[20]; int32_t x, y, z; } SfHeightFrame;
    typedef struct SfHeightModel { uint8_t pad00[40]; uint32_t flags; } SfHeightModel;
    typedef struct SfHeightAnimation { uint8_t pad00[8]; uint8_t flags; uint8_t pad09[7]; SfHeightModel *model; uint8_t pad14[4]; SfHeightFrame **frames; } SfHeightAnimation;
    typedef struct SfHeightMove { SfHeightVector position; uint8_t pad10[252]; SfHeightVector lower, upper; } SfHeightMove;
    typedef struct SfHeightObject { uint8_t pad00[8]; SfHeightAnimation *animation; SfHeightMove *move; uint8_t pad10[18]; uint8_t state; } SfHeightObject;
    SfHeightObject *object = (SfHeightObject *)argument;
    SfHeightVector point;
    SfHeightFrame *frame;
    int32_t minimum;
    int32_t maximum;
    int32_t i;

    if ((object->state == 1 || object->state == 2) &&
        (object->animation->model->flags & 0x400000) &&
        !(object->animation->flags & 16) && object->move != 0) {
        frame = object->animation->frames[0];
        point.x = frame->x;
        point.y = frame->y;
        point.z = frame->z;
        point.y = -point.y;
        minimum = maximum = point.y;
        for (i = 1; i < 15; i++) {
            frame = object->animation->frames[i];
            point.x = frame->x;
            point.y = frame->y;
            point.z = frame->z;
            point.y = -point.y;
            if (point.y < minimum) {
                minimum = point.y;
            } else if (maximum < point.y && i != 8 && i != 2 && i != 9 && i != 3 &&
                       i != 7 && i != 1 && i != 10 && i != 4) {
                maximum = point.y;
            }
        }
        object->move->lower.x = object->move->position.x;
        object->move->lower.y = minimum;
        object->move->lower.z = object->move->position.z;
        object->move->upper.x = object->move->position.x;
        object->move->upper.y = maximum;
        object->move->upper.z = object->move->position.z;
    } else {
        point = object->move->position;
        object->move->lower = point;
        object->move->upper = point;
    }
    return 1;
}
#endif

/* Retail 0x800284C8, 600 bytes. Enters an animation set by applying
 * each selected sequence action's set/clear flags, falling back to the set's
 * flags when no action applies, and copying the optional model header.
 * A state-1 request also clears the pending 0x100000 flag. Corresponds to
 * the unnamed prototype helper at 0x80029920 in cas.c. The retail function
 * name and minimum record access views are authored; complete extents of
 * object, state and animation records remain unknown.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_800284C8(void *object, void *set, uint8_t *request, int32_t sub)
{
    typedef struct SfEnterModel { int32_t words[8]; } SfEnterModel;
    typedef struct SfEnterAnim { uint8_t pad00[16]; SfEnterModel *model; } SfEnterAnim;
    typedef struct SfEnterAction { uint32_t events, set_flags, clear_flags, other[5]; } SfEnterAction;
    typedef struct SfEnterSlots { int32_t current, action[3], state[3]; } SfEnterSlots;
    typedef struct SfEnterQueue { uint8_t pad00[8]; SfEnterSlots slots; } SfEnterQueue;
    typedef struct SfEnterCas { uint32_t flags; uint8_t pad04[8]; SfEnterQueue *queue; void *sets; SfEnterAction *actions; } SfEnterCas;
    typedef struct SfEnterObject { uint8_t pad00[8]; SfEnterAnim *anim; uint8_t pad0c[4]; SfEnterCas *cas; } SfEnterObject;
    typedef struct SfEnterSet { uint8_t pad00[16]; uint32_t set_flags, clear_flags; uint8_t pad18[12]; SfEnterModel *model; } SfEnterSet;
    typedef struct SfEnterSequence { uint8_t pad00[6]; uint8_t actions[3]; } SfEnterSequence;
    extern SfEnterSequence *sfEnterSequence(SfEnterSet *, int32_t, int32_t) __asm__("CASGetAnimSequence");
    SfEnterSlots *slots;
    SfEnterSequence *sequence;
    SfEnterAction *action;
    uint8_t applied;

    slots = &((SfEnterObject *)object)->cas->queue->slots;
    action = ((SfEnterObject *)object)->cas->actions;
    applied = 0;
    if (action != 0 && slots->current != -1 && slots->state[slots->current] == 2) {
        sequence = sfEnterSequence((SfEnterSet *)set, request[1], sub);
        if (sequence->actions[0] != 255) {
            action = &((SfEnterObject *)object)->cas->actions[sequence->actions[0]];
            applied = 1;
            ((SfEnterObject *)object)->cas->flags |= action->set_flags;
            ((SfEnterObject *)object)->cas->flags &= ~action->clear_flags;
        }
        if (sequence->actions[1] != 255) {
            action = &((SfEnterObject *)object)->cas->actions[sequence->actions[1]];
            applied = 1;
            ((SfEnterObject *)object)->cas->flags |= action->set_flags;
            ((SfEnterObject *)object)->cas->flags &= ~action->clear_flags;
        }
        if (sequence->actions[2] != 255) {
            action = &((SfEnterObject *)object)->cas->actions[sequence->actions[2]];
            applied = 1;
            ((SfEnterObject *)object)->cas->flags |= action->set_flags;
            ((SfEnterObject *)object)->cas->flags &= ~action->clear_flags;
        }
    }
    if (!applied) {
        ((SfEnterObject *)object)->cas->flags |= ((SfEnterSet *)set)->set_flags;
        ((SfEnterObject *)object)->cas->flags &= ~((SfEnterSet *)set)->clear_flags;
    }
    if (((SfEnterSet *)set)->model != 0)
        *((SfEnterObject *)object)->anim->model = *((SfEnterSet *)set)->model;
    if (request[0] == 1 && (((SfEnterObject *)object)->cas->flags & 0x100000))
        ((SfEnterObject *)object)->cas->flags &= ~0x100000;
}
#endif

/* Retail 0x8008A0AC, 624 bytes. Builds four-vertex collision walls
 * from collected edges, offsetting each endpoint eight fixed-point units
 * along its normal. Retail selects a 384- or 64-unit wall height from the
 * third argument. Corresponds to prototype friendly.c's unnamed 0x80088BAC
 * helper, whose height is always 64. The collector's retail count and face
 * array are at +36/+40. The 84-byte polygon follows the prototype access
 * layout, including its unknown final word; no independent Data credit.
 * Original helper and local field names remain unknown.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_8008A0AC(void *object, void *collector, uint8_t high)
{
    typedef struct SfEdgeVector { int32_t x, y, z, pad; } SfEdgeVector;
    typedef struct SfEdgeFace { SfEdgeVector a, b, unknown20, normal; } SfEdgeFace;
    typedef struct SfEdgeCollector { uint8_t pad00[36]; int32_t count; SfEdgeFace *faces[16]; } SfEdgeCollector;
    typedef struct SfEdgePolygon { int32_t count; SfEdgeVector vertices[4]; int32_t nx, ny, nz, unknown50; } SfEdgePolygon;
    extern uint8_t sub_800356CC(void *object);
    extern void sub_80087E74(uint8_t *, uint8_t *, uint8_t);
    SfEdgePolygon polygon;
    SfEdgeVector a, b, normal, offset;
    SfEdgeFace **edges;
    int32_t i, count;

    if (sub_800356CC(object)) {
        count = ((SfEdgeCollector *)collector)->count;
        polygon.count = 4;
        edges = ((SfEdgeCollector *)collector)->faces;
        for (i = 0; i < count; i++) {
            a = edges[i]->a;
            b = edges[i]->b;
            normal = edges[i]->normal;
            offset.x = EGSMathFIXMul(normal.x, 8);
            offset.y = EGSMathFIXMul(normal.y, 8);
            offset.z = EGSMathFIXMul(normal.z, 8);
            a.x += offset.x;
            a.y += offset.y;
            a.z += offset.z;
            b.x += offset.x;
            b.y += offset.y;
            b.z += offset.z;
            polygon.vertices[0] = b;
            polygon.vertices[1] = a;
            polygon.vertices[2] = a;
            polygon.vertices[3] = b;
            polygon.vertices[2].y += high ? 384 : 64;
            polygon.vertices[3].y += high ? 384 : 64;
            polygon.nx = -normal.x;
            polygon.ny = -normal.y;
            polygon.nz = -normal.z;
            sub_80087E74(object, (uint8_t *)&polygon, 0);
        }
    }
}
#endif

/* Retail 0x80092590, 252 bytes. SavePlayerPreserve (prototype SIPHON.MAP
 * at 0x80090418, save.c). Retail clamps health to ten, saves health, armor,
 * weapon availability and all 26 four-byte inventory slots, and records the
 * current tick. On a level change it updates the saved level and invokes the
 * no-argument SOL snapshot helper. That helper reads the saved level itself;
 * the live argument-register value in its caller is incidental to the store.
 * Access views and local names are authored; no Data matching credit.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t SavePlayerPreserve(void)
{
    typedef struct SfPreserveSlot { uint8_t bytes[4]; } SfPreserveSlot;
    typedef struct SfPreserveHealth { uint8_t pad00[6]; uint16_t armor; int16_t health; } SfPreserveHealth;
    typedef struct SfPreserveObject { uint8_t pad00[24]; SfPreserveHealth *health; } SfPreserveObject;
    typedef struct SfPreserveState { int32_t weapon; uint32_t available; SfPreserveSlot slots[26]; uint8_t pad70[32]; uint32_t tick; uint8_t pad94[32]; uint16_t health, armor; } SfPreserveState;
    extern SfPreserveObject *sfPreservePlayer __asm__("gObjPlayer");
    extern SfPreserveState sfPreserveState __asm__("SfSaveGameState");
    extern SfPreserveSlot sfPreserveSlots[] __asm__("gWeaponState");
    extern uint8_t sfPreserveLevel[] __asm__("mLevelData");
    extern int16_t sfPreserveCurrentLevel __asm__("gSysInfo");
    extern uint32_t sfPreserveTick __asm__("gExeTick");
    extern void sfPreserveInitLevel(void) __asm__("sub_800924D0");
    extern int32_t sfPreserveWeapon __asm__("gCurrentWeapon");
    extern uint32_t sfPreserveAvailable __asm__("gWeaponsAvailable");
    int32_t i;

    if (sfPreservePlayer->health->health < 10)
        sfPreservePlayer->health->health = 10;
    sfPreserveState.health = sfPreservePlayer->health->health;
    sfPreserveState.armor = sfPreservePlayer->health->armor;
    sfPreserveState.weapon = sfPreserveWeapon;
    sfPreserveState.available = sfPreserveAvailable;
    for (i = 0; i < 26; i++)
        sfPreserveState.slots[i] = sfPreserveSlots[i];
    sfPreserveState.tick = sfPreserveTick;
    if (sfPreserveLevel[0] != sfPreserveCurrentLevel) {
        sfPreserveLevel[0] = sfPreserveCurrentLevel;
        sfPreserveInitLevel();
    }
    return 1;
}
#endif

/* Retail 0x8009268C, 380 bytes. SavePlayerRestore (prototype SIPHON.MAP
 * at 0x8009058C, save.c). Restores saved health, armor, availability and all
 * 26 inventory slots, then reselects the weapon and rebuilds player CAS state.
 * Retail additionally restores the saved-weapon view through sub_800923F8.
 * The linked object's weapon byte and kind bitfield retain the original
 * fallback selection. Record fields are authored minimum access views.
 * This true function start follows SavePlayerPreserve's return and delay
 * slot, splitting the former combined 632-byte inventory span.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t SavePlayerRestore(void)
{
    typedef struct SfRestoreSlot { uint8_t bytes[4]; } SfRestoreSlot;
    typedef struct SfRestoreHealth { uint8_t pad00[6]; uint16_t armor, health; } SfRestoreHealth;
    typedef struct SfRestoreObject { int16_t flags, id; uint8_t pad04[20]; SfRestoreHealth *health; } SfRestoreObject;
    typedef struct SfRestoreState { int32_t weapon; uint32_t available; SfRestoreSlot slots[26]; uint8_t pad70[68]; uint16_t health, armor; } SfRestoreState;
    typedef union SfRestoreWeaponBits { uint8_t weapon; struct { uint32_t weapon : 8, unknown : 4, kind : 2, rest : 18; } bits; } SfRestoreWeaponBits;
    typedef struct SfRestoreInfo { uint8_t pad00[36]; SfRestoreWeaponBits weapon; uint8_t pad28[36]; } SfRestoreInfo;
    typedef struct SfRestoreWeapon { uint8_t pad00[12]; uint32_t type : 3, cas : 3, rest : 26; uint8_t pad10[16]; } SfRestoreWeapon;
    extern SfRestoreObject *sfRestorePlayer __asm__("gObjPlayer");
    extern SfRestoreState sfRestoreState __asm__("SfSaveGameState");
    extern SfRestoreSlot sfRestoreSlots[] __asm__("gWeaponState");
    extern SfRestoreInfo *sfRestoreInfo __asm__("gameObjectsInfo");
    extern SfRestoreWeapon sfRestoreWeapons[] __asm__("gWeaponInfo");
    extern uint32_t sfRestoreAvailable __asm__("gWeaponsAvailable");
    extern int32_t sfRestoreWeapon __asm__("gCurrentWeapon");
    extern int32_t sfRestorePlayerOffset __asm__("gPlayerOffset");
    extern void sfRestoreSelect(SfRestoreObject *, int32_t, int32_t) __asm__("WeaponSelect");
    extern void sfRestoreReplace(SfRestoreObject *) __asm__("WeaponReplace");
    extern void sfRestoreCas(SfRestoreObject *, int32_t) __asm__("PlayerCASInit");
    extern void sub_800923F8(int32_t weapon);
    extern void sub_80040294(void);
    int32_t i;

    sfRestorePlayer->health->health = sfRestoreState.health;
    sfRestorePlayer->health->armor = sfRestoreState.armor;
    sfRestoreAvailable = sfRestoreState.available;
    for (i = 0; i < 26; i++)
        sfRestoreSlots[i] = sfRestoreState.slots[i];
    sfRestoreSelect(sfRestorePlayer, sfRestoreState.weapon, 1);
    sfRestoreReplace(sfRestorePlayer);
    sfRestoreCas(sfRestorePlayer,
        sfRestoreWeapons[sfRestorePlayer->id != sfRestorePlayerOffset
            ? (sfRestoreInfo[sfRestorePlayer->id].weapon.weapon
                ?: (sfRestoreInfo[sfRestorePlayer->id].weapon.bits.kind == 1 ? 19
                    : sfRestoreInfo[sfRestorePlayer->id].weapon.bits.kind == 2 ? 20 : 0))
            : sfRestoreWeapon].cas);
    sub_800923F8(sfRestoreState.weapon);
    sub_80040294();
    return 1;
}
#endif

/* Retail 0x80092308, 224 bytes. SaveObjectivesNTimersReinit restores six objective words, restores or aborts the saved countdown, and writes the optional internal timer.
 * Prototype SIPHON.MAP identifies SaveObjectivesNTimersReinit at 0x800902A4.
 * Counterpart source is save.c. Local record fields are authored access
 * views with unknown complete allocation extents and no independent Data credit.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SaveObjectivesNTimersReinit(void *argument, int32_t *timer)
{
    typedef struct SfReinitObjectives { uint8_t pad00[16]; uint32_t bits[6]; } SfReinitObjectives;
    typedef struct SfReinitSaved { uint8_t pad00[112]; uint32_t bits[6]; int32_t countdown, timer; } SfReinitSaved;
    extern SfReinitObjectives *sfReinitObjectives __asm__("SfNpcObjectiveState");
    extern SfReinitSaved sfReinitSaved __asm__("SfSaveGameState");
    extern void InterfaceCountdownAbort(void);
    extern void InterfaceCountdownReset(int32_t ticks);

    sfReinitObjectives = argument;
    if (argument != 0) {
        ((SfReinitObjectives *)argument)->bits[0] = sfReinitSaved.bits[0];
        ((SfReinitObjectives *)argument)->bits[1] = sfReinitSaved.bits[1];
        ((SfReinitObjectives *)argument)->bits[2] = sfReinitSaved.bits[2];
        ((SfReinitObjectives *)argument)->bits[3] = sfReinitSaved.bits[3];
        ((SfReinitObjectives *)argument)->bits[4] = sfReinitSaved.bits[4];
        ((SfReinitObjectives *)argument)->bits[5] = sfReinitSaved.bits[5];
    }
    if (sfReinitSaved.countdown == 0)
        InterfaceCountdownAbort();
    else if (sfReinitSaved.countdown != 0x7fffffff)
        InterfaceCountdownReset(sfReinitSaved.countdown);
    if (timer != 0)
        *timer = sfReinitSaved.timer;
}
#endif

/* Retail 0x800923E8, 16 bytes. SaveInternalTimer writes the saved internal timer word.
 * Prototype SIPHON.MAP identifies SaveInternalTimer at 0x80090384.
 * Counterpart source is save.c. Local record fields are authored access
 * views with unknown complete allocation extents and no independent Data credit.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SaveInternalTimer(uint32_t timer)
{
    typedef struct SfSavedTimer { uint8_t pad00[140]; uint32_t timer; } SfSavedTimer;
    extern SfSavedTimer sfSavedTimer __asm__("SfSaveGameState");
    sfSavedTimer.timer = timer;
}
#endif

/* Retail 0x800923F8, 48 bytes. An unnamed retail helper applies PlayerChangeWpnCAS action 37 for weapon 21. Original helper name is unknown.
 * Counterpart source is save.c. Local record fields are authored access
 * views with unknown complete allocation extents and no independent Data credit.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_800923F8(int32_t weapon)
{
    extern int16_t sfSolOffset __asm__("gPlayerOffset");
    extern void sfSolChange(int16_t id, int32_t action) __asm__("PlayerChangeWpnCAS");
    if (weapon == 21)
        sfSolChange(sfSolOffset, 37);
}
#endif

/* Retail 0x80092428, 168 bytes. SaveReturnToSOL restores saved health, armor, weapon, availability and all 26 inventory slots from mSOLState, preserving the retail weapon-21 adjustment.
 * Prototype SIPHON.MAP identifies SaveReturnToSOL at 0x80090394.
 * Counterpart source is save.c. Local record fields are authored access
 * views with unknown complete allocation extents and no independent Data credit.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SaveReturnToSOL(void)
{
    typedef struct SfReturnSlot { uint8_t bytes[4]; } SfReturnSlot;
    typedef struct SfReturnSaved { int32_t weapon; uint32_t available; SfReturnSlot slots[26]; uint8_t pad70[68]; uint16_t health, armor; } SfReturnSaved;
    typedef struct SfReturnState { int32_t weapon; uint32_t available; SfReturnSlot slots[26]; uint16_t health, armor; } SfReturnState;
    extern SfReturnSaved sfReturnSaved __asm__("SfSaveGameState");
    extern SfReturnState mSOLState;
    extern void sub_800923F8(int32_t weapon);
    int32_t i;

    sfReturnSaved.health = mSOLState.health;
    sfReturnSaved.armor = mSOLState.armor;
    sfReturnSaved.weapon = mSOLState.weapon;
    sub_800923F8(mSOLState.weapon);
    sfReturnSaved.available = mSOLState.available;
    for (i = 0; i < 26; i++)
        sfReturnSaved.slots[i] = mSOLState.slots[i];
}
#endif

/* Retail 0x800924D0, 192 bytes. An unnamed retail helper updates the highest unlocked level and copies saved health, armor, weapon, availability and all 26 slots into mSOLState. The narrow level values use the signed comparison observed in retail. Original helper name is unknown.
 * Counterpart source is save.c. Local record fields are authored access
 * views with unknown complete allocation extents and no independent Data credit.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_800924D0(void)
{
    typedef struct SfSolSlot { uint8_t bytes[4]; } SfSolSlot;
    typedef struct SfSolBits { uint32_t level : 8, weapon : 8, radar : 1, flight : 1, highest : 5, rest : 9; } SfSolBits;
    typedef struct SfSolSaved { int32_t weapon; uint32_t available; SfSolSlot slots[26]; uint8_t pad70[68]; uint16_t health, armor; } SfSolSaved;
    typedef struct SfSolState { int32_t weapon; uint32_t available; SfSolSlot slots[26]; uint16_t health, armor; } SfSolState;
    extern SfSolBits sfSolBits[] __asm__("mLevelData");
    extern SfSolSaved sfSolSaved __asm__("SfSaveGameState");
    extern SfSolState mSOLState;
    int32_t i;

    if ((int32_t)sfSolBits[0].highest < (int32_t)sfSolBits[0].level)
        sfSolBits[0].highest = sfSolBits[0].level;
    mSOLState.health = sfSolSaved.health;
    mSOLState.armor = sfSolSaved.armor;
    mSOLState.weapon = sfSolSaved.weapon;
    mSOLState.available = sfSolSaved.available;
    for (i = 0; i < 26; i++)
        mSOLState.slots[i] = sfSolSaved.slots[i];
}
#endif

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
    extern void sub_800C4AC4(void);
    extern void AdjustRunningMusicVol(void);
    extern void sfMasterSetSound(SfMasterBlock *, int16_t, int16_t, int16_t, int16_t) __asm__("SetSoundVol");
    int16_t left, right, xa_volume;
    int32_t i;
    int16_t j;

    if (gDucking != 0 && gDucking != 3 && which != 2) {
        if (gDucking == 2)
            sub_800C4AC4();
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
        sub_800C34C0(xa_volume, gLastXAPan, &left, &right, which);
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

/* Retail 0x800591FC, 652 bytes. npcGrenadeLanded (prototype SIPHON.MAP
 * at 0x8005A5DC, npc.c). Scans the active NPC slots after a grenade lands,
 * updates response flags and releases kneeling NPCs within the retail range.
 * Retail additionally remembers a close NPC and selects its warning voice
 * from the number of nearby NPCs, the voice class and random selection.
 * Preserve the observed last-iterated object's id parity for voice class 0,
 * even when it differs from the retained close object. The special voice-2
 * case uses the original retail constant. The first scan has its own local
 * index, following the prototype's inlined NPCGetFirstID helper.
 * The MAP also names npcGrenadeLandedCheck, npcAlertByScream and mGrenadeGobj.
 * Local record fields are authored minimum access views; state45's meaning
 * and full allocation extents remain unknown. No independent Data credit.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void npcGrenadeLanded(int32_t which)
{
    typedef struct SfGrenadeNpc { uint8_t pad00[32]; uint32_t flags; uint8_t pad24[33]; uint8_t state45; uint8_t pad46[2]; uint8_t awareness; uint8_t pad49[9]; uint8_t voice; } SfGrenadeNpc;
    typedef struct SfGrenadeHealth { uint8_t pad00[8]; int16_t health; } SfGrenadeHealth;
    typedef struct SfGrenadeObject { uint16_t flags, id; uint8_t pad04[8]; void *move; uint8_t pad10[8]; SfGrenadeHealth *health; SfGrenadeNpc *npc; } SfGrenadeObject;
    typedef struct SfGrenadeInfo { uint8_t pad00[52]; SfGrenadeObject *object; uint8_t pad38[20]; } SfGrenadeInfo;
    extern uint8_t npcGrenadeLandedCheck, npcAlertByScream;
    extern SfGrenadeObject *mGrenadeGobj[];
    extern SfGrenadeInfo *sfGrenadeInfo __asm__("gameObjectsInfo");
    extern int32_t npcList[];
    extern int16_t getNPCIndex;
    extern void sfGrenadeDistance(void *, void *, int32_t *) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern int32_t sfGrenadeRelease(SfGrenadeObject *) __asm__("npcRequestKneelRelease");
    extern void sfGrenadeVoice(int32_t voice, SfGrenadeObject *object, int32_t force) __asm__("SysPlayXA");
    extern int32_t rand(void);
    SfGrenadeObject *close_object;
    int32_t safe;
    SfGrenadeObject *object;
    int32_t id, i;
    void *grenade;
    int32_t distance;
    SfGrenadeNpc *npc;
    int32_t voice;

    if (!(npcGrenadeLandedCheck & (which + 1))) {
        safe = 1;
        object = 0;
        close_object = 0;
        grenade = mGrenadeGobj[which]->move;
        getNPCIndex = 0;
        {
            int32_t first;
            for (first = 0; first < 6; first++) {
                id = npcList[first];
                if (id >= 0) {
                    getNPCIndex = first + 1;
                    break;
                }
            }
        }
        while (id >= 0) {
            object = sfGrenadeInfo[id].object;
            if (object->health->health > 0 && object->npc->awareness != 0) {
                sfGrenadeDistance(object->move, grenade, &distance);
                if (distance < 2560) {
                    npc = object->npc;
                    npc->state45 = 0;
                    npc->flags = (npc->flags | 0x200000) & ~0x40000;
                    sfGrenadeRelease(object);
                    if (distance < 640) {
                        safe--;
                        close_object = object;
                    }
                }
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
        npcAlertByScream = 0;
        npcGrenadeLandedCheck |= which + 1;
        if (which == 0 && close_object != 0 && !(rand() & 1)) {
            voice = -1;
            if (close_object->npc->voice == 0)
                voice = object->id & 1;
            else if (close_object->npc->voice == 1)
                voice = 2;
            if (voice >= 0) {
                if (safe < 0) {
                    switch (voice) {
                    case 2:
                        sfGrenadeVoice(433, close_object, 0);
                        break;
                    default:
                        sfGrenadeVoice(voice + 445, close_object, 0);
                        break;
                    }
                } else if (safe == 0)
                    sfGrenadeVoice((rand() & 1) ? voice + 386 : voice + 449, close_object, 0);
            }
        }
    }
}
#endif

/* Retail 0x80093540, 668 bytes. ShadowInit (prototype SIPHON.MAP at
 * 0x80091344, shadow.c). Resets the shadow request head and all four polygon
 * data fields in each of six pool entries, then generates the 16x32 grayscale
 * shadow texture. Retail divides the radial fade term by three, as confirmed
 * by its signed constant-division sequence. Fixed-point conversion truncates
 * negative values toward zero, and the channel intensity is clamped to 0..31
 * before packing the three 5-bit channels and texture high bit.
 * The vector and polygon records are authored access views. Texture dimensions
 * describe the observed writes; full allocation extents remain unknown and
 * no independent Data credit is added. The existing host stub is preserved.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void ShadowInit(void)
{
#define SF_SHADOW_FIX(x) ((x) >= 0 ? (x) >> 12 : -(-(x) >> 12))
#define SF_SHADOW_MAX(a, b) ((a) > (b) ? (a) : (b))
#define SF_SHADOW_MIN(a, b) ((a) > (b) ? (b) : (a))
    typedef struct SfShadowVector { int32_t x, y, z, pad; } SfShadowVector;
    typedef struct SfShadowPolygon { int32_t data; uint8_t pad04[44]; } SfShadowPolygon;
    typedef struct SfShadowEntry { SfShadowPolygon polygons[4]; } SfShadowEntry;
    extern SfShadowEntry sfShadowPool[6] __asm__("mShadowPool");
    extern uint16_t sfShadowTexture[32][16] __asm__("mShadowTexture");
    extern uint32_t mShadowRequestList;
    extern void sfShadowModulus(SfShadowVector *, int32_t *) __asm__("EGSMath_VectorModulus");
    SfShadowVector point;
    int32_t length;
    int32_t i, j, intensity;

    mShadowRequestList = 0;
    for (i = 0; i < 6; i++) {
        for (j = 3; j >= 0; j--)
            sfShadowPool[i].polygons[j].data = 0;
    }
    for (i = 0; i < 32; i++) {
        for (j = 0; j < 16; j++) {
            point.x = (j - 7) << 9;
            point.y = (i - 15) << 8;
            point.z = 0;
            sfShadowModulus(&point, &length);
            intensity = SF_SHADOW_FIX((4096 - length) * 155 / 3);
            intensity = SF_SHADOW_FIX(intensity * (4096 - (__builtin_abs(point.x) < __builtin_abs(point.y)
                ? (int32_t)__builtin_abs(point.y) : (int32_t)__builtin_abs(point.x)) / 4));
            intensity = SF_SHADOW_MIN(SF_SHADOW_MAX(intensity, 0), 31);
            sfShadowTexture[i][j] = 0x8000 | intensity << 10 | intensity << 5 | intensity;
        }
    }
#undef SF_SHADOW_MIN
#undef SF_SHADOW_MAX
#undef SF_SHADOW_FIX
}
#endif

/* Retail 0x80083B1C, 732 bytes. Screen-segment clipping coordinator, kept
 * under its authored address name because no original MAP identity is known.
 * Builds two endpoint outcodes for x -150..134 and y -88..72. It computes
 * the three coordinate differences, calls the existing clipping helpers and,
 * for a single shared outside edge, collapses the two screen endpoints in
 * the original order. Zero or unhandled shared masks run both helpers; their
 * return values are intentionally ignored. Only x/y are copied on collapse.
 * The four-word difference vector retains its unwritten fourth component.
 * Local names and vector views are authored; original source attribution is
 * unknown. Reconstructed independently from the US retail executable.
 * The native draft implementation remains unchanged. */
#ifdef SF_PS1_MATCHING
void sub_80083B1C(int32_t *first, int32_t *second)
{
    extern int32_t sub_80083800(int32_t *, int32_t *, int32_t *, int32_t *);
    extern int32_t sub_8008398C(int32_t *, int32_t *, int32_t *, int32_t *);
    int32_t delta[4]; /* Only the three observed coordinate differences are written. */
    int32_t flags[2] = { 0, 0 };
    int32_t i;
    int32_t *point;
    for (i = 0; i < 2; i++) {
        point = second;
        if (i == 0) point = first;
        if (point[0] > 134) flags[i] |= 2;
        if (point[0] < -150) flags[i] |= 1;
        if (point[1] > 72) flags[i] |= 8;
        if (point[1] < -88) flags[i] |= 4;
    }
    if (!flags[0] && !flags[1]) return;
    delta[0] = first[0]-second[0];
    delta[1] = first[1]-second[1];
    delta[2] = first[2]-second[2];
    if ((flags[0] & flags[1]) != 0) {
        switch (flags[0] & flags[1]) {
        case 4:
            sub_80083800(first, second, delta, flags);
            if (first[1]<second[1]) {
                first[1]=second[1];
                first[0]=second[0];
            }
            else if (first[1]>second[1]) {
                second[1]=first[1];
                second[0]=first[0];
            }
            return;
        case 8:
            sub_80083800(first, second, delta, flags);
            if (first[1]>second[1]) {
                first[1]=second[1];
                first[0]=second[0];
            }
            else if (first[1]<second[1]) {
                second[1]=first[1];
                second[0]=first[0];
            }
            return;
        case 1:
            sub_8008398C(first, second, delta, flags);
            if (first[0]<second[0]) {
                first[1]=second[1];
                first[0]=second[0];
            }
            else if (first[0]>second[0]) {
                second[1]=first[1];
                second[0]=first[0];
            }
            return;
        case 2:
            sub_8008398C(first, second, delta, flags);
            if (first[0]>second[0]) {
                first[1]=second[1];
                first[0]=second[0];
            }
            else if (first[0]<second[0]) {
                second[1]=first[1];
                second[0]=first[0];
            }
            return;
        default: break;
        }
    }
    sub_80083800(first, second, delta, flags);
    sub_8008398C(first, second, delta, flags);
}
#endif

/* Retail 0x80030FA4, 760 bytes. Targeting movement-penalty update. The
 * prototype-oriented counterpart is func_80031C70 in target.c; it has no
 * original name in SIPHON.MAP, so the authored retail address name is kept.
 * Retail compares the saved bone/target identity, ramps the NPC penalty up to
 * 128 steps, and preserves a decaying transition through the high-bit progress
 * state. That transition divides its unsigned weighted interval by 40.
 * The movement value truncates to signed 16 bits before the profile clamp.
 * Player overrides and the original NPC activity/rate choices are retained.
 * Record layouts, new retail timing fields and unknown flag names are authored
 * access views; complete allocation extents remain unknown, with no new Data
 * credit. Native host draft and shared headers remain unchanged.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_80030FA4(void *actor)
{
    typedef struct SfMoveProfile { uint8_t opaque00[26]; int16_t maximum; uint8_t opaque1C[12]; uint16_t idle; } SfMoveProfile;
    typedef struct SfMoveTarget { int16_t id; uint8_t opaque02[2]; uint32_t flags; uint8_t opaque08[40]; SfMoveProfile *profile; uint8_t opaque34[14]; int16_t movement; uint8_t opaque44[22]; int16_t bone; uint8_t opaque5C[72]; uint32_t moveTick; int32_t progress; } SfMoveTarget;
    typedef struct SfMoveNpc { uint8_t opaque00[32]; uint32_t flags; uint8_t opaque24[46]; uint8_t active; } SfMoveNpc;
    typedef struct SfMoveActor { uint8_t opaque00[2]; int16_t id; uint8_t opaque04[16]; SfMoveTarget *target; uint8_t opaque18[4]; SfMoveNpc *npc; } SfMoveActor;
    extern int32_t gPlayerOffset;
    extern int32_t gExeTick;
    extern int16_t gSysInfo;
    extern uint8_t *sfMoveLev __asm__("gLevData");
    extern uint8_t SfByte_801168D0, SfByte_801168D1;
    SfMoveActor *rt = actor;
    SfMoveTarget *target = rt->target;
    int32_t moving = 0;
    uint32_t time;
    int32_t elapsed, rate;
    SfMoveActor *other;
    if (rt->id==gPlayerOffset) {
        other=*(SfMoveActor **)((uint8_t *)&gameObjectsInfo[target->id]+52);
        if (target->flags&2) moving=other->id==target->bone;
    } else if ((target->flags&2) && target->id==target->bone && (rt->npc->flags&256)) moving=1;
    if (moving) {
        if (rt->id!=gPlayerOffset) {
            if (target->progress<0) {
                time=target->progress&0x7fffffff;
                elapsed=gExeTick-target->moveTick;
                if (elapsed<40) target->moveTick=gExeTick-((time<<2)*(40-elapsed))/40u;
                else target->moveTick=gExeTick;
            }
            time=(uint32_t)(gExeTick-target->moveTick)>>2;
            if (time>128) time=128;
            target->progress=time;
            if ((rt->id==666 ? 666 : gameObjectsModelInfo[gameObjectsInfo[rt->id].definition_00].class_00)!=2 && !(rt->npc->flags&0x20000000)) {
                if (gSysInfo!=0 || target->id==gPlayerOffset) rate=*(int16_t *)(sfMoveLev+76);
                else rate=3;
            } else {
                rate=4;
                if (rt->npc->active!=3) rate=10;
            }
            if (SfByte_801168D0 && target->id==gPlayerOffset) rate+=6;
            target->movement=rate*time;
            if (target->movement>target->profile->maximum) target->movement=target->profile->maximum;
        } else {
            if (SfByte_801168D1) target->movement=200;
        }
    } else {
        target->movement=target->profile->idle;
        if (target->progress>=0) {
            target->progress|=0x80000000;
            target->moveTick=gExeTick;
        }
    }
}
#endif

/* Retail 0x8004A240, 796 bytes. MovementGobjInitCAS (prototype SIPHON.MAP
 * at 0x8004AD60, movement.c). Reuses or allocates the character movement state
 * with the observed 344-byte allocation request, writes the two incoming
 * initial words, clears the selected motion fields and sets the two types to
 * 5. The word at byte offset 304 is set to 0x80000001 and byte 308 is cleared.
 * Unwritten vector padding and holes remain untouched, including retail's
 * additional fields. The typed prefix follows the prototype-oriented input,
 * velocity and type accesses; unknown fields retain explicit byte offsets.
 * View/type/member names and the initial-word meanings are authored. No new
 * Data credit is added. The PS1 body returns success/failure; the existing
 * void native forwarding ABI is preserved in tools/host_compat/main_b_calls.c.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t MovementGobjInitCAS(void *actor, int32_t arg1, int32_t arg2, int32_t arg3, int32_t initial00, int32_t initial04, int32_t arg6)
{
    typedef struct SfCasVector { int32_t x, y, z, pad; } SfCasVector;
    typedef struct SfCasState {
        int32_t initial00, initial04;
        SfCasVector input, velocity;
        int32_t word28;
        SfCasVector vector2C;
        int32_t type, previousType;
        uint8_t byte44;
    } SfCasState;
    typedef struct SfCasMove { uint8_t opaque00[408]; SfCasState *state; } SfCasMove;
    typedef struct SfCasActor { uint8_t opaque00[12]; SfCasMove *move; } SfCasActor;
    extern void *sfCasMalloc(int32_t size) __asm__("EGSMemMalloc");
    SfCasMove *move;
    SfCasState **state;
    if (actor == 0) return 0;
    move = ((SfCasActor *)actor)->move;
    if (move == 0) return 0;
    state = &move->state;
    if (move->state == 0) {
        *state = sfCasMalloc(344);
        if (*state == 0) return 0;
    }
    (*state)->initial00 = initial00;
    (*state)->initial04 = initial04;
    (*state)->input.x = 0;
    (*state)->input.y = 0;
    (*state)->input.z = 0;
    (*state)->velocity.x = 0;
    (*state)->velocity.y = 0;
    (*state)->velocity.z = 0;
    (*state)->word28 = 0;
    (*state)->vector2C.x = 0;
    (*state)->vector2C.y = 0;
    (*state)->vector2C.z = 0;
    (*state)->type = 5;
    (*state)->previousType = 5;
    (*state)->byte44 = 1;
    *(uint32_t *)((uint8_t *)*state + 72) = 0;
    *(uint32_t *)((uint8_t *)*state + 76) = 0;
    *(uint32_t *)((uint8_t *)*state + 80) = 0;
    *(uint32_t *)((uint8_t *)*state + 88) = 0;
    *(uint32_t *)((uint8_t *)*state + 92) = 0;
    *(uint32_t *)((uint8_t *)*state + 96) = 0;
    *(uint32_t *)((uint8_t *)*state + 104) = 0;
    *(uint32_t *)((uint8_t *)*state + 108) = 0;
    *(uint32_t *)((uint8_t *)*state + 112) = 0;
    *(uint32_t *)((uint8_t *)*state + 116) = 0;
    *(uint32_t *)((uint8_t *)*state + 124) = 0;
    *(uint32_t *)((uint8_t *)*state + 128) = 0;
    *(uint32_t *)((uint8_t *)*state + 132) = 0;
    *(uint32_t *)((uint8_t *)*state + 140) = 0;
    *(uint32_t *)((uint8_t *)*state + 144) = 0;
    *(uint32_t *)((uint8_t *)*state + 148) = 0;
    *(uint32_t *)((uint8_t *)*state + 156) = 0;
    *(uint32_t *)((uint8_t *)*state + 160) = 0;
    *(uint32_t *)((uint8_t *)*state + 164) = 0;
    *(uint32_t *)((uint8_t *)*state + 172) = 0;
    *(uint32_t *)((uint8_t *)*state + 176) = 0;
    *(uint32_t *)((uint8_t *)*state + 180) = 0;
    *(uint32_t *)((uint8_t *)*state + 184) = 0;
    *(uint32_t *)((uint8_t *)*state + 188) = 0;
    *(uint32_t *)((uint8_t *)*state + 196) = 0;
    *(uint32_t *)((uint8_t *)*state + 200) = 0;
    *(uint32_t *)((uint8_t *)*state + 204) = 0;
    *(uint32_t *)((uint8_t *)*state + 240) = 0;
    *(uint32_t *)((uint8_t *)*state + 244) = 0;
    *(uint32_t *)((uint8_t *)*state + 248) = 0;
    *(uint32_t *)((uint8_t *)*state + 256) = 0;
    *(uint32_t *)((uint8_t *)*state + 260) = 0;
    *(uint32_t *)((uint8_t *)*state + 264) = 0;
    *(uint32_t *)((uint8_t *)*state + 272) = 0;
    *(uint32_t *)((uint8_t *)*state + 276) = 0;
    *(uint32_t *)((uint8_t *)*state + 280) = 0;
    *(uint32_t *)((uint8_t *)*state + 288) = 0;
    *(uint32_t *)((uint8_t *)*state + 292) = 0;
    *(uint32_t *)((uint8_t *)*state + 296) = 0;
    *(uint32_t *)((uint8_t *)*state + 304) = 0x80000001;
    ((uint8_t *)*state)[308] = 0;
    return 1;
}
#endif

/* Retail 0x8002DE00, 184 bytes. ObjectElectronicDestruction (prototype
 * SIPHON.MAP at 0x8002BD68, object.c). Emits smoke at the animation-frame
 * position with inverted y, optionally shows the detail definition, then uses
 * retail's shared sound-stop/timer helper. The position's padding is unwritten.
 * Local views and field names are authored; no independent Data credit.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void ObjectElectronicDestruction(void *object)
{
    typedef struct SfElectronicVector { int32_t x, y, z, pad; } SfElectronicVector;
    typedef struct SfElectronicFrame { uint8_t opaque00[20]; int32_t x, y, z; } SfElectronicFrame;
    typedef struct SfElectronicAnim { uint8_t opaque00[10]; uint8_t flags; uint8_t opaque0B; SfElectronicFrame *frame; } SfElectronicAnim;
    typedef struct SfElectronicObject { uint8_t opaque00[8]; SfElectronicAnim *anim; } SfElectronicObject;
    extern SfElectronicVector gExploDir;
    extern void sfElectronicSmoke(int32_t, SfElectronicVector *, SfElectronicVector *, int32_t, int32_t) __asm__("ParticleSmoke");
    extern void sfElectronicShow(SfElectronicAnim *) __asm__("EGSAnimShowDetailDef");
    extern void sub_8002DDBC(void *);
    SfElectronicObject *gobj=object;
    SfElectronicVector pos;
    pos.x=gobj->anim->frame->x;
    pos.y=gobj->anim->frame->y;
    pos.z=gobj->anim->frame->z;
    pos.y=-pos.y;
    sfElectronicSmoke(-1,&pos,&gExploDir,1433,1);
    if (gobj->anim->flags&8) sfElectronicShow(gobj->anim);
    sub_8002DDBC(gobj);
}
#endif

/* Retail 0x8002DEB8, 644 bytes. Breakable-object explosion and launch handler,
 * corresponding to unnamed prototype object.c func_8002CAB0. Keeps its authored
 * address name because no original MAP name is known. Applies explosion damage
 * at the y-inverted frame position. Types 61 and 102 enter movement, receive
 * the original random upward/spin impulses, lose their bullet holes, clear the
 * caller's state byte and post message 10/subtype 4 with the object's signed id.
 * Record/vector/member names are authored access views; untouched padding and
 * unknown allocations remain unclaimed, with no independent Data credit.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_8002DEB8(void *object,int16_t type,int32_t from,uint8_t *intact)
{
    typedef struct SfExplodeVector { int32_t x, y, z, pad; } SfExplodeVector;
    typedef struct SfExplodeFrame { uint8_t opaque00[20]; int32_t x, y, z; } SfExplodeFrame;
    typedef struct SfExplodeAnim { uint8_t opaque00[12]; SfExplodeFrame *frame; } SfExplodeAnim;
    typedef struct SfExplodeMove { uint8_t opaque00[112]; SfExplodeVector velocity; uint8_t opaque80[112]; SfExplodeVector rotationVelocity; } SfExplodeMove;
    typedef struct SfExplodeObject { uint8_t flags,byte01; int16_t id; uint8_t opaque04[4]; SfExplodeAnim *anim; SfExplodeMove *move; } SfExplodeObject;
    extern void sfExplodeDamage(int32_t id, void *position, uint8_t fired) __asm__("DamageExplosion");
    extern void sfExplodeMove(void *) __asm__("MovementAddGobj");
    extern void sfExplodeRemove(void *) __asm__("ObjectRemoveAndIgnoreBulletHoles");
    extern void sfExplodePost(int32_t,int32_t,int32_t,int32_t,int32_t,int32_t,int32_t,int32_t) __asm__("SysPostMessage");
    extern int32_t rand(void);
    SfExplodeObject *gobj=object;
    SfExplodeVector pos,vel;
    pos.x=gobj->anim->frame->x;
    pos.y=gobj->anim->frame->y;
    pos.z=gobj->anim->frame->z;
    pos.y=-pos.y;
    sfExplodeDamage(from,&pos,0);
    if (type==61 || type==102) {
        gobj->flags|=8;
        sfExplodeMove(gobj);
        vel.z=0;
        vel.x=0;
        vel.y=((rand()%10)*327+3276)<<5;
        gobj->move->velocity.x+=vel.x;
        gobj->move->velocity.y+=vel.y;
        gobj->move->velocity.z+=vel.z;
        vel.x=(((rand()%15)<<12)/360)<<12;
        vel.y=0;
        vel.z=(((rand()%15)<<12)/360)<<12;
        gobj->move->rotationVelocity.x+=vel.x;
        gobj->move->rotationVelocity.y+=vel.y;
        gobj->move->rotationVelocity.z+=vel.z;
        sfExplodeRemove(gobj);
        *intact=0;
        sfExplodePost(10,4,gobj->id,gobj->id,0,0,0,0);
    }
}
#endif

/* Retail 0x8007DFD4, 832 bytes. Animation aiming-mode selector. The
 * prototype-oriented animate.c counterpart is unnamed func_8007D120, so the
 * authored retail address name is retained. Rejects actions 7/9 and flagged
 * states, then chooses aim type/two-handedness from the action, weapon class
 * and pose. The weapon lookup preserves its byte class and flags24 fallback.
 * Retail action 8 additionally excludes weapon kinds 19 and 20 when enabling
 * aiming; fallback kind 0 remains allowed in that action. The final flag can
 * clear aim type 1. Plain nested branches preserve the original code without
 * a goto. Local record/type/member names are authored views and receive no
 * independent Data credit. Native drafts and shared headers are unchanged.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint8_t sub_8007DFD4(void *record)
{
    typedef struct SfAimClass { uint8_t opaque00[36]; uint32_t flags24; uint8_t opaque28[36]; } SfAimClass;
    typedef struct SfAimCharState { uint32_t flags; uint8_t opaque04[4]; uint8_t action,weaponPose; } SfAimCharState;
    typedef struct SfAimCharacter { uint8_t opaque00[2]; int16_t id; uint8_t opaque04[12]; SfAimCharState *state; } SfAimCharacter;
    typedef struct SfAimSlot { uint8_t opaque00[4]; SfAimCharacter *gobj; uint8_t opaque08[32]; int32_t aimType; uint8_t twoHanded; } SfAimSlot;
    extern SfAimClass *sfAimInfo __asm__("gameObjectsInfo");
#define SF_AIM_CLASS(id) (*(uint8_t *)&sfAimInfo[id].flags24)
#define SF_AIM_KIND(id) (sfAimInfo[id].flags24 & 0x3000)
#define SF_AIM_WEAPON(id) (SF_AIM_CLASS(id) != 0 ? SF_AIM_CLASS(id) : SF_AIM_KIND(id) != 0x1000 ? (SF_AIM_KIND(id) == 0x2000 ? 20 : 0) : 19)
    SfAimSlot *slot = record;
    SfAimCharState *state = slot->gobj->state;
    SfAimCharState *pose;
    if (state->action==7) return 0;
    if (state->flags&0x2000) return 0;
    if (state->action==9 || (state->flags&0x400)) return 0;
    if (state->action==8) {
        if ((state->flags&0x200000) && SF_AIM_WEAPON(slot->gobj->id)!=19 && SF_AIM_WEAPON(slot->gobj->id)!=20) {
            slot->aimType = 1; slot->twoHanded = 0;
        } else {slot->aimType = 0; slot->twoHanded = 0;}
    } else {
        if (SF_AIM_WEAPON(slot->gobj->id)==0 || SF_AIM_WEAPON(slot->gobj->id)==19 || SF_AIM_WEAPON(slot->gobj->id)==20) {
            if (slot->gobj->state->action==2 && !(slot->gobj->state->flags&2)) {slot->aimType = 0; slot->twoHanded = 0;}
            else {slot->aimType = 0; slot->twoHanded = 1;}
        } else {
            pose = slot->gobj->state;
            if (pose->weaponPose==2 || (pose->weaponPose==6 && (pose->flags&2))) {slot->aimType = 1; slot->twoHanded = 1;}
            else if (pose->weaponPose==6) {slot->aimType = 1; slot->twoHanded = 0;}
            else if (pose->weaponPose==3 || (pose->weaponPose==7 && (pose->flags&2))) {slot->aimType = 2; slot->twoHanded = 1;}
            else if (pose->weaponPose==7) {slot->aimType = 2; slot->twoHanded = 0;}
            else {slot->aimType = 0; slot->twoHanded = 0;}
        }
    }
    if ((slot->gobj->state->flags&0x1000000) && slot->aimType == 1) slot->aimType = 0;
    return 1;
#undef SF_AIM_WEAPON
#undef SF_AIM_KIND
#undef SF_AIM_CLASS
}
#endif

/* Retail 0x8002A0A4, 432 bytes. Ambient-sound timer callback; original MAP
 * name unknown, so its existing address name is retained. Copies the player's
 * position, visits the saved object ids and starts eligible object sounds at
 * distances below 960, stopping active ones only above 960. Equality leaves
 * state unchanged. Runtime lookup uses the full id; position lookup narrows it
 * to signed 16 bits. A nonzero count requeues the callback after five ticks,
 * including negative counts which skip the loop. Local record/member names
 * are authored views; no independent Data credit. Reconstructed from US retail
 * with the existing project's native draft as orientation. Native unchanged. */
#ifdef SF_PS1_MATCHING
void sub_8002A0A4(void *record)
{
    typedef struct SfAmbVec { int32_t x,y,z,pad; } SfAmbVec;
    typedef struct SfAmbObject { uint8_t flags,flags01; uint8_t opaque02[10]; SfAmbVec *position; } SfAmbObject;
    typedef struct SfAmbInfo { uint8_t opaque00[24]; int32_t x,y,z; uint8_t opaque24[16]; SfAmbObject *runtime; uint8_t opaque38[20]; } SfAmbInfo;
    typedef struct SfAmbQueue { int32_t word00,count; int32_t ids[12]; int32_t channel,song; } SfAmbQueue;
    extern SfAmbObject *sfAmbPlayer __asm__("gObjPlayer");
    extern SfAmbInfo *sfAmbInfo __asm__("gameObjectsInfo");
    extern void sfAmbDistance(SfAmbVec *,SfAmbVec *,int32_t *) __asm__("EGSGeometry_GetFuzzyXZDistancePoint2Point");
    extern void sfAmbStart(int32_t,int32_t,SfAmbObject *) __asm__("SfObjectStartSong");
    extern void sfAmbStop(int32_t,SfAmbObject *) __asm__("SfObjectStopSong");
    extern void sfAmbQueue(void (*)(void *),int32_t,void *) __asm__("SysExeTickQueueTimer");
    SfAmbQueue *timer=record;
    SfAmbVec pos,player;
    int32_t distance,count,i;
    SfAmbObject *object;
    int32_t id;
    if(timer->count) {
        player=*sfAmbPlayer->position;
        count=timer->count;
        for(i=0;i<count;i++) {
            id=timer->ids[i];
            object=sfAmbInfo[id].runtime;
            pos.x=sfAmbInfo[(int16_t)id].x;
            pos.y=sfAmbInfo[(int16_t)id].y;
            pos.z=sfAmbInfo[(int16_t)id].z;
            sfAmbDistance(&player,&pos,&distance);
            if((object->flags&64) && distance<960 && !(object->flags01&127)) sfAmbStart(timer->channel,timer->song,object);
            if(distance>960 && (object->flags01&127)) sfAmbStop(timer->channel,object);
        }
        sfAmbQueue(sub_8002A0A4,5,timer);
    }
}
#endif

/* Retail 0x8002A254, 76 bytes. iObjectDoMovieEx (prototype SIPHON.MAP at
 * 0x8002B328). Forces the interface off, performs the retail display callback,
 * pops state and starts the prepared movie, then sets the retail latch. The
 * extra callback/latch relative to the prototype are preserved. The movie-info
 * binding is an observed access prefix with no independent Data credit.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. Native unchanged. */
#ifdef SF_PS1_MATCHING
void iObjectDoMovieEx(void)
{
    extern void sfMovieInterfaceOff(void) __asm__("InterfaceForceOff");
    extern void sub_800CA750(void);
    extern void sfMoviePop(void) __asm__("SysStatePop");
    extern void sfMoviePlay(void *) __asm__("SysPlayMovie");
    extern uint8_t gObjectMovieInfo[148];
    extern uint8_t SfByte_80116925;
    sfMovieInterfaceOff();
    sub_800CA750();
    sfMoviePop();
    sfMoviePlay(gObjectMovieInfo);
    SfByte_80116925=1;
}
#endif

/* Retail 0x8002A2A0, 340 bytes. ObjectDoMovieEx (prototype SIPHON.MAP at
 * 0x8002B368). Formats the movie path and sets dimensions/message fields, exits
 * sniper mode through the observed camera view at offset 3356, clears stream
 * bit 0, verifies the mode is cleared and stalls for the movie callback.
 * The retained retail assertion points to the literal s/object.c (line 384),
 * giving direct source-path evidence. Its source/format/stall strings are
 * verified bound prefixes; complete allocations/ownership remain unknown.
 * Movie/camera types and member names are authored access views. No new Data
 * credit. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream
 * 8950f27, used with the author's permission) as orientation. Native unchanged. */
#ifdef SF_PS1_MATCHING
void ObjectDoMovieEx(char *name,int32_t doneMsgId,int32_t doneMsgTo,int32_t doneMsgFrom)
{
    typedef struct SfObjMovie { char name[128]; uint16_t width,height,word84,halfSize; uint8_t trueColor,doneMsgId; uint8_t opaque8A[2]; int32_t doneMsgFrom,doneMsgTo; } SfObjMovie;
    typedef struct SfMovieCamera { uint8_t opaque00[3356]; int32_t mode; } SfMovieCamera;
    extern SfObjMovie sfMovieState __asm__("gObjectMovieInfo");
    extern SfMovieCamera sfMovieSniper __asm__("gSniperCam");
    extern const char SfMovieNameFormat[8],SfMovieStallName[6],SfObjectSourceFile[11];
    extern uint32_t gSniperMode;
    extern uint8_t mSniperCameraIsActive,SfByte_80116925;
    extern uint16_t SfStreamFlags;
    extern int32_t sprintf(char *,const char *,...);
    extern void sfMovieMode(int32_t) __asm__("SniperSetMode");
    extern void sfMovieAccess(void *,int32_t,int32_t,int32_t) __asm__("CameraAccessMoveInfo");
    extern void sfMovieActivate(void *,int32_t) __asm__("CameraActivateAndDisplay");
    extern void sfMovieAssert(int32_t,void *,const char *,int32_t) __asm__("EGSDebugAssert");
    extern void sfMovieStall(const char *,int32_t,void (*)(void)) __asm__("SysStall");
    extern void iObjectDoMovieEx(void);
    SfMovieCamera *camera;
    int32_t *view;
    sprintf(sfMovieState.name,SfMovieNameFormat,name);
    sfMovieState.halfSize=40;
    sfMovieState.width=320;
    sfMovieState.height=240;
    sfMovieState.word84=0;
    sfMovieState.doneMsgId=doneMsgId;
    sfMovieState.doneMsgFrom=doneMsgFrom;
    sfMovieState.doneMsgTo=doneMsgTo;
    sfMovieState.trueColor=1;
    SfByte_80116925=0;
    if(gSniperMode) {
        sfMovieMode(0);
        view=&sfMovieSniper.mode;
        camera=(SfMovieCamera *)((uint8_t *)view-3356);
        *view=827;
        sfMovieAccess(camera,1,8,0);
        mSniperCameraIsActive=0;
        sfMovieActivate(camera,0);
        SfStreamFlags&=~1;
        if(gSniperMode) sfMovieAssert(1,0,SfObjectSourceFile,384);
    }
    sfMovieStall(SfMovieStallName,14,iObjectDoMovieEx);
}
#endif

/* Retail 0x8004FD20, 856 bytes. ParticleFireShow (prototype SIPHON.MAP at
 * 0x80050878; prototype-oriented particle.c). Uses path points when available
 * to seed a linked particle group and velocity/lifetime progression; otherwise
 * emits at the supplied position. Retail selects level 19, uses constructor
 * word 0x201010 in the fallback, raises its y by 112 for sizes at least 410,
 * and sets group byte 0x26 to 12 for type 3. The group pointer is returned.
 * The fallback reads input x before writing the constructor word and input z
 * after adjusting y, preserving the observed memory order. Path allocation
 * checks, variable division traps and the four-word velocity copy (including
 * the original unwritten vector component) remain in their retail order.
 * Path speed is a required out-parameter whose result this routine ignores.
 * Group/node/type/member names are authored views; complete allocations remain
 * unknown and no independent Data credit is added. Native drafts and shared
 * headers are unchanged. Reconstructed from US retail with MrSapps/
 * UnfilteredSyphon (upstream 8950f27, used with the author's permission) as
 * orientation. */
#ifdef SF_PS1_MATCHING
void *ParticleFireShow(int16_t id,void *position,int32_t size,int32_t type)
{
    typedef struct SfFireVec { int32_t x,y,z,pad; } SfFireVec;
    typedef struct SfFirePoint { int16_t x,y,z,pad; } SfFirePoint;
    typedef struct SfFirePath { int32_t count; SfFirePoint *points; } SfFirePath;
    typedef struct SfFireGroup { uint32_t fade; uint8_t opaque04[10]; int16_t dx,dy,dz; uint8_t opaque14[6]; int16_t wind; uint8_t opaque1C[2]; int16_t head; uint8_t opaque20[6]; uint8_t byte26,byte27; } SfFireGroup;
    typedef struct SfFireNode { uint8_t opaque00[16]; SfFireVec velocity; uint8_t opaque20[4]; int16_t state,next; uint8_t opaque28[56]; int16_t life; uint8_t opaque62[6]; } SfFireNode;
    extern int32_t gLevelGameObjCount,gParticleSmokeSize;
    extern int16_t gSysInfo;
    extern SfFireNode sfFirePool[] __asm__("SfParticlePool");
    extern uint8_t sfFirePath(int32_t,int32_t *,SfFirePath **) __asm__("LevelGetPathInfo");
    extern void sfFireColor(int32_t,int32_t) __asm__("ParticleInitLifeColorNoInfrared");
    extern SfFireGroup *sfFireExplosion(int32_t,SfFireVec *,int32_t,int32_t,int32_t,int32_t,int32_t) __asm__("iParticleExplosion");
    extern int32_t rand(void);
    int32_t pathSpeed;
    SfFirePath *path=0;
    SfFireGroup *group;
    int32_t divisor,life,i;
    SfFireNode *particle;
    if(id<gLevelGameObjCount) sfFirePath(id,&pathSpeed,&path);
    if(path!=0) {
        SfFireVec v;
        sfFireColor(16,0x808080);
        v.x=path->points[0].x;
        v.y=path->points[0].y;
        v.z=path->points[0].z;
        gParticleSmokeSize=0x41010;
        if(gSysInfo!=19 || type!=0) {
            divisor=9;
            if(gSysInfo==19) size>>=1;
            group=sfFireExplosion(-1,&v,9,type,id,size>>1,0);
        } else {
            group=sfFireExplosion(-1,&v,2,0,0,size+size/2,0);
            group->byte27=(rand()&15)+(rand()&7);
            divisor=2;
            group->fade=!(id&1) ? 0x801F7F7F : 0x80007F7F;
        }
        if(group!=0) {
            v.x=(path->points[1].x-v.x)>>4;
            v.y=(path->points[1].y-v.y)<<8;
            v.z=(path->points[1].z-v.z)>>4;
            life=1;
            for(i=group->head;i>=0;i=particle->next) {
                particle=&sfFirePool[i];
                particle->velocity=v;
                particle->life=18;
                particle->state=life;
                life+=particle->life/divisor;
            }
            group->dx=v.x;
            group->dy=v.y>>12;
            group->dz=v.z;
            group->wind=0;
        }
    } else {
        SfFireVec p;
        SfFireVec *pos=position;
        sfFireColor(16,0x808080);
        p.x=pos->x;
        gParticleSmokeSize=0x201010;
        p.y=pos->y;
        if(size>=410) p.y+=112;
        p.z=pos->z;
        group=sfFireExplosion(-1,&p,2,type,id,size,0);
        if(type==3 && group!=0) group->byte26=12;
    }
    return group;
}
#endif

/* Retail 0x80015364, 888 bytes. SysPostMessage (prototype SIPHON.MAP
 * 0x80015048; counterpart system.c). The PS1 definition uses its address alias
 * because the legacy native SysPostMessage interface widens id and priority
 * to 32 bits; native forwarding and declarations remain unchanged. Retail
 * masks both inputs to bytes, stores each into a halfword message field,
 * invokes optional sender hooks, then dispatches immediate messages or queues
 * nonduplicates. Global and level descriptors have distinct handler offsets.
 * The 65533 immediate path initializes only the local message header, leaving
 * its payload unwritten; regular object dispatch initializes all four words.
 * Retail also stores d0 into a queued message, unlike the prototype-oriented
 * counterpart. The immediate global/level handlers have no null check; only
 * sender hooks and object handlers are checked. The 100-entry capacity guard
 * precedes sender hooks and queue count is reread after callbacks. Type/member
 * and non-MAP global names are authored access views, with no Data credit or
 * full dispatch-table allocation claim (including the special index 666).
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream
 * 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_80015364(uint8_t id,uint8_t priority,int32_t from,int32_t to,int32_t d0,int32_t d1,int32_t d2,int32_t d3)
{
    typedef struct SfPostMsg { uint16_t id,priority; int32_t from,to,data[4]; } SfPostMsg;
    typedef void (*SfPostHandler)(SfPostMsg *);
    typedef void (*SfPostInit)(SfPostMsg *,int32_t,int32_t,int32_t,int32_t);
    typedef struct SfPostGlobalEntry { SfPostHandler handle; SfPostInit onPost; uint32_t word08; } SfPostGlobalEntry;
    typedef struct SfPostLevelEntry { uint32_t word00; SfPostHandler handle; SfPostInit onPost; } SfPostLevelEntry;
    typedef struct SfPostQueue { int32_t count; SfPostMsg messages[100]; } SfPostQueue;
    extern SfPostQueue SfSysMessageQueue;
    extern SfPostHandler gDispatchFunctions[];
    extern SfPostGlobalEntry SfSysGlobalMessageHandlers[];
    extern SfPostLevelEntry *SfSysLevelMessageTable;
    SfPostMsg *msg,local;
    SfPostHandler fn,*dispatch,*table;
    int32_t i;
    if(id==0 || SfSysMessageQueue.count>=100) return;
    msg=&SfSysMessageQueue.messages[SfSysMessageQueue.count];
    if(from==65535) {
        if(SfSysGlobalMessageHandlers[id].onPost!=0)
            SfSysGlobalMessageHandlers[id].onPost(msg,d0,d1,d2,d3);
    } else if(from==65534) {
        if(SfSysLevelMessageTable[id].onPost!=0)
            SfSysLevelMessageTable[id].onPost(msg,d0,d1,d2,d3);
    }
    if(priority==5) {
        if(to==65535) {
            msg->data[0]=d0;
            SfSysGlobalMessageHandlers[id].handle(msg);
        } else if(to==65534) SfSysLevelMessageTable[id].handle(msg);
        else if(to==65533) {
            local.id=id; local.priority=priority;
            local.from=from; local.to=to;
            SfSysLevelMessageTable[id].handle(&local);
        } else {
            table=gDispatchFunctions;
            if(to!=666) dispatch=&table[gameObjectsModelInfo[gameObjectsInfo[to].definition_00].class_00];
            else dispatch=&table[666];
            fn=*dispatch;
            local.id=id; local.priority=priority;
            local.from=from; local.to=to;
            local.data[0]=d0; local.data[1]=d1; local.data[2]=d2; local.data[3]=d3;
            if(fn!=0) fn(&local);
        }
        return;
    }
    for(i=0;i<SfSysMessageQueue.count;i++) {
        if(SfSysMessageQueue.messages[i].id==id &&
           SfSysMessageQueue.messages[i].from==from &&
           SfSysMessageQueue.messages[i].to==to && to!=65534) return;
    }
    msg->id=id; msg->priority=priority;
    msg->from=from; msg->to=to; msg->data[0]=d0;
    SfSysMessageQueue.count++;
}
#endif

/* Retail 0x8005653C: BASEEXT and PARK forward two words to this entry.
 * Only the low byte of the second word reaches the particle state byte. */
#ifdef SF_PS1_MATCHING
void sub_8005653C(int32_t value, int32_t byte)
{
    extern uint8_t SfByte_80116ACE;

    (void)value;
    SfByte_80116ACE = (uint8_t)byte;
}
#endif

/* Retail 0x80040B50: report 0 at the upper limit even when the step stores 13. */
#ifdef SF_PS1_MATCHING
uint8_t sub_80040B50(uint8_t up, long *value)
{
    if (up) {
        if (*value >= 13)
            goto at_limit;
        ++*value;
        if (*value < 13)
            return 1;
at_limit:
        return 0;
    }
    if (*value < 0)
        goto at_limit;
    --*value;
    return 1;
}

/* Retail 0x8008E3BC. Both record views cover only the fields accessed here. */
void sub_8008E3BC(void *object)
{
    typedef struct {
        uint8_t fields[8];
        uint8_t flags;
    } Frame;
    typedef struct {
        uint8_t flags;
        uint8_t fields[7];
        Frame *frame;
    } Object;

    if (((Object *)object)->flags & 1)
        ((Object *)object)->frame->flags &= (uint8_t)~8;
}

/* Retail 0x8008E3F0: select object sound cues from two flag bytes and the level. */
void sub_8008E3F0(uint8_t *object)
{
    extern int16_t gSysInfo;
    extern int16_t SysPlaySong(int32_t type, int32_t song, int32_t source, int32_t position);

    if (object[0] & 0x40) {
        if (object[1] & 0x80) {
            if (gSysInfo != 8) {
                SysPlaySong(0, 8, (int32_t)(uintptr_t)object, 0);
                SysPlaySong(0, 9, (int32_t)(uintptr_t)object, 0);
            } else {
                SysPlaySong(0, 19, (int32_t)(uintptr_t)object, 0);
                SysPlaySong(0, 21, (int32_t)(uintptr_t)object, 0);
            }
        } else {
            if (gSysInfo != 8) {
                SysPlaySong(0, 27, (int32_t)(uintptr_t)object, 0);
                SysPlaySong(0, 28, (int32_t)(uintptr_t)object, 0);
            } else {
                SysPlaySong(0, 30, (int32_t)(uintptr_t)object, 0);
                SysPlaySong(0, 21, (int32_t)(uintptr_t)object, 0);
            }
        }
    } else if (object[1] & 0x80) {
        SysPlaySong(0, gSysInfo != 5 ? 19 : 27, (int32_t)(uintptr_t)object, 0);
    } else {
        SysPlaySong(0, 30, (int32_t)(uintptr_t)object, 0);
    }
}

/* Retail 0x8008E51C: stop or replace the active cue; level 8 only stops it. */
void sub_8008E51C(uint8_t *object)
{
    extern int16_t gSysInfo;
    extern void SysStopSong(int32_t type, int32_t song);
    extern int16_t SysPlaySong(int32_t type, int32_t song, int32_t source, int32_t position);

    if (object[0] & 0x40) {
        if (object[1] & 0x80) {
            if (gSysInfo != 8) {
                SysStopSong(0, 9);
                SysPlaySong(0, 6, (int32_t)(uintptr_t)object, 0);
            } else {
                SysStopSong(0, 21);
            }
        } else if (gSysInfo != 8) {
            SysStopSong(0, 28);
            SysPlaySong(0, 29, (int32_t)(uintptr_t)object, 0);
        } else {
            SysStopSong(0, 21);
        }
    }
}

/* Retail 0x800C9714: display interrupt that turns off the scheduled flashlight. */
void sub_800C9714(void)
{
    extern uint8_t SfInterruptFlashlight[];
    extern uint32_t sfInterruptFlashlightOff(uint32_t slot) __asm__("EGSDisplayFlashlightOff");

    sfInterruptFlashlightOff((uint32_t)(uintptr_t)SfInterruptFlashlight);
}

/* Retail 0x800DDBDC: install the callback used by EGSDebugAssert. */
void sub_800DDBDC(void (*callback)(void))
{
    extern void (*sfAssertCallback)(void) __asm__("D_801165D4");

    sfAssertCallback = callback;
}

/* Retail 0x80040548: rebuild the seven-group weapon strip for a selection step. */
void sub_80040548(int32_t weapon, int32_t direction)
{
    extern void sub_800404D0(void);
    extern int32_t WeaponGetNextID(int32_t weapon);
    extern int32_t WeaponGetPreviousID(int32_t weapon);
    extern SfSpriteMulti SfWeaponStripMultis[];
    SfSpriteMulti *group;
    int32_t i;

    sub_800404D0();
    if (direction > 0)
        weapon = WeaponGetNextID(weapon);
    else
        weapon = WeaponGetPreviousID(weapon);
    sub_80040328(weapon);
    for (i = 0, group = SfWeaponStripMultis; i < 7; i++, group++) {
        int32_t strip_slot = i - 3;
        SpriteSetMultiXY(group, (strip_slot + direction) * 98, -80);
    }
}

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

/* Retail 0x800C37FC, prototype MAP 0x800BECD4. */
int16_t GetMasterVolume(int32_t channel)
{
    extern int16_t SfHalf_80116858[];

    return SfHalf_80116858[channel];
}

/* Retail 0x8006F818, prototype MAP 0x8006EECC. */
int32_t CollisionGobjSetModeEdgeGrab(uint8_t *object, void *probe)
{
    extern uint8_t sub_8006EC64(uint8_t *object, void *probe);
    extern void sub_8006F288(uint8_t *object, void *probe);

    sub_8006EC64(object, probe);
    *(uint32_t *)((uint8_t *)probe + 32) = (uint32_t)(uintptr_t)sub_8006F288;
    *(void **)((uint8_t *)probe + 36) = probe;
    return 1;
}

/* Retail 0x8006F854, prototype MAP 0x8006F450. */
void CollisionGobjReleaseModeGrabCAS(int16_t id, int32_t message)
{
    extern uint8_t sub_8006EC64(uint8_t *object, void *probe);

    (void)message;
    sub_8006EC64(*(uint8_t **)((uint8_t *)&gameObjectsInfo[id] + 52), 0);
}

/* Retail 0x80039600, prototype MAP 0x80039CD4. */
void JoystickGobjTeleport(void *gobj, int32_t *position, void *orientation, int32_t flags)
{
    extern int32_t gCASJoystickGobjID;
    extern void MovementGobjTeleport(uint8_t *gobj, void *position, void *direction, int32_t roll);
    extern void JoystickDirInputDeactivate(uint32_t value, int8_t flag);

    if (gobj == *(void **)((uint8_t *)&gameObjectsInfo[gCASJoystickGobjID] + 52)) {
        MovementGobjTeleport(gobj, position, orientation, flags);
        GameCameraRequestGetBehind();
        JoystickDirInputDeactivate(5, 0);
    }
}

/* Retail 0x8008C358; prototype SIPHON.MAP identifies the paired call target. */
void PickupAddUseMsg(int16_t object_id, int32_t message_id)
{
    typedef struct {
        int16_t object_id, message_id, next_text_id;
    } SfUseSlotView;
    extern int32_t SfScriptCamBusy;
    extern int16_t SfData_80116830[];
    extern int32_t SfWord_8011683C;
    extern SfUseSlotView SfHalf_8012175A[];
    extern void sub_8008C10C(int32_t object_id, int32_t message_id, int32_t index);

    if (SfScriptCamBusy) {
        int32_t queued;

        for (queued = 0; queued < 2; ++queued)
            if (SfData_80116830[queued] == -1)
                break;
        if (queued < 2)
            SfData_80116830[queued] = object_id;
    } else {
        int32_t i;

        for (i = 0; i < SfWord_8011683C; ++i)
            if (object_id == SfHalf_8012175A[i].object_id)
                return;
        if (SfWord_8011683C < 2) {
            int32_t slot = SfWord_8011683C;
            SfHalf_8012175A[slot].message_id = message_id;
            SfHalf_8012175A[slot].object_id = object_id;
            sub_8008C10C(object_id, (int16_t)message_id, slot);
            SfWord_8011683C++;
        }
    }
}

/* Retail 0x8006EC64: installs or releases grab movement mode 1. */
uint8_t sub_8006EC64(uint8_t *object, void *probe)
{
    typedef struct {
        int32_t current;
        int32_t previous;
    } SfGrabMode;
    typedef struct {
        uint8_t reserved[416];
        SfGrabMode *grab_mode;
    } SfGrabMovement;
    extern uint8_t sub_8006EB60(uint8_t *object, void *probe);
#define SF_GRAB_MOVEMENT (*(SfGrabMovement **)(object + 12))

    if (!object || !SF_GRAB_MOVEMENT || !SF_GRAB_MOVEMENT->grab_mode)
        return 0;
    if (sub_8006EB60(object, probe) == 0)
        return 0;

    if (probe == 0) {
        SfGrabMode *mode = SF_GRAB_MOVEMENT->grab_mode;
        if (mode->current == 1)
            mode->current = mode->previous;
    } else {
        SfGrabMode *mode = SF_GRAB_MOVEMENT->grab_mode;
        int32_t current = mode->current;
        if (current != 1)
            mode->previous = current;
        SF_GRAB_MOVEMENT->grab_mode->current = 1;
    }
    return 1;
#undef SF_GRAB_MOVEMENT
}

/* Retail 0x8006EB60: attaches a grab probe, preserving state for the same slot. */
uint8_t sub_8006EB60(uint8_t *object, void *probe_arg)
{
    typedef struct {
        int32_t words[4];
    } SfGrabVector;
    typedef struct SfGrabProbe {
        int32_t requested_slot;
        uint8_t use_previous_slot;
        uint8_t reserved05[27];
        void *callback;
        void *callback_arg;
        uint8_t active;
        uint8_t reserved41[3];
        SfGrabVector point;
        int32_t slot;
        SfGrabVector direction;
        int32_t timer;
    } SfGrabProbe;
    typedef struct {
        int32_t current;
        int32_t previous;
        SfGrabProbe *probe;
    } SfGrabMode;
    typedef struct {
        uint8_t reserved[416];
        SfGrabMode *grab_mode;
    } SfGrabMovement;
#define SF_PROBE_MODE ((*(SfGrabMovement **)(object + 12))->grab_mode)
    SfGrabProbe *probe = probe_arg;
    uint8_t result = 1;

    if (probe) {
        SfGrabProbe *previous = SF_PROBE_MODE->probe;
        int32_t previous_slot = -1;

        probe->timer = 0;
        if (previous)
            previous_slot = previous->slot;
        if (probe->use_previous_slot && previous_slot >= 0)
            probe->slot = previous_slot;
        else
            probe->slot = probe->requested_slot;

        if ((uint32_t)probe->slot < 15) {
            probe->callback = 0;
            probe->callback_arg = 0;
            if (probe->slot == previous_slot) {
                probe->active = previous->active;
                probe->point = previous->point;
                probe->direction = previous->direction;
            } else {
                probe->active = 0;
            }
        } else {
            probe = 0;
            result = 0;
        }
    }
    SF_PROBE_MODE->probe = probe;
    return result;
#undef SF_PROBE_MODE
}

/* Retail 0x8008BFEC: compacts the pending pickup table after removing a slot. */
void sub_8008BFEC(int32_t index)
{
    typedef struct {
        int16_t object_id;
        uint8_t armor;
        uint8_t weapon;
        int16_t amount;
        int16_t show_message;
    } SfPickupSlot;
    extern SfPickupSlot SfHalf_80121738[];
    extern int32_t SfWord_80116840;
    int32_t last;

    if (index < --SfWord_80116840) {
        int32_t next = index + 1;
        do {
            SfHalf_80121738[index].object_id = SfHalf_80121738[next].object_id;
            SfHalf_80121738[index].armor = SfHalf_80121738[next].armor;
            SfHalf_80121738[index].weapon = SfHalf_80121738[next].weapon;
            SfHalf_80121738[index].amount = SfHalf_80121738[next].amount;
            SfHalf_80121738[index].show_message = SfHalf_80121738[next].show_message;
            ++index;
            ++next;
        } while (index < SfWord_80116840);
    }
    last = SfWord_80116840;
    SfHalf_80121738[last].armor = 0;
    SfHalf_80121738[last].object_id = -1;
    SfHalf_80121738[SfWord_80116840].weapon = 0;
    SfHalf_80121738[SfWord_80116840].amount = 0;
    SfHalf_80121738[SfWord_80116840].show_message = 0;
}

/* Retail 0x8006ACEC: advances the timed gas effect and clears its flag at expiry. */
void sub_8006ACEC(void *argument)
{
    typedef struct {
        int32_t position[4];
        int32_t object_id;
        uint32_t remaining;
        uint8_t variant;
    } SfTimedEffect;
    extern uint32_t SfEffectConfig_8010C618;
    extern int32_t gPlayerOffset;
    extern uint8_t npcGrenadeLandedCheck;
    extern int32_t rand(void);
    extern int32_t sfEffectRadius(int32_t id, void *position, int32_t damage,
                                  int32_t inner, int32_t outer, int32_t kind,
                                  int32_t self) __asm__("DamageRadius");
    extern void SysExeTickQueueTimer(void *callback, int32_t delay, int32_t data);
    SfTimedEffect *effect = argument;

    if (effect->remaining != 0) {
        int32_t radius = 384 - (((200 - effect->remaining) * 3) >> 1);
        uint32_t delay;
        sfEffectRadius((int16_t)effect->object_id, effect, (SfEffectConfig_8010C618 >> 6) & 0x3ff,
                       radius, radius, 18, 1);
        delay = rand() % 3 + 2;
        if (effect->remaining >= delay) {
            effect->remaining -= delay;
        } else {
            delay = effect->remaining;
            effect->remaining = 0;
        }
        SysExeTickQueueTimer((void *)sub_8006ACEC, delay, (int32_t)(uintptr_t)effect);
    } else if (effect->variant) {
        int32_t id = effect->object_id;
        int32_t player = gPlayerOffset;
        uint8_t flags = npcGrenadeLandedCheck;
        npcGrenadeLandedCheck = id == player ? flags & ~1 : flags & ~2;
    }
}

/* Retail 0x8006AE14: starts the gas effect and schedules its first tick. */
void sub_8006AE14(int32_t object_id, void *position, uint8_t variant)
{
    typedef struct {
        int32_t x, y, z, w;
    } SfEffectVector;
    typedef struct {
        SfEffectVector position;
        int32_t object_id;
        uint32_t remaining;
        uint8_t variant;
    } SfTimedEffect;
    extern const SfEffectVector SfEffectTemplate_800120B4;
    extern SfTimedEffect SfEffectState_8011E880;
    extern uint32_t SfEffectConfig_8010C618;
    extern int32_t sfEffectRadius(int32_t id, void *position, int32_t damage,
                                  int32_t inner, int32_t outer, int32_t kind,
                                  int32_t self) __asm__("DamageRadius");
    extern int16_t sfEffectSong(int32_t type, int32_t song, int32_t source,
                                 int32_t position) __asm__("SysPlaySong");
    extern void NPCSoundGobj(int32_t type, int32_t id, void *position, int32_t value);
    extern uint8_t *sfEffectExplosion(int32_t id, void *position, int32_t vector,
                                       int32_t size, int32_t big) __asm__("ParticleExplosion");
    extern uint8_t *sfEffectFire(int32_t owner, void *position, int32_t radius,
                                  int32_t color, int32_t red, int32_t green,
                                  int32_t blue) __asm__("sub_8004FBA0");
    extern void SysExeTickQueueTimer(void *callback, int32_t delay, int32_t data);
    extern void sub_8006ACEC(void *argument);
    SfEffectVector initial;
    SfEffectVector *location = position;

    initial = SfEffectTemplate_800120B4;
    sfEffectRadius((int16_t)object_id, position, (SfEffectConfig_8010C618 >> 6) & 0x3ff,
                   384, 384, 18, 1);
    sfEffectSong(1, 29, 0, (int32_t)(uintptr_t)position);
    NPCSoundGobj(1, object_id, position, 960);
    sfEffectExplosion(-1, position, (int32_t)(uintptr_t)&initial, 1024, 0);
    sfEffectFire(-1, position, 5120, 0x203c5a14, 100, 0, 100);
    SfEffectState_8011E880.position.x = location->x;
    SfEffectState_8011E880.position.y = location->y;
    SfEffectState_8011E880.position.z = location->z;
    SfEffectState_8011E880.object_id = object_id;
    SfEffectState_8011E880.remaining = 195;
    SfEffectState_8011E880.variant = variant;
    SysExeTickQueueTimer((void *)sub_8006ACEC, 5, (int32_t)(uintptr_t)&SfEffectState_8011E880);
}

/* Retail 0x80015E80: applies a system state and its transition-side effects. */
void SfSysStateApply(int32_t state, int32_t push)
{
    extern int32_t gSystemState;
    extern int32_t SfWord_80115C80;
    extern uint32_t SfWord_80115CD4;
    extern uint8_t *gObjPlayer;
    extern uint16_t SfStreamFlags;
    extern char SfStateStallOverlay_80115CA8[];
    extern const char SfStateOverlayName_80010090[];
    extern const char SfData_80010050[];
    extern const char SfSystemSourceFile[];
    extern uint8_t SfStateOverlayBase_80146630[];
    extern void sub_8006C12C(int32_t channel);
    extern void UnpauseTerrainStream(void);
    extern void PauseTerrainStream(void);
    extern void SysStopXA(void);
    extern void sub_80082724(void);
    extern void EGSDisplayStopLevel(void);
    extern void sub_800CA618(void);
    extern int32_t DrawSync(int32_t mode);
    extern int32_t SysLoadOverlay(const char *name, void *base, uint8_t flags);
    extern void SysLoadTextureCacheOverlay(const char *name, uint32_t flags);
    extern void EGSMemSetHeap(uint32_t address);
    extern void EGSDisplayResetOTs(void);
    extern uint32_t EGSMemAvail(void);
    extern int32_t EGSDisplayMalloc(int32_t size);
    extern void SysStall(char *overlay, int32_t mode, void (*callback)(void));
    extern void sub_80015CA0(void);
    extern void EGSDebugAssert(uint8_t halt, const char *message, const char *file, int32_t line);

    gSystemState = state;
    switch (state) {
    case 0:
        sub_8006C12C(0);
        UnpauseTerrainStream();
        break;
    case 1:
    case 2:
        break;
    case 3:
        PauseTerrainStream();
        break;
    case 4:
        if (push) {
            SysStopXA();
            sub_80082724();
            SfWord_80115C80 = 0;
            if (SfWord_80115CD4) {
                gObjPlayer = 0;
                EGSDisplayStopLevel();
                sub_800CA618();
                DrawSync(0);
            }
            SysLoadOverlay(SfStateOverlayName_80010090, SfStateOverlayBase_80146630, 1);
            SysLoadTextureCacheOverlay(SfData_80010050, 0);
            if (SfWord_80115CD4) {
                sub_800CA618();
                EGSMemSetHeap(SfWord_80115CD4);
                EGSDisplayResetOTs();
                EGSDisplayMalloc(EGSMemAvail());
            }
        }
        break;
    case 5:
    case 6:
        break;
    case 7:
        if (push) {
            SfStreamFlags &= ~1;
            SysStall(SfStateStallOverlay_80115CA8, 14, sub_80015CA0);
        }
        break;
    case 8:
    case 9:
        break;
    case 10:
        if ((uint32_t)state >= 10)
            EGSDebugAssert(1, 0, SfSystemSourceFile, 1462);
        break;
    default:
        EGSDebugAssert(1, 0, SfSystemSourceFile, 1467);
        break;
    }
}

/* US retail 0x80088FB4: joins nearby friendly-edge rows with aligned normals. */
#ifdef SF_PS1_MATCHING
void sub_80088FB4(void *context)
{
    typedef struct { int32_t x, y, z, pad; } Vec;
    typedef struct Row {
        Vec end[2];
        uint8_t reserved20[16];
        Vec facing;
        uint8_t reserved40[12];
        int32_t group;
        struct Row *root, *next;
    } Row;
    typedef struct {
        uint8_t reserved00[640];
        Row rows[32];
        int32_t rowsUsed;
    } EdgeState;
    extern int32_t approxDistance(const Vec *, const Vec *) __asm__("sub_80088EFC");
    extern void exactDistance(const Vec *, const Vec *, int32_t *)
        __asm__("EGSGeometryINT_GetDistancePointToPoint");
    EdgeState *state = context;
    Row *rows = state->rows;
    int32_t count = state->rowsUsed;
    int32_t i, j;

#define SF_EDGE_NEAR(a, b) ((uint32_t)(a) - (uint32_t)(b) + 8u < 17u)
#define SF_EDGE_SAME(a, b) (SF_EDGE_NEAR((a).x, (b).x) && \
                            SF_EDGE_NEAR((a).y, (b).y) && \
                            SF_EDGE_NEAR((a).z, (b).z))
    for (i = 0; i < count; ++i) {
        rows[i].root = &rows[i];
        rows[i].next = 0;
    }
    for (i = 0; i < count; ++i) {
        Row *left = &rows[i];
        for (j = i + 1; j < count; ++j) {
            Row *right = &rows[j];
            int32_t measures[4];
            uint8_t connects;
            if (left->root == right->root || left->group != right->group)
                continue;
            if (SF_EDGE_SAME(left->end[0], right->end[0]) ||
                SF_EDGE_SAME(left->end[0], right->end[1]) ||
                SF_EDGE_SAME(left->end[1], right->end[0]) ||
                SF_EDGE_SAME(left->end[1], right->end[1])) {
                connects = 1;
            } else {
                measures[0] = approxDistance(&right->end[0], &right->end[1]);
                measures[1] = approxDistance(&left->end[0], &right->end[0]);
                measures[2] = approxDistance(&left->end[0], &right->end[1]);
                connects = 0;
                if (measures[1] + measures[2] > measures[0] + 40) {
                    measures[1] = approxDistance(&left->end[1], &right->end[0]);
                    measures[2] = approxDistance(&left->end[1], &right->end[1]);
                }
                if (measures[1] + measures[2] <= measures[0] + 40)
                    connects = 1;
                if (!connects)
                    continue;

                connects = 0;
                exactDistance(&right->end[0], &right->end[1], &measures[0]);
                exactDistance(&left->end[0], &right->end[0], &measures[1]);
                exactDistance(&left->end[0], &right->end[1], &measures[2]);
                if (measures[1] + measures[2] > measures[0] + 8) {
                    exactDistance(&left->end[1], &right->end[0], &measures[1]);
                    exactDistance(&left->end[1], &right->end[1], &measures[2]);
                }
                if (measures[1] + measures[2] <= measures[0] + 8)
                    connects = 1;
            }
            if (connects) {
                int32_t x = EGSMathFIXMul(left->facing.x, right->facing.x);
                int32_t y = EGSMathFIXMul(left->facing.y, right->facing.y);
                int32_t z = EGSMathFIXMul(left->facing.z, right->facing.z);
                measures[3] = x + y + z;
                connects = measures[3] >= 3974;
                if (connects) {
                    Row *tail = left->root;
                    Row *row;
                    while (tail->next)
                        tail = tail->next;
                    tail->next = right->root;
                    for (row = right->root; row; row = row->next)
                        row->root = left->root;
                }
            }
        }
    }
#undef SF_EDGE_SAME
#undef SF_EDGE_NEAR
}
#endif

#ifdef SF_PS1_MATCHING
/* US retail 0x8008AD30: initializes the friendly-edge cache and runs the requested group once. */
void sub_8008AD30(void *object, int32_t edge)
{
    typedef struct Vec { int32_t x, y, z, pad; } Vec;
    typedef struct ShortExtent {
        uint8_t pad_00[4];
        int16_t x;
        uint8_t pad_06[4];
        int16_t y;
        uint8_t pad_0c[4];
        int16_t z;
    } ShortExtent;
    typedef struct ModelPoint {
        uint8_t pad_00[20];
        Vec position;
    } ModelPoint;
    typedef struct Pose {
        uint8_t pad_00[8];
        const ModelPoint *secondary;
        uint8_t pad_0c[20];
        const ModelPoint *primary;
    } Pose;
    typedef struct RenderInfo {
        uint8_t pad_00[12];
        const ShortExtent *extent;
        uint8_t pad_10[8];
        const Pose *pose;
    } RenderInfo;
    typedef struct Motion {
        Vec position;
        uint8_t pad_10[80];
        Vec offset, velocity;
    } Motion;
    typedef struct Actor {
        uint8_t pad_00[8];
        const RenderInfo *render;
        const Motion *motion;
    } Actor;
    typedef struct Slot {
        uint8_t pad_00[32];
        uint8_t ready;
        uint8_t pad_21[3];
        int32_t count;
        uint8_t pad_28[68];
    } Slot;
    typedef struct FoundFace { uint8_t bytes[88]; } FoundFace;
    typedef struct Scratch {
        Slot slots[5];
        uint8_t collected;
        uint8_t pad_21d[3];
        Vec origin, extent, travel, reference, primary, secondary;
        FoundFace faces[32];
        int32_t face_count;
    } Scratch;
    extern Scratch sf_edge_scratch __asm__("SfFriendlyEdges_8010D038");
    extern int32_t FriendlyGobjGetReferenceY(uint8_t *, uint8_t);
    extern void sub_80088FB4(void *);
    extern void sub_80089440(void *, void *, void *);
    extern void sf_edge_case_3(Actor *, Scratch *) __asm__("sub_8008A31C");
    extern void sf_edge_case_4(Actor *, Scratch *) __asm__("nullsub_9");
    extern void sf_edge_case_5(Actor *, Scratch *) __asm__("sub_8008A3BC");
    extern void sf_edge_case_6(Actor *, Scratch *) __asm__("sub_8008A3DC");
    extern void sf_edge_case_7(Actor *, Scratch *) __asm__("sub_8008A3FC");
    Scratch *scratch = &sf_edge_scratch;
#define SF_EDGE_ACTOR ((Actor *)object)

    if (!scratch->collected) {
        int32_t i;
        scratch->collected = 1;
        scratch->origin = SF_EDGE_ACTOR->motion->position;
        scratch->primary.x = SF_EDGE_ACTOR->render->pose->primary->position.x;
        scratch->primary.y = SF_EDGE_ACTOR->render->pose->primary->position.y;
        scratch->primary.z = SF_EDGE_ACTOR->render->pose->primary->position.z;
        scratch->primary.y = -scratch->primary.y;
        scratch->secondary.x = SF_EDGE_ACTOR->render->pose->secondary->position.x;
        scratch->secondary.y = SF_EDGE_ACTOR->render->pose->secondary->position.y;
        scratch->secondary.z = SF_EDGE_ACTOR->render->pose->secondary->position.z;
        scratch->secondary.y = -scratch->secondary.y;
        scratch->reference = scratch->origin;
        scratch->reference.y = FriendlyGobjGetReferenceY((uint8_t *)object, 0);
        scratch->extent.x = SF_EDGE_ACTOR->render->extent->x;
        scratch->extent.y = SF_EDGE_ACTOR->render->extent->y;
        scratch->extent.z = SF_EDGE_ACTOR->render->extent->z;
        scratch->extent.y = -scratch->extent.y;
        scratch->travel.x = SF_EDGE_ACTOR->motion->offset.x + SF_EDGE_ACTOR->motion->velocity.x;
        scratch->travel.y = SF_EDGE_ACTOR->motion->offset.y + SF_EDGE_ACTOR->motion->velocity.y;
        scratch->travel.z = SF_EDGE_ACTOR->motion->offset.z + SF_EDGE_ACTOR->motion->velocity.z;
#define SF_TRUNCATE_TRAVEL(n) ((n) >= 0 ? (n) >> 12 : -(-(n) >> 12))
        scratch->travel.x = SF_TRUNCATE_TRAVEL(scratch->travel.x);
        scratch->travel.y = SF_TRUNCATE_TRAVEL(scratch->travel.y);
        scratch->travel.z = SF_TRUNCATE_TRAVEL(scratch->travel.z);
#undef SF_TRUNCATE_TRAVEL
        sub_80088FB4(scratch);
        scratch->slots[0].ready = 0;
        scratch->slots[1].ready = 0;
        scratch->slots[2].ready = 0;
        scratch->slots[3].ready = 0;
        scratch->slots[4].ready = 0;
        scratch->slots[0].count = 0;
        scratch->slots[1].count = 0;
        scratch->slots[2].count = 0;
        scratch->slots[3].count = 0;
        scratch->slots[4].count = 0;
        for (i = 0; i < scratch->face_count; ++i)
            sub_80089440(object, scratch, &scratch->faces[i]);
    }

    switch (edge) {
    case 3:
        if (!scratch->slots[0].ready) {
            scratch->slots[0].ready = 1;
            sf_edge_case_3(object, scratch);
        }
        break;
    case 4:
        if (!scratch->slots[1].ready) {
            scratch->slots[1].ready = 1;
            sf_edge_case_4(object, scratch);
        }
        break;
    case 5:
        if (!scratch->slots[2].ready) {
            scratch->slots[2].ready = 1;
            sf_edge_case_5(object, scratch);
        }
        break;
    case 6:
        if (!scratch->slots[3].ready) {
            scratch->slots[3].ready = 1;
            sf_edge_case_6(object, scratch);
        }
        break;
    case 7:
        if (!scratch->slots[4].ready) {
            scratch->slots[4].ready = 1;
            sf_edge_case_7(object, scratch);
        }
        break;
    }
#undef SF_EDGE_ACTOR
}
#endif

/* US retail 0x8008B164: queries the found edge and optionally copies its vectors. */
uint8_t sub_8008B164(void *object, int32_t edge, uint8_t take)
{
    typedef struct {
        int32_t components[4];
    } SfEdgeVector;
    typedef struct {
        SfEdgeVector position, unused_10, normal, direction;
    } SfFoundEdge;
    typedef struct {
        uint8_t pad00[104];
        SfFoundEdge *found;
    } SfEdgeSlot;
    typedef struct {
        uint8_t pad00[124];
        SfEdgeVector position, normal, direction;
    } SfEdgeOutput;
    typedef struct {
        uint8_t pad00[404];
        uint32_t edges;
        SfEdgeOutput *output;
    } SfEdgeMovement;
    extern SfEdgeSlot SfFriendlyEdges_8010D038[];
    extern void sub_8008AD30(void *object, int32_t edge);
#define SF_EDGE_MOVEMENT (*(SfEdgeMovement **)((uint8_t *)object + 12))
    SfFoundEdge *found = 0;
    int32_t mode = 0;
    SfEdgeSlot *slots = SfFriendlyEdges_8010D038;
    SfEdgeMovement *movement;
    SfEdgeOutput *output;

    if (edge == 15) {
        mode = 1;
        edge = 6;
    } else if (edge == 14) {
        mode = 2;
        edge = 6;
    } else if (edge == 6) {
        mode = 3;
    }
    sub_8008AD30(object, edge);
    /* The retail caller contract requires a live object and movement state here. */
    movement = SF_EDGE_MOVEMENT;
    if (!(movement->edges & (1U << edge)))
        goto no_edge;
    if (!object)
        goto no_edge;
    if (movement) {
        if (!movement->output)
            goto no_edge;
        output = movement->output;

        switch (edge) {
        case 3:
            found = slots[0].found;
            break;
        case 4:
            found = slots[1].found;
            break;
        case 5:
            found = slots[2].found;
            break;
        case 6:
            if ((mode == 1 && (SF_EDGE_MOVEMENT->edges & 0x8000)) ||
                (mode == 2 && (SF_EDGE_MOVEMENT->edges & 0x4000)) || mode == 3)
                found = slots[3].found;
            break;
        case 7:
            found = slots[4].found;
            break;
        }
        if (!found)
            goto no_edge;
        if (!take)
            return 1;
        output->position = found->position;
        output->normal = found->normal;
        output->direction = found->direction;
        return 1;
    }
no_edge:
    return 0;
#undef SF_EDGE_MOVEMENT
}

/* US retail 0x80088154: dispatches proximity and hit queries for a friendly object. */
int32_t sub_80088154(void *gobj)
{
    typedef struct {
        int32_t x, y, z, w;
    } SfHotboxPoint;
    typedef struct {
        union {
            int32_t (*xz)(uint8_t **node, void *query, uint8_t *hit);
            int32_t (*box)(void *node, void *query, uint8_t *hit);
        } test;
        uint8_t opaque04[4];
        SfHotboxPoint point;
        void *self;
        int32_t radius;
        uint8_t opaque20[108];
    } SfHotboxQuery;
    typedef struct {
        int16_t sector;
        int32_t type;
        uint8_t flags;
        SfHotboxQuery proximity, hit;
    } SfHotboxRequest;
    extern int16_t gGabeSector;
    extern int32_t FriendlyGobjGetReferenceY(uint8_t *gobj, uint8_t use_move);
    extern int32_t CobjHandleHotBoxXZ(uint8_t **node, void *query, uint8_t *hit);
    extern int32_t CobjHandleHotBox(void *node, void *query, uint8_t *hit);
    extern int32_t sub_80075B08(SfHotboxRequest *request);
    SfHotboxPoint point = **(SfHotboxPoint **)((uint8_t *)gobj + 12);
    SfHotboxRequest request;

    point.y = FriendlyGobjGetReferenceY(gobj, 1) + 105;
    request.sector = gGabeSector;
    request.type = 4;
    request.flags = 0;
    request.proximity.test.xz = CobjHandleHotBoxXZ;
    request.proximity.point = point;
    request.proximity.self = gobj;
    request.proximity.radius = 9600;
    request.hit.test.box = CobjHandleHotBox;
    request.hit.point = point;
    request.hit.self = gobj;
    request.hit.radius = 2560;
    sub_80075B08(&request);
    return 0;
}

/* US retail 0x8006AAF0: applies explosion damage, particles, sound flags and camera shake. */
void DamageExplosion(int32_t id, void *position, uint8_t fired)
{
    typedef struct {
        int32_t x, y, z, w;
    } SfExplosionVec;
    typedef struct {
        uint8_t pad00[82];
        uint8_t effect_mode;
    } SfDamageAnim;
    typedef struct {
        uint8_t pad00[28];
        SfDamageAnim *anim;
    } SfDamageRuntime;
    typedef struct {
        uint8_t pad00[52];
        SfDamageRuntime *runtime;
        uint8_t pad38[20];
    } SfDamageObject;
    extern SfDamageObject *sfExplosionObjects __asm__("gameObjectsInfo");
    extern const SfExplosionVec sfExplosionDir __asm__("SfEffectTemplate_800120B4");
    extern const SfExplosionVec SfExplosionShake_800120C4;
    extern uint32_t SfWord_8010C5F8;
    extern int32_t gPlayerOffset;
    extern uint8_t npcGrenadeLandedCheck;
    extern void sfExplosionWeaponFired(int32_t id, int32_t weapon) __asm__("WeaponDoFiredCallback");
    extern int32_t DamageRadius(int32_t id, int32_t *position, int32_t damage,
                               int32_t inner, int32_t outer, int32_t kind, int32_t self);
    extern void ParticleExplosion(int32_t id, int32_t *position, int32_t *direction,
                                  int32_t size, int32_t count);
    extern void sub_8004FBA0(int32_t id, int32_t *position, int32_t radius, uint32_t color,
                            int32_t a4, int32_t a5, int32_t a6);
    extern void GameCameraShakeStart(uint8_t *shake, int32_t magnitude, int32_t duration,
                                    int32_t *amplitude, uint8_t *frame, int32_t *position);
    SfExplosionVec direction = sfExplosionDir;
    SfExplosionVec shake = SfExplosionShake_800120C4;
    int32_t inner = 640;
    int32_t outer = 640;
    int32_t apply;
    int32_t damaged;

    if (fired) {
        sfExplosionWeaponFired(id, 19);
        if (id != -1) {
            SfDamageAnim *anim = sfExplosionObjects[id].runtime->anim;
            if (anim && anim->effect_mode == 9) {
                inner = 320;
                outer = 320;
            }
        }
    }
    apply = 1;
    damaged = DamageRadius((int16_t)id, position, (SfWord_8010C5F8 >> 6) & 0x3ff,
                           inner, outer, 17, apply);
    if (damaged > 0 || !fired)
        ParticleExplosion(666, position, &direction.x, 4096, apply);
    else
        ParticleExplosion(-1, position, &direction.x, 4096, apply);
    if (damaged > 0)
        sub_8004FBA0(-1, position, 4096, (uint32_t)-1, 0, 50, 75);
    GameCameraShakeStart(0, 5, 1, &shake.x, 0, position);
    if (fired) {
        int32_t player = gPlayerOffset;
        uint8_t flags = npcGrenadeLandedCheck;
        npcGrenadeLandedCheck = id == player ? flags & ~1 : flags & ~2;
    }
}

/* US retail 0x80017BB0: reports a mission failure, with a level-specific voice cue. */
void sub_80017BB0(void)
{
    extern uint8_t SfByte_80116B24;
    extern uint16_t sfMissionLevel __asm__("gSysInfo");
    extern const char *SfMissionFailureMessage_801162EC;
    extern void StringMissionFailedMsg(void);
    extern void LevelObjectivesIncomplete(const char *message);
    extern void SysPlayXA(int32_t track, void *entity, int32_t force);
    uint16_t level;

    if (SfByte_80116B24) {
        StringMissionFailedMsg();
    } else {
        level = sfMissionLevel;
        if ((uint32_t)(level - 10) >= 2 && (uint32_t)(level - 12) >= 2)
            SysPlayXA(76, 0, 1);
        LevelObjectivesIncomplete(SfMissionFailureMessage_801162EC);
    }
}

/* US retail 0x80017C24: records an objective completion and shows its notification. */
void LevelObjectiveComplete(int16_t objective)
{
    typedef struct {
        uint8_t pad00[8];
        uint8_t mode;
    } SfObjectiveAction;
    typedef struct {
        uint8_t pad00[8];
        int16_t count;
    } SfObjectiveList;
    typedef struct {
        uint8_t pad00[16];
        SfObjectiveAction *action;
        uint8_t pad14[4];
        SfObjectiveList *list;
    } SfObjectivePlayer;
    typedef struct {
        uint8_t pad00[16];
        uint32_t notified;
        uint8_t pad14[4];
        uint32_t reported;
    } SfObjectiveStatus;
    extern SfObjectivePlayer *sfObjectivePlayer __asm__("gObjPlayer");
    extern SfObjectiveStatus *sfObjectiveStatus __asm__("SfNpcObjectiveState");
    extern char *sfObjectiveReminder __asm__("SfWord_801162E0");
    extern uint8_t SfByte_80116B24;
    extern uint32_t gExeTick;
    extern void sub_80017ED8(int32_t objective, int32_t source);
    extern void StringObjectiveMsg(char *msg, int32_t objective, uint32_t primary, uint32_t secondary);
    extern uint32_t TextStatusMessage(const char *msg, int32_t ticks);
    extern int32_t LevelMissionCtrMsg(char *msg, int32_t ticks);
    extern size_t strlen(const char *msg);
    char message[32];
    int32_t duration;

    if (sfObjectivePlayer->list->count > 0) {
        if (sfObjectiveStatus) {
            uint32_t mask = 1U << objective;
            if (!(sfObjectiveStatus->reported & mask))
                sub_80017ED8(objective, -1);
            sfObjectiveStatus->notified |= mask;
        }
        StringObjectiveMsg(message, objective, 1, 1);
        duration = strlen(message) * 2 + 24;
        SetNextTickAllowMsgLongText(gExeTick + duration + 16);
        TextStatusMessage(message, duration);
        if (!SfByte_80116B24 && sfObjectivePlayer->list->count > 0 &&
            sfObjectivePlayer->action->mode != 6) {
            LevelMissionCtrMsg(sfObjectiveReminder, strlen(sfObjectiveReminder) * 2 + 24);
            SaveCreateContinue();
        }
    }
}
#endif

/* US retail 0x8002AFF0: dispatches events for fire-effect objects. */
#ifdef SF_PS1_MATCHING
void sub_8002AFF0(void *event)
{
    typedef struct {
        int32_t x, y, z, pad;
    } SfEffectVector;
    typedef struct {
        uint8_t flags;
        uint8_t pad01;
        int16_t id;
        uint8_t pad04[4];
        uint8_t *runtime;
        uint8_t pad0c[12];
        uint8_t *health;
        uint8_t pad1c[7];
        uint8_t effect_flags;
    } SfEffectObject;
    typedef struct {
        int32_t model;
        uint8_t pad04[48];
        SfEffectObject *object;
        uint8_t pad38[20];
    } SfEffectLevelObject;
    typedef struct {
        int16_t class_id;
        uint8_t pad02[18];
    } SfEffectModel;
    extern SfEffectLevelObject *sfEffectObjects __asm__("gameObjectsInfo");
    extern SfEffectModel *sfEffectModels __asm__("gameObjectsModelInfo");
    extern SfEffectObject *sfEffectPlayer __asm__("gObjPlayer");
    extern uint8_t gPlayerOnFireFlag;
    extern uint32_t sfEffectPlayerOffset __asm__("gPlayerOffset");
    extern void *ParticleFireShow(int16_t, void *, int32_t, int32_t);
    extern void ParticleFireHide(int16_t);
    extern void sub_8002AF78(void *);
    extern void sub_8002AFB4(void *);
    extern void SfInitFireObject_8014F5CC(void *, int32_t);
    extern void SysPostMessage(int32_t, int32_t, int32_t, int32_t,
                               int32_t, int32_t, int32_t, int32_t);
    SfEffectObject *obj = sfEffectObjects[*(int32_t *)((uint8_t *)event + 8)].object;
    int32_t class_id = obj->id == 666 ? 666 :
        sfEffectModels[sfEffectObjects[obj->id].model].class_id;
    SfEffectVector pos;
    int32_t size, type;

    switch (*(uint16_t *)event) {
    case 6:
        CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)obj, 1, 0, 0, 1);
        pos.x = *(int32_t *)(*(uint8_t **)(obj->runtime + 12) + 20);
        pos.y = *(int32_t *)(*(uint8_t **)(obj->runtime + 12) + 24);
        pos.z = *(int32_t *)(*(uint8_t **)(obj->runtime + 12) + 28);
        pos.y = -pos.y;
        obj->flags = (obj->flags & 0x7f) | 0x40;
        type = 0;
        switch (class_id) {
        case 48: size = 2457; break;
        case 37: size = 2048; break;
        case 90: size = 300; type = 3; break;
        case 39: size = 1228; break;
        default: return;
        }
        ParticleFireShow(obj->id, &pos, size, type);
        sub_8002AF78(obj);
        break;
    case 5:
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)obj);
        obj->flags &= ~0x40;
        if (class_id == 48 || class_id == 37 || class_id == 39 || class_id == 90) {
            ParticleFireHide(obj->id);
            sub_8002AFB4(obj);
        }
        break;
    case 26:
        if (*(int16_t *)(sfEffectPlayer->health + 8) > 0 && !gPlayerOnFireFlag)
            SysPostMessage(13, 4, 666, sfEffectPlayerOffset, 0, 0, 0, 0);
        break;
    case 42:
        if (*(int16_t *)(obj->health + 8) > 0)
            break;
        /* Fall through when the object is already out of health. */
    case 20:
        obj->effect_flags |= 2;
        *(int16_t *)(obj->health + 8) = -1;
        break;
    case 2:
        SfInitFireObject_8014F5CC(obj, class_id);
        break;
    default:
        break;
    }
}
#endif

/* US retail 0x8008DE28: dispatches computer-object events. */
#ifdef SF_PS1_MATCHING
void sub_8008DE28(void *event_ptr)
{
    typedef struct {
        uint16_t id;
        uint16_t pad02;
        int32_t source;
        int32_t object;
        uint32_t *saved_flags;
    } SfComputerEvent;
    typedef struct {
        uint8_t flags;
        uint8_t pad01;
        int16_t id;
        uint8_t pad04[4];
        uint8_t *runtime;
        uint8_t pad0c[12];
        uint8_t *health;
    } SfComputerObject;
    typedef struct {
        int32_t model;
        uint8_t pad04[48];
        SfComputerObject *object;
        uint8_t pad38[20];
    } SfComputerLevelObject;
    typedef struct {
        int16_t class_id;
        uint8_t pad02[18];
    } SfComputerModel;
    extern SfComputerLevelObject *sfComputerObjects __asm__("gameObjectsInfo");
    extern SfComputerModel *sfComputerModels __asm__("gameObjectsModelInfo");
    extern int16_t gSysInfo;
    extern uint8_t (*sfComputerBomb)(int16_t) __asm__("SfBombCallback");
    extern char *(*sfComputerLockedText)(int16_t) __asm__("SfLockedStringCallback");
    extern void (*sfComputerMovieDone)(int16_t) __asm__("gObjectMovieDoneCallback");
    extern void PickupRemoveUseMsg(int16_t);
    extern void sfComputerDestroy(void *, int32_t) __asm__("ObjectElectronicDestruction");
    extern int32_t sub_8008BEA0(int16_t);
    extern int32_t rand(void);
    extern int16_t SysPlaySong(int32_t, int32_t, int32_t, int32_t);
    extern void UseObject(int16_t);
    extern uint16_t TextStatusMessage(char *, int32_t);
    extern void SfInitComputerObject_8014EE38(void *, int32_t);
    SfComputerEvent *event = event_ptr;
    SfComputerObject *obj = sfComputerObjects[event->object].object;
    int32_t class_id = obj->id == 666 ? 666 :
        sfComputerModels[sfComputerObjects[obj->id].model].class_id;

    switch (event->id) {
    case 6:
        obj->flags |= 0x40;
        CobjAddBulletCollisionBoxGobj(obj, 1, 0, 0);
        if (!(obj->flags & 1))
            CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)obj, 1, 0, 1, 1);
        break;
    case 5:
        obj->flags &= ~0x40;
        CobjRemoveBulletCollisionBoxGobj(obj);
        if (!(obj->flags & 1))
            CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)obj);
        break;
    case 18:
        if (!(*(uint32_t *)obj & 0xa0)) {
            PickupAddUseMsg(obj->id, 1);
            if (!(obj->flags & 8))
                SysPostMessage(21, 4, obj->id, gPlayerOffset, 0, 0, 0, 0);
        }
        break;
    case 19:
        if (!(obj->flags & 0x20))
            goto remove_pickup;
        break;
    case 41:
        *event->saved_flags = obj->flags;
        break;
    case 42:
        obj->flags = *event->saved_flags;
        /* Restored objects still run the health-dependent path. */
    case 13:
        if (*(int16_t *)(obj->health + 8) > 0)
            break;
        if (!(obj->flags & 0x80)) {
            obj->flags |= 0x80;
            sfComputerDestroy(obj, event->source);
            if (!(uint8_t)sub_8008BEA0(obj->id))
                break;
remove_pickup:
            PickupRemoveUseMsg(obj->id);
            if (!(obj->flags & 8))
                SysPostMessage(25, 3, obj->id, gPlayerOffset, 0, 0, 0, 0);
        } else if (obj->runtime[10] & 8) {
            EGSAnimShowDetailDef((SfAnimDetail *)obj->runtime);
        }
        break;
    case 20:
    case 27:
        if (obj->flags & 0x10)
            obj->flags &= ~0x10;
        break;
    case 21:
    case 39:
        if (!(obj->flags & 0x10)) {
            uint8_t use;
            if (obj->flags & 0x20)
                break;
            if ((obj->flags & 0x80) && gSysInfo == 8)
                break;
            obj->flags |= 0x20;
            use = 1;
            if (sfComputerBomb)
                use = sfComputerBomb(obj->id);
            SysPlaySong(2, rand() & 1 ? 33 : 34, (int32_t)(uintptr_t)obj, 0);
            if (use == 1)
                ObjectRefMultiSYSPOSTMSG0(obj->id, 21, 3);
            UseObject(obj->id);
        } else if (sfComputerLockedText) {
            char *message = sfComputerLockedText(obj->id);
            if (message)
                TextStatusMessage(message, 0);
        }
        break;
    case 45:
        if (sfComputerMovieDone && (obj->flags & 0x20))
            sfComputerMovieDone(obj->id);
        break;
    case 2:
        SfInitComputerObject_8014EE38(obj, class_id);
        break;
    default:
        break;
    }
}
#endif

/* US retail 0x80039410: samples the weapon-select buttons and passes the held state and direction to InterfaceWeaponSelect. */
#ifdef SF_PS1_MATCHING
int32_t sub_80039410(const uint8_t *input)
{
    typedef struct {
        uint8_t unused[40];
        int32_t previous_bit, next_bit;
    } SfWeaponPadBinding;
    extern int32_t EGSDeviceControllerRead(void *out, uint32_t port);
    extern void InterfaceWeaponSelect(uint8_t held, int32_t direction);
    extern uint16_t SfHalf_80115EDE;
    extern int32_t gJoyMap[9];
#define SF_PAD_MASK(base, index) ({ \
        uint8_t *bits = (base); \
        int32_t n = (index); \
        uint32_t offset = (uintptr_t)bits & 3; \
        int32_t word; \
        uint32_t mask; \
        if (offset != 0) { \
            n += offset * 8; \
            bits = (uint8_t *)((uintptr_t)bits & ~(uintptr_t)3); \
        } \
        word = n >> 5; \
        mask = 1u << (n & 31); \
        ((uint32_t *)bits)[word] & mask; \
    })
    uint8_t *pad;
    int32_t direction = 0;
    uint32_t slot;
    uint8_t held;

    EGSDeviceControllerRead(&pad, 0);
    if (SfHalf_80115EDE != *(uint16_t *)(pad + 4)) {
        uint8_t *buttons = pad + 4;
        uint8_t previous = SF_PAD_MASK(buttons, ((const SfWeaponPadBinding *)input)->previous_bit);
        uint8_t next = SF_PAD_MASK(buttons, ((const SfWeaponPadBinding *)input)->next_bit);
        if (previous) {
            if (!next)
                direction = -1;
        } else if (next) {
            direction = 1;
        }
        SfHalf_80115EDE = *(uint16_t *)(pad + 4);
    }

    for (slot = 0; slot < 9; ++slot) {
        if (gJoyMap[slot] == 8)
            break;
    }
    held = 0;
    if (slot < 9) {
        uint8_t *buttons = pad + 4;
        if (SF_PAD_MASK(buttons, slot) && !SF_PAD_MASK(buttons, 11)) {
            held = 1;
            if (pad[0] != 255)
                goto select;
        }
        held = 0;
    }
select:
    InterfaceWeaponSelect(held, direction);
    return 1;
#undef SF_PAD_MASK
}
#endif

/* US retail 0x80096708: checks a movement segment against a plane and records the corrected contact offset. */
#ifdef SF_PS1_MATCHING
void sub_80096708(uint8_t *record)
{
    typedef struct { int32_t x, y, z, pad; } SfPlaneVector;
    typedef struct {
        uint8_t unused00[8];
        const int16_t *normal;
        uint8_t unused0c[8];
        const int16_t *origin;
    } SfContactPlane;
    typedef struct {
        SfPlaneVector origin;
        int32_t clearance;
        SfPlaneVector travel;
        const SfContactPlane *plane;
        int32_t upper_limit, lower_limit, unused30, correction_limit;
        uint8_t hit;
        int32_t offset_dot, approach_dot;
        SfPlaneVector contact;
    } SfPlaneContact;
    extern int32_t EGSMathFIXDiv(int32_t numerator, int32_t denominator);
    SfPlaneContact *context = (SfPlaneContact *)record;
    SfPlaneVector normal, travel, offset, correction, contact;
    struct { int32_t approach, depth, fraction; } projection;
    int32_t clearance, approach, limit, depth, depth_xy, depth_z;

#define SF_WHOLE_FIXED(value) ((value) >= 0 ? (value) >> 12 : -(-(value) >> 12))
    context->hit = 0;
    normal.x = context->plane->normal[0];
    normal.y = context->plane->normal[1];
    normal.z = context->plane->normal[2];
    travel.x = SF_WHOLE_FIXED(context->travel.x);
    travel.y = SF_WHOLE_FIXED(context->travel.y);
    travel.z = SF_WHOLE_FIXED(context->travel.z);
    projection.approach = -(travel.x * normal.x + travel.y * normal.y + travel.z * normal.z);
    if (projection.approach < -21696)
        return;

    offset.x = context->origin.x - context->plane->origin[0];
    offset.y = context->origin.y - context->plane->origin[1];
    offset.z = context->origin.z - context->plane->origin[2];
    depth_xy = offset.x * normal.x + offset.y * normal.y;
    depth_z = offset.z * normal.z;
    offset.x = (int32_t)((uint32_t)offset.x << 12);
    offset.y = (int32_t)((uint32_t)offset.y << 12);
    offset.z = (int32_t)((uint32_t)offset.z << 12);
    clearance = (int32_t)((uint32_t)context->clearance << 12);
    projection.depth = depth_xy + depth_z;
    if (context->upper_limit < projection.depth - projection.approach - clearance)
        return;
    if (projection.depth < -context->lower_limit)
        return;

    context->hit = 1;
    approach = projection.approach;
    limit = context->correction_limit;
    depth = projection.depth;
    context->offset_dot = depth;
    context->approach_dot = approach;
    if (limit >= approach) {
        correction.x = EGSMathFIXMul(normal.x, approach - depth);
        correction.y = EGSMathFIXMul(normal.y, projection.approach - projection.depth);
        correction.z = EGSMathFIXMul(normal.z, projection.approach - projection.depth);
        contact.x = context->travel.x + correction.x;
        contact.y = context->travel.y + correction.y;
        contact.z = context->travel.z + correction.z;
    } else {
        int32_t fraction = EGSMathFIXDiv(depth, approach);
        int32_t x = context->travel.x;
        int32_t y, fraction_y, contact_x;
        projection.fraction = fraction;
        contact_x = EGSMathFIXMul(x, fraction);
        y = context->travel.y;
        fraction_y = projection.fraction;
        contact.x = contact_x;
        contact.y = EGSMathFIXMul(y, fraction_y);
        contact.z = EGSMathFIXMul(context->travel.z, projection.fraction);
    }
    context->contact.x = offset.x + contact.x;
    context->contact.y = offset.y + contact.y;
    context->contact.z = offset.z + contact.z;
#undef SF_WHOLE_FIXED
}

/* US retail animation callback at 0x80024654. Its table entries share one guarded three-byte reset. */
void sub_80024654(int16_t id)
{
    typedef struct {
        uint8_t unused[29];
        uint8_t state[3];
    } ResetState;
    typedef struct {
        uint8_t unused[416];
        ResetState *state;
    } ResetAnimation;
    typedef struct {
        uint8_t unused[12];
        ResetAnimation *animation;
    } ResetRuntime;
    typedef struct {
        uint8_t unused[52];
        ResetRuntime *runtime;
        uint8_t tail[20];
    } ResetObject;
    extern ResetObject *sfResetObjects __asm__("gameObjectsInfo");
    ResetRuntime *runtime = sfResetObjects[id].runtime;
    if (runtime) {
        ResetAnimation *animation = runtime->animation;
        if (animation) {
            ResetState *state = animation->state;
            if (state) {
                state->state[0] = 0;
                state->state[1] = 0;
                state->state[2] = 0;
            }
        }
    }
}

/* US retail save-block accessor at 0x800932AC. */
void sub_800932AC(uint32_t **block, uint32_t *size, uint32_t *word)
{
    extern uint32_t SfSaveBlockView[64];
    *block = SfSaveBlockView;
    *size = sizeof(SfSaveBlockView);
    if (word)
        *word = SfSaveBlockView[32];
}

/* US retail save-block writer at 0x80092FF8. */
void sub_80092FF8(void)
{
    typedef struct { uint8_t b[4]; } SaveSlot;
    typedef struct {
        uint32_t level : 8, weapon : 8, radar : 1, flight : 1, highest : 5;
        uint32_t stereo : 1, ambient : 6, systemFlag : 1, unused : 1;
    } SaveBits;
    typedef struct {
        uint16_t health, armor;
        SaveBits bits;
        uint8_t volume[3], joyMap[8], unused;
        uint32_t weaponsAvailable;
        SaveSlot weapons[25];
        uint16_t screen[2];
        uint32_t savedWord;
        uint8_t tail[0x74];
        uint32_t xorSum, sum;
    } SaveBlock;
    typedef union {
        SaveBlock fields;
        uint32_t words[64];
    } SaveView;
    typedef struct {
        int32_t weapon;
        uint32_t weaponsAvailable;
        SaveSlot weapons[26];
        uint8_t tail[0x44];
        uint16_t health, armor;
    } ContinueState;
    extern SaveView sfSaveView __asm__("SfSaveBlockView");
    extern SaveBits sfSaveBits __asm__("mLevelData");
    extern ContinueState sfContinueState __asm__("SfSaveGameState");
    extern int32_t gJoyMap[];
    extern uint16_t sfCurrentLevel __asm__("gSysInfo");
    extern uint8_t SfByte_801168D0;
    extern int32_t SfWord_801163B4;
    extern uint8_t JoystickGetFlightControls(void);
    extern uint8_t InterfaceRadarIsOn(void);
    extern int32_t SysSoundGetMasterVolume(int32_t);
    extern uint8_t SysSoundGetStereoFlag(void);
    uint32_t xorSum = 0, sum = 0;
    uint32_t *word;
    int32_t i;

    for (i = 0; i < 8; ++i)
        sfSaveView.fields.joyMap[i] = gJoyMap[i];
    sfSaveView.fields.weaponsAvailable = sfContinueState.weaponsAvailable;
    for (i = 0; i < 25; ++i)
        sfSaveView.fields.weapons[i] = sfContinueState.weapons[i + 1];
    sfSaveView.fields.health = sfContinueState.health;
    sfSaveView.fields.armor = sfContinueState.armor;
    sfSaveBits.weapon = sfContinueState.weapon;
    sfSaveBits.flight = JoystickGetFlightControls() != 0;
    sfSaveBits.radar = InterfaceRadarIsOn() != 0;
    sfSaveBits.ambient = gAmbientLight;
    sfSaveView.fields.volume[0] = SysSoundGetMasterVolume(0);
    sfSaveView.fields.volume[1] = SysSoundGetMasterVolume(1);
    sfSaveView.fields.volume[2] = SysSoundGetMasterVolume(2);
    sfSaveBits.stereo = SysSoundGetStereoFlag();
    sfSaveBits.systemFlag = SfByte_801168D0;
    sfSaveBits.level = sfCurrentLevel;
    if ((int32_t)sfSaveBits.highest < (int32_t)sfSaveBits.level)
        sfSaveBits.highest = sfSaveBits.level;
    sfSaveView.fields.screen[0] = SfScreenOffset.x;
    sfSaveView.fields.screen[1] = SfScreenOffset.y;
    sfSaveView.fields.savedWord = SfWord_801163B4;
    for (word = sfSaveView.words; word < sfSaveView.words + 62; ++word) {
        uint32_t value = *word;
        sum += value;
        xorSum ^= value;
    }
    sfSaveView.fields.xorSum = xorSum;
    sfSaveView.fields.sum = sum;
}

/* US retail NPC latch at 0x80066A74. */
void sub_80066A74(int16_t entity, int16_t id)
{
    extern uint8_t SfByte_801167C0;
    int32_t index = entity;
    const SfLevelObjectRecord76 *objects = gameObjectsInfo;
    const SfLevelObjectRecord76 *object =
        (const SfLevelObjectRecord76 *)((uintptr_t)(index * (int32_t)sizeof(*objects)) + (uintptr_t)objects);
    int32_t kind;

    if (index != 666)
        kind = (int16_t)gameObjectsModelInfo[object->definition_00].class_00;
    else
        kind = 666;

    if (!SfByte_801167C0 && (kind == 53 || kind == 76))
        SfByte_801167C0 = 1;
}

/* US 0x8002C378. UseBeaconUpdate, November MAP 0x8008BCF0.
 * See MrSapps/UnfilteredSyphon 8950f27, src/main/pickup.c. Retail
 * delegates the light state change to sub_8002C2E8. */
#ifdef SF_PS1_MATCHING
void UseBeaconUpdate(uint8_t *object)
{
    typedef struct { uint8_t flags; uint8_t pad01[31]; uint32_t options; } BeaconSource;
    extern uint8_t *iObjectFindNearbyLight(uint8_t *, int32_t);
    extern void sub_8002C2E8(uint8_t *, uint8_t *, uint8_t);
    BeaconSource *source = (BeaconSource *)object;
    uint8_t *light = iObjectFindNearbyLight(object, 111);

    if (light != 0) {
        int32_t on = 0;

        if (!(source->options & 0x0A000000)) {
            uint32_t active = source->flags & 0x20;
            on = active != 0;
        }
        sub_8002C2E8(light, (uint8_t *)source, on);
    }
}
#endif

/* US 0x80091D08 handles slots 46 and 89. In the November image these
 * belong to BOMBObjDispatch and INTERACTObjDispatch respectively.
 * Both beacon calls here correspond to the prototype bomb paths. */
void sub_80091D08(void *input)
{
    typedef struct { uint8_t gap[20]; int32_t x, y, z; } SwitchPose;
    typedef struct {
        uint8_t gap[10];
        uint8_t flags, unused;
        const SwitchPose *pose;
    } SwitchAnim;
    typedef struct { uint8_t gap[8]; int16_t active; } SwitchPhysics;
    typedef struct {
        uint8_t flags, state;
        int16_t id;
        uint8_t gap4[4];
        SwitchAnim *anim;
        uint8_t gap12[12];
        const SwitchPhysics *physics;
        uint8_t gap28[7];
        uint8_t event;
    } SwitchObject;
    typedef struct {
        uint32_t definition;
        uint8_t gap[44];
        int16_t link;
        uint8_t gap50[2];
        SwitchObject *object;
        uint8_t tail[20];
    } SwitchRecord;
    typedef struct {
        uint16_t type;
        uint16_t unused;
        int32_t sender, receiver;
        uint32_t *event;
        uint16_t *state;
    } SwitchMessage;
    typedef struct { int32_t x, y, z, pad; } SwitchPosition;
    extern SwitchRecord *sfSwitchRecords __asm__("gameObjectsInfo");
    extern int32_t gPlayerOffset;
    extern void InterfaceAddBomb(int32_t);
    extern void InterfaceDeleteBomb(void);
    extern void ObjectDetonateBomb(uint8_t *);
    extern void PickupRemoveUseMsg(int16_t);
    extern void UseObject(int16_t);
    extern void UseBeaconUpdate(uint8_t *);
    extern void sub_800669B4(int32_t);
    extern int16_t SysPlaySong(int32_t, int32_t, int32_t, int32_t);
    extern void (*sfSwitchNotify)(int16_t, int16_t) __asm__("SfSwitchCallback");
    extern void SfOvlEntry_80150E9C(SwitchObject *, int32_t);
    const SwitchMessage *msg = input;
    SwitchRecord *records = sfSwitchRecords;
    SwitchObject *object = ((SwitchRecord *)
        ((uintptr_t)(msg->receiver * (int32_t)sizeof(*records)) + (uintptr_t)records))->object;
    int32_t id = object->id;
    int32_t kind;

    if (id != 666) {
        const SwitchRecord *record = (const SwitchRecord *)
            ((uintptr_t)(id * (int32_t)sizeof(*records)) + (uintptr_t)records);
        kind = gameObjectsModelInfo[record->definition].class_00;
    } else {
        kind = 666;
    }
    switch (msg->type) {
    case 6:
        object->flags |= 0x40;
        if (kind == 46) {
            CobjAddBulletCollisionBoxGobj(object, 1, 0, 0);
            CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)object, 1, 0, 1, 0);
            if ((object->state & 0x80) || object->physics->active <= 0)
                break;
        } else if (object->flags & 0x20) {
            break;
        }
        InterfaceAddBomb(object->id);
        break;
    case 5:
        object->flags &= ~0x40;
        if (kind == 46) {
            CobjRemoveBulletCollisionBoxGobj(object);
            CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)object);
            if (!(object->state & 0x80) && object->physics->active > 0)
                InterfaceDeleteBomb();
        } else if (!(object->flags & 0x20)) {
            InterfaceDeleteBomb();
        }
        break;
    case 18:
        if (!(object->flags & 0x20) && object->physics->active > 0) {
            PickupAddUseMsg(object->id, 0);
            SysPostMessage(36, 4, object->id, gPlayerOffset, 0, 0, 0, 0);
        }
        break;
    case 19:
        if (!(object->flags & 0x20)) {
            PickupRemoveUseMsg(object->id);
            SysPostMessage(25, 3, object->id, gPlayerOffset, 0, 0, 0, 0);
        }
        break;
    case 13:
        if (!(object->state & 0x80) && object->physics->active <= 0 && kind == 46)
            ObjectDetonateBomb((uint8_t *)object);
        break;
    case 20:
        if (kind == 46) {
            if (!(object->state & 0x80)) {
                SwitchRecord *entries = sfSwitchRecords;
                int32_t link = ((SwitchRecord *)
                    ((uintptr_t)(object->id * (int32_t)sizeof(*entries)) + (uintptr_t)entries))->link;
                if (link != -1) {
                    SwitchObject *linked = ((SwitchRecord *)
                        ((uintptr_t)(link * (int32_t)sizeof(*entries)) + (uintptr_t)entries))->object;
                    linked->event &= ~1;
                    NPCEnableGenerator(link);
                }
            }
            break;
        }
        /* Fall through. */
    case 36:
    case 39: {
        uint8_t byPlayer = msg->sender == gPlayerOffset;
        uint8_t canUse = byPlayer ? !(object->flags & 0x20) : !(object->state & 0x80);
        SwitchPosition position;

        if (!canUse)
            break;
        if (byPlayer) {
            object->flags |= 0x20;
            UseBeaconUpdate((uint8_t *)object);
            UseObject(object->id);
            if (kind != 46)
                InterfaceDeleteBomb();
        } else {
            uint8_t state = object->state | 0x80;
            uint8_t event = object->event | 8;
            object->state = state;
            object->event = event;
            UseBeaconUpdate((uint8_t *)object);
            sub_800669B4(msg->sender);
            InterfaceDeleteBomb();
            if (object->anim->flags & 8)
                EGSAnimShowDetailDef((SfAnimDetail *)object->anim);
        }
        position.x = object->anim->pose->x;
        position.y = object->anim->pose->y;
        position.z = object->anim->pose->z;
        position.y = -position.y;
        SysPlaySong(1, 20, 0, (int32_t)(uintptr_t)&position);
        if (object->physics->active > 0 && sfSwitchNotify)
            sfSwitchNotify(object->id, (int16_t)msg->sender);
        break;
    }
    case 41:
        *msg->event = (object->event >> 1) & 1;
        *msg->state = object->flags | (object->state << 8);
        break;
    case 42:
        object->flags = ((const uint8_t *)msg->state)[0];
        object->state = ((const uint8_t *)msg->state)[1];
        if (object->state & 0x80) {
            object->event |= 2;
            if ((object->state & 0x80) && (object->anim->flags & 8))
                EGSAnimShowDetailDef((SfAnimDetail *)object->anim);
        }
        break;
    case 2:
        SfOvlEntry_80150E9C(object, kind);
        break;
    }
}

/* US retail target-state reset at 0x80032730. */
void sub_80032730(void)
{
    typedef struct { int16_t id; uint16_t pad; uint32_t tick; } ResetTargetSlot;
    typedef struct { uint8_t gap[76]; uint16_t targetSetting; } ResetTargetLevel;
    extern ResetTargetSlot resetTargetSlots[8] __asm__("SfTargetCasSlots");
    extern const ResetTargetLevel *resetTargetLevel __asm__("gLevData");
    extern uint16_t SfHalf_80115EAA;
    extern uint8_t SfTargetAcquireNonePending;
    extern uint32_t SfWord_801169BC;
    extern uint8_t SfTargetProfiles[];
    int32_t i;
    uint16_t setting;

    SfHalf_80115EAA = (uint16_t)-1;
    SfTargetAcquireNonePending = 0;
    for (i = 7; i >= 0; --i)
        resetTargetSlots[i].id = -1;
    setting = resetTargetLevel->targetSetting;
    SfWord_801169BC = 0;
    *(uint16_t *)&SfTargetProfiles[2 * 54 + 24] = setting;
}

void sub_8007E6A8(void)
{
    extern uint8_t SfAnimateSlots[7 * 96];
    int32_t offset;

    for (offset = 6 * 96; offset >= 0; offset -= 96)
        SfAnimateSlots[offset + 1] = 0;
}

int32_t sub_80066768(int32_t id)
{
    typedef struct { uint8_t bytes[216]; } NpcTargetSlot;
    typedef struct { uint8_t bytes[424]; } NpcMoveSlot;
    typedef struct {
        uint8_t reserved_00[12];
        NpcMoveSlot *move;
        uint8_t reserved_10[4];
        NpcTargetSlot *target;
    } NpcSlotState;
    typedef struct {
        uint8_t reserved_00[52];
        NpcSlotState *state;
        uint8_t reserved_38[20];
    } NpcSlotInfo;
    extern NpcSlotInfo *npcSlotInfo __asm__("gameObjectsInfo");
    extern NpcTargetSlot SfNpcTargetSlots[];
    extern NpcMoveSlot SfNpcMoveSlots[];
    extern int32_t npcList[];
    int32_t slot = -1;
    int32_t i;
    NpcSlotState *state = npcSlotInfo[id].state;

    for (i = 0; i < 6; ++i) {
        if (npcList[i] < 0) {
            slot = i;
            break;
        }
    }
    npcList[slot] = id;
    state->target = &SfNpcTargetSlots[slot];
    state->move = &SfNpcMoveSlots[slot];
    return slot;
}

void sub_8006682C(int32_t id, int32_t slot)
{
    extern int32_t npcList[];

    npcList[slot] = -1;
}

void sub_800865EC(uint32_t panel)
{
    typedef struct {
        uint8_t *text;
        uint32_t reserved;
        void *next;
    } TextPanel;
    typedef struct { int16_t x, y, w, h; } TextRect;
    extern TextRect *textPanelRect(uint8_t *, int32_t) __asm__("SfTextStringRectOf");
    extern SfDisplayView *gTextCamera;
    extern uint32_t SfTextBackdropPoly[];
    extern uint32_t SfRadarPolyColor;
    TextPanel *line = (TextPanel *)(uintptr_t)panel;
    TextRect rect;
    TextRect *child = textPanelRect(line->text, 1);
    int32_t x0, y0, x1, y1;
    uint32_t left;

    rect.x = child->x;
    rect.y = child->y;
    rect.w = child->w;
    rect.h = child->h;
    while ((line = line->next) != 0) {
        child = textPanelRect(line->text, 1);
        if (child->x < rect.x) {
            rect.w += rect.x - child->x;
            rect.x = child->x;
        }
        if (child->y < rect.y) {
            rect.h += rect.y - child->y;
            rect.y = child->y;
        }
        if (child->x + child->w > rect.x + rect.w)
            rect.w = child->x + child->w - rect.x;
        if (child->y + child->h > rect.y + rect.h)
            rect.h = child->y + child->h - rect.y;
    }
    x0 = (rect.x -= 3);
    left = (uint32_t)x0 & 0xFFFFu;
    y0 = (rect.y -= 2);
    rect.w += 7;
    rect.h += 4;
    x1 = rect.x + rect.w;
    y1 = rect.y + rect.h;
    SfTextBackdropPoly[4] = left | ((uint32_t)y0 << 16);
    SfTextBackdropPoly[5] = left | ((uint32_t)y1 << 16);
    SfTextBackdropPoly[6] = (uint16_t)x1 | ((uint32_t)y0 << 16);
    SfTextBackdropPoly[7] = (uint16_t)x1 | ((uint32_t)y1 << 16);
    if (SfTextBackdropPoly[0] == 0)
        EGSDisplayAddPoly(gTextCamera, SfTextBackdropPoly);
    SfTextBackdropPoly[3] = SfRadarPolyColor | 0x28000000;
    ((uint8_t *)SfTextBackdropPoly)[15] |= 2;
}

void NPCRestore(int32_t id, uint8_t resumeMode, int32_t savedFlags, uint8_t pathPoint)
{
    typedef struct {
        uint8_t reserved_00[16];
        uint32_t originX, originY, originZ;
        uint8_t reserved_1c[4];
        uint32_t flags;
        uint32_t tick;
        uint8_t reserved_28[27];
        uint8_t currentPoint, nextPoint;
        uint8_t reserved_45[3];
        uint8_t resumeMode;
    } RestoreNpc;
    typedef struct { uint8_t reserved[12]; SfFrame *frame; } RestoreAnim;
    typedef struct {
        uint8_t flags0, flags1;
        int16_t id;
        uint32_t reserved_04;
        RestoreAnim *anim;
        uint8_t reserved_0c[16];
        RestoreNpc *npc;
        uint8_t reserved_20[3];
        uint8_t stateFlags;
    } RestoreObject;
    typedef struct {
        int32_t model;
        uint8_t reserved_04[20];
        SfVector3 position;
        uint8_t reserved_24[12];
        int32_t refId;
        RestoreObject *object;
        uint8_t reserved_38[20];
    } RestoreObjectInfo;
    typedef struct { int16_t type; uint8_t reserved[18]; } RestoreModel;
    typedef struct { int16_t x, y, z; uint8_t reserved[6]; } RestorePathPoint;
    typedef struct { uint8_t data[16]; } RestoreGenerator;
    extern RestoreObjectInfo *restoreObjects __asm__("gameObjectsInfo");
    extern RestoreModel *restoreModels __asm__("gameObjectsModelInfo");
    extern RestoreObject *restorePlayer __asm__("gObjPlayer");
    extern RestoreGenerator *restoreGeneratorInfo __asm__("generatorInfo");
    extern RestorePathPoint *restorePathInfo __asm__("pathInfo");
    extern uint16_t restoreLevel __asm__("gSysInfo");
    extern uint32_t gExeTick;
    extern int32_t NPCCreateGenerator(uint8_t *, int32_t, int32_t, int32_t);
    RestoreObject *object = restoreObjects[id].object;
    RestoreNpc *npc = object->npc;
    int32_t ref;
    int32_t refType;
    int32_t generator;
    int32_t start;
    SfVector3 position;
    RestoreObject *linked;

    if (!(savedFlags & 0x40)) {
        object->stateFlags |= 2;
        if (object->id != 666 && restoreModels[restoreObjects[object->id].model].type == 92 &&
            (uint32_t)(restoreLevel - 11) < 2 && (savedFlags & 0x80)) {
            object->flags0 |= 0x20;
        }
        return;
    }
    ref = restoreObjects[object->id].refId;
    if (ref >= 0 && (linked = restoreObjects[ref].object) != 0) {
        if (ref != 666)
            refType = restoreModels[restoreObjects[ref].model].type;
        else
            refType = 666;
        if (refType == 46 && (linked->flags1 & 0x80)) {
            object->stateFlags |= 2;
            return;
        }
    }
    object->stateFlags &= ~2;
    if (savedFlags & 0x80)
        object->flags0 |= 0x20;
    else
        object->flags0 &= ~0x20;
    if ((savedFlags & 0x20) && id >= 0) {
        generator = (savedFlags >> 8) & 0xFF;
        if (generator != 0xFF) {
            NPCCreateGenerator(restoreGeneratorInfo[generator].data, id,
                               (savedFlags >> 16) & 0xFF, (uint32_t)savedFlags >> 24);
        }
    }
    LevelGetPathInfo(id, &start, (int32_t *)&restorePathInfo);
    if (pathPoint != 0) {
        position.word[0] = restorePathInfo[pathPoint].x;
        position.word[1] = restorePathInfo[pathPoint].y;
        position.word[2] = restorePathInfo[pathPoint].z;
        restoreObjects[id].position.word[0] = position.word[0];
        restoreObjects[id].position.word[1] = position.word[1];
        restoreObjects[id].position.word[2] = position.word[2];
        EGSFrameSetPosition(object->anim->frame, 0, &position);
        EGSFrameUpdateHierarchy(object->anim->frame);
    }
    npc->resumeMode = resumeMode;
    npc->currentPoint = pathPoint;
    npc->nextPoint = pathPoint;
    npc->flags = (npc->flags & ~0x3Fu) | (savedFlags & 0x3Fu);
    if (resumeMode != 0) {
        npc->originX = restorePlayer->anim->frame->x_14;
        npc->originY = restorePlayer->anim->frame->y_18;
        npc->originZ = restorePlayer->anim->frame->z_1c;
        npc->originY = -npc->originY;
        npc->resumeMode = 2;
    }
    npc->tick = gExeTick;
}
#endif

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

/* US 0x80090D88: pickup object message dispatcher; message 2 calls the INIT overlay. */
#ifdef SF_PS1_MATCHING
void sub_80090D88(void *event)
{
    typedef struct {
        uint8_t reserved_00[20];
        int32_t x, y, z;
    } PickupFrame;
    typedef struct {
        uint8_t reserved_00[10];
        uint8_t flags;
        uint8_t reserved_0b;
        PickupFrame *frame;
    } PickupAnimation;
    typedef struct {
        uint8_t reserved_00[268];
        SfOffset4 position;
    } PickupMovement;
    typedef struct {
        uint8_t flags;
        uint8_t use;
        int16_t id;
        uint32_t reserved_04;
        PickupAnimation *animation;
        PickupMovement *movement;
    } Pickup;
    typedef struct {
        int32_t model;
        uint8_t reserved_04[20];
        int32_t x, y, z;
        uint8_t reserved_24[16];
        Pickup *object;
        uint8_t reserved_38[20];
    } PickupRecord;
    typedef struct {
        uint8_t reserved_00[4];
        uint8_t *modelInfo;
        uint8_t reserved_08[12];
    } PickupModel;
    typedef struct {
        uint16_t type;
        uint16_t reserved_02;
        int32_t from;
        int32_t to;
        uint32_t *state;
    } PickupEvent;
    extern PickupRecord *pickupRecords __asm__("gameObjectsInfo");
    extern PickupModel *pickupModels __asm__("gameObjectsModelInfo");
    extern Pickup *pickupPlayer __asm__("gObjPlayer");
    extern int32_t CobjAddBulletCollisionBoxGobj(void *, uint8_t, int32_t, uint8_t);
    extern int32_t CobjRemoveBulletCollisionBoxGobj(void *);
    extern void PickupObjectAddUseMsgs(uint8_t *, uint32_t);
    extern void PickupRemoveUseMsg(int16_t);
    extern uint8_t PickupObjectTake(uint8_t);
    extern void sub_80090CDC(int32_t);
    extern void SfOvlEntry_80150148(Pickup *);
    PickupEvent *message = event;
    Pickup *object = pickupRecords[message->to].object;
#define PICKUP_HAS_MODEL (*pickupModels[pickupRecords[message->to].model].modelInfo != 0)

    switch (message->type) {
    case 6:
        if (PICKUP_HAS_MODEL) {
            CobjAddBulletCollisionBoxGobj(object, 1, 0, 0);
            CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)object, 1, 0, 1, 0);
        }
        break;
    case 5:
        if (PICKUP_HAS_MODEL) {
            CobjRemoveBulletCollisionBoxGobj(object);
            CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)object);
        }
        break;
    case 18:
        if (!(object->flags & 0x20)) {
            struct { int32_t x, y, z; } position;
            SfOffset4 playerPosition;
            if (PICKUP_HAS_MODEL) {
                position.x = object->animation->frame->x;
                position.y = object->animation->frame->y;
                position.z = object->animation->frame->z;
                position.y = -position.y;
            } else {
                PickupRecord *record = (PickupRecord *)((uint32_t)object->id * sizeof(PickupRecord)
                                                       + (uintptr_t)pickupRecords);
                position.x = record->x;
                position.y = record->y;
                position.z = record->z;
            }
            playerPosition = pickupPlayer->movement->position;
            SysPostMessage(position.y < (int32_t)playerPosition.word[1] + 105 ? 22 : 23,
                           4, object->id, gPlayerOffset, 0, 0, 0, 0);
            PickupObjectAddUseMsgs((uint8_t *)object, object->use);
        }
        break;
    case 19:
        if (!(object->flags & 0x20)) {
            PickupRemoveUseMsg(object->id);
            SysPostMessage(25, 4, object->id, gPlayerOffset, 0, 0, 0, 0);
        }
        break;
    case 22:
    case 23:
    case 39:
        if (!(object->flags & 0x20) && message->from == gPlayerOffset && PickupObjectTake(1)) {
            sub_80090CDC(message->type != 23 ? 36 : 65);
        }
        break;
    case 41:
        *message->state = object->flags;
        break;
    case 42:
        object->flags = *message->state;
        if ((object->flags & 0x20) && PICKUP_HAS_MODEL && (object->animation->flags & 8))
            EGSAnimShowDetailDef((SfAnimDetail *)object->animation);
        break;
    case 2:
        SfOvlEntry_80150148(object);
        break;
    }
#undef PICKUP_HAS_MODEL
}
#endif

#ifdef SF_PS1_MATCHING
/* US retail 0x80026608: table callback that selects the target, lift and charge. */
void sub_80026608(int16_t id)
{
    typedef struct {
        int16_t target;
        uint8_t reserved_02[86];
        int16_t charge;
    } ThrowControl;
    typedef struct {
        uint8_t reserved_00[20];
        ThrowControl *control;
    } ThrowObject;
    typedef struct {
        uint8_t reserved_00[52];
        ThrowObject *object;
        uint8_t reserved_38[20];
    } ThrowRecord;
    extern ThrowRecord *throwRecords __asm__("gameObjectsInfo");
    extern uint8_t *SfNpcGrenadeGobjs[2];
    extern uint32_t gExeTick;
    extern uint32_t SfWord_80127DA0;
    extern uint32_t gSniperMode;
    extern int32_t grenadePos[];
    extern void *SniperGetTarget(int32_t *);
    extern void sub_80027584(ThrowObject *, ThrowObject *, int32_t, int32_t, void *);
    ThrowObject *target = 0;
    int32_t strength = 1351;
    int32_t lift = 0;
    void *position = 0;
    ThrowObject *thrower = throwRecords[id].object;
    uint32_t tick = gExeTick;
    uint8_t shouldThrow = 0;

    if (id == gPlayerOffset) {
        if (*SfNpcGrenadeGobjs[0]) {
            ThrowControl *control = thrower->control;
            int16_t targetId = control->target;
            int32_t scaledElapsed;
            int32_t minimumCharge;
            int32_t sniper;
            if (targetId >= 0) {
                int32_t charge = control->charge > 100 ? 100 : control->charge;
                lift = ((100 - charge) / 10) * 32;
                target = throwRecords[targetId].object;
            } else {
                uint32_t sinceThrow = tick - SfWord_80127DA0;
                if (sinceThrow < 20)
                    sinceThrow = 20;
                if (sinceThrow > 80)
                    sinceThrow = 80;
                lift = (int32_t)(sinceThrow << 5);
            }
            if (gSniperMode)
                position = SniperGetTarget(&sniper);
            scaledElapsed = (int32_t)((tick - SfWord_80127DA0) << 12);
            minimumCharge = scaledElapsed / 120;
            if (minimumCharge < 655)
                minimumCharge = 655;
            if (minimumCharge < 3277) {
                strength = scaledElapsed / 120;
                if (strength < 655)
                    strength = 655;
                shouldThrow = 1;
            } else {
                strength = 3276;
                shouldThrow = 1;
            }
        }
    } else {
        position = grenadePos;
        shouldThrow = 1;
    }
    if (shouldThrow)
        sub_80027584(thrower, target, strength, lift, position);
}
#endif

/* ParticleFireWaveDeath (prototype 0x80051504). Claude's SF1 draft with
 * MrSapps/UnfilteredSyphon 76bbd94's display-camera view (used with permission).
 * CameraGetDisplay supplies the camera, whose first field points to the frame.
 * The fourth word of each XYZ vector is padding, not a velocity component. */
#ifdef SF_PS1_MATCHING
void sub_80050AB0(void)
{
    typedef struct SfFwVec { int32_t vx, vy, vz; uint32_t : 32; } SfFwVec;
    typedef struct SfFwMat { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfFwMat;
    typedef struct SfFwDisplay { SfFwMat *frame; } SfFwDisplay;
    typedef struct SfFwPart {
        uint8_t pad00[16];
        SfFwVec vel;
        uint8_t pad20[4];
        int16_t state;
        int16_t next;
        uint8_t pad28[56];
        int16_t life;
        uint8_t pad62[6];
    } SfFwPart;
    typedef struct SfFwGroup {
        uint32_t fade;
        uint8_t pad04[4];
        int16_t x;
        uint8_t pad0a[16];
        int16_t wind;
        uint8_t pad1c[2];
        int16_t head;
        uint8_t pad20[6];
        int8_t depthBias;
    } SfFwGroup;
    extern void EGSDisplaySetFlashTime(int32_t time);
    extern uint8_t particleFireWaveFlag;
    extern int32_t gParticleSmokeSize;
    extern SfFwDisplay *SfParticleViewMatrixRef;
    extern int16_t SfParticleDefaultFloor;
    extern SfFwPart SfParticlePool[];
    extern SfFwGroup *iParticleExplosion(int32_t, SfFwVec *, int32_t, int32_t, int32_t, int32_t, int32_t);
    SfFwVec pos;
    SfFwVec vel;
    SfFwVec step;
    SfFwGroup *g;
    SfFwPart *p;
    int32_t n;
    int32_t i;
    int32_t delay;

    if (particleFireWaveFlag == 0) {
        pos.vx = SfParticleViewMatrixRef->frame->t[0];
        pos.vy = SfParticleViewMatrixRef->frame->t[1];
        pos.vz = SfParticleViewMatrixRef->frame->t[2];
        pos.vy = (int32_t)(0u - (uint32_t)pos.vy);
        vel.vx = SfParticleViewMatrixRef->frame->m[0][2];
        vel.vy = SfParticleViewMatrixRef->frame->m[1][2];
        vel.vz = SfParticleViewMatrixRef->frame->m[2][2];
        particleFireWaveFlag = 1;
        vel.vy = -vel.vy;
        pos.vx = (uint32_t)pos.vx + (vel.vx >> 2);
        pos.vy = SfParticleDefaultFloor;
        pos.vz = (uint32_t)pos.vz + (vel.vz >> 2);
        ParticleInitLifeColorNoInfrared(16, 0x808080);
        gParticleSmokeSize = 0x3010;
        step.vx = -(vel.vz >> 3);
        step.vz = vel.vx >> 3;
        pos.vx = (uint32_t)pos.vx - step.vx;
        pos.vz = (uint32_t)pos.vz - step.vz;
        vel.vx = -vel.vx >> 7;
        vel.vz = -vel.vz >> 7;
        vel.vy = -vel.vy * 32;
        for (n = 0; n < 3; n++) {
            pos.vx = (uint32_t)pos.vx + step.vx;
            pos.vz = (uint32_t)pos.vz + step.vz;
            g = iParticleExplosion(-1, &pos, 3, -1, 0, 0x800, 0);
            if (g != 0) {
                delay = 1;
                for (i = g->head; i >= 0; i = p->next) {
                    p = &SfParticlePool[i];
                    p->vel = vel;
                    p->life = 12;
                    p->state = delay;
                    delay += p->life / 3;
                }
                g->x = n - 1;
                g->wind = 0;
                g->depthBias = -127;
                g->fade = 0x8000FF00;
            }
        }
        EGSDisplaySetFlashTime(100);
    }
}
#endif

/* 0x800426A0: mode 3 (night vision). Based on game_batch7.c and the
 * permitted MrSapps/UnfilteredSyphon 76bbd94 InterfaceModeNightvisionAnimate.
 * The frame shares its drawing lists with the scope; wait for them to clear
 * before starting a new transition. */
#ifdef SF_PS1_MATCHING
uint8_t sub_800426A0(uint8_t active)
{
    typedef struct {
        uint32_t attribute;
        int16_t x, y;
        uint16_t w, h, tpage;
        uint8_t u, v;
        int16_t cx, cy;
        uint8_t r, g, b;
        int16_t mx, my;
        int16_t scalex, scaley;
        int32_t rotate, unk24, link;
    } IfaceSprite;
    typedef union {
        struct { uint32_t addr, color; } words;
        struct { uint32_t addr; uint8_t r, g, b, code; } bytes;
    } Packet;
    typedef struct {
        uint32_t link;
        int32_t depth;
        Packet tag;
        uint32_t xy0, xy1;
    } IfaceLine;
    typedef struct {
        uint32_t link;
        int32_t depth;
        Packet tag;
        uint32_t xy[4];
        uint32_t pad;
    } IfacePoly4;
    typedef struct {
        uint32_t link;
        int32_t depth;
        Packet tag;
        uint32_t xy0, xy1, xy2;
    } IfacePolyF3;
    extern void InterfaceRadarSetColors(int32_t, int32_t, int32_t);
    extern void iDestroyDirectionSprites(void);
    extern void iAnimateDirectionSprites(int32_t);
    extern long gMultiTextures[];
    extern int32_t SfCountdownState, SfInterfaceMode;
    extern long D_80115F44;
    extern SfDisplayView *gInterfaceWindow;
    extern IfaceLine SfTargetCursorPolys[], SfRadarLinePolysC[];
    extern IfacePoly4 SfSniperBarPolys[];
    extern IfacePolyF3 SfSniperArrowPolys[];
    extern uint8_t sub_80040B50(uint8_t, long *);
    extern void sub_80040FDC(IfaceLine *, int32_t, int32_t, int32_t);
#define SF_IR_SEMI(t) ((t)->bytes.code |= 2)
#define XY16(x, y) ((uint16_t)(x) | ((uint32_t)(uint16_t)(y) << 16))
#define XY32(x, y) (((x) & 65535) | ((uint32_t)(y) << 16))
    IfaceSprite *spr = (IfaceSprite *)sf_ui_sprite_get(0x2E);
    long *level;
    int32_t lvl, i, y, h;
    IfaceLine *line;
    IfacePoly4 *p;

    if (gMultiTextures[76] < 0) {
        if (D_80115F44 != 0)
            return SfInterfaceMode == 3;
        {
            IfacePolyF3 *f3;
            for (i = 0, f3 = SfSniperArrowPolys; i < 2; i++, f3++) {
                if (f3->link != 0)
                    return SfInterfaceMode == 3;
            }
        }
        {
            IfaceLine *l;
            for (i = 0, l = SfTargetCursorPolys; i < 18; i++, l++) {
                if (l->link != 0)
                    return SfInterfaceMode == 3;
            }
        }
        {
            IfacePoly4 *q;
            for (i = 0, q = SfSniperBarPolys; i < 16; i++, q++) {
                if (q->link != 0)
                    return SfInterfaceMode == 3;
            }
        }
    }
    level = &gMultiTextures[76];
    if (!sub_80040B50(active, level))
        return 0;
    lvl = *level;
    if (lvl < 0 && !active) {
        iDestroyDirectionSprites();
        for (i = 0; i < 2; i++)
            EGSDisplayDeletePoly(gInterfaceWindow, (uint32_t *)&SfSniperArrowPolys[i]);
        for (i = 0; i < 18; i++)
            EGSDisplayDeletePoly(gInterfaceWindow, (uint32_t *)&SfTargetCursorPolys[i]);
        for (i = 0; i < 16; i++)
            EGSDisplayDeletePoly(gInterfaceWindow, (uint32_t *)&SfSniperBarPolys[i]);
        for (i = 0; i < 5; i++)
            sf_texture_delete_sprite((uint32_t)gInterfaceWindow, (SfMultiRecord44 *)&spr[i]);
        EGSDisplayInfraredOff((SfInfraredPacket *)gCamera->display);
        InterfaceRadarSetColors(0x503028, 0xE77E6B, 0xD0D0D0);
        SfCountdownState = 5;
        for (i = 0x19; i < 0x1C; i++) {
            IfaceSprite *s = (IfaceSprite *)sf_ui_sprite_get(i);
            s->b = 0x80;
            s->g = 0x80;
            s->r = 0x80;
        }
        for (i = 0; i < 4; i++) {
            SfRadarLinePolysC[i].tag.words.color = 0x40E77E6B;
            SF_IR_SEMI(&SfRadarLinePolysC[i].tag);
        }
        return 0;
    }
    if (active && lvl == 0) {
        iSetupDirectionSprites(SfInterfaceMode);
        spr[1].mx = -1;
        spr[0].mx = spr[0].w;
        spr[2].mx = spr[2].w + ((spr[3].w >> 1) - 1);
        spr[3].mx = (spr[3].w >> 1) - 1;
        spr[4].mx = 1 - (spr[3].w >> 1);
        for (i = 0; i < 5; i++) {
            spr[i].b = 0x20;
            spr[i].g = 0x20;
            spr[i].r = 0x20;
            spr[i].y = 0;
            spr[i].x = 0;
            spr[i].link = (int32_t)sf_multi_list_add(&gInterfaceWindow->sprites_90, (SfMultiRecord44 *)&spr[i]);
        }
        for (i = 0; i < 16; i++) {
            SfSniperBarPolys[i].tag.words.color = 0x28106010;
            SF_IR_SEMI(&SfSniperBarPolys[i].tag);
            EGSDisplayAddPoly(gInterfaceWindow, (uint32_t *)&SfSniperBarPolys[i]);
        }
        sub_80040FDC(SfTargetCursorPolys, 18, 0x106010, 1);
        for (i = 0; i < 2; i++) {
            SF_IR_SEMI(&SfSniperArrowPolys[i].tag);
            EGSDisplayAddPoly(gInterfaceWindow, (uint32_t *)&SfSniperArrowPolys[i]);
        }
        EGSDisplayInfraredOn((SfInfraredPacket *)gCamera->display, 0);
        InterfaceRadarSetColors(0x285030, 0x40FF40, 0x20D020);
        SfCountdownState = 5;
        for (i = 0x19; i < 0x1C; i++) {
            IfaceSprite *s = (IfaceSprite *)sf_ui_sprite_get(i);
            s->b = 0x20;
            s->r = 0x20;
            s->g = 0xA0;
        }
    }

    spr[2].scaley = spr[3].scaley = spr[4].scaley = spr[0].scalex = spr[1].scalex =
        ((int32_t)((uint32_t)lvl << 12)) / 12;

    /* The two halves of the frame occupy four quads each. */
    for (i = 0; i < 2; i++) {
        int32_t x0, x1, x2, dx, tx, y2, ty, ty2;
        y = i ? lvl * 50 / 12 : -(lvl * 50) / 12;
        y2 = i ? y + 2 : y - 2;
        x0 = i ? 140 : -140;
        x1 = i ? 137 : -137;
        x2 = i ? 155 : -155;
        dx = i ? -1 : 1;
        tx = i ? 2 : -2;
        ty = i ? lvl * 31 / 12 : -(lvl * 31) / 12;
        ty2 = i ? lvl * 50 / 12 : -(lvl * 50) / 12;
        p = &SfSniperBarPolys[i * 4];
        p[0].xy[0] = XY32(i ? -1 : 1, y);
        p[0].xy[1] = p[1].xy[3] = XY32(x0, y);
        p[0].xy[2] = XY32(i ? -1 : 1, y2);
        p[0].xy[3] = XY32(x0, y2);
        p[1].xy[0] = XY32(x1, -y);
        p[1].xy[1] = XY32(x0, -y);
        p[1].xy[2] = XY32(x1, y);
        p[2].xy[0] = XY32(x1, -y2);
        p[2].xy[1] = XY32(x2, -y2);
        p[2].xy[2] = XY32(x1, -y);
        p[2].xy[3] = XY32(x2, -y);
        p[3].xy[0] = XY32(tx, ty);
        p[3].xy[1] = XY32(dx, ty);
        p[3].xy[2] = XY32(tx, ty2);
        p[3].xy[3] = XY32(dx, ty2);
    }

    for (i = 0; i < 9; i++) {
        int32_t step = lvl * 10;
        line = &SfTargetCursorPolys[i];
        line->xy0 = XY16(139 - lvl * ((i & 1) ? 5 : 8) / 12, (i - 4) * step / 12);
        line->xy1 = XY16(lvl / 3 + 139, (i - 4) * step / 12);
    }
    for (i = 0; i < 9; i++) {
        IfaceLine *l = &SfTargetCursorPolys[9 + i];
        l->xy0 = XY16((i + 1) * -140 / 10, lvl * -55 / 12);
        l->xy1 = XY16((i + 1) * -140 / 10, (i & 1) ? -(lvl * 48) / 12 : -(lvl * 46) / 12);
    }
    {
        int32_t zy = 52;
        for (i = 0; i < 8; i++) {
            p = &SfSniperBarPolys[8 + i];
            h = i * 2 + 4;
            zy -= h + 2;
            p->xy[0] = XY32(-149, zy);
            p->xy[1] = XY32(-144, zy);
            h = h * lvl / 12;
            p->xy[2] = XY32(-149, zy + h);
            p->xy[3] = XY32(-144, zy + h);
        }
    }
    SfSniperArrowPolys[0].xy0 = XY32(140 - lvl / 4, 0);
    SfSniperArrowPolys[0].xy1 = XY32(140 - lvl, 3);
    SfSniperArrowPolys[0].xy2 = XY32(140 - lvl, -3);
    SfSniperArrowPolys[1].xy0 = XY32(-70, -(lvl * 50) / 12);
    SfSniperArrowPolys[1].xy1 = XY32(-66, lvl * -43 / 12);
    SfSniperArrowPolys[1].xy2 = XY32(-74, lvl * -43 / 12);
    iAnimateDirectionSprites(lvl);
    return 1;
#undef XY32
#undef XY16
#undef SF_IR_SEMI
}
#endif

/* Small target cursor. Adapted from the permitted MrSapps/UnfilteredSyphon
 * 76bbd94 InterfaceTargetCursorDrawSmall and the project's cursor draft.
 * Retail takes a model-size bias and clamps all twelve foreground depths. */
#ifdef SF_PS1_MATCHING
void sub_8003EE3C(SfTcVec *scr, int32_t fresh, int32_t bias)
{
    typedef struct { int32_t link, depth; uint32_t tag, color, xy0, xy1; } CursorLine;
    typedef struct { int32_t pad0; uint16_t projection; } CursorView;
    extern CursorLine SfTargetCursorPolys[36];
    extern int32_t SfTargetCursorActive;
#define SF_TC_XY(x, y) ((uint16_t)(x) | ((uint32_t)(uint16_t)(y) << 16))
    CursorLine *lines = SfTargetCursorPolys;
    int32_t i, size, len, span, extent, half, tick, depth;

    for (i = 29; i >= 18; i--) {
        lines[i].xy0 = lines[i - 6].xy0;
        lines[i].xy1 = lines[i - 6].xy1;
        lines[i].depth = lines[i - 6].depth + 4;
    }
    if (fresh) {
        for (i = 17; i >= 12; i--) {
            lines[i].xy0 = lines[i - 8].xy0;
            lines[i].xy1 = lines[i - 8].xy1;
            lines[i].depth = lines[i - 8].depth + 4;
        }
    } else {
        for (i = 17; i >= 12; i--) {
            lines[i].xy1 = 0x04000400;
            lines[i].xy0 = 0x04000400;
        }
    }
    if (scr->vz > 0) {
        extent = ((CursorView *)(uintptr_t)gCamera->display)->projection * 30 / scr->vz;
        size = 4;
        if (extent >= 4) {
            size = extent;
        }
        len = size * SfTargetCursorActive / 4;
        span = len * 2;
        extent = len * SfTargetCursorActive / 4;
        lines[0].xy0 = SF_TC_XY(scr->vx - span, scr->vy);
        lines[0].xy1 = SF_TC_XY(scr->vx - len, scr->vy);
        lines[1].xy0 = SF_TC_XY(scr->vx + len, scr->vy);
        lines[1].xy1 = SF_TC_XY(scr->vx + span, scr->vy);
        half = extent / 2;
        lines[2].xy0 = SF_TC_XY(scr->vx, scr->vy - extent);
        lines[2].xy1 = SF_TC_XY(scr->vx, scr->vy - half);
        lines[3].xy0 = SF_TC_XY(scr->vx, scr->vy + half);
        lines[3].xy1 = SF_TC_XY(scr->vx, scr->vy + extent);
        lines[4].xy0 = SF_TC_XY(scr->vx - len, scr->vy - half);
        lines[4].xy1 = SF_TC_XY(scr->vx + len, scr->vy - half);
        lines[5].xy0 = SF_TC_XY(scr->vx - len, scr->vy + half);
        lines[5].xy1 = SF_TC_XY(scr->vx + len, scr->vy + half);
        extent = half / 2;
        lines[6].xy0 = SF_TC_XY(scr->vx - len, scr->vy - half);
        lines[6].xy1 = SF_TC_XY(scr->vx - len, scr->vy - extent);
        lines[7].xy0 = SF_TC_XY(scr->vx - len, scr->vy + half);
        lines[7].xy1 = SF_TC_XY(scr->vx - len, scr->vy + extent);
        lines[8].xy0 = SF_TC_XY(scr->vx + len, scr->vy - half);
        lines[8].xy1 = SF_TC_XY(scr->vx + len, scr->vy - extent);
        lines[9].xy0 = SF_TC_XY(scr->vx + len, scr->vy + half);
        lines[9].xy1 = SF_TC_XY(scr->vx + len, scr->vy + extent);
        tick = len / 8;
        extent = half / 6;
        lines[10].xy0 = SF_TC_XY(scr->vx, scr->vy - extent);
        lines[10].xy1 = SF_TC_XY(scr->vx, scr->vy + extent);
        lines[11].xy0 = SF_TC_XY(scr->vx - tick, scr->vy);
        lines[11].xy1 = SF_TC_XY(scr->vx + tick, scr->vy);
        depth = (scr->vz >> 3) + bias - 18;
        if (depth < 0) {
            depth = 0;
        }
        for (i = 11; i >= 0; i--) {
            lines[i].depth = depth;
        }
        return;
    }
    for (i = 0; i < 12; i++) {
        lines[i].xy1 = 0x04000400;
        lines[i].xy0 = 0x04000400;
    }
#undef SF_TC_XY
}
#endif

/* 0x80041830: mode 2 (scope). Adapted from game_batch4.c and the permitted
 * MrSapps/UnfilteredSyphon 76bbd94 InterfaceModeScopeAnimate. The two rulers
 * share the cursor line array with the crosshairs and the text connector. */
#ifdef SF_PS1_MATCHING
uint8_t sub_80041830(uint8_t active)
{
    typedef struct {
        uint32_t attribute;
        int16_t x, y;
        uint16_t w, h, tpage;
        uint8_t u, v;
        int16_t cx, cy;
        uint8_t r, g, b;
        int16_t mx, my;
        int16_t scalex, scaley;
        int32_t rotate, unk24, link;
    } IfaceSprite;
    typedef union {
        struct { uint32_t addr, color; } words;
        struct { uint32_t addr; uint8_t r, g, b, code; } bytes;
    } Packet;
    typedef struct {
        uint32_t link;
        int32_t depth;
        Packet tag;
        uint32_t xy0, xy1;
    } IfaceLine;
    typedef struct {
        uint32_t link;
        int32_t depth;
        Packet tag;
        uint32_t xy[4];
        uint32_t pad;
    } IfacePoly4;
    typedef struct {
        uint32_t link;
        int32_t depth;
        Packet tag;
        uint32_t xy0, xy1, xy2;
    } IfacePolyF3;
    extern long gMultiTextures[];
    extern int32_t SfInterfaceMode;
    extern long D_80115F44;
    extern SfDisplayView *gInterfaceWindow;
    extern IfaceLine SfTargetCursorPolys[];
    extern IfacePoly4 SfSniperBarPolys[];
    extern IfacePolyF3 SfSniperArrowPolys[];
    extern uint8_t sub_80040B50(uint8_t, long *);
    extern uint8_t *sub_80040FDC(uint8_t *, int32_t, uint32_t, int32_t);
    extern void iAnimateDirectionSprites(int32_t);
    extern void iDestroyDirectionSprites(void);
    extern uint8_t gSpareTextWindow;
    extern int16_t gSniperView[4];
    extern char *SfData_8010DE90[];
    extern int32_t TextRemoveWindowNow(uint32_t);
    extern uint8_t TextAddWindow(int16_t, int16_t, int16_t, int16_t);
    extern void TextSetWindowMini(uint32_t, uint32_t);
    extern uint16_t TextAddString(uint8_t, char *, int32_t, void *);
    extern int rand(void);
#define XY32(x, y) (((x) & 65535) | ((uint32_t)(y) << 16))
    long *level;
    int32_t lvl, scale;
    int32_t i, cx, cy, w, h;
    IfaceSprite *spr;
    IfaceLine *line;

    if (gMultiTextures[75] < 0 && (D_80115F44 != 0 || SfTargetCursorPolys[0].link != 0)) {
        return SfInterfaceMode == 2;
    }
    level = &gMultiTextures[75];
    if (!sub_80040B50(active, level)) {
        return 0;
    }
    lvl = *level;
    if (!active) {
        if (gSpareTextWindow != 0xFF) {
            TextRemoveWindowNow(gSpareTextWindow);
            gSpareTextWindow = 0xFF;
        }
        if (lvl < 0) {
            iDestroyDirectionSprites();
            for (i = 0; i < 2; i++) {
                EGSDisplayDeletePoly(gInterfaceWindow, (uint32_t *)&SfSniperArrowPolys[i]);
            }
            sf_texture_delete_sprite((uint32_t)gInterfaceWindow, (SfMultiRecord44 *)sf_ui_sprite_get(0x2D));
            for (i = 0; i < 26; i++) {
                EGSDisplayDeletePoly(gInterfaceWindow, (uint32_t *)&SfTargetCursorPolys[i]);
            }
            for (i = 0; i < 14; i++) {
                EGSDisplayDeletePoly(gInterfaceWindow, (uint32_t *)&SfSniperBarPolys[i]);
            }
            return 0;
        }
    } else {
        if (gSpareTextWindow == 0xFF) {
            gSpareTextWindow = TextAddWindow(
                (int16_t)(sf_ui_direction_view.x + sf_ui_direction_view.width + 11), -2, 100, 100);
            TextSetWindowMini(gSpareTextWindow, 1);
            TextSetWindowColor(gSpareTextWindow, 0x10, 0x60, 0x10);
            TextAddString(gSpareTextWindow, SfData_8010DE90[4], 30, 0);
            TextAddString(gSpareTextWindow, SfData_8010DE90[5], 20, 0);
            TextAddString(gSpareTextWindow, SfData_8010DE90[6], 20, 0);
            TextAddString(gSpareTextWindow, SfData_8010DE90[7], 25, 0);
        }
        if (lvl == 0) {
            IfaceSprite *setup = (IfaceSprite *)sf_ui_sprite_get(0x2D);
            setup->y = 0;
            setup->x = 0;
            setup->link = (int32_t)sf_multi_list_add(&gInterfaceWindow->sprites_90, (SfMultiRecord44 *)setup);
            sub_80040FDC((uint8_t *)SfTargetCursorPolys, 26, 0x40FF40, 1);
            for (i = 0; i < 14; i++) {
                Packet *tag = &SfSniperBarPolys[i].tag;
                SfSniperBarPolys[i].tag.words.color = 0x2840FF40;
                if (i >= 8) {
                    tag->bytes.code |= 2;
                } else {
                    tag->bytes.code &= ~2;
                }
                EGSDisplayAddPoly(gInterfaceWindow, (uint32_t *)&SfSniperBarPolys[i]);
            }
            for (i = 0; i < 2; i++) {
                EGSDisplayAddPoly(gInterfaceWindow, (uint32_t *)&SfSniperArrowPolys[i]);
            }
            iSetupDirectionSprites(SfInterfaceMode);
        }
    }

    spr = (IfaceSprite *)sf_ui_sprite_get(0x2D);
    scale = (int32_t)((uint32_t)lvl << 12) / 12;
    cx = sf_ui_direction_view.x * lvl / 12;
    cy = sf_ui_direction_view.y * lvl / 12;
    w = sf_ui_direction_view.width * lvl / 12;
    h = sf_ui_direction_view.height * lvl / 12;
    spr->scalex = scale;
    gSniperView[0] = sf_multi_origin.x + cx;
    gSniperView[1] = sf_multi_origin.y + cy;
    if (w != 0 || h != 0) {
        gSniperView[2] = w + 1;
        gSniperView[3] = h + 1;
    } else {
        gSniperView[2] = 0;
        gSniperView[3] = 0;
    }

    /* Two quads form each corner bracket. */
    for (i = 0; i < 4; i++) {
        int32_t x, y, x2, y2, x3, y3;
        IfacePoly4 *p;

        if (i & 1) {
            x = cx;
        } else {
            x = cx + w + 1;
        }
        if (i & 2) {
            y = cy;
        } else {
            y = cy + h + 1;
        }
        x2 = (i & 1) ? x + 20 : x - 20;
        y2 = (i & 2) ? y + 15 : y - 15;
        x3 = (i & 1) ? x + 3 : x - 3;
        y3 = (i & 2) ? y + 2 : y - 2;
        if (i & 1) {
            x2 = x2 > 0 ? 0 : x2;
            x3 = x3 > 0 ? 0 : x3;
        } else {
            if (x2 < 0) {
                x2 = 0;
            }
            if (x3 < 0) {
                x3 = 0;
            }
        }
        if (i & 2) {
            y2 = y2 > 0 ? 0 : y2;
            y3 = y3 > 0 ? 0 : y3;
        } else {
            if (y2 < 0) {
                y2 = 0;
            }
            if (y3 < 0) {
                y3 = 0;
            }
        }
        p = SfSniperBarPolys;
        p += i * 2;
        p[0].xy[0] = p[1].xy[0] = XY32(x, y);
        p[0].xy[1] = p[1].xy[2] = XY32(x3, y3);
        p[0].xy[2] = XY32(x, y2);
        p[0].xy[3] = XY32(x3, y2);
        p[1].xy[1] = XY32(x2, y);
        p[1].xy[3] = XY32(x2, y3);
    }

    {
        int32_t top = sf_ui_direction_view.y + sf_ui_direction_view.height;
        int32_t m = sf_ui_direction_view.x;

        SfSniperBarPolys[8].xy[0] = XY32(cx, top + 15);
        SfSniperBarPolys[8].xy[1] = XY32(cx + w + 1, top + 15);
        SfSniperBarPolys[8].xy[2] = XY32(cx, top + 16);
        SfSniperBarPolys[8].xy[3] = XY32(cx + w + 1, top + 16);
        SfSniperBarPolys[9].xy[0] = XY32(cx, top + 9);
        SfSniperBarPolys[9].xy[1] = XY32(cx + 2, top + 9);
        SfSniperBarPolys[9].xy[2] = XY32(cx, top + 15);
        SfSniperBarPolys[9].xy[3] = XY32(cx + 2, top + 15);
        SfSniperBarPolys[10].xy[0] = XY32(cx + w - 1, top + 9);
        SfSniperBarPolys[10].xy[1] = XY32(cx + w + 1, top + 9);
        SfSniperBarPolys[10].xy[2] = XY32(cx + w - 1, top + 15);
        SfSniperBarPolys[10].xy[3] = XY32(cx + w + 1, top + 15);
        SfSniperBarPolys[11].xy[0] = XY32(m - 19, cy);
        SfSniperBarPolys[11].xy[1] = XY32(m - 17, cy);
        SfSniperBarPolys[11].xy[2] = XY32(m - 19, cy + h + 1);
        SfSniperBarPolys[11].xy[3] = XY32(m - 17, cy + h + 1);
        SfSniperBarPolys[12].xy[0] = XY32(m - 17, cy);
        SfSniperBarPolys[12].xy[1] = XY32(m - 10, cy);
        SfSniperBarPolys[12].xy[2] = XY32(m - 17, cy + 1);
        SfSniperBarPolys[12].xy[3] = XY32(m - 10, cy + 1);
        SfSniperBarPolys[13].xy[0] = XY32(m - 17, cy + h);
        SfSniperBarPolys[13].xy[1] = XY32(m - 10, cy + h);
        SfSniperBarPolys[13].xy[2] = XY32(m - 17, cy + h + 1);
        SfSniperBarPolys[13].xy[3] = XY32(m - 10, cy + h + 1);
    }

    /* Each pair of crosshairs jitters until the corresponding span opens. */
    if (w > 100) {
        SfTargetCursorPolys[0].xy0 = XY32(cx + 40, cy);
        SfTargetCursorPolys[0].xy1 = XY32(cx + w - 40, cy);
        SfTargetCursorPolys[1].xy0 = XY32(cx + 40, cy + h);
        SfTargetCursorPolys[1].xy1 = XY32(cx + w - 40, cy + h);
    } else {
        int32_t r;

        r = rand() % (h + 1) - h / 2;
        SfTargetCursorPolys[0].xy0 = XY32(cx, r);
        SfTargetCursorPolys[0].xy1 = XY32(cx + w, r);
        r = rand() % (h + 1) - h / 2;
        SfTargetCursorPolys[1].xy0 = XY32(cx, r);
        SfTargetCursorPolys[1].xy1 = XY32(cx + w, r);
    }
    if (h > 70) {
        SfTargetCursorPolys[2].xy0 = XY32(cx, cy + 30);
        SfTargetCursorPolys[2].xy1 = XY32(cx, cy + h - 30);
        SfTargetCursorPolys[3].xy0 = XY32(cx + w, cy + 30);
        SfTargetCursorPolys[3].xy1 = XY32(cx + w, cy + h - 30);
    } else {
        int32_t r;

        r = rand() % (h + 1) - h / 2;
        SfTargetCursorPolys[2].xy0 = XY32(cx, r);
        SfTargetCursorPolys[2].xy1 = XY32(cx + w, r);
        r = rand() % (h + 1) - h / 2;
        SfTargetCursorPolys[3].xy0 = XY32(cx, r);
        SfTargetCursorPolys[3].xy1 = XY32(cx + w, r);
    }

    /* Each ruler has nine ticks centered on index 4. */
    {
        int32_t left = sf_ui_direction_view.x;

        for (i = 0; i < 9; i++) {
            int32_t d;

            line = &SfTargetCursorPolys[4 + i];
            line->xy0 = XY32(left - 18 + lvl * ((i & 1) ? 5 : 7) / 12, (i - 4) * h / 10);
            d = lvl / 3 + 18;
            line->xy1 = XY32(left - d, (i - 4) * h / 10);
        }
    }
    {
        int32_t baseTop = sf_ui_direction_view.y;
        int32_t height = sf_ui_direction_view.height;

        for (i = 0; i < 9; i++) {
            int32_t top = baseTop + height;
            IfaceLine *tick = &SfTargetCursorPolys[13 + i];
            int16_t x = (i - 4) * w / 10;

            tick->xy0 = XY32(x, (uint16_t)(top + (lvl / 4 + 15)));
            tick->xy1 = XY32(x, (uint16_t)(top + 15 - ((i & 1) ? lvl / 3 : lvl / 2)));
        }
    }
    {
        int32_t top = sf_ui_direction_view.y + sf_ui_direction_view.height;
        int32_t ax, ay, u, t;

        SfSniperArrowPolys[0].xy0 = XY32(sf_ui_direction_view.x - 17, 0);
        SfSniperArrowPolys[1].xy0 = (uint32_t)(top + 15) << 16;
        u = lvl * 9 / 12 - 17;
        ax = sf_ui_direction_view.x + u;
        SfSniperArrowPolys[0].xy1 = XY32(ax, 3);
        SfSniperArrowPolys[0].xy2 = XY32(ax, -3);
        t = lvl * 7 / 12 - 15;
        ay = top - t;
        SfSniperArrowPolys[1].xy1 = XY32(4, ay);
        SfSniperArrowPolys[1].xy2 = XY32(-4, ay);
    }

    iAnimateDirectionSprites(lvl);

    /* Draw the connector to the spare-text window one segment at a time. */
    switch (lvl) {
    case 0:
        SfTargetCursorPolys[22].xy0 = 0;
        break;
    case 3:
        SfTargetCursorPolys[23].xy0 = SfTargetCursorPolys[23].xy1 = 0x04000400;
        /* fallthrough */
    case 1:
    case 2:
        SfTargetCursorPolys[22].xy1 = (uint32_t)((sf_ui_direction_view.y - 20) * lvl / 4) << 16;
        break;
    case 4:
        SfTargetCursorPolys[22].xy1 = (uint32_t)(sf_ui_direction_view.y - 20) << 16;
        SfTargetCursorPolys[23].xy0 = SfTargetCursorPolys[23].xy1 = SfTargetCursorPolys[22].xy1 | 1;
        break;
    case 6:
        SfTargetCursorPolys[24].xy0 = SfTargetCursorPolys[24].xy1 = 0x04000400;
        /* fallthrough */
    case 5:
        SfTargetCursorPolys[23].xy1 = XY32((lvl - 4) * 25, sf_ui_direction_view.y - 20);
        break;
    case 7:
        SfTargetCursorPolys[23].xy1 =
            XY32(sf_ui_direction_view.x + sf_ui_direction_view.width + 16, sf_ui_direction_view.y - 20);
        SfTargetCursorPolys[24].xy0 = SfTargetCursorPolys[24].xy1 =
            XY32(sf_ui_direction_view.x + sf_ui_direction_view.width + 16, sf_ui_direction_view.y - 19);
        break;
    case 8:
        SfTargetCursorPolys[25].xy0 = SfTargetCursorPolys[25].xy1 = 0x04000400;
        SfTargetCursorPolys[24].xy1 =
            XY32(sf_ui_direction_view.x + sf_ui_direction_view.width + 16, (sf_ui_direction_view.y - 20) / 2);
        break;
    case 9:
        SfTargetCursorPolys[24].xy1 = SfTargetCursorPolys[25].xy0 = SfTargetCursorPolys[25].xy1 =
            XY32(sf_ui_direction_view.x + sf_ui_direction_view.width + 16, -6);
        break;
    case 10:
        SfTargetCursorPolys[25].xy0 =
            XY32(sf_ui_direction_view.x + sf_ui_direction_view.width + 11, -5);
        SfTargetCursorPolys[25].xy1 =
            XY32(sf_ui_direction_view.x + sf_ui_direction_view.width + 41, -5);
        break;
    }
    SfTargetCursorPolys[22].xy0 = XY32(0, cy - 1);
    return 1;
#undef XY32
}
#endif

#ifdef SF_PS1_MATCHING
/* 0x80036A1C, joystick look and camera update. US retail reconstruction
 * from the team's input draft and the permitted MrSapps/UnfilteredSyphon
 * 76bbd940 joystick.c (iJoyLookStick and JoyBitMask). See docs/UPSTREAM.md.
 * FORCED: shaping_local for the shared vector slots, address-taken projections,
 * speed spill and folded state test. block_barrier separates the first two
 * mode flags. offset_arithmetic uses the retail stick and camera access views.
 * spelled_arithmetic keeps signed fixed-point truncation and wrap explicit. */
int32_t sub_80036A1C(void *controller)
{
    typedef struct {
        int32_t word[4];
    } JoyVec;
    uint32_t entry_camera, counter_word, mode_word;
    uint32_t actor;
    uint32_t move, look;
    uint8_t still;
    uint8_t firstPerson;
    uint8_t behind;
    int zoomOut;
    int minZoom;
    int zoomIn;
    int maxZoom;
    uint32_t sniper;
    uint32_t zoomCamera;
    int ticks;
    int32_t *override;
    int eyeZ;
    int strafe;
    int rightTicks;
    int leftTicks;
    uint32_t panCamera;
    uint32_t maskCamera;
    int maxSpeed;
    uint32_t motionState;
    int action;
    int flags;
    int unitX;
    uint32_t turnState;
    int turnAction;
    int turnFlags;
    int unitZ;
    int moveX;
    int fov;
    uint32_t fovCamera;
    int forwardX;
    int forwardY;
    int sideX;
    int sideY;
    int limit;
    int adjusted;
    int lateral;
    /* Only X, Y and Z are fields. CameraAccessMoveInfo(3, 6, 1) consumes
     * three words through sub_800195D8, with X and Y enabled here.
     * The 16-byte PS1 copy includes padding, never a fourth input. */
    typedef struct {
        int32_t axis[3];
        unsigned : 32;
    } CameraPacket;
    typedef char JoyPacketIs16Bytes[(sizeof(CameraPacket) == 16) ? 1 : -1];
    CameraPacket packet;
#define cam packet.axis
    SfOffset4 axes;
    uint8_t *pad[2];
    union {
        JoyVec vector;
        SfOffset4 bits;
    } basis;
#define basis_vector basis.vector

    /* Zoom and the later line-of-sight and motion vectors occupy
     * overlapping stack slots with disjoint lifetimes. */
    union {
        JoyVec sniper;
        struct {
            int32_t reserved[2];
            int32_t target[4];
            JoyVec cur;
        } motion;
    } statevec;
#define zoom statevec.sniper
#define los statevec.motion.target
#define motion_vector statevec.motion.cur
    /* The compiler spills the scaled speed at offset 116. */
    struct {
        int hole, speed;
    } timing;
#define speed timing.speed
    {
        JoyVec rate;
        int32_t side[4];
        int along;
        int across;
#define r_u8(addr) (*(uint8_t *)(addr))
#define w_u8(addr, v) (r_u8(addr) = (v))
#define r_u32(addr) (*(uint32_t *)(addr))
#define w_u32(addr, v) (r_u32(addr) = (v))
        auto inline int32_t JoySpeedUnits(int32_t scale);
        inline int32_t JoySpeedUnits(int32_t scale)
        {
            int32_t product = (int32_t)((uint32_t)scale << 2);
            if (product < 0)
                return (int32_t)(0u - (uint32_t)((int32_t)(0u - (uint32_t)product) >> 12));
            return product >> 12;
        }

        auto inline void JoyStoreVector(uint32_t camera, uint32_t offset, const SfOffset4 *values);
        inline void JoyStoreVector(uint32_t camera, uint32_t offset, const SfOffset4 *values)
        {
            *(SfOffset4 *)(camera + offset) = *values;
        }

        auto inline int32_t JoyDirection(uint32_t object, uint8_t reverse);
        inline int32_t JoyDirection(uint32_t object, uint8_t reverse)
        {
            int32_t x, z;
            if (reverse) {
                z = (int32_t)r_u32(object + 24u);
                x = (int32_t)r_u32(object + 16u);
                z = (int32_t)(0u - (uint32_t)z);
            } else {
                x = (int32_t)r_u32(object + 16u);
                z = (int32_t)r_u32(object + 24u);
            }
            return (int32_t)sf_math_arctan_provider(x, z);
        }

        extern int32_t gCASJoystickGobjID;
        extern const SfOffset4 D_80011440, SfJoyZeroVector, D_80011460, D_80011470, D_80011480;
        extern void InterfaceSetSniperDoodads(int32_t, int32_t, int32_t);
#define JOY_ANGLE(r) ((int32_t)((r) ? 0u - JoyDirection(look, 1) : (uint32_t)JoyDirection(look, 0)))
#define JOY_ABS(x) ((x) >= 0 ? (x) : (int32_t)(0u - (uint32_t)(x)))
#define JOY_SCALE(a, b, k)                                                                                        \
    ((uint32_t)((int32_t)((uint32_t)JoySpeedUnits(speed) * ((uint32_t)JOY_ABS(JOY_ANGLE(a)) - (uint32_t)(b))) /   \
                (k))                                                                                              \
     << 12)

        auto inline int32_t JoyStillAndTurn(SfJpGobj * actor);
        inline int32_t JoyStillAndTurn(SfJpGobj * actor)
        {
            int8_t still = 0;
            if (SfJpTurnIsStill(actor) && SfJpCasIsStill(actor))
                still = 1;
            return still;
        }

        auto inline uint32_t JoyBitMask(uint8_t * bits, int32_t idx);
        inline uint32_t JoyBitMask(uint8_t * bits, int32_t idx)
        {
            uint32_t misalign = (uint32_t)bits & 3u;
            int32_t word;
            uint32_t bit;
            if (misalign != 0) {
                idx = (int32_t)((uint32_t)idx + misalign * 8u);
                bits = (uint8_t *)((uint32_t)bits & ~3u);
            }
            word = idx >> 5;
            bit = 1u << (idx & 31);
            return r_u32((uint32_t)bits + (uint32_t)word * 4u) & bit;
        }

        (void)&along;
        (void)&across;
        /* The two 60-byte stick records begin at offsets 160 and 220. */
        move = (uint32_t)controller + 160u;
        actor = r_u32((uint32_t)&gameObjectsInfo[gCASJoystickGobjID] + 52u);
        axes = SfJoyZeroVector;
        look = (uint32_t)controller + 220u;
        still = JoyStillAndTurn((SfJpGobj *)actor);
        /* Keep the still result ahead of the first camera-mode test. */
        do {
        } while (0);
        firstPerson = 0;
        if ((uint8_t)GameCameraCheckMode(6) || (uint8_t)GameCameraCheckMode(7) ||
            (uint8_t)GameCameraCheckMode(8) || (uint8_t)GameCameraCheckMode(9))
            firstPerson = 1;
        behind = (uint8_t)GameCameraCheckMode(0);
        /* Update zoom and pass the camera angles and FOV to the HUD. */
        if (gSniperMode - 2u < 2u) {
            EGSDeviceControllerRead(pad, 0);
            if (JoyBitMask(pad[0] + 4u, (int32_t)r_u32((uint32_t)controller + 32u))) {
                zoomOut = (int32_t)r_u32((uint32_t)controller + 372u);
                minZoom = (int32_t)((uint32_t)zoomOut - 45u);
                if (zoomOut <= 0) {
                    if (minZoom < -45)
                        minZoom = -45;
                    w_u32((uint32_t)controller + 372u, (uint32_t)minZoom);
                    goto apply_zoom;
                }
            } else {
                if (JoyBitMask(pad[0] + 4u, (int32_t)r_u32((uint32_t)controller + 48u))) {
                    zoomIn = (int32_t)r_u32((uint32_t)controller + 372u);
                    if (zoomIn >= 0) {
                        maxZoom = 45;
                        if ((int32_t)((uint32_t)zoomIn + 45u) < 46)
                            maxZoom = (int32_t)((uint32_t)zoomIn + 45u);
                        w_u32((uint32_t)controller + 372u, (uint32_t)maxZoom);
                        goto apply_zoom;
                    }
                }
            }
            w_u32((uint32_t)controller + 372u, 0u);
        apply_zoom:
            entry_camera = (uint32_t)SniperGetCam();
            counter_word = r_u32((uint32_t)controller + 372u);
            w_u32(entry_camera + 3356u, counter_word);
            entry_camera = (uint32_t)SniperGetCam();
            w_u8(entry_camera + 3392u, 1u);
            sniper = (uint32_t)SniperGetCam();
            CameraAccessMoveInfo((SfCamera *)sniper, 3, 8, 1);
            CameraAccessFrameInfo((uint8_t *)gCamera, 0, 0, 4);
            basis_vector = *(const JoyVec *)((uint32_t)gCamera + 3356u);
            zoomCamera = (uint32_t)SniperGetCam();
            if (!r_u32(zoomCamera + 3028u))
                zoom.word[0] = (int32_t)r_u32(zoomCamera + 3036u);
            else
                zoom = *(const JoyVec *)(zoomCamera + 3036u);
            InterfaceSetSniperDoodads(basis_vector.word[0], basis_vector.word[1], zoom.word[0]);
        } else
            w_u32((uint32_t)controller + 372u, 0u);

        /* A sustained pan substitutes the camera X/Z for the actor test point. */
        if ((uint8_t)GameCameraCheckMode(6) || (uint8_t)GameCameraCheckMode(7) ||
            (uint8_t)GameCameraCheckMode(8)) {
            basis.bits = SfJoyZeroVector;
            ticks = (int32_t)r_u32((uint32_t)controller + 376u);
            if (ticks < 0)
                ticks = (int32_t)(0u - (uint32_t)ticks);
            override = 0;
            if ((unsigned int)ticks >= 0x14) {
                LOSGetGobjLOSTestPoint((void *)actor, los);
                motion_vector.word[0] = (int32_t)r_u32(r_u32(r_u32((uint32_t)gCamera)) + 20u);
                motion_vector.word[1] = (int32_t)r_u32(r_u32(r_u32((uint32_t)gCamera)) + 24u);
                override = los;
                eyeZ = (int32_t)r_u32(r_u32(r_u32((uint32_t)gCamera)) + 28u);
                motion_vector.word[1] = (int32_t)(0u - (uint32_t)motion_vector.word[1]);
                los[0] = motion_vector.word[0];
                motion_vector.word[2] = eyeZ;
                los[2] = eyeZ;
            }
            LOSOverride(override);
            strafe = (int32_t)r_u32((uint32_t)controller + 24u);
            if (strafe == 1) {
                basis_vector.word[0] = 128;
                rightTicks = (int32_t)r_u32((uint32_t)controller + 376u);
                if (rightTicks <= 0)
                    w_u32((uint32_t)controller + 376u, 1u);
                else if (rightTicks < 20)
                    w_u32((uint32_t)controller + 376u, (uint32_t)rightTicks + 1u);
            } else if (strafe == 2) {
                basis_vector.word[0] = -128;
                leftTicks = (int32_t)r_u32((uint32_t)controller + 376u);
                if (leftTicks >= 0)
                    w_u32((uint32_t)controller + 376u, 0xFFFFFFFFu);
                else if (leftTicks >= -19)
                    w_u32((uint32_t)controller + 376u, (uint32_t)leftTicks - 1u);
            } else {
                basis_vector.word[0] = 0;
                w_u32((uint32_t)controller + 376u, 0u);
            }
            axes.word[0] = 1;
            axes.word[1] = 0;
            axes.word[2] = 0;
            panCamera = (uint32_t)gCamera;
            *(JoyVec *)(panCamera + 3356u) = basis_vector;
            maskCamera = (uint32_t)gCamera;
            JoyStoreVector(maskCamera, 3376u, &axes);
            w_u8((uint32_t)gCamera + 3392u, 0u);
            CameraAccessMoveInfo(gCamera, 1, 1, 1);
        } else {
            w_u32((uint32_t)controller + 376u, 0u);
            LOSOverride(0);
        }
        /* Scale the turn speed by the stick angle and source dead zone. */
        mode_word = gSniperMode;
        if (mode_word - 2u < 2u || mode_word == 4u) {
            maxSpeed = 184320;
            speed = 184320;
            goto apply_length;
        }
        if (firstPerson) {
            GameCameraCheckMode(9);
            maxSpeed = 311296;
        } else if (behind) {
            {
                int resting = SfJpGobjIsStill((SfJpGobj *)actor);
                /* Both cases use the same base speed in retail. Reuse the
                 * acceleration test below to preserve the extra active-byte
                 * read at +1588. The folded comparisons are source shaping. */
                uint8_t active;
                if (resting &&
                    ((uint32_t)(active = r_u8(r_u32(actor + 16u) + 8u)) - 1u < 2u || (uint8_t)active == 9))
                    maxSpeed = 311296;
                else
                    maxSpeed = 311296;
            }
            motionState = r_u32(actor + 16u);
            action = r_u8(motionState + 8u);
            if (action != 10) {
                flags = (int32_t)r_u32(motionState);
                if ((flags & 0x8000) == 0 && action != 12 && action != 7 && (flags & 0x2000) == 0 && action != 4 &&
                    (flags & 0x1000) == 0)
                    maxSpeed = (int32_t)((uint32_t)maxSpeed * 3) / 2;
            }
        } else
            maxSpeed = 311296;

        unitX = (int32_t)r_u32(look + 16u);
        speed = maxSpeed;
        if (!unitX && !r_u32(look + 20u)) {
            if (!r_u32(look + 24u))
                goto apply_length;
        }
        turnState = r_u32(actor + 16u);
        turnAction = r_u8(turnState + 8u);
        if (turnAction == 10 || ((turnFlags = (int32_t)r_u32(turnState)) & 0x8000) || turnAction == 12 ||
            turnAction == 7 || (turnFlags & 0x2000)) {
            unitZ = (int32_t)r_u32(look + 24u);
            if (JOY_ABS(unitZ) >= 2634)
                speed = 0;
        } else {
            if (turnAction == 4 || (turnFlags & 0x1000) != 0) {
                speed = 0;
                goto apply_length;
            }
            if (r_u32((uint32_t)controller + 356u)) {
                int32_t units = JoySpeedUnits(speed);
                if (JOY_ABS(JOY_ANGLE(0)) <= 1024)
                    speed = (uint32_t)((int32_t)((uint32_t)units * (uint32_t)JOY_ABS(JOY_ANGLE(0))) / 4096) << 12;
                else
                    speed = (uint32_t)(units / 4) << 12;
            } else if (!still) {
                if (r_u32(look + 36u) == 1 || r_u32(look + 40u) == 1 || r_u32(look + 36u) == 0 ||
                    r_u32(look + 40u) == 0) {
                    if (r_u32((uint32_t)controller + 348u) >= 2) {
                        if ((int32_t)((uint32_t)JOY_ABS(JOY_ANGLE(1)) - 284u) > 0)
                            speed = JOY_SCALE(1, 284, 2960);
                        else
                            speed = 0;
                    } else if ((int32_t)((uint32_t)JOY_ABS(JOY_ANGLE(0)) - 284u) > 0)
                        speed = JOY_SCALE(0, 284, 2960);
                    else
                        speed = 0;
                } else if (r_u32((uint32_t)controller + 348u) >= 2)
                    speed = JOY_SCALE(1, 0, 4096);
                else
                    speed = JOY_SCALE(0, 0, 4096);
            }
        }

    apply_length:
        if (firstPerson)
            speed = EGSMathFIXMul(speed, (int32_t)r_u32(move + 32u));
        else
            speed = EGSMathFIXMul(speed, (int32_t)r_u32(look + 32u));
        if ((r_u32(look + 36u) == 1 || r_u32(look + 40u) == 1 || !r_u32(look + 36u) || !r_u32(look + 40u)) &&
            !still && behind && !r_u32((uint32_t)controller + 356u)) {
            {
                uint32_t motion;
                moveX = (int32_t)r_u32(move);
                w_u32(move + 52u, 0u);
                if (moveX <= 0) {
                    if (moveX < 0)
                        motion = 0u - (uint32_t)speed;
                    else
                        motion = 0u;
                } else
                    motion = (uint32_t)speed;
                w_u32(move + 44u, motion);
            }
        } else {
            if (firstPerson) {
                mode_word = gSniperMode;
                if (mode_word - 2u < 2u || mode_word == 4u) {
                    rate.word[1] = 294;
                    rate.word[2] = 4096;
                    fovCamera = (uint32_t)SniperGetCam();
                    if (!r_u32(fovCamera + 3028u))
                        rate.word[0] = (int32_t)r_u32(fovCamera + 3036u);
                    else
                        rate = *(JoyVec *)(fovCamera + 3036u);
                    fov = rate.word[0];
                    rate.word[1] = (int32_t)((uint32_t)rate.word[1] * (uint32_t)fov) / 827;
                } else if ((uint8_t)GameCameraCheckMode(9)) {
                    rate.word[1] = 256;
                    rate.word[2] = 3072;
                } else if (gSniperMode == 5u) {
                    rate.word[1] = 341;
                    rate.word[2] = 4096;
                } else {
                    rate.word[1] = 128;
                    rate.word[2] = 614;
                }
            } else {
                int resting = SfJpGobjIsStill((SfJpGobj *)actor);
                if (resting && (((SfJpGobj *)actor)->cas->active == 1 || ((SfJpGobj *)actor)->cas->active == 2 ||
                                ((SfJpGobj *)actor)->cas->active == 9))
                    rate.word[1] = 409;
                else
                    rate.word[1] = 273;
                rate.word[2] = 4096;
            }

            if (rate.word[1] >= 4097)
                rate.word[1] = 4096;
            if (rate.word[2] >= 4097)
                rate.word[2] = 4096;
            rate.word[1] = EGSMathFIXMul(rate.word[1], speed);
            rate.word[2] = EGSMathFIXMul(rate.word[2], maxSpeed);
            if (speed && rate.word[1] < 61)
                rate.word[1] = 61;
            if (maxSpeed && rate.word[2] < 61)
                rate.word[2] = 61;
            /* Resolve the old turn along the input and its perpendicular.
             * Approach the requested speed while damping the side component. */
            motion_vector = *(JoyVec *)(move + 44u);
            basis_vector = *(JoyVec *)(move + 16u);
            if (!basis_vector.word[0] && !basis_vector.word[1] && !basis_vector.word[2] &&
                (motion_vector.word[0] || motion_vector.word[1] || motion_vector.word[2])) {
                GTEMath_VectorNormal((uint32_t)(&motion_vector.word[0]), (uint32_t)(&basis_vector.word[0]));
                basis_vector.word[0] = (int32_t)(0u - (uint32_t)basis_vector.word[0]);
                basis_vector.word[1] = (int32_t)(0u - (uint32_t)basis_vector.word[1]);
                basis_vector.word[2] = (int32_t)(0u - (uint32_t)basis_vector.word[2]);
            }
            side[1] = 0;
            side[0] = basis_vector.word[2];
            side[2] = (int32_t)(0u - (uint32_t)basis_vector.word[0]);
            forwardX = EGSMathFIXMul(motion_vector.word[0], basis_vector.word[0]);
            forwardY = EGSMathFIXMul(motion_vector.word[1], basis_vector.word[1]);
            along = (int32_t)((uint32_t)forwardX + (uint32_t)forwardY +
                              (uint32_t)EGSMathFIXMul(motion_vector.word[2], basis_vector.word[2]));
            sideX = EGSMathFIXMul(motion_vector.word[0], side[0]);
            sideY = EGSMathFIXMul(motion_vector.word[1], side[1]);
            across = (int32_t)((uint32_t)sideX + (uint32_t)sideY +
                               (uint32_t)EGSMathFIXMul(motion_vector.word[2], side[2]));
            if (along > speed) {
                adjusted = (int32_t)((uint32_t)along - (uint32_t)rate.word[2]);
                limit = adjusted;
                if (speed >= limit)
                    limit = speed;
                along = limit;
            } else if (along >= 0) {
                limit = speed;
                if ((int32_t)((uint32_t)along + (uint32_t)rate.word[1]) < limit)
                    limit = (int32_t)((uint32_t)along + (uint32_t)rate.word[1]);
                along = limit;
            } else {
                adjusted = (int32_t)((uint32_t)along + (uint32_t)rate.word[2]);
                if (adjusted > 0)
                    adjusted = 0;
                along = adjusted;
            }
            if (across > 0) {
                lateral = (int32_t)((uint32_t)across - (uint32_t)rate.word[1]);
                if (lateral < 0)
                    lateral = 0;
                across = lateral;
            } else if (across < 0) {
                lateral = (int32_t)((uint32_t)across + (uint32_t)rate.word[1]);
                if (lateral > 0)
                    lateral = 0;
                across = lateral;
            }
            basis_vector.word[0] = EGSMathFIXMul(basis_vector.word[0], along);
            basis_vector.word[1] = EGSMathFIXMul(basis_vector.word[1], along);
            basis_vector.word[2] = EGSMathFIXMul(basis_vector.word[2], along);
            side[0] = EGSMathFIXMul(side[0], across);
            side[1] = EGSMathFIXMul(side[1], across);
            side[2] = EGSMathFIXMul(side[2], across);
            w_u32(move + 44u, (uint32_t)basis_vector.word[0] + (uint32_t)side[0]);
            w_u32(move + 48u, (uint32_t)basis_vector.word[1] + (uint32_t)side[1]);
            w_u32(move + 52u, (uint32_t)basis_vector.word[2] + (uint32_t)side[2]);
        }

        {
            SfOffset4 literal;
            /* Convert fixed-point requests to signed steps, retaining a
             * one-unit step for nonzero movement below the unit threshold. */
            cam[0] = r_u32(move + 52u);
            cam[1] = r_u32(move + 44u);
            cam[2] = 0;
            {
                if ((cam[0] >= 0 ? cam[0] : (int32_t)(0u - (uint32_t)cam[0])) > 4096)
                    cam[0] = (cam[0] >= 0 ? cam[0] >> 12
                                          : (int32_t)(0u - (uint32_t)((int32_t)(0u - (uint32_t)cam[0]) >> 12)));
                else
                    cam[0] = (cam[0] > 0 ? 1 : cam[0] >> 31);
            }
            {
                if ((cam[1] >= 0 ? cam[1] : (int32_t)(0u - (uint32_t)cam[1])) > 4096)
                    cam[1] = (cam[1] >= 0 ? cam[1] >> 12
                                          : (int32_t)(0u - (uint32_t)((int32_t)(0u - (uint32_t)cam[1]) >> 12)));
                else
                    cam[1] = (cam[1] > 0 ? 1 : cam[1] >> 31);
            }
            if (!r_u8((uint32_t)controller + 384u))
                cam[0] = 0u - cam[0];
            if (r_u32((uint32_t)controller + 348u) == 3u)
                cam[1] = 2048;
            axes.word[0] = 1u;
            axes.word[1] = 1u;
            axes.word[2] = 0;
            *(CameraPacket *)((uint32_t)gCamera + 3356u) = packet;
            JoyStoreVector((uint32_t)gCamera, 3376u, &axes);
            w_u8((uint32_t)gCamera + 3392u, 1u);
            CameraAccessMoveInfo(gCamera, 3, 6, 1);
            if ((uint8_t)GameCameraCheckMode(0)) {

                literal = D_80011460;
                axes.word[0] = 1u;
                axes.word[1] = 0;
                axes.word[2] = 0;
                JoyStoreVector((uint32_t)gCamera, 3356u, &literal);
                JoyStoreVector((uint32_t)gCamera, 3376u, &axes);
                w_u8((uint32_t)gCamera + 3392u, 0u);
                CameraAccessMoveInfo(gCamera, 1, 6, 2);
            }
            if ((uint8_t)GameCameraCheckMode(0)) {
                if (SfJpTurnIsStill((SfJpGobj *)actor)) {
                    SfOffset4 multiplier, scaled, mask;
                    /* Apply the still-turn camera limits and fixed-point multipliers. */
                    literal = D_80011470;
                    multiplier = D_80011480;
                    axes.word[0] = 1u;
                    axes.word[1] = 0u;
                    axes.word[2] = 1u;
                    JoyStoreVector((uint32_t)gCamera, 3356u, &literal);
                    JoyStoreVector((uint32_t)gCamera, 3376u, &axes);
                    w_u8((uint32_t)gCamera + 3392u, 0u);
                    CameraAccessMoveInfo(gCamera, 1, 0, 6);
                    scaled = literal;
                    if ((int32_t)scaled.word[0] > 0) {
                        int32_t p = (int32_t)(scaled.word[0] * multiplier.word[0]);
                        if (p >= 0)
                            scaled.word[0] = (uint32_t)(p >> 12);
                        else
                            scaled.word[0] = 0u - (uint32_t)((int32_t)(0u - (uint32_t)p) >> 12);
                    }
                    if ((int32_t)scaled.word[1] > 0) {
                        int32_t p = (int32_t)(scaled.word[1] * multiplier.word[1]);
                        if (p >= 0)
                            scaled.word[1] = (uint32_t)(p >> 12);
                        else
                            scaled.word[1] = 0u - (uint32_t)((int32_t)(0u - (uint32_t)p) >> 12);
                    }
                    if ((int32_t)scaled.word[2] > 0) {
                        int32_t p = (int32_t)(scaled.word[2] * multiplier.word[2]);
                        if (p >= 0)
                            scaled.word[2] = (uint32_t)(p >> 12);
                        else
                            scaled.word[2] = 0u - (uint32_t)((int32_t)(0u - (uint32_t)p) >> 12);
                    }
                    JoyStoreVector((uint32_t)gCamera, 3356u, &scaled);
                    JoyStoreVector((uint32_t)gCamera, 3376u, &axes);
                    w_u8((uint32_t)gCamera + 3392u, 0u);
                    CameraAccessMoveInfo(gCamera, 1, 3, 6);
                    mask = D_80011440;
                    scaled.word[0] = literal.word[0];
                    scaled.word[1] = literal.word[0];
                    scaled.word[2] = literal.word[0];
                    JoyStoreVector((uint32_t)gCamera, 3356u, &scaled);
                    JoyStoreVector((uint32_t)gCamera, 3376u, &mask);
                    w_u8((uint32_t)gCamera + 3392u, 0u);
                    CameraAccessMoveInfo(gCamera, 1, 2, 6);
                }
            }
        }
        return 1;
    }
#undef basis_vector
#undef cam
#undef zoom
#undef los
#undef motion_vector
#undef speed
#undef r_u8
#undef w_u8
#undef r_u32
#undef w_u32
#undef JOY_ANGLE
#undef JOY_ABS
#undef JOY_SCALE
}
#endif

#ifdef SF_PS1_MATCHING
/* 0x800959EC, two-pass camera collision. Adapted for US retail from the
 * team's camera sweep draft and the permitted MrSapps/UnfilteredSyphon
 * 76bbd940 GameCamCollide in gamecam.c. See docs/UPSTREAM.md.
 * FORCED: asm_barrier keeps the list head and face assignment in place.
 * shaping_local preserves the dot spill, bounds result and spread comparison.
 * volatile repeats each edge pointer read. offset_arithmetic covers the
 * pre-test owner fetch. spelled_arithmetic preserves wrapping and Q12 shifts. */
uint8_t sub_800959EC(int32_t *start, int32_t *step, int32_t *direction, int32_t *end)
{
    typedef struct {
        int32_t v[3];
        uint32_t : 32; /* Only three axes have values in the four-word copy. */
    } Vector;
    typedef struct {
        int16_t v[3];
        uint16_t flags;
    } Point;
    typedef struct {
        int32_t vertices, reserved4;
        const Point *normal;
        Point embedded;
        const Point *point[4];
    } Face;
    typedef struct Link {
        uint32_t reserved0;
        struct Link *next;
        Face face;
    } Link;
    typedef struct {
        Vector position;
        int32_t radius;
        Vector movement;
        const Face *face;
        int32_t bias, limit, scale, slide_limit;
        uint8_t hit, reserved57[3];
        int32_t offset_dot, approach_dot;
        Vector contact;
        Vector correction, other, difference;
    } Clip;
    typedef struct {
        uint8_t reserved[40];
        Link *faces;
    } Shape;
    typedef struct {
        uint8_t reserved0[2];
        int16_t id;
        uint8_t reserved4[4];
        Shape *shape;
        uint8_t reserved12[22];
        uint8_t kind;
    } Actor;
    extern const Vector D_800135C4;
    extern int32_t gCASJoystickGobjID;
    extern int32_t SfGameCameraGetModeWord5C(void);
    extern void sub_80094DEC(int32_t *, int32_t, int32_t, int32_t, int32_t *, int32_t, int32_t, int32_t *);
    extern void sub_80096A30(uint8_t *);
    Vector normal_step;
    Clip clip;
    int32_t bounds[8];
    uint8_t collided = 0;
    Actor *camera_actor = (Actor *)(uintptr_t)GameCameraGetPrimaryGobj();
    int32_t camera_mode = GameCameraGetMode();
    int32_t camera_submode = SfGameCameraGetModeWord5C();
    uint32_t pass;

#define Q12(v) ((v) >= 0 ? (v) >> 12 : (int32_t)(0u - (uint32_t)((int32_t)(0u - (uint32_t)(v)) >> 12)))
#define ADDR(p) ((uint32_t)(uintptr_t)(p))
#define IN_BOUNDS3(axis)                                                                                          \
    ((p0->v[axis] >= bounds[axis] || p1->v[axis] >= bounds[axis] || p2->v[axis] >= bounds[axis]) &&               \
     (p0->v[axis] <= bounds[(axis) + 4] || p1->v[axis] <= bounds[(axis) + 4] ||                                   \
      p2->v[axis] <= bounds[(axis) + 4]))
#define IN_BOUNDS4(axis)                                                                                          \
    ((p0->v[axis] >= bounds[axis] || p1->v[axis] >= bounds[axis] || p2->v[axis] >= bounds[axis] ||                \
      p3->v[axis] >= bounds[axis]) &&                                                                             \
     (p0->v[axis] <= bounds[(axis) + 4] || p1->v[axis] <= bounds[(axis) + 4] ||                                   \
      p2->v[axis] <= bounds[(axis) + 4] || p3->v[axis] <= bounds[(axis) + 4]))

    GTEMath_VectorNormal(ADDR(step), ADDR(&normal_step));
    for (pass = 0; pass < 2; ++pass) {
        Vector shift = D_800135C4, positive = D_800135C4, negative = D_800135C4;
        int32_t spread;
        uint32_t list;
        /* Sweep first, then resolve penetration at the corrected endpoint. */
        if (!pass) {
            int32_t bias, limit, scale;
            clip.position = *(const Vector *)start;
            clip.radius = 0;
            clip.movement.v[0] = (uint32_t)step[0] << 12;
            clip.movement.v[1] = (uint32_t)step[1] << 12;
            clip.movement.v[2] = (uint32_t)step[2] << 12;
            clip.bias = 0;
            clip.limit = 0;
            clip.scale = 0x10000;
            clip.slide_limit = 0;
            end[0] = (uint32_t)start[0] + step[0];
            end[1] = (uint32_t)start[1] + step[1];
            end[2] = (uint32_t)start[2] + step[2];
#define CABS(x) ((x) >= 0 ? (x) : (int32_t)(0u - (uint32_t)(x)))
#define CMAX(x, y) ((x) < (y) ? (y) : (x))
            bias = CABS(clip.bias);
            limit = CABS(clip.limit);
            scale = CABS(clip.scale);
            if (bias < CMAX(limit, scale))
                spread = CMAX(CABS(clip.limit), CABS(clip.scale));
            else
                spread = CABS(clip.bias);
            sub_80094DEC(clip.position.v, clip.radius, (uint32_t)clip.position.v[1] - clip.radius,
                         (uint32_t)clip.position.v[1] + clip.radius, clip.movement.v, spread, spread, bounds);
        } else {
            clip.position = *(const Vector *)end;
            clip.radius = 80;
            clip.bias = 0x8000;
            clip.limit = 0x20000;
            clip.scale = 0x10000;
            clip.movement.v[0] = 0;
            clip.movement.v[1] = 0;
            clip.movement.v[2] = 0;
            clip.slide_limit = 0;
            spread = 0x20000;
            sub_80094DEC(clip.position.v, clip.radius, (uint32_t)clip.position.v[1] - clip.radius,
                         (uint32_t)clip.position.v[1] + clip.radius, clip.movement.v, spread, spread, bounds);
        }
        for (list = 0; list < 2; ++list) {
            Link *node;
            if (!list)
                node = (Link *)gCameraAnim.model_28;
            else {
                node = 0;
                if (camera_actor && camera_actor->id == gCASJoystickGobjID)
                    node = camera_actor->shape->faces;
            }

            if ((int32_t)(uintptr_t)node >= 0)
                continue;
            /* Retain the list walk after the address sign test. */
            __asm__("" : "=r"(node) : "0"(node));
            for (; node; node = node->next) {
                const Face *face = &node->face;
                int32_t id = (((uint32_t)face->embedded.flags << 18) >> 22) - 1;
                const Point *p0, *p1, *p2;
                int32_t j;
                uint32_t owner;
                clip.face = face;
                __asm__("" : : "m"(clip.face));
                /* The ID is one-based in bits 4..13. For a static face, retail
                 * fetches a word 24 bytes before the object table in the loaded
                 * world, but never interprets that word as an actor. */
                owner = *(const uint32_t *)((uint32_t)gameObjectsInfo + (uint32_t)id * 76u + 52u);
                if (id >= 0 && (uint32_t)(((const Actor *)owner)->kind - 1) < 2 &&
                    (camera_mode != 12 || camera_submode != 2))
                    continue;
                p0 = clip.face->point[0];
                p1 = clip.face->point[1];
                p2 = clip.face->point[2];
                {
                    uint8_t inside;
                    if (clip.face->vertices == 3) {
                        if (IN_BOUNDS3(1) && IN_BOUNDS3(0) && IN_BOUNDS3(2))
                            goto keep;
                        else
                            goto skip;
                    } else if (clip.face->vertices == 4) {
                        const Point *p3 = clip.face->point[3];
                        if (IN_BOUNDS4(1) && IN_BOUNDS4(0) && IN_BOUNDS4(2))
                            goto keep;
                    }
                skip:
                    inside = 0;
                    goto checked;
                keep:
                    inside = 1;
                checked:
                    if (!inside)
                        continue;
                }
                if (pass == 1) {
                    int32_t dot;
                    (void)&dot; /* Keep the intermediate in the probe frame. */
                    dot = clip.face->normal->v[0] * (uint32_t)direction[0] +
                          clip.face->normal->v[1] * (uint32_t)direction[1] +
                          clip.face->normal->v[2] * (uint32_t)direction[2];
                    dot = Q12(dot);
#define ANGLE(x) ((x) >= -4096 ? (x) : -4096)
#define RADIUS(x) ((4096 - ANGLE(x)) >= 6145 ? (120 << 12) : 80 * (4096 - ANGLE(x)))
                    clip.radius = Q12(RADIUS(dot));
                    dot = clip.face->normal->v[0] * (uint32_t)normal_step.v[0] +
                          clip.face->normal->v[1] * (uint32_t)normal_step.v[1] +
                          clip.face->normal->v[2] * (uint32_t)normal_step.v[2];
                    dot = Q12(dot);
                    dot = (int32_t)(0u - (uint32_t)dot);
                    clip.limit = 32 * Q12(3723 * (ANGLE(dot) + 409));
                }
                sub_80096A30((uint8_t *)&clip);
                /* Reject nonzero edge lengths below 24. */
                if (clip.hit == 1) {
                    for (j = 0; j < clip.face->vertices; ++j) {
                        int32_t next = j == clip.face->vertices - 1 ? 0 : j + 1;
                        Vector edge;
                        int32_t length;
#define EDGE_POINT(index) (*(const Point *volatile *)&clip.face->point[(index)])
                        edge.v[0] = EDGE_POINT(next)->v[0] - EDGE_POINT(j)->v[0];
                        edge.v[1] = EDGE_POINT(next)->v[1] - EDGE_POINT(j)->v[1];
                        edge.v[2] = EDGE_POINT(next)->v[2] - EDGE_POINT(j)->v[2];
#undef EDGE_POINT
                        EGSMathFIX_VectorModulus(edge.v, &length);
                        if (((uint32_t)length - 1u) < 23) {
                            clip.hit = 0;
                            break;
                        }
                    }
                }
                if (clip.hit) {
                    collided = 1;
                    if (!pass) {
                        clip.movement.v[0] += (uint32_t)clip.correction.v[0];
                        clip.movement.v[1] += (uint32_t)clip.correction.v[1];
                        clip.movement.v[2] += (uint32_t)clip.correction.v[2];
                        shift.v[0] += (uint32_t)clip.correction.v[0];
                        shift.v[1] += (uint32_t)clip.correction.v[1];
                        shift.v[2] += (uint32_t)clip.correction.v[2];
                    } else {
                        if (clip.correction.v[0] > positive.v[0])
                            positive.v[0] = clip.correction.v[0];
                        if (clip.correction.v[0] < negative.v[0])
                            negative.v[0] = clip.correction.v[0];
                        if (clip.correction.v[1] > positive.v[1])
                            positive.v[1] = clip.correction.v[1];
                        if (clip.correction.v[1] < negative.v[1])
                            negative.v[1] = clip.correction.v[1];
                        if (clip.correction.v[2] > positive.v[2])
                            positive.v[2] = clip.correction.v[2];
                        if (clip.correction.v[2] < negative.v[2])
                            negative.v[2] = clip.correction.v[2];
                    }
                }
            }
        }
        if (pass == 1) {
            shift.v[0] = (uint32_t)positive.v[0] + negative.v[0];
            shift.v[1] = (uint32_t)positive.v[1] + negative.v[1];
            shift.v[2] = (uint32_t)positive.v[2] + negative.v[2];
        }
        shift.v[0] = Q12(shift.v[0]);
        shift.v[1] = Q12(shift.v[1]);
        shift.v[2] = Q12(shift.v[2]);
        end[0] += (uint32_t)shift.v[0];
        end[1] += (uint32_t)shift.v[1];
        end[2] += (uint32_t)shift.v[2];
    }
#undef RADIUS
#undef ANGLE
#undef CABS
#undef CMAX
#undef IN_BOUNDS4
#undef IN_BOUNDS3
#undef ADDR
#undef Q12
    return collided;
}
#endif

#ifdef SF_PS1_MATCHING
/* 0x800CB250, display camera creation. Adapted for US retail from the
 * team's draft and the permitted MrSapps/UnfilteredSyphon 76bbd940
 * EGSCameraCreate in egsdisp.c. See docs/UPSTREAM.md.
 * FORCED: asm_barrier for incoming parent, position, index and slot.
 * volatile keeps both index constraints. register_hint fixes position
 * in s2. spelled_arithmetic preserves the
 * signed halfword slot. offset_arithmetic uses the 244-byte camera
 * stride. dummy_argument reflects the ignored second argument of
 * EGSFrameCreate. */
int32_t sub_800CB250(SfFrame *parent, SfVector3 *posPtr, uint16_t dist, void *region, uint16_t priority,
                     uint8_t otShift, int32_t unused, void **out)
{
    typedef struct SfCcCamera {
        void *frame;
        uint16_t projection, flags;
        uint8_t priority, index, otShift, pad0B;
        void *region;
        uint8_t bgColor[3], pad13;
        int32_t id;
        uint8_t coord[80];
        SfMatrix32 view;
        void *viewCoord;
        void *anims, *sprites, *glines, *polys, *refAnim;
        uint8_t padA0[64];
        uint8_t ambient[3], padE3[13];
        uint8_t fogOn, padF1[3];
    } SfCcCamera;
    extern const SfMatrix32 GsIDMATRIX2;

    register SfVector3 *pos __asm__("$18");
    uint16_t id;
    SfCcCamera *camera;
    SfVector3 p;
    int32_t err, shifted, slot;

    (void)unused;
    /* Three empty clobbers move the incoming parent save ahead of the
     * stack argument loads. With two, the output pointer loads first. */
    __asm__("" : : : "$4");
    __asm__("" : : : "$4");
    __asm__("" : : : "$4");
    pos = posPtr;
    id = gCameraID++;
    __asm__ volatile("" : "=r"(id) : "0"(id));

    __asm__("" : "=r"(pos) : "0"(pos));
    shifted = (int32_t)((uint32_t)id << 16);
    slot = shifted >> 16;
    __asm__ volatile("" : "=r"(slot) : "0"(slot), "r"(shifted));
    camera = (SfCcCamera *)((uintptr_t)&gCameraArray + sizeof(SfCcCamera) * (uint32_t)slot);

    /* The matched allocator ignores argument two, which holds the
     * signed slot at the call site. It never follows this value. */
    err = EGSFrameCreate(&camera->frame, (void *)(uintptr_t)slot);
    if (err != 0) {
        return err;
    }
    camera->id = -1;
    camera->projection = dist;
    camera->priority = priority;
    camera->region = region;
    camera->index = id;
    camera->otShift = otShift;
    camera->flags = 0;
    camera->anims = 0;
    camera->sprites = 0;
    camera->glines = 0;
    camera->polys = 0;
    camera->refAnim = 0;
    camera->bgColor[0] = camera->bgColor[1] = camera->bgColor[2] = 0;
    camera->fogOn = 0;
    camera->ambient[0] = 0x80;
    camera->ambient[1] = 0x80;
    camera->ambient[2] = 0x80;
    /* Set up the view before placing its newly allocated frame. */
    camera->view = GsIDMATRIX2;
    GsInitCoordinate2(0, (uint32_t)(uintptr_t)camera->coord);
    camera->viewCoord = camera->coord;
    EGSFrameGetPosition((SfFrame *)camera->frame, parent, &p);
    p.word[0] += pos->word[0];
    p.word[1] += pos->word[1];
    p.word[2] += pos->word[2];
    EGSFrameSetPosition((SfFrame *)camera->frame, (SfAddress)(uintptr_t)parent, &p);
    *out = camera;
    return 0;
}
#endif

#ifdef SF_PS1_MATCHING
/* 0x8001B584, apply a game camera mode. US retail reconstruction using
 * MrSapps/UnfilteredSyphon 76bbd940 GameCameraApplyMode in gamecam.c
 * with the author's permission. See docs/UPSTREAM.md.
 * FORCED: register_hint keeps the spring apply flags in s2 and s0.
 * duplicate_alias uses a typed control view and the canonical activation
 * field on the same linker symbol. shaping_local retains the initial
 * speed packet and separate mask copies. offset_arithmetic copies the
 * yaw lane at byte four. spelled_arithmetic keeps the original fixed
 * point gain rounding and signed pitch comparison. */
int32_t sub_8001B584(uint32_t mode, uint8_t on, uint8_t cut)
{
    typedef struct {
        int32_t vx, vy, vz, w;
    } Quad;
    typedef struct {
        int32_t vx, vy, vz;
        uint32_t : 32;
    } Triple;
    typedef struct {
        uint8_t prefix[12];
        SfAddress frame;
    } Animation;
    typedef struct {
        uint8_t prefix[8];
        Animation *animation;
    } Actor;
    typedef struct {
        int32_t view;
        SfAddress leadFrame, watchFrame;
        uint32_t scriptType;
        Actor *primary, *target;
        Quad lead, watch;
        uint8_t cut;
        uint8_t pad[3];
    } Mode;
    typedef struct {
        Quad lead, watch, offset, angle;
        int32_t distance, fov;
        Quad yaw, maxVel, maxAccel, gain, angleMin, angleMax;
    } View;
    typedef struct {
        uint32_t index;
        Quad pos;
    } Placement;
    typedef struct {
        Placement *data;
    } Slot;
    typedef struct {
        Actor *primary, *target;
        uint8_t prefix[4];
        SfAddress fixedFrame;
        uint8_t unknown[36];
        struct {
            int32_t matrix[5];
            int32_t t[3];
            SfAddress node;
        } posFrame;
        int32_t mode;
        uint32_t scriptType;
        uint8_t rest[16];
        View *views;
        Mode *modes;
        uint8_t more[14];
        uint8_t cut;
        uint8_t end;
    } Control;
    extern Slot *SfData_80119398[];
    extern const Quad SfByte_800101D0, SfGameCamGainScale, SfGameCamTargetScale;
    extern Control mGameCam __asm__("sf_game_camera_control");
#define SF_MODE_COPY(destination, quad) __builtin_memcpy(&(destination), &(quad), sizeof(SfOffset4))
#define SF_MODE_FRAME(src, dst)                                                                                   \
    do {                                                                                                          \
        if ((src) && (src)->animation)                                                                            \
            (dst) = (src)->animation->frame;                                                                      \
    } while (0)
#define SF_MODE_GAIN(target, factor)                                                                              \
    do {                                                                                                          \
        if ((target) > 0) {                                                                                       \
            int32_t p = (uint32_t)(target) * (uint32_t)(factor);                                                  \
            if (p >= 0)                                                                                           \
                p >>= 12;                                                                                         \
            else                                                                                                  \
                p = -((int32_t)(0u - p) >> 12);                                                                   \
            target = p;                                                                                           \
        }                                                                                                         \
    } while (0)

    extern Mode *SfGameCameraModeTable;
    Mode *info = &SfGameCameraModeTable[mode];
    int32_t *modeSlot = &mGameCam.mode;
    int32_t oldMode = *modeSlot;
    View *view = &mGameCam.views[info->view];
    Quad initialSpeed = SfByte_800101D0, mask = SfByte_800101D0;
    int32_t distance = view->distance;
    Triple angleMaxAccel;
    typedef struct {
        int32_t vx, vy;
        uint32_t : 32;
        uint32_t : 32;
    } Pair;
    typedef struct {
        int32_t vx;
        uint32_t : 32;
        uint32_t : 32;
        uint32_t : 32;
    } Pitch;
    union {
        Quad position;
        Pair intent;
        Pitch pitch;
    } packet;
    union {
        Pitch scalar;
        Quad vector;
    } source;
    union {
        Quad full;
        Triple axes;
    } value;
    union {
        Quad complete;
        Triple active;
    } flags;
    Quad *gainScale;
    register uint8_t applyG __asm__("$18");
    register uint8_t applyM __asm__("$16");
    Triple watch;
    Slot *active;
    (void)on;
    /* Retail copies a second zero vector at sp+16 even though the
     * later speed request takes its values from the view. */
    (void)initialSpeed;
    mGameCam.scriptType = 0;
    mask.vx = 1;
    mask.vy = 1;
    mask.vz = 1;

    /* Yaw and pitch limits. */
    SF_MODE_COPY(gCamera->move_scratch.packet_08, view->angleMax);
    SF_MODE_COPY(gCamera->move_scratch.components_1c, mask);
    gCamera->move_scratch.enabled_2c = 1;
    CameraAccessMoveInfo(gCamera, 1, 6, 3);
    SF_MODE_COPY(gCamera->move_scratch.packet_08, view->angleMin);
    SF_MODE_COPY(gCamera->move_scratch.components_1c, mask);
    gCamera->move_scratch.enabled_2c = 1;
    CameraAccessMoveInfo(gCamera, 1, 6, 2);

    /* An active placement overrides the lead position. */
    active = SfData_80119398[0];
    if (active != 0) {
        mGameCam.modes[mode].lead = ((Placement *)active->data)->pos;
        if (mGameCam.posFrame.node == 0) {
            mGameCam.posFrame.t[0] = mGameCam.modes[mode].lead.vx;
            mGameCam.posFrame.t[1] = 0u - (uint32_t)mGameCam.modes[mode].lead.vy;
            mGameCam.posFrame.t[2] = mGameCam.modes[mode].lead.vz;
        } else {
            EGSFrameSetPosition((SfFrame *)&mGameCam.posFrame, 0, (SfVector3 *)&mGameCam.modes[mode].lead);
        }
    }

    angleMaxAccel.vx = -1;
    angleMaxAccel.vy = -1;
    angleMaxAccel.vz = -1;
    switch (mode) {
    case 4:
    case 10:
        /* look from the fixed frame at the primary */
        info->leadFrame = mGameCam.fixedFrame;
        SF_MODE_FRAME(mGameCam.primary, info->watchFrame);
        if (mode == 4) {
            angleMaxAccel.vx = 0xB60B;
            angleMaxAccel.vy = 0xB60B;
            angleMaxAccel.vz = -1;
        }
        break;

    case 2:
    case 5:
    case 11:
        /* follow the primary, watch the target */
        SF_MODE_FRAME(mGameCam.primary, info->leadFrame);
        SF_MODE_FRAME(mGameCam.target, info->watchFrame);
        angleMaxAccel.vx = 0xB60B;
        angleMaxAccel.vy = 0xB60B;
        angleMaxAccel.vz = -1;
        break;

    case 6:
    case 7:
    case 8:
    case 9:
        /* Mode 9 sets pitch only. Modes 6-8 also request yaw from the
           current angle. Copy the packet as an object representation.
           An inactive axis is not a scalar input. */
        SF_MODE_FRAME(mGameCam.primary, info->leadFrame);
        info->watchFrame = 0;
        mask.vx = 1;
        mask.vy = 0;
        mask.vz = 0;
        if (mode == 9) {
            packet.pitch.vx = view->angle.vx;
        } else {
            int32_t delta;
            mask.vx = 1;
            mask.vy = 1;
            mask.vz = 0;
            if (gCamera->move_channels[6].word_04 == 0) {
                source.scalar.vx = gCamera->move_channels[6].value_0c.word[0];
            } else
                __builtin_memcpy(&source.vector, &gCamera->move_channels[6].value_0c, sizeof(source.vector));
            delta = (uint32_t)view->angle.vx - (uint32_t)source.scalar.vx;
            if ((delta < 0 ? (int32_t)((uint32_t)source.scalar.vx - (uint32_t)view->angle.vx) : delta) < 114)
                packet.intent.vx = view->angle.vx;
            else
                packet.intent.vx = source.scalar.vx;
            /* Only vector channels consume yaw. On a scalar channel
             * this is a copy of object representation, including the
             * first word of padding, never a signed value read. */
            __builtin_memcpy((uint8_t *)&packet + 4, (uint8_t *)&source + 4, 4);
        }
        __builtin_memcpy(&gCamera->move_scratch.packet_08, &packet, 16);
        SF_MODE_COPY(gCamera->move_scratch.components_1c, mask);
        gCamera->move_scratch.enabled_2c = 1;
        CameraAccessMoveInfo(gCamera, 1, 6, 1);
        break;

    case 12:
        /* The first primary check and the reload both use the same
           camera control. No call can replace the pointer between
           the check and its use. */
        {
            uint32_t *script = &mGameCam.scriptType;
            *script = mGameCam.modes[mode].scriptType;
        }
        mGameCam.primary = mGameCam.modes[mode].primary;
        mGameCam.target = mGameCam.modes[mode].target;
        packet.position = mGameCam.modes[mode].lead;
        value.full = mGameCam.modes[mode].watch;
        mGameCam.cut = mGameCam.modes[mode].cut;
        switch (mGameCam.modes[mode].scriptType) {
        case 1:
            /* follow the primary, yaw/pitch along the watch direction */
            {
                Actor *prior = mGameCam.primary;
                mGameCam.target = 0;
                if (prior) {
                    Actor *src = (Actor *)sf_game_camera_control.activation_object;
                    if (src->animation)
                        info->leadFrame = src->animation->frame;
                }
            }
            info->watchFrame = 0;
            flags.active.vx = 1;
            flags.active.vy = 1;
            flags.active.vz = 0;
            SF_MODE_COPY(gCamera->move_scratch.packet_08, value.full);
            __builtin_memcpy(&gCamera->move_scratch.components_1c, &flags.active, 16);
            gCamera->move_scratch.enabled_2c = 1;
            CameraAccessMoveInfo(gCamera, 2, 6, 1);
            break;
        case 2:
            /* look from lead at the primary */
            mGameCam.target = 0;
            info->leadFrame = (SfAddress)&mGameCam.posFrame;
            if (mGameCam.primary) {
                Actor *src = (Actor *)sf_game_camera_control.activation_object;
                if (src->animation)
                    info->watchFrame = src->animation->frame;
            }
            EGSFrameSetPosition((SfFrame *)&mGameCam.posFrame, 0, (SfVector3 *)&packet.position);
            view->distance = 0;
            break;
        case 3:
            /* stand at lead, looking along the watch direction */
            mGameCam.primary = 0;
            mGameCam.target = 0;
            info->leadFrame = (SfAddress)&mGameCam.posFrame;
            info->watchFrame = 0;
            EGSFrameSetPosition((SfFrame *)&mGameCam.posFrame, 0, (SfVector3 *)&packet.position);
            flags.active.vx = 1;
            flags.active.vy = 1;
            flags.active.vz = 0;
            SF_MODE_COPY(gCamera->move_scratch.packet_08, value.full);
            __builtin_memcpy(&gCamera->move_scratch.components_1c, &flags.active, 16);
            gCamera->move_scratch.enabled_2c = 1;
            CameraAccessMoveInfo(gCamera, 2, 6, 1);
            view->distance = 0;
            break;
        case 9: {
            Actor *prior = mGameCam.primary;
            mGameCam.target = 0;
            if (prior) {
                Actor *src = (Actor *)sf_game_camera_control.activation_object;
                if (src->animation)
                    info->leadFrame = src->animation->frame;
            }
        }
            info->watchFrame = 0;
            break;
        }
        angleMaxAccel.vx = 46603;
        angleMaxAccel.vy = 46603;
        angleMaxAccel.vz = -1;
        break;

    default:
        /* follow and watch the primary */
        SF_MODE_FRAME(mGameCam.primary, info->leadFrame);
        info->watchFrame = info->leadFrame;
        if (mode == 1 || mode == 3) {
            /* pitch from the view */
            mask.vx = 1;
            mask.vy = 0;
            mask.vz = 0;
            SF_MODE_COPY(gCamera->move_scratch.packet_08, view->angle);
            SF_MODE_COPY(gCamera->move_scratch.components_1c, mask);
            gCamera->move_scratch.enabled_2c = 1;
            CameraAccessMoveInfo(gCamera, 1, 6, 1);
            if (mode == 1) {
                angleMaxAccel.vx = 0x38E38;
                angleMaxAccel.vy = 0x38E38;
                angleMaxAccel.vz = -1;
            }
        } else {
            angleMaxAccel.vx = 0xB60B;
            angleMaxAccel.vy = 0x22222;
            angleMaxAccel.vz = -1;
        }
        break;
    }

    mask.vx = 1;
    mask.vy = 1;
    mask.vz = 0;
    __builtin_memcpy(&gCamera->move_scratch.packet_08, &angleMaxAccel, 16);
    SF_MODE_COPY(gCamera->move_scratch.components_1c, mask);
    gCamera->move_scratch.enabled_2c = 1;
    CameraAccessMoveInfo(gCamera, 1, 6, 5);

    mGameCam.mode = mode;
    CameraSetLeadFrame(gCamera, info->leadFrame, (SfOffset4 *)&view->lead);
    CameraSetWatchFrame(gCamera, info->watchFrame, (SfOffset4 *)&view->watch);

    /* Leaving script mode also applies the goals immediately. */
    mask.vx = 1;
    mask.vy = 1;
    mask.vz = 1;
    SF_MODE_COPY(gCamera->move_scratch.packet_08, view->offset);
    SF_MODE_COPY(gCamera->move_scratch.components_1c, mask);
    gCamera->move_scratch.enabled_2c = 1;
    CameraAccessMoveInfo(gCamera, 1, 1, 1);
    if (oldMode == 11) {
        SF_MODE_COPY(gCamera->move_scratch.packet_08, view->offset);
        SF_MODE_COPY(gCamera->move_scratch.components_1c, mask);
        CameraAccessMoveInfo(gCamera, 1, 1, 0);
    }
    mask.vx = 1;
    mask.vy = 1;
    mask.vz = 1;
    SF_MODE_COPY(gCamera->move_scratch.packet_08, view->angle);
    SF_MODE_COPY(gCamera->move_scratch.components_1c, mask);
    gCamera->move_scratch.enabled_2c = 1;
    CameraAccessMoveInfo(gCamera, 1, 7, 1);
    if (oldMode == 11) {
        SF_MODE_COPY(gCamera->move_scratch.packet_08, view->angle);
        SF_MODE_COPY(gCamera->move_scratch.components_1c, mask);
        CameraAccessMoveInfo(gCamera, 1, 7, 0);
    }
    gCamera->move_scratch.packet_08.word[0] = view->distance;
    gCamera->move_scratch.enabled_2c = 1;
    CameraAccessMoveInfo(gCamera, 1, 5, 1);
    if (oldMode == 11) {
        gCamera->move_scratch.packet_08.word[0] = view->distance;
        CameraAccessMoveInfo(gCamera, 1, 5, 0);
    }
    if (view->fov >= 0) {
        gCamera->move_scratch.packet_08.word[0] = view->fov;
        gCamera->move_scratch.enabled_2c = 1;
        CameraAccessMoveInfo(gCamera, 1, 8, 1);
    }

    /* The retail view carries the full three-axis speed limit. */

    mask.vx = 1;
    mask.vy = 1;
    mask.vz = 1;
    SF_MODE_COPY(gCamera->move_scratch.packet_08, view->yaw);
    SF_MODE_COPY(gCamera->move_scratch.components_1c, mask);
    gCamera->move_scratch.enabled_2c = 1;
    CameraAccessMoveInfo(gCamera, 1, 6, 4);

    /* The watch point repeats the first spring coefficient on each axis. */
    mask.vx = 1;
    mask.vy = 1;
    mask.vz = 1;
    source.vector = SfGameCamGainScale;
    if (mode == 7 || mode == 8 || mode == 6) {
        gainScale = 0;
    } else {
        gainScale = &source.vector;
    }
    {
        int32_t gain = view->gain.vx, accel = view->maxAccel.vx, speed = view->maxVel.vx;
        watch.vx = gain;
        watch.vy = accel;
        watch.vz = speed;
    }

    applyG = 1;
    if (&view->gain != 0) {
        SF_MODE_COPY(gCamera->move_scratch.packet_08, view->gain);
        SF_MODE_COPY(gCamera->move_scratch.components_1c, mask);
        gCamera->move_scratch.enabled_2c = applyG;
        CameraAccessMoveInfo(gCamera, 1, 0, 6);
        value.full = view->gain;
        if (gainScale != 0) {
            SF_MODE_GAIN(value.full.vx, gainScale->vx);
            SF_MODE_GAIN(value.full.vy, gainScale->vy);
            SF_MODE_GAIN(value.full.vz, gainScale->vz);
        }
        SF_MODE_COPY(gCamera->move_scratch.packet_08, value.full);
        SF_MODE_COPY(gCamera->move_scratch.components_1c, mask);
        gCamera->move_scratch.enabled_2c = applyG;
        CameraAccessMoveInfo(gCamera, 1, 3, 6);
        /* Both branches load the mask used by the watch request. */
        flags.complete = SfGameCamTargetScale;
    } else {
        flags.complete = SfGameCamTargetScale;
    }
    value.axes.vx = watch.vx;
    value.axes.vy = watch.vx;
    value.axes.vz = watch.vx;
    __builtin_memcpy(&gCamera->move_scratch.packet_08, &value.axes, 16);
    SF_MODE_COPY(gCamera->move_scratch.components_1c, flags.complete);
    gCamera->move_scratch.enabled_2c = applyG;
    CameraAccessMoveInfo(gCamera, 1, 2, 6);

    applyM = 1;
    if (&view->maxAccel != 0) {
        SF_MODE_COPY(gCamera->move_scratch.packet_08, view->maxAccel);
        SF_MODE_COPY(gCamera->move_scratch.components_1c, mask);
        gCamera->move_scratch.enabled_2c = applyM;
        CameraAccessMoveInfo(gCamera, 1, 0, 5);
        SF_MODE_COPY(gCamera->move_scratch.packet_08, view->maxAccel);
        SF_MODE_COPY(gCamera->move_scratch.components_1c, mask);
        gCamera->move_scratch.enabled_2c = applyM;
        CameraAccessMoveInfo(gCamera, 1, 3, 5);
        flags.complete = SfGameCamTargetScale;
    } else {
        flags.complete = SfGameCamTargetScale;
    }
    value.axes.vx = watch.vy;
    value.axes.vy = watch.vy;
    value.axes.vz = watch.vy;
    __builtin_memcpy(&gCamera->move_scratch.packet_08, &value.axes, 16);
    SF_MODE_COPY(gCamera->move_scratch.components_1c, flags.complete);
    gCamera->move_scratch.enabled_2c = applyM;
    CameraAccessMoveInfo(gCamera, 1, 2, 5);

    if (&view->maxVel != 0) {
        SF_MODE_COPY(gCamera->move_scratch.packet_08, view->maxVel);
        SF_MODE_COPY(gCamera->move_scratch.components_1c, mask);
        gCamera->move_scratch.enabled_2c = applyM;
        CameraAccessMoveInfo(gCamera, 1, 0, 4);
        SF_MODE_COPY(gCamera->move_scratch.packet_08, view->maxVel);
        SF_MODE_COPY(gCamera->move_scratch.components_1c, mask);
        gCamera->move_scratch.enabled_2c = applyM;
        CameraAccessMoveInfo(gCamera, 1, 3, 4);
    }
    flags.complete = SfGameCamTargetScale;
    value.axes.vx = watch.vz;
    value.axes.vy = watch.vz;
    value.axes.vz = watch.vz;
    __builtin_memcpy(&gCamera->move_scratch.packet_08, &value.axes, 16);
    SF_MODE_COPY(gCamera->move_scratch.components_1c, flags.complete);
    gCamera->move_scratch.enabled_2c = applyM;
    CameraAccessMoveInfo(gCamera, 1, 2, 4);

    if (cut == 1) {
        GameCameraRequestCut();
    }
    view->distance = distance;
    return 1;
#undef SF_MODE_COPY
#undef SF_MODE_FRAME
#undef SF_MODE_GAIN
}
#endif

#ifdef SF_PS1_MATCHING
/* 0x80096A90, classify and resolve detector contacts against the face list.
 * US retail reconstruction from the team contact draft. Compared with
 * MrSapps/UnfilteredSyphon 76bbd940 CollisionDetectorCollideFaces in
 * collision.c with the author's permission. See docs/UPSTREAM.md.
 * FORCED: register_hint and asm_barrier preserve endpoint and vertex
 * lifetimes and the active face across the box call. shaping_local
 * retains the dot product store and separate per-end radius products.
 * volatile keeps the first hit read after the probe. offset_arithmetic
 * locates packed flag words and owner records. spelled_arithmetic keeps
 * the retail fixed-point scaling and sign handling. */
void sub_80096A90(SfCdGobj *actor_input, SfCdDet *detector_input, int32_t correction_limit, void *slots_input,
                  int32_t *count)
{
    typedef struct {
        int16_t v[3];
        uint16_t flags;
    } Vertex;
    typedef union {
        Vertex xyz;
        uint32_t words[2];
    } PackedVertex;
    typedef struct {
        int32_t count;
        uint8_t *flags;
        Vertex *normal;
        PackedVertex embedded;
        Vertex *verts[4];
    } Polygon;
    typedef struct Face {
        struct Face *prev, *next;
        Polygon polygon;
    } Face;
    typedef struct {
        int32_t x, y, z;
        uint32_t : 32;
    } Vector;
    typedef struct {
        uint8_t prefix[404];
        uint32_t flags;
    } ActorState;
    typedef struct {
        uint32_t flags, unused;
        uint8_t type;
    } Classification;
    typedef struct {
        uint16_t unused;
        int16_t id;
        uint8_t prefix[8];
        ActorState *state;
        Classification *classification;
    } Actor;
    typedef struct {
        uint8_t prefix[20];
        int32_t radius, height;
        uint8_t body[288];
        union {
            Vector vector;
            int32_t words[4];
        } position;
        Vector move, result;
    } Detector;
    typedef struct {
        int32_t count;
        Vector points[4];
        Vector normal;
        uint8_t body[40];
        int32_t parameter_a, parameter_b, unknown, elapsed;
        Polygon *polygon;
    } Collision;
    extern void *sub_80097F98(void *);
    extern void sub_80094DEC(int32_t *, int32_t, int32_t, int32_t, int32_t *, int32_t, int32_t, int32_t *);
    extern void sub_80096A30(uint8_t *);
    register Detector *detector __asm__("$23") = (Detector *)(void *)detector_input;
    Vector lo, hi;
    union {
        Vector vec[3];
        int32_t words[12];
    } motion;

    int32_t bounds[8];
    typedef struct {
        Vector origin;
        int32_t clearance;
        Vector travel;
        void *plane;
        int32_t upper_limit, lower_limit, tolerance, correction_limit;
        uint8_t hit;
        int32_t elapsed, duration;
        Vector intercept, start, end;
        Vector difference;
    } Contact;

    register Polygon *poly __asm__("$22");
    Vertex **v;
    Classification *classification;

    register int32_t k __asm__("$2");
    int32_t magnitudeB;
    int32_t magnitudeT;

    int32_t radius;

    uint8_t empty;

    int32_t one;
    Face *face;
    int32_t vertexCount;
    int32_t slope;

    register int32_t tolerance __asm__("$2");
    int32_t ownerIndex;
    uint32_t solidAddr;
    int32_t solidBit;
    SfFlInfo *owner;
    extern void sub_80015364(uint8_t, uint8_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
    extern void sub_80097ED8(uint8_t *, uint8_t *);
    int32_t modelClass;
    int32_t actorId;
    int32_t objectId;
    int32_t vertexIndex;
    Vertex **vertex;
    register uintptr_t nextVertex __asm__("$6");

    register int32_t dx __asm__("$4");
    register int32_t dy __asm__("$5");
    register int32_t dz __asm__("$2");
    register int32_t px __asm__("$2");
    register int32_t py __asm__("$2");
    int32_t pz;
    register int32_t az __asm__("$6");

    int32_t swap;
    Classification *traits;
    uint32_t fakeAddr;
    int32_t fakeBit;
    int32_t contactIndex;
    Collision **slot;
    uintptr_t priorAddr;
    int32_t priorBit;
    int32_t otherX;
    int32_t normalX;
    int32_t dotX;
    int32_t dotY;
    Collision *output;
    int32_t contactClass;

    ActorState *movement;
    int32_t preferTop;
    int32_t *origin;

    Contact record;
    extern const Vector D_800135C4;

    Vector positive, negative;
    Vector edge, length;

    int32_t bottomThreshold, topThreshold;
    register int32_t slideLimit __asm__("$16");

    int32_t dot;
    Actor *actor;
    Collision **slots;
    uint8_t collect;
    Face *head;
    int32_t scaleB, scaleT, radB, radT;
    int32_t spreadB, spreadT;
    char onGround;
    char onSteep;
    uint8_t onWall;
    uint32_t pass;
    int32_t lastOwner;
    char fixedTolerance;
    int32_t floorMinimum;
    int32_t wordIndex;
    int32_t bitOffset;

    __asm__("" : : "r"(detector) : "$16");
    /* Keep the stored intermediate of the duplicate normal test. */
    (void)&dot;
    actor = (Actor *)(void *)actor_input;
    slots = slots_input;
    onGround = 0;
    onSteep = 0;
    onWall = 0;
    lastOwner = -1;
    fixedTolerance = 0;
    classification = actor->classification;
    __asm__("" : "=rm"(actor), "=rm"(slots) : "0"(actor), "1"(slots));
    slideLimit = correction_limit;
    if (classification->type == 9 || (classification->flags & 0x400) != 0)
        fixedTolerance = 1;
    positive = D_800135C4;
    negative = D_800135C4;
    collect = 0;
    if (count)
        collect = slots != 0;
    if (collect)
        *count = 0;
    /* Sweep both detector endpoints. The orientation draft uses a
     * single radius product, but the US routine evaluates each end. */
    head = sub_80097F98(actor);
    hi = detector->position.vector;
    lo = hi;
    lo.y -= (uint32_t)detector->radius;
    hi.y += (uint32_t)detector->radius + detector->height;

    motion.vec[0] = detector->move;
    radB = detector->radius;
    radT = detector->radius;
    motion.vec[1] = lo;
    motion.vec[1].y += (uint32_t)radB;
    motion.vec[2] = hi;
    motion.vec[2].y -= (uint32_t)radT;

#define SF_TOUCH_MAX(a, b) ((a) < (b) ? (b) : (a))
#define SF_TOUCH_MAXF(a, b) ((a) > (b) ? (a) : (b))
    k = (int32_t)(1228u * (uint32_t)radB);

    magnitudeB = (k >= 0) ? k : (int32_t)(0u - (uint32_t)k);
    scaleB = k;
    spreadB = SF_TOUCH_MAXF(SF_TOUCH_MAX(magnitudeB, 26208), 19648);
    k = (int32_t)(1228u * (uint32_t)radT);

    magnitudeT = (k >= 0) ? k : (int32_t)(0u - (uint32_t)k);
    scaleT = k;
    spreadT = SF_TOUCH_MAXF(SF_TOUCH_MAX(magnitudeT, 26208), 19648);
#define SF_TOUCH_FIX12(v) ((v) >= 0 ? (v) >> 12 : -((int32_t)(0u - (uint32_t)(v)) >> 12))
#define SF_TOUCH_POS(v) ((v) >= 0 ? (v) : 0)

    bottomThreshold =
        motion.words[5] + (uint32_t)SF_TOUCH_FIX12((int32_t)((uint32_t)SF_TOUCH_POS(motion.words[1]) + spreadB));
    topThreshold = motion.words[9] +
                   (uint32_t)SF_TOUCH_FIX12((motion.words[1] <= 0 ? (int32_t)((uint32_t)motion.words[1] - spreadT)
                                                                  : (int32_t)(0u - (uint32_t)spreadT)));
    origin = detector->position.words;
    radius = radT;
    if (radB >= radT)
        radius = radB;

    preferTop = spreadB < spreadT;
    sub_80094DEC(origin, radius, lo.y, hi.y, motion.words, (preferTop == 0 ? spreadB : spreadT),
                 (preferTop == 0 ? spreadB : spreadT), bounds);

    record.upper_limit = 19648;
    record.tolerance = 26208;
    record.correction_limit = slideLimit;
    __asm__("" : "=r"(face) : "0"(head));
    /* Mark triangles and quads that overlap the swept box. */
    for (; face; face = face->next) {
        uint16_t *info;
#define IN_BOUNDS3(axis)                                                                                          \
    ((p0->v[axis] >= bounds[axis] || p1->v[axis] >= bounds[axis] || p2->v[axis] >= bounds[axis]) &&               \
     (p0->v[axis] <= bounds[(axis) + 4] || p1->v[axis] <= bounds[(axis) + 4] ||                                   \
      p2->v[axis] <= bounds[(axis) + 4]))
#define IN_BOUNDS4(axis)                                                                                          \
    ((p0->v[axis] >= bounds[axis] || p1->v[axis] >= bounds[axis] || p2->v[axis] >= bounds[axis] ||                \
      p3->v[axis] >= bounds[axis]) &&                                                                             \
     (p0->v[axis] <= bounds[(axis) + 4] || p1->v[axis] <= bounds[(axis) + 4] ||                                   \
      p2->v[axis] <= bounds[(axis) + 4] || p3->v[axis] <= bounds[(axis) + 4]))

        const Vertex *p0, *p1, *p2;
        uint32_t flag;
        uint32_t bit;
        poly = &face->polygon;
        __asm__("" : : "r"(poly));
        info = &face->polygon.embedded.xyz.flags;
        flag = (uintptr_t)info;
        bit = 0;
        if (flag & 3u) {
            bit = (flag & 3u) * 8u;
            flag &= ~3u;
        }
        {
            uint32_t ignored = *(uint32_t *)flag & (1u << bit);
            __asm__("" : : "r"(ignored));
            if (ignored)
                goto next_face;
        }
        p0 = face->polygon.verts[0];
        p1 = face->polygon.verts[1];
        p2 = face->polygon.verts[2];
        {
            uint8_t inside;
            if (face->polygon.count == 3) {
                if (IN_BOUNDS3(1) && IN_BOUNDS3(0) && IN_BOUNDS3(2))
                    goto keep;
                else
                    goto skip;
            } else if (face->polygon.count == 4) {
                const Vertex *p3 = face->polygon.verts[3];
                if (IN_BOUNDS4(1) && IN_BOUNDS4(0) && IN_BOUNDS4(2))
                    goto keep;
            }
        skip:
            inside = 0;
            goto checked;
        keep:
            inside = 1;
        checked:
            if (inside != 1)
                goto next_face;
        }
        {
            vertexCount = poly->count;
            v = poly->verts;
            *info |= 2u;
            if (v[0]->v[1] <= bottomThreshold || v[1]->v[1] <= bottomThreshold || v[2]->v[1] <= bottomThreshold ||
                (vertexCount == 4 && v[3]->v[1] <= bottomThreshold))
                *info |= 8u;
            if (v[0]->v[1] >= topThreshold || v[1]->v[1] >= topThreshold || v[2]->v[1] >= topThreshold ||
                (vertexCount == 4 && v[3]->v[1] >= topThreshold))
                *info |= 4u;
        }
    next_face:;
    }
    __asm__("" : : : "$10");
    /* Test the upper end first. The second pass also checks the
     * lowest accepted vertex before trying a floor correction. */
    pass = 0;
    one = 1;
    floorMinimum = (uint32_t)bottomThreshold - 20u;
    do {
        face = head;
        __asm__("" : : "r"(face));
        if (head) {
            do {
                poly = &face->polygon;
                if ((face->polygon.embedded.xyz.flags & 2) != 0) {
                    __asm__("" : : "r"(poly));
                    vertexCount = face->polygon.count;
                    slope = face->polygon.embedded.xyz.v[1];
                    v = poly->verts;
                    record.hit = 0;
                    if (pass == one) {
                        if ((face->polygon.embedded.xyz.flags & 8) != 0 && slope >= -2047 &&
                            (slope >= 2896 || v[0]->v[1] >= floorMinimum || v[1]->v[1] >= floorMinimum ||
                             v[2]->v[1] >= floorMinimum || (vertexCount == 4 && v[3]->v[1] >= floorMinimum))) {
                            record.plane = poly;
                            record.origin = motion.vec[1];
                            record.travel = detector->move;
                            record.tolerance = 26208;
                            record.lower_limit = scaleB;
                            record.clearance = radB;

                            sub_80096A30((uint8_t *)&record);
                            __asm__ volatile("" : : "m"(record.hit));
                        }
                    } else if ((face->polygon.embedded.xyz.flags & 4) != 0 && slope < 2048) {
                        record.plane = poly;
                        record.origin = motion.vec[2];
                        record.travel = detector->move;
                        record.lower_limit = scaleT;
                        if (!fixedTolerance)
                            tolerance = (int32_t)((uint32_t)radT << 11);
                        else
                            tolerance = 26208;
                        __asm__("" : : "r"(tolerance));
                        record.tolerance = tolerance;
                        __asm__("" : : "m"(record.tolerance));
                        record.clearance = radT;

                        sub_80096A30((uint8_t *)&record);
                    }
                    if (record.hit) {
                        ownerIndex = (int32_t)(((uint32_t)poly->embedded.xyz.flags << 18) >> 22) - 1;
                        if (ownerIndex >= 0) {
                            solidAddr = (uintptr_t)&poly->embedded.xyz.flags;
                            if (ownerIndex != lastOwner) {
                                solidBit = 14;
                                if ((solidAddr & 3) != 0) {
                                    solidBit = 8 * (solidAddr & 3) + 14;
                                    solidAddr &= 0xFFFFFFFC;
                                }
                                wordIndex = solidBit >> 5;
                                solidBit &= 31;
                                if ((*(uint32_t *)(solidAddr + 4u * (uint32_t)wordIndex) &
                                     ((uint32_t)one << solidBit)) != 0) {
                                    owner = (SfFlInfo *)((uint32_t)ownerIndex * 76u + (uintptr_t)gameObjectsInfo);
                                    if (owner->runtime->npcState != 7) {
                                        if (ownerIndex == 666 ||
                                            (modelClass = gameObjectsModelInfo[owner->modelIndex].class_00,
                                             modelClass != 32) &&
                                                modelClass != 55) {
                                            actorId = actor->id;
                                            objectId = ownerIndex;
                                            sub_80015364(0x1Au, 1u, actorId, objectId, 0, 0, 0, 0);
                                        }
                                    }
                                }
                            }
                        }
                        lastOwner = ownerIndex;
                        if (record.hit == one) {
                            if (slope >= 2897) {
                                int32_t last;
                                /* The final edge wraps back to the first vertex. */
                                for (vertexIndex = 0; vertexIndex < vertexCount; ++vertexIndex) {
                                    last = vertexCount - 1;
                                    vertex = &v[vertexIndex];
                                    nextVertex = (vertexIndex != last) ? vertexIndex + 1 : 0;
                                    nextVertex = nextVertex * 4u + (uintptr_t)v;
                                    __asm__("" : "=r"(nextVertex) : "0"(nextVertex));
                                    dx = (*(Vertex **)nextVertex)->v[0];
                                    px = (*vertex)->v[0];
                                    dx -= px;
                                    edge.x = dx;
                                    dy = (*(Vertex **)nextVertex)->v[1];
                                    py = (*vertex)->v[1];
                                    if (dx < 0)
                                        dx = -dx;
                                    length.x = dx;
                                    __asm__("" : : "m"(length.x));
                                    dy -= py;
                                    edge.y = dy;
                                    dz = (*(Vertex **)nextVertex)->v[2];
                                    pz = (*vertex)->v[2];
                                    if (dy < 0)
                                        dy = -dy;
                                    length.y = dy;
                                    dz -= pz;
                                    az = dz;
                                    if (dz < 0)
                                        az = -az;
                                    edge.z = dz;
                                    length.z = az;
                                    if (length.x < length.y) {
                                        swap = length.x;
                                        length.x = length.y;
                                        length.y = swap;
                                    }
                                    if (length.x < length.z) {
                                        swap = length.x;
                                        length.x = length.z;
                                        length.z = swap;
                                    }
                                    if ((uint32_t)(length.x + ((length.y + length.z) >> 2) - 1) < 0xA)
                                        record.hit = 0;
                                }
                            }
                            if (record.hit == one) {
                                if (ownerIndex >= 0 && ownerIndex != 666 &&
                                    gameObjectsModelInfo[gameObjectsInfo[ownerIndex].definition_00].class_00 ==
                                        55) {
                                    traits = actor->classification;
                                    if ((traits->flags & 8) != 0 || traits->type == 8 ||
                                        (traits->flags & 0x400) != 0)
                                        record.hit = 0;
                                }
                                fakeAddr = (uintptr_t)&poly->embedded.xyz.flags;
                                if (record.hit == one) {
                                    fakeBit = 15;
                                    if ((fakeAddr & 3) != 0) {
                                        fakeBit = 8 * (fakeAddr & 3) + 15;
                                        fakeAddr &= 0xFFFFFFFC;
                                    }
                                    wordIndex = fakeBit >> 5;
                                    fakeBit &= 31;
                                    if ((*(uint32_t *)(fakeAddr + 4u * (uint32_t)wordIndex) &
                                         ((uint32_t)one << fakeBit)) == 0) {
                                        /* Reject an opposing contact already in the list. */
                                        for (contactIndex = 0; contactIndex < *count; ++contactIndex) {
                                            slot = &slots[contactIndex];
                                            if (record.elapsed < 20960 || (*slot)->elapsed < 20960) {
                                                register uint32_t flagWord __asm__("$2");
                                                priorAddr = (uintptr_t) & (*slot)->polygon->embedded.xyz.flags;
                                                priorBit = 15;
                                                if ((priorAddr & 3) != 0) {
                                                    bitOffset = 8 * (priorAddr & 3);
                                                    __asm__("" : : "r"(bitOffset));
                                                    priorBit = bitOffset + 15;
                                                    priorAddr &= 0xFFFFFFFC;
                                                }
                                                __asm__("" : : "r"(priorAddr), "r"(priorBit));
                                                wordIndex = priorBit >> 5;
                                                priorBit &= 31;
                                                flagWord = *(uint32_t *)(priorAddr + 4u * (uint32_t)wordIndex);
                                                __asm__("" : : "r"(flagWord));
                                                if ((flagWord & ((uint32_t)one << priorBit)) == 0) {
                                                    otherX = (*slot)->normal.x;
                                                    normalX = poly->normal->v[0];
                                                    dotX = EGSMathFIXMul(normalX, otherX);
                                                    dotY = EGSMathFIXMul(poly->normal->v[1], ((*slot)->normal.y));
                                                    dot = (uint32_t)dotX + (uint32_t)dotY +
                                                          EGSMathFIXMul(poly->normal->v[2], ((*slot)->normal.z));
                                                    if (dot < -4014) {
                                                        record.hit = 0;
                                                        goto duplicates_checked;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                duplicates_checked:
                                    if (record.hit == one) {
                                        detector->move.x += (uint32_t)record.end.x;
                                        detector->move.y += (uint32_t)record.end.y;
                                        detector->move.z += (uint32_t)record.end.z;
                                        detector->result.x += (uint32_t)record.end.x;
                                        detector->result.y += (uint32_t)record.end.y;
                                        detector->result.z += (uint32_t)record.end.z;
                                        if (record.difference.x > positive.x)
                                            positive.x = record.difference.x;
                                        if (record.difference.x < negative.x)
                                            negative.x = record.difference.x;
                                        if (record.difference.y > positive.y)
                                            positive.y = record.difference.y;
                                        if (record.difference.y < negative.y)
                                            negative.y = record.difference.y;
                                        if (record.difference.z > positive.z)
                                            positive.z = record.difference.z;
                                        if (record.difference.z < negative.z)
                                            negative.z = record.difference.z;
                                        if (slope >= 2048) {
                                            if (pass == one) {
                                                onGround = 1;
                                                if (slope >= 2896)
                                                    onSteep = 1;
                                            }
                                        } else if (slope >= -2048)
                                            onWall = 1;
                                        if (collect == one && (int32_t)*count < 15) {
                                            output = slots[*count];
                                            sub_80097ED8((uint8_t *)poly, (uint8_t *)output);
                                            if (ownerIndex >= 0 && ownerIndex != 666 &&
                                                ((contactClass = gameObjectsModelInfo[gameObjectsInfo[ownerIndex]
                                                                                          .definition_00]
                                                                     .class_00,
                                                  contactClass == 15) ||
                                                 contactClass == 67)) {
                                                slots[*count]->parameter_a = 0u;
                                                slots[*count]->parameter_b = 0u;
                                            } else {
                                                slots[*count]->parameter_a = 6195u;
                                                slots[*count]->parameter_b = 2162u;
                                            }

                                            slots[*count]->elapsed = record.elapsed;
                                            slots[*count]->polygon = poly;
                                            ++*count;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                face = face->next;
            } while (face);
        }
        ++pass;
    } while (pass < 2);
    /* Apply one third of the signed extrema on each axis, then
     * clear the temporary face flags before publishing movement. */
    edge.x = positive.x + negative.x;
    edge.y = positive.y + negative.y;
    edge.z = positive.z + negative.z;
    edge.x /= 3;
    edge.y /= 3;
    edge.z /= 3;
    detector->result.x += (uint32_t)edge.x;
    detector->result.y += (uint32_t)edge.y;
    face = head;
    empty = head == 0;
    detector->result.z += (uint32_t)edge.z;
    if (!empty) {
        int32_t keep = -15;
        __asm__("" : "=r"(keep) : "0"(keep));
        do {
            face->polygon.embedded.xyz.flags &= keep;
            face = face->next;
        } while (face);
    }
    if (onSteep)
        actor->state->flags |= 0x100000u;
    if (onGround)
        actor->state->flags |= 4u;

    if (onWall) {
        movement = actor->state;

        movement->flags |= 2u;
    }
#undef IN_BOUNDS3
#undef IN_BOUNDS4
#undef SF_TOUCH_FIX12
#undef SF_TOUCH_MAX
#undef SF_TOUCH_MAXF
#undef SF_TOUCH_POS
}
#endif

#ifdef SF_PS1_MATCHING
/* US pane particle range mask. Compared with ParticleRangeMask in
 * MrSapps/UnfilteredSyphon 76bbd940 particle.c with the author's permission.
 * FORCED: register_hint binds the GTE output to v1. The asm_barrier keeps
 * extent and the initial return value live. spelled_arithmetic preserves
 * the nontrapping negate even for INT_MIN. gte_lzc_asm covers only the
 * approved SF_GTE_LZC at 0x80052460 through 0x8005246F. */
int32_t sub_80052448(int32_t extent)
{
    register int32_t leadingBits __asm__("$3");
    int32_t result = 0;

    if (extent < 0)
        extent = (int32_t)(0u - (uint32_t)extent);
    if (extent > 0) {
        __asm__("" : "=r"(extent) : "0"(extent), "r"(result));
        leadingBits = 0;
        SF_GTE_LZC(leadingBits, extent);
        /* Retail performs the transfer but never uses its result. */
        result = 0x7fffffff;
    }
    return result;
}
#endif
