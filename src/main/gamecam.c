/* SF1 unit: camera_calls part 3 of 7 */
int32_t GameCameraRequestModeBit(int32_t mode, uint8_t enabled, uint8_t *unused_option, uint32_t *context)
{
    int32_t highest;
    (void)unused_option;
    if (enabled == 0) {
        if ((sf_game_camera_control.requested_modes_64 & SF_CAMERA_MODE_BIT(mode)) == 0)
            return 0;
        sf_game_camera_control.requested_modes_64 &= ~SF_CAMERA_MODE_BIT(mode);
    } else
        sf_game_camera_control.requested_modes_64 |= SF_CAMERA_MODE_BIT(mode);
    for (highest = SF_CAMERA_MAX_REQUESTED_MODE; highest >= 0; --highest) {
        if ((sf_game_camera_control.requested_modes_64 & (1u << highest)) != 0) {
            if (mode < highest)
                return 0;
            *context = ((uint32_t *)(uintptr_t)sf_game_camera_control.mode_contexts_78)[highest];
            return 1;
        }
    }
    return 0;
}


/* SF1 unit: camera_calls part 1 of 7 */
#include "sf/recovered.h"

int32_t GameCameraRequestJoystickMode(int32_t mode, uint8_t enabled)
{
    int32_t priority = ((int32_t *)(uintptr_t)sf_game_camera_control.joystick_priorities_7c)[mode];
    int32_t highest;
    if (enabled == 0) {
        if ((sf_game_camera_control.joystick_requests_6c & SF_CAMERA_MODE_BIT(priority)) == 0)
            return 0;
        sf_game_camera_control.joystick_requests_6c &= ~SF_CAMERA_MODE_BIT(priority);
    } else
        sf_game_camera_control.joystick_requests_6c |= SF_CAMERA_MODE_BIT(priority);
    for (highest = SF_CAMERA_MAX_REQUESTED_MODE; highest >= 0; --highest) {
        if ((sf_game_camera_control.joystick_requests_6c & (1u << highest)) != 0) {
            GameSysJoystickSetMode(((int32_t *)(uintptr_t)sf_game_camera_control.joystick_modes_80)[highest]);
            sf_game_camera_control.joystick_mode_68 = ((int32_t *)(uintptr_t)sf_game_camera_control.joystick_modes_80)[highest];
            return 1;
        }
    }
    GameSysJoystickSetMode(5);
    sf_game_camera_control.joystick_mode_68 = 5;
    return 1;
}


/* SF1 unit: camera_calls part 2 of 7 */
int32_t GameCameraGetMode(void)
{
    return sf_game_camera_control.mode_58;
}

int32_t GameCameraGetAction(void)
{
    return sf_game_camera_control.action_60;
}


/* SF1 unit: main_a_retail part 138 of 278 */
/* GameCameraCheckMode: retail 0x8001C960, 24 bytes; prototype 0x8001C4D4 (SIPHON.MAP). */
int32_t GameCameraCheckMode(int32_t mode)
{
    return sf_game_camera_control.mode_58 == mode;
}

/* SfGameCameraGetModeWord5C: retail 0x8001C978, 16 bytes; AUTHORED name. */
int32_t SfGameCameraGetModeWord5C(void)
{
    return *(int32_t *)sf_game_camera_control.unknown_5c;
}

/* SfGameCameraCheckModeWord5C: retail 0x8001C988, 24 bytes; AUTHORED name. */
int32_t SfGameCameraCheckModeWord5C(int32_t mode)
{
    return *(int32_t *)sf_game_camera_control.unknown_5c == mode;
}

/* GameCameraCheckAction: retail 0x8001C9B0, 24 bytes; prototype 0x8001C4FC (SIPHON.MAP). */
int32_t GameCameraCheckAction(int32_t action)
{
    return sf_game_camera_control.action_60 == action;
}

/* GameCameraCheckJoystickMode: retail 0x8001C9D8, 24 bytes; prototype 0x8001C524 (SIPHON.MAP). */
int32_t GameCameraCheckJoystickMode(int32_t mode)
{
    return sf_game_camera_control.joystick_mode_68 == mode;
}


/* SF1 unit: main_a_retail part 10 of 278 */
/* GameCameraSetAction: retail 0x8001C9C8, 16 bytes; prototype 0x8001C514 (SIPHON.MAP). */
void GameCameraSetAction(int32_t action)
{
    extern int32_t SfGameCameraAction;
    SfGameCameraAction = action;
}


/* SF1 unit: camera_calls part 4 of 7 */
int32_t GameCameraSetModeDefault(uint8_t enabled, SfAddress object, int8_t option)
{
    uint8_t checked_option = (uint8_t)option;
    uint32_t context;
    if ((uint8_t)GameCameraRequestModeBit(0, enabled, &checked_option, &context) == 1) {
        if (object != 0)
            sf_game_camera_control.activation_object = object;
        GameCameraApplyMode(context, enabled, checked_option);
    }
    GameCameraRequestJoystickMode(0, enabled);
    return 1;
}


/* SF1 unit: main_a_retail part 128 of 278 */
/* GameCameraSetModeFixedDirection: retail 0x8001CA84, 156 bytes; prototype 0x8001C5D0 (SIPHON.MAP). */
int32_t GameCameraSetModeFixedDirection(uint8_t enabled, SfAddress object, int8_t option)
{
    uint8_t checked_option = (uint8_t)option;
    uint32_t context;
    int32_t mode = 1;
    if ((uint8_t)GameCameraRequestModeBit(1, enabled, &checked_option, &context) == mode) {
        if (object != 0)
            sf_game_camera_control.activation_object = object;
        GameCameraApplyMode(context, enabled, checked_option);
    }
    GameCameraRequestJoystickMode(mode, enabled);
    return 1;
}


/* SF1 unit: main_a_retail part 186 of 278 */
/* GameCameraSetModeFollowAndWatch: retail 0x8001CB20, 176 bytes; prototype 0x8001C66C (SIPHON.MAP). */
int32_t GameCameraSetModeFollowAndWatch(uint8_t enabled, SfAddress object, SfAddress watch, int8_t option)
{
    uint8_t checked_option = (uint8_t)option;
    uint32_t context;
    if ((uint8_t)GameCameraRequestModeBit(2, enabled, &checked_option, &context) == 1) {
        if (object != 0)
            sf_game_camera_control.activation_object = object;
        if (watch != 0)
            *(SfAddress *)sf_game_camera_control.unknown_04 = watch;
        GameCameraApplyMode(context, enabled, checked_option);
    }
    GameCameraRequestJoystickMode(2, enabled);
    return 1;
}

/* GameCameraSetModeHang: retail 0x8001CDAC, 176 bytes; prototype 0x8001C828 (SIPHON.MAP). */
int32_t GameCameraSetModeHang(uint8_t enabled, SfAddress object, SfAddress watch, int8_t option)
{
    uint8_t checked_option = (uint8_t)option;
    uint32_t context;
    if ((uint8_t)GameCameraRequestModeBit(5, enabled, &checked_option, &context) == 1) {
        if (object != 0)
            sf_game_camera_control.activation_object = object;
        if (watch != 0)
            *(SfAddress *)sf_game_camera_control.unknown_04 = watch;
        GameCameraApplyMode(context, enabled, checked_option);
    }
    GameCameraRequestJoystickMode(5, enabled);
    return 1;
}


/* SF1 unit: main_a_retail part 60 of 278 */
/* GameCameraSetModeGetBehind: retail 0x8001CBD0, 148 bytes; prototype 0x8001C700 (SIPHON.MAP). */
int32_t GameCameraSetModeGetBehind(uint8_t enabled, SfAddress object, int8_t option)
{
    uint8_t checked_option = (uint8_t)option;
    uint32_t context;
    if ((uint8_t)GameCameraRequestModeBit(3, enabled, &checked_option, &context) == 1) {
        if (object != 0)
            sf_game_camera_control.activation_object = object;
        GameCameraApplyMode(context, enabled, checked_option);
    }
    GameCameraRequestJoystickMode(3, enabled);
    return 1;
}

/* GameCameraSetModeWaist: retail 0x8001CE5C, 148 bytes; prototype 0x8001C8BC (SIPHON.MAP). */
int32_t GameCameraSetModeWaist(uint8_t enabled, SfAddress object, int8_t option)
{
    uint8_t checked_option = (uint8_t)option;
    uint32_t context;
    if ((uint8_t)GameCameraRequestModeBit(6, enabled, &checked_option, &context) == 1) {
        if (object != 0)
            sf_game_camera_control.activation_object = object;
        GameCameraApplyMode(context, enabled, checked_option);
    }
    GameCameraRequestJoystickMode(6, enabled);
    return 1;
}

/* GameCameraSetModeHead: retail 0x8001CEF0, 148 bytes; prototype 0x8001C950 (SIPHON.MAP). */
int32_t GameCameraSetModeHead(uint8_t enabled, SfAddress object, int8_t option)
{
    uint8_t checked_option = (uint8_t)option;
    uint32_t context;
    if ((uint8_t)GameCameraRequestModeBit(7, enabled, &checked_option, &context) == 1) {
        if (object != 0)
            sf_game_camera_control.activation_object = object;
        GameCameraApplyMode(context, enabled, checked_option);
    }
    GameCameraRequestJoystickMode(7, enabled);
    return 1;
}


/* SF1 unit: main_a_retail part 190 of 278 */
/* GameCameraSetModeSnapToWall: retail 0x8001CC64, 328 bytes; prototype 0x8001C794 (SIPHON.MAP). */
int32_t GameCameraSetModeSnapToWall(uint8_t enabled, SfAddress object, SfVector3 *position, int32_t extra, uint8_t option)
{
    extern int32_t SfGameCameraModeRequest(uint8_t *enabled, int32_t mode, SfVector3 *position, int32_t extra);
    uint8_t checked_option = (uint8_t)option;
    uint32_t context;
    int32_t mode = 4;
    if ((uint8_t)SfGameCameraModeRequest(&enabled, 4, position, extra) != 0) {
        if (object != 0)
            sf_game_camera_control.activation_object = object;
        if (position != 0) {
            EGSFrameSetPosition((SfFrame *)(sf_game_camera_control.unknown_04 + 48), 0, position);
        } else {
            SfVector3 wall;
            wall.word[0] = *(uint32_t *)(**(uint8_t ***)gCamera + 20);
            wall.word[1] = *(uint32_t *)(**(uint8_t ***)gCamera + 24);
            wall.word[2] = *(uint32_t *)(**(uint8_t ***)gCamera + 28);
            wall.word[1] = 0u - wall.word[1];
            EGSFrameSetPosition((SfFrame *)(sf_game_camera_control.unknown_04 + 48), 0, &wall);
        }
        *(SfFrame **)(sf_game_camera_control.unknown_04 + 8) = (SfFrame *)(sf_game_camera_control.unknown_04 + 48);
        if ((uint8_t)GameCameraRequestModeBit(mode, enabled, &checked_option, &context) == 1)
            GameCameraApplyMode(context, enabled, checked_option);
        GameCameraRequestJoystickMode(mode, enabled);
    }
    return 1;
}


/* SF1 unit: main_a_retail part 209 of 278 */
/* GameCameraSetModeStrafe: retail 0x8001CF84, 148 bytes; prototype 0x8001C9E4 (SIPHON.MAP). */
int32_t GameCameraSetModeStrafe(uint8_t enabled, SfAddress object, int8_t option)
{
    uint8_t checked_option = (uint8_t)option;
    uint32_t context;
    if ((uint8_t)GameCameraRequestModeBit(8, enabled, &checked_option, &context) == 1) {
        if (object != 0)
            sf_game_camera_control.activation_object = object;
        GameCameraApplyMode(context, enabled, checked_option);
    }
    GameCameraRequestJoystickMode(8, enabled);
    return 1;
}

/* GameCameraSetModeTarget: retail 0x8001D018, 148 bytes; prototype 0x8001CA78 (SIPHON.MAP). */
int32_t GameCameraSetModeTarget(uint8_t enabled, SfAddress object, int8_t option)
{
    uint8_t checked_option = (uint8_t)option;
    uint32_t context;
    if ((uint8_t)GameCameraRequestModeBit(9, enabled, &checked_option, &context) == 1) {
        if (object != 0)
            sf_game_camera_control.activation_object = object;
        GameCameraApplyMode(context, enabled, checked_option);
    }
    GameCameraRequestJoystickMode(9, enabled);
    return 1;
}


/* SF1 unit: main_a_retail part 203 of 278 */
/* GameCameraSetModeRail: retail 0x8001D1F0, 172 bytes; prototype 0x8001CBBC (SIPHON.MAP). */
void GameCameraSetModeRail(uint8_t enabled, SfAddress object, SfAddress watch, int8_t option)
{
    uint8_t checked_option = (uint8_t)option;
    uint32_t context;
    if ((uint8_t)GameCameraRequestModeBit(11, enabled, &checked_option, &context) == 1) {
        if (object != 0)
            sf_game_camera_control.activation_object = object;
        if (watch != 0)
            *(SfAddress *)sf_game_camera_control.unknown_04 = watch;
        GameCameraApplyMode(context, enabled, checked_option);
    }
    GameCameraRequestJoystickMode(11, enabled);
}

/* GameCameraSetModeFirstPerson: retail 0x8001D0AC, 324 bytes; prototype 0x8001CB28 (SIPHON.MAP). */
void GameCameraSetModeFirstPerson(uint8_t enabled, SfAddress object, SfVector3 *position, int32_t extra, uint8_t option)
{
    extern int32_t SfGameCameraModeRequest(uint8_t *enabled, int32_t mode, SfVector3 *position, int32_t extra);
    uint8_t checked_option = (uint8_t)option;
    uint32_t context;
    int32_t mode = 10;
    if ((uint8_t)SfGameCameraModeRequest(&enabled, 10, position, extra) != 0) {
        if (object != 0)
            sf_game_camera_control.activation_object = object;
        if (position != 0) {
            EGSFrameSetPosition((SfFrame *)(sf_game_camera_control.unknown_04 + 48), 0, position);
        } else {
            SfVector3 wall;
            wall.word[0] = *(uint32_t *)(**(uint8_t ***)gCamera + 20);
            wall.word[1] = *(uint32_t *)(**(uint8_t ***)gCamera + 24);
            wall.word[2] = *(uint32_t *)(**(uint8_t ***)gCamera + 28);
            wall.word[1] = 0u - wall.word[1];
            EGSFrameSetPosition((SfFrame *)(sf_game_camera_control.unknown_04 + 48), 0, &wall);
        }
        *(SfFrame **)(sf_game_camera_control.unknown_04 + 8) = (SfFrame *)(sf_game_camera_control.unknown_04 + 48);
        if ((uint8_t)GameCameraRequestModeBit(mode, enabled, &checked_option, &context) == 1)
            GameCameraApplyMode(context, enabled, checked_option);
        GameCameraRequestJoystickMode(mode, enabled);
    }
}


/* SF1 unit: demo_map_matches part 89 of 270 */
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

/* 0x8002062C: GameCameraGetLeadDistance (authored name; counterpart unnamed in both MAPs). Reads the lead-entry distance (+0x40) selected by the current camera mode's lead index into *out, through the lead and mode tables held in the camera control words at +0x70 and +0x74. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void GameCameraGetLeadDistance(int32_t *out)
{
    typedef struct LeadMode {
        int32_t lead;
        uint8_t opaque04[56];
    } LeadMode;
    typedef struct LeadEntry {
        SfTransformVector4 lead_offset;
        SfTransformVector4 watch_offset;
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

/* 0x80020684: GameCameraSetLeadDistance (authored name; counterpart unnamed in both MAPs). Sets the lead-entry distance (+0x40) selected by camera mode `mode` to `value` (counterpart of GameCameraGetLeadDistance). Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void GameCameraSetLeadDistance(int32_t mode, int32_t value)
{
    typedef struct LeadMode {
        int32_t lead;
        uint8_t opaque04[56];
    } LeadMode;
    typedef struct LeadEntry {
        SfTransformVector4 lead_offset;
        SfTransformVector4 watch_offset;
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
    typedef struct LeadMode {
        int32_t lead;
        uint8_t opaque04[56];
    } LeadMode;
    typedef struct LeadEntry {
        SfTransformVector4 lead_offset;
        SfTransformVector4 watch_offset;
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


/* SF1 unit: main_a_retail part 212 of 278 */
/* GameCameraSetMode: retail 0x8001D384, 272 bytes; prototype 0x8001D354 (SIPHON.MAP). */
void GameCameraSetMode(int32_t mode, int32_t kind, int32_t a2, int32_t a3, SfVector3 *position, int32_t a5, int32_t extra, uint8_t enabled, int8_t option)
{
    extern int32_t SfGameCameraModeRequest(uint8_t *enabled, int32_t mode, SfVector3 *position, int32_t extra);
    extern void SfGameCameraModeConfigure(SfAddress context, int32_t kind, int32_t a2, int32_t a3, SfVector3 *position, int32_t a5, int32_t option);
    uint32_t context;
    if (kind == 2 && (uint8_t)SfGameCameraModeRequest(&enabled, mode, position, extra) == 0)
        return;
    SfGameCameraModeConfigure(((SfAddress *)(uintptr_t)sf_game_camera_control.mode_contexts_78)[mode], kind, a2, a3, position, a5, (uint8_t)option);
    if ((uint8_t)GameCameraRequestModeBit(mode, enabled, (uint8_t *)&option, &context) == 1)
        GameCameraApplyMode(context, enabled, (uint8_t)option);
    GameCameraRequestJoystickMode(mode, enabled);
}


/* SF1 unit: demo_map_matches part 100 of 270 */
/* 0x8001D494: GameCameraSetModeDeath (prototype and demo SIPHON.MAP name, directly before GameCameraResetModeToDefault). Selects the death camera mode (12) through GameCameraSetMode, passing the caller's arguments through with `enabled` and `option` as the trailing bytes. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void GameCameraSetModeDeath(uint8_t enabled, int32_t kind, int32_t a2, int32_t a3, SfVector3 *position, int32_t a5, int32_t extra, uint8_t option)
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


/* SF1 unit: main_a_retail part 163 of 278 */
/* SfGameCameraModeReturnTrue: retail 0x8001D5A4, 8 bytes; AUTHORED name. */
int32_t SfGameCameraModeReturnTrue(void)
{
    return 1;
}


/* SF1 unit: demo_map_matches part 173 of 270 */
/* 0x8001D5AC: GameCameraUpdateLeadAndWatchOffsets (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Refreshes the game camera's lead and watch offsets: for the primary and target objects whose frame is the camera's lead or watch frame and whose NPC state is 1 or 2, starts from the current mode's default lead/watch offset and, unless camera modes 6, 7 or 8 are active, the object is in a type-1 collision volume or it does not track height, lowers the offset by the object's height above its ground reference (inline frame-height helpers; FriendlyGobjGetReferenceY when the object has a collision volume) when under 234 units, with retail's 32-unit drops for mode 5 objects in health state 2 or flagged 0x100000 and for the primary in mode 12 outside submode 9. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void GameCameraUpdateLeadAndWatchOffsets(void)
{
    typedef struct { uint8_t pad00[20]; int32_t x, y, z; } SfGlFrame;
    typedef struct { uint8_t pad00[12]; SfGlFrame *frame; } SfGlAnim;
    typedef struct { uint8_t pad00[264]; uint8_t tracksHeight; uint8_t pad109[35]; int32_t groundY; uint8_t pad130[112]; int32_t *coll; } SfGlMove;
    typedef struct { uint32_t flags; uint8_t pad04[4]; uint8_t state; } SfGlHealth;
    typedef struct { uint8_t pad00[8]; SfGlAnim *anim; SfGlMove *move; SfGlHealth *health; uint8_t pad14[14]; uint8_t npcState; } SfGlGobj;
    typedef struct { uint8_t pad000[268]; SfGteVector leadOffset; uint8_t pad11C[124]; SfGteVector watchOffset; uint8_t pad1A8[2924]; SfGlFrame *accessFrame; } SfGlCam;
    typedef struct { SfGlGobj *primary; SfGlGobj *target; uint8_t pad08[80]; int32_t mode; int32_t submode; } SfGlCtl;
    extern SfGlCam *sfGlCam __asm__("gCamera");
    extern SfGlCtl sfGlCtl __asm__("sf_game_camera_control");
    extern void SfGlAccess(SfGlCam *cam, int32_t a, int32_t b, int32_t c) __asm__("CameraAccessFrameInfo");
    extern void SfGlLead(int32_t mode, SfGteVector *out) __asm__("GameCameraModeGetDefaultLeadOffset");
    extern void SfGlWatch(int32_t mode, SfGteVector *out) __asm__("GameCameraModeGetDefaultWatchOffset");
    extern uint8_t SfGlCheck(int32_t mode) __asm__("GameCameraCheckMode");
    extern int32_t SfGlRefY(SfGlGobj *gobj, int32_t flag) __asm__("FriendlyGobjGetReferenceY");
    SfGteVector pos;
    SfGteVector offset;
    SfGlFrame *frames[2];
    SfGlGobj *gobj;
    SfGlFrame *frame;
    int32_t i;
    int32_t height;
    auto inline void sfGlPos(SfGlFrame *f, SfGteVector *out);
    auto inline int32_t sfGlHeight(SfGlFrame *f, int32_t ground, SfGteVector *out);
    inline void sfGlPos(SfGlFrame *f, SfGteVector *out)
    {
        out->vx = f->x;
        out->vy = f->y;
        out->vz = f->z;
        out->vy = -out->vy;
    }
    inline int32_t sfGlHeight(SfGlFrame *f, int32_t ground, SfGteVector *out)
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
    typedef struct { uint8_t pad00[4]; int32_t leadFrame; int32_t watchFrame; int32_t scriptType; int32_t primary; int32_t target; int32_t lead[3]; uint8_t pad24[4]; int32_t watch[3]; uint8_t pad34[4]; uint8_t cut; uint8_t pad39[3]; } SfGiMode;
    typedef struct { uint8_t active; uint8_t pad01[67]; } SfGiShake;
    typedef struct { int32_t mode; uint8_t pad04[16]; } SfGiSlot;
    typedef struct {
        void *primary; void *target; uint8_t pad08[8];
        SfGteMatrix base; int32_t baseFlag; SfGteMatrix current;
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
    extern SfGteMatrix sfGiIdentity __asm__("gEGSIdentityMatrix");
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
    extern void SfGiCameraInit(SfGiCam *cam, int32_t a, SfGteVector *pos, SfGteVector *angle, int32_t fov, void *info, int32_t b, int32_t far, void *c, void *d, int32_t e, int32_t f) __asm__("CameraInit");
    extern void *SfGiMemset(void *p, int32_t v, uint32_t n) __asm__("memset");
    extern void SfGiMoveInfo(SfGiCam *cam, int32_t a, int32_t b, int32_t c) __asm__("CameraAccessMoveInfo");
    SfGteVector pos = { 0, 0x180, 0, 0 };
    SfGteVector angle = { 0, 0x800, 0, 0 };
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


/* SF1 unit: claude_main_r6_forced part 1 of 4 */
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
    typedef struct SfCdCamera {
        uint8_t pad000[2704];
        int32_t mode;
        int32_t pad2708;
        SfGteVector value;
    } SfCdCamera;
#define pos ((SfGteVector *)posPtr)
    /* FORCED: args and unused are never referenced; they only give the 120-byte frame retail reserves (the
       vector copies at sp+16 and sp+32, 72 dead bytes above them), as in the upstream draft of the prototype
       func_8001D89C. Without them the body is identical but the frame is 48 bytes (20/32 words). */
    uint8_t args[0x10];
    SfGteVector in;
    SfGteVector out;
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


/* SF1 unit: camera_fov */
/* 0x8001D9A4: sub_8001D9A4 (prototype counterpart in UnfilteredSyphon gamecam.c GameCameraUpdateAngle; retail name unknown).
   Game camera angle update: aims the camera from the eye frame toward the watch frame, eases the eye angle 1/256 of the way
   toward its channel-6 goal, then limits the yaw and pitch error by a dead zone derived from the channel-8 field of view
   and the current camera-control mode. Scripted modes 3 and 9 take the channel-6 goal directly.
   Original bug kept: like GameCameraPlaceOrbit and GameCameraSnapToTargets, retail copies the whole 16-byte channel-8
   goal into an 8-byte field-of-view local when channel 8 is not scalar. In this routine the extra bytes land on the saved
   s0/s1 slots at 176/180(sp). Channel 8 is scalar in every US mode table, so retail never takes that copy; the C keeps
   it because the retail code contains it. This applies only to this routine and needs no audit waiver.
   FORCED (register_hint): see the comment in the body. Reconstructed from US retail with MrSapps/UnfilteredSyphon
   (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body reads retail layouts. */
#include "sf/recovered.h"

#ifdef SF_PS1_MATCHING
int32_t sub_8001D9A4(void)
{
    /* Team camera draft plus MrSapps/UnfilteredSyphon,
       gamecam.c GameCameraUpdateAngle, with the author's permission.
       Channel 8 is scalar in the US retail tables. */
    /* FORCED: register_hint keeps the inlined watch result in v0. */
    typedef struct { int16_t id; int16_t reserved; uint32_t flags; } Ref;
    typedef struct { uint8_t prefix[20]; Ref *reference; uint8_t body[10]; uint8_t state; } Actor;
    extern void sub_8001D924(void *);
    extern const SfOffset4 SfByte_800101D0;
    SfOffset4 dir, angle, scale;
    SfAddress frames[2];
    SfOffset4 at, from, eye, diff, cur;
    SfOffset4 delta;
    uint32_t fov[2];
    int32_t down, up;
#define X(v) ((int32_t)(v).word[0])
#define Y(v) ((int32_t)(v).word[1])
#define Z(v) ((int32_t)(v).word[2])
#define GET_FRAME(which,what) CameraAccessFrameInfo((uint8_t *)gCamera,0,(which),(what))
#define GOAL(index) (*(const SfOffset4 *)gCamera->move_channels[index].unknown_3c)
#define GET_FIRST(index,source,out) if(gCamera->move_channels[index].word_04==0){out.word[0]=source.word[0];}else out=source
#define MODE sf_game_camera_control.mode_58
#define SCRIPT (*(const int32_t *)sf_game_camera_control.unknown_5c)
#define WRAP(axis) {diff.word[axis]=angle.word[axis]-eye.word[axis]; if((int32_t)diff.word[axis]>2048)diff.word[axis]-=4096;else if((int32_t)diff.word[axis]<-2048)diff.word[axis]+=4096;}
#define ALIGN() { GET_FRAME(1,7);dir=gCamera->move_scratch.packet_08; angle.word[1]=sf_math_arctan_provider(dir.word[0],dir.word[2]); EGSGeometryINT_VectorGetAngleFromXZPlane((int32_t *)dir.word,(int32_t *)angle.word);angle.word[2]=0;}
#define APPLY() {scale.word[0]=1;scale.word[1]=1;scale.word[2]=0;sub_8001D924(&angle);}
    angle=SfByte_800101D0;
    scale=SfByte_800101D0;
    GET_FRAME(1,0);
    frames[0]=gCamera->move_scratch.unknown_00;
    GET_FRAME(2,0);
    frames[1]=gCamera->move_scratch.unknown_00;
    if(frames[1]){
        if((uint8_t)GameCameraCheckMode(0) && sf_game_camera_control.action_60==5){
            ALIGN();
            APPLY();
        } else if(MODE==0 || SCRIPT==3 || SCRIPT==1){
            GET_FIRST(6,GOAL(6),angle);
            APPLY();
        } else if(frames[0]==frames[1]){
            ALIGN();
            APPLY();
        } else {
            GET_FRAME(2,1);
            at=gCamera->move_scratch.packet_08;
            if(!sf_game_camera_control.requested_cut_86){
                GET_FIRST(3,GOAL(3),from);
            }else{
                GET_FRAME(1,1);
                from=gCamera->move_scratch.packet_08;
            }
            dir.word[0]=at.word[0]-from.word[0];
            dir.word[2]=at.word[2]-from.word[2];
            dir.word[1]=at.word[1]-from.word[1];
            angle.word[1]=sf_math_arctan_provider(dir.word[0],dir.word[2]);
            EGSGeometryINT_VectorGetAngleFromXZPlane((int32_t *)dir.word,(int32_t *)angle.word);
            angle.word[2]=0;
            GET_FIRST(6,GOAL(6),eye);
            GET_FIRST(6,gCamera->move_channels[6].value_0c,cur);
            delta.word[0]=eye.word[0]-cur.word[0];
            delta.word[1]=eye.word[1]-cur.word[1];
            delta.word[2]=eye.word[2]-cur.word[2];
            delta.word[0]=X(delta)/256;
            delta.word[1]=Y(delta)/256;
            delta.word[2]=Z(delta)/256;
            eye.word[0]=cur.word[0]+delta.word[0];
            eye.word[1]=cur.word[1]+delta.word[1];
            eye.word[2]=cur.word[2]+delta.word[2];
            WRAP(0);
            WRAP(1);
            WRAP(2);
            /* Port note: retail stores the full 16-byte channel-8 goal at 168..183(sp), so its last
             * eight bytes overwrite the saved s0/s1 slots at 176/180. That path is unreachable in
             * retail: channel 8 has type 0 in both mode tables (0x80103B78, 0x8010B790) and CameraSetMode
             * copies that zero into word_04 (camera+3028), so only the first word is copied. A port that enables
             * channel 8 must give this copy a 16-byte destination. */
            if(gCamera->move_channels[8].word_04==0) fov[0]=GOAL(8).word[0]; else *(SfOffset4 *)fov=GOAL(8);

            if(MODE==4||MODE==11)up=0;
            else if(MODE==12)up=(int32_t)(7u*(int32_t)fov[0])/50;
            else if(MODE==2||MODE==5){
                register int32_t result __asm__("$2");
                {
                    Actor *primary=(Actor *)sf_game_camera_control.activation_object;
                    Actor *watch;
                    int32_t locked=0;
                    if(primary && primary->reference && primary->reference->id>=0 && (primary->reference->flags&2)
                       && (watch=*(Actor **)sf_game_camera_control.unknown_04) && watch->state==2)
                        { uint32_t hidden=watch->reference->flags&32; locked=hidden==0; }
                    result=locked;
                }
                up = result ? 0:(int32_t)(3u*(int32_t)fov[0])/8;
            }else up=0;
            if(Y(diff)>=up)angle.word[1]=eye.word[1]+(diff.word[1]-up);
            else if(Y(diff)<=-up)angle.word[1]=eye.word[1]+(diff.word[1]+up);
            else angle.word[1]=eye.word[1];
            if(MODE==11||MODE==12)down=up=0;
            else if(MODE==5){
                up=(int32_t)fov[0]/4;
                down=(int32_t)(0u-(uint32_t)(int32_t)fov[0])/4;
            }else{
                int32_t neg=(int32_t)(0u-(uint32_t)(int32_t)fov[0]);
                up=(int32_t)(3u*neg)/64;
                down=neg/8;
            }
            if(X(diff)>=up){
                angle.word[0]=eye.word[0]+(diff.word[0]-up);
            } else if(X(diff)<=down){
                angle.word[0]=eye.word[0]+(diff.word[0]-down);
            } else angle.word[0]=eye.word[0];
            scale.word[0]=1;scale.word[1]=1;scale.word[2]=0;
        }
        gCamera->move_scratch.packet_08=angle;
    }else if(SCRIPT==3){
        GET_FIRST(6,GOAL(6),angle);
        scale.word[0]=1;scale.word[1]=1;scale.word[2]=0;
        gCamera->move_scratch.packet_08=angle;
    }else if(SCRIPT==9){
        GET_FIRST(6,GOAL(6),angle);
        angle.word[1]+=34;
        GET_FIRST(7,gCamera->move_channels[7].value_0c,eye);
        scale.word[0]=1;scale.word[1]=1;scale.word[2]=0;
        angle.word[0]=eye.word[0];
        gCamera->move_scratch.packet_08=angle;
    }else return 1;
    gCamera->move_scratch.components_1c=scale;
    gCamera->move_scratch.enabled_2c=0;
    CameraAccessMoveInfo(gCamera,1,6,1);
    return 1;
}
#undef X
#undef Y
#undef Z
#undef GET_FRAME
#undef GOAL
#undef GET_FIRST
#undef MODE
#undef SCRIPT
#undef WRAP
#undef ALIGN
#undef APPLY
#endif


/* SF1 unit: game_shape_ports part 3 of 14 */
/* 0x8001E314: same instruction shape as Syphon Filter 2 (SCUS-94451) iGameCameraUpdateTargetOffset at 0x80033F60. Retail name unknown. */
void sub_8001E314(void)
{
    typedef struct SfCameraOffset16 { int word[4]; } SfCameraOffset16;
    extern SfCameraOffset16 SfByte_800101D0;
    SfCameraOffset16 offsets[7];
    offsets[1] = SfByte_800101D0;
#ifndef SF_PS1_MATCHING
    (void)offsets;
#endif
}


/* SF1 unit: demo_map_matches part 145 of 270 */
/* 0x8001E350: GameCameraPlaceOrbit (placeholder name kept because src/xport host drafts reference it; the prototype counterpart func_8001E218 (gamecam.c) is unnamed in the prototype SIPHON.MAP). Game camera orbit placement: derives the view direction from the camera angle, backs the eye off by the camera distance from the offset focus point, and in camera-control mode 1 steps the eye at most 16 units toward the position target before storing eye, unit scale and the move info. When the distance mode is non-zero it copies the whole 16-byte distance record into a 4-byte local, as the retail code does. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t GameCameraPlaceOrbit(void)
{
    typedef struct SfGcMat { int16_t m[3][3]; int32_t t[3]; } SfGcMat;
    typedef struct SfGcParam { int32_t mode; int32_t pad4; SfGteVector value; } SfGcParam;
    typedef struct SfGcCamera {
        uint8_t pad0[436];
        int32_t posMode;
        uint8_t pad440[52];
        SfGteVector posTarget;
        uint8_t pad508[1548];
        SfGcParam dist;
        uint8_t pad2080[300];
        SfGcParam angle;
        uint8_t pad2404[952];
        SfGteVector eye;
        uint8_t pad3372[4];
        SfGteVector scale;
        uint8_t reset;
    } SfGcCamera;
    typedef struct SfGcState {
        uint8_t pad0[88];
        int32_t mode;
        uint8_t pad92[44];
        int32_t offX, offY, offZ;
    } SfGcState;
    extern SfGcCamera *sfGcCamera __asm__("gCamera");
    extern SfGteVector sfGcScaleInit __asm__("SfByte_800101D0");
    extern SfGcState sfGcState __asm__("sf_game_camera_control");
    extern int32_t sfGcFixMul(int32_t, int32_t) __asm__("EGSMathFIXMul");
    extern void sfGcFrameInfo(SfGcCamera *, int32_t, int32_t, int32_t) __asm__("CameraAccessFrameInfo");
    extern void sfGcMoveInfo(SfGcCamera *, int32_t, int32_t, int32_t) __asm__("CameraAccessMoveInfo");
    extern void sfGcModulus(SfGteVector *, int32_t *) __asm__("EGSMath_VectorModulus");
    extern void sfGcNormal(SfGteVector *, SfGteVector *) __asm__("GTEMath_VectorNormal");
    extern void sfGcRotMatrixYXZ(SfGteSVector *, SfGcMat *) __asm__("RotMatrixYXZ");
    SfGteVector cur;
    SfGteVector angle;
    SfGteVector dir;
    SfGteVector off;
    SfGteVector eye;
    SfGteVector scale;

    scale = sfGcScaleInit;
    if (sfGcCamera->angle.mode == 0) {
        angle.vx = sfGcCamera->angle.value.vx;
    } else {
        angle = sfGcCamera->angle.value;
    }
    {
        SfGteVector *a = &angle;
        SfGteVector *d = &dir;
        {
            SfGcMat m;
            SfGteSVector rot;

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
            *(SfGteVector *)&dist = sfGcCamera->dist.value;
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
        SfGteVector p;
        SfGteVector delta;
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

/* 0x8001E8A4: GameCameraSnapToTargets (placeholder name kept because src/xport host drafts reference it; the prototype counterpart func_8001E76C (gamecam.c) is unnamed in the prototype SIPHON.MAP). Game camera cut: fetches the camera move info, snaps every camera parameter (position, look, eye, distance, angle, roll and field of view) straight to its target, refreshes the watch point and orbit placement, resets the move target and scale, then rebuilds the view on the scratchpad stack. Keeps the retail 16-byte copies into the 4-byte distance and field-of-view slots. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void GameCameraSnapToTargets(void)
{
    typedef struct SfCcParam { int32_t mode; uint8_t pad4[52]; SfGteVector target; } SfCcParam;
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
        SfGteVector moveTarget;
        uint8_t pad3372[4];
        SfGteVector moveScale;
        uint8_t moveReset;
    } SfCcCamera;
    extern SfCcCamera *sfCcCamera __asm__("gCamera");
    extern void sfCcMoveInfo(SfCcCamera *, int32_t, int32_t, int32_t) __asm__("CameraAccessMoveInfo");
    extern int32_t sfCcOrbit(int32_t) __asm__("GameCameraPlaceOrbit");
    extern void sfCcWatch(SfGteVector *) __asm__("GameCameraSetLookAhead");
    extern int32_t sub_8001D9A4(void);
    extern void sub_8001E314(void);
    extern void CameraMapTargetToView(void);
    extern void GameCameraClampCollision(void);
    SfGteVector pos;
    SfGteVector look;
    SfGteVector angle;
    SfGteVector roll;
    SfGteVector watch;
    SfGteVector eye;
    SfGteVector ones;
    int32_t dist;
    int32_t fov;

    if (sfCcCamera->dist.mode == 0) {
        dist = sfCcCamera->dist.target.vx;
    } else {
        *(SfGteVector *)&dist = sfCcCamera->dist.target;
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
    CameraMapTargetToView();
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
    SF_SPAD_CALL0(GameCameraClampCollision);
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
        *(SfGteVector *)&fov = sfCcCamera->fov.target;
    }
    sfCcCamera->moveTarget.vx = fov;
    sfCcMoveInfo(sfCcCamera, 1, 8, 0);
}
#endif


/* SF1 unit: demo_map_matches part 121 of 270 */
/* 0x8001E710: GameCameraSetLookAhead (authored name; counterpart is an unnamed static game-camera helper in the prototype (UnfilteredSyphon gamecam.c func_8001E5D8)). Computes a camera look target 0x2C0 units ahead of the camera position along its angle (EGSGeometry_VectorRotateYXZ), stores it with the SfGameCamTargetScale vector in the camera, clears the look flag and selects camera move 2 (CameraAccessMoveInfo); returns 1. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t GameCameraSetLookAhead(int32_t *out)
{
    typedef struct SfGcuCam {
        uint8_t opaque000[436];
        int32_t posMode;
        uint8_t opaque1b8[52];
        SfGteVector posTarget;
        uint8_t opaque1fc[1872];
        int32_t angleMode;
        uint8_t opaque950[4];
        SfGteVector angleValue;
        uint8_t opaque964[952];
        SfGteVector lookTarget;
        uint8_t opaqued2c[4];
        SfGteVector lookScale;
        uint8_t lookActive;
    } SfGcuCam;
    extern SfGcuCam *sfGcuCamera __asm__("gCamera");
    extern SfGteVector SfGameCamTargetScale;
    SfGteVector *result = (SfGteVector *)out;
    SfGteVector pos;
    SfGteVector angle;
    SfGteVector off;
    SfGteVector scale;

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


/* SF1 unit: claude_main_r18_forced part 3 of 14 */
/* Camera callback at 0x80103B7C. Adapted from Claude's r18e03 and game_batch16.c.
 * FORCED: dummy_argument (retail clears a0 for the orbit call), volatile and
 * shaping_local (the saved -1; a plain scalar produces 948 B instead of 952).
 * Only the stack switch is original inline asm. Command 1 consumes XYZ, not
 * the fourth word of either packet (CameraMoveWriteValue). */
#ifdef SF_PS1_MATCHING
int32_t GameCameraUpdateCallback(void)
{
    typedef struct SfCeVec { int32_t vx, vy, vz; int32_t : 32; } SfCeVec;
    typedef struct SfCeCamera {
        uint8_t pad0[3356];
        SfCeVec moveTarget;
        uint8_t pad3372[4];
        SfCeVec moveScale;
        uint8_t moveReset;
    } SfCeCamera;
    extern SfCeCamera *sfCeCamera __asm__("gCamera");
    extern int32_t sfCeOrbit(int32_t) __asm__("GameCameraPlaceOrbit");
    extern int32_t GameCameraSetLookAhead(int32_t *);
    extern SfCeVec SfGameCamTargetScale;
    extern void GameCameraSnapToTargets(void);
    extern int32_t sub_8001D9A4(void);
    extern void sub_8001E314(void);
    extern void CameraMapTargetToView(void);
    extern int32_t GameCameraClampCollision(void);
    extern uint8_t SfByte_8011921A;
    extern int32_t SfGameCameraAction;
    extern int32_t SfWord_801191EC;
    extern int32_t SfWord_80119394[];
    int32_t pos[4];

    if (SfByte_8011921A == 1) {
        GameCameraSnapToTargets();
    } else {
        sub_8001D9A4();
        sub_8001E314();
        CameraMapTargetToView();
        sfCeOrbit(0);
        GameCameraSetLookAhead(pos);
        SF_SPAD_STACK_ENTER();
        GameCameraClampCollision();
        SF_SPAD_STACK_LEAVE();
    }
    if (SfGameCameraAction == 7 && SfWord_801191EC == 0) {
        SfCeVec lo = { -1, 0, -1 };
        SfCeVec hi = { 1, 0, 1 };
        SfCeVec at;
        SfCeVec up;
        volatile int32_t k;
        SfCeVec watch;
        SfCeVec scale;

        k = -1;
        up = (SfCeVec){ 0, 1, 0 };
        sfCeCamera->moveTarget = lo;
        sfCeCamera->moveScale = hi;
        sfCeCamera->moveReset = 0;
        CameraAccessMoveInfo((SfCamera *)sfCeCamera, 1, 0, 5);
        sfCeCamera->moveTarget = lo;
        sfCeCamera->moveScale = hi;
        sfCeCamera->moveReset = 0;
        CameraAccessMoveInfo((SfCamera *)sfCeCamera, 1, 3, 5);
        scale = SfGameCamTargetScale;
        watch.vz = watch.vy = watch.vx = k;
        sfCeCamera->moveTarget = watch;
        sfCeCamera->moveScale = scale;
        sfCeCamera->moveReset = 0;
        CameraAccessMoveInfo((SfCamera *)sfCeCamera, 1, 2, 5);
        at.vx = 0;
        at.vy = 0x18E000;
        at.vz = 0;
        sfCeCamera->moveTarget = at;
        sfCeCamera->moveScale = up;
        sfCeCamera->moveReset = 0;
        CameraAccessMoveInfo((SfCamera *)sfCeCamera, 1, 6, 4);
        at.vx = 0;
        at.vy = -1;
        at.vz = 0;
        sfCeCamera->moveTarget = at;
        sfCeCamera->moveScale = up;
        sfCeCamera->moveReset = 0;
        CameraAccessMoveInfo((SfCamera *)sfCeCamera, 1, 6, 5);
    }
    if (SfWord_80119394[0] != 0 && SfWord_80119394[0] > 0)
        SfWord_80119394[0]--;
    SfByte_8011921A = 0;
    return 1;
}
#endif


/* SF1 unit: camera_shake */
#include "sf/recovered.h"

#ifdef SF_PS1_MATCHING
/* US 0x8001F1B8. Adapted from MrSapps/UnfilteredSyphon 8950f27, gamecam.c
 * func_8001EF10 (with permission), and the team's game_batch12.c. The distance
 * block uses the C magnitude idiom from FriendlyApproxDistance3D, not prototype assembly.
 * FORCED: shaping_local (vector slots and snapshots), volatile Y loads,
 * asm_barrier (keep eyeX live), spelled_arithmetic (vibration scale). */
void GameCameraApplyShake(void)
{
    typedef struct {
        int16_t m[3][3];
        struct { int32_t vx, vy, vz; } pos;
        SfAddress node;
    } SfShakeFrame;
    typedef struct { SfShakeFrame **display; } SfShakeCamera;
    typedef struct {
        uint8_t active;
        int32_t magnitude, duration;
        SfGteVector axis;
        SfShakeFrame *frame;
    } SfShakePulse;
    typedef struct SfShakeNode {
        SfShakePulse *data;
        struct SfShakeNode *prev, *next;
    } SfShakeNode;
    typedef struct {
        uint8_t prefix[164];
        uint32_t head;
        uint8_t slots[5][68];
        int8_t signs[3];
    } SfShakeControl;
    extern SfShakeControl control __asm__("sf_game_camera_control");
    extern const SfGteVector shakeZero __asm__("SfByte_800101D0");
    extern SfShakeCamera *camera __asm__("gCamera");
    extern int32_t rand(void);
    union { SfGteVector v; SfVector3 position; } eye;
    union { SfGteVector v; int32_t words[4]; } offset;
    SfGteVector right, side, alongRight, alongSide, amp, base, total;
    SfShakeNode *node, *next;
    SfShakePulse *shake;
    int32_t len;
    uint8_t any;
    int32_t v, r;

#define SHAKE_FADE(dist) ((int32_t)((uint32_t)(dist) + 0x100u) <= 0x1000 ? (int32_t)(0xF00u - (uint32_t)(dist)) : 0)
#define SHAKE_HALF(x) ((x) >= 0 ? (x) >> 1 : -((int32_t)(0u - (uint32_t)(x)) >> 1))
#define SHAKE_SIGN(out, x) { \
        int32_t product = (x); \
        int32_t sign; \
        if (product > 0) { \
            sign = 1; \
        } else { \
            sign = product >> 31; \
        } \
        out = sign; \
    }
    offset.v = shakeZero;
    eye.v.vx = (*camera->display)->pos.vx;
    eye.v.vy = (*camera->display)->pos.vy;
    eye.v.vz = (*camera->display)->pos.vz;
    eye.v.vy = (int32_t)(0u - (uint32_t)eye.v.vy);
    any = 0;
    node = (SfShakeNode *)(uintptr_t)control.head;
    if (node != NULL) {
        any = 1;
        do {
            shake = node->data;
            next = node->next;
            if (shake->magnitude == 0) {
                shake->axis.vx = EGSMathFIXMul(shake->axis.vx, 0xD99);
                shake->axis.vy = EGSMathFIXMul(shake->axis.vy, 0xD99);
                shake->axis.vz = EGSMathFIXMul(shake->axis.vz, 0xD99);
            }
            {
                struct { int16_t m[3][3]; int32_t t[3]; } m;
                m.m[0][0] = (*camera->display)->m[0][0];
                m.m[0][1] = -(*camera->display)->m[0][1];
                m.m[0][2] = (*camera->display)->m[0][2];
                m.m[1][0] = -(*camera->display)->m[1][0];
                m.m[1][1] = (*camera->display)->m[1][1];
                m.m[1][2] = -(*camera->display)->m[1][2];
                m.m[2][0] = (*camera->display)->m[2][0];
                m.m[2][1] = -(*camera->display)->m[2][1];
                m.m[2][2] = (*camera->display)->m[2][2];
                right.vx = m.m[0][0];
                right.vy = m.m[1][0];
                right.vz = m.m[2][0];
                side.vx = -m.m[2][0];
                side.vy = 0;
                side.vz = m.m[0][0];
            }
            amp.vx = (int32_t)((uint32_t)control.signs[0] * shake->axis.vx * (rand() % 4096)) / 4096;
            amp.vy = (int32_t)((uint32_t)control.signs[1] * shake->axis.vy);
            amp.vz = (int32_t)((uint32_t)control.signs[2] * shake->axis.vz * (rand() % 4096)) / 4096;
            __builtin_memcpy(&base, &amp, sizeof(base));
            if (shake->frame != NULL) {
                SfGteVector src, unused, d, a;
                int32_t t, dist;
                int32_t dx, dy, dz, ax, ay, az, sy, sz;
                int32_t eyeX, eyeY, eyeZ;
                SfShakeFrame *frame;

                src.vx = shake->frame->pos.vx;
                eyeX = eye.v.vx;
                eyeZ = eye.v.vz;
                frame = shake->frame;
                dx = (int32_t)((uint32_t)src.vx - eyeX);
                sy = ((volatile SfShakeFrame *)frame)->pos.vy;
                __asm__ volatile("" : "=r"(eyeX) : "0"(eyeX));
                eyeY = ((volatile SfGteVector *)&eye.v)->vy;
                ax = (int32_t)(dx < 0 ? -(long long)dx : (long long)dx);
                a.vx = ax;
                src.vy = sy;
                sy = (int32_t)(0u - (uint32_t)sy);
                dy = (int32_t)((uint32_t)sy - eyeY);
                sz = shake->frame->pos.vz;
                ay = (int32_t)(dy < 0 ? -(long long)dy : (long long)dy);
                a.vy = ay;
                src.vy = sy;
                d.vx = dx;
                d.vy = dy;
                src.vz = sz;
                dz = (int32_t)((uint32_t)sz - eyeZ);
                az = (int32_t)(dz < 0 ? -(long long)dz : (long long)dz);
                d.vz = dz;
                a.vz = az;
                if (a.vx < a.vy) {
                    t = a.vx;
                    a.vx = a.vy;
                    a.vy = t;
                }
                if (a.vx < a.vz) {
                    t = a.vx;
                    a.vx = a.vz;
                    a.vz = t;
                }
                dist = (int32_t)((uint32_t)a.vx + ((int32_t)((uint32_t)a.vy + a.vz) >> 2));
                amp.vx = EGSMathFIXMul(amp.vx, SHAKE_FADE(dist));
                amp.vy = EGSMathFIXMul(amp.vy, SHAKE_FADE(dist));
                amp.vz = EGSMathFIXMul(amp.vz, SHAKE_FADE(dist));
            }
            alongRight.vx = EGSMathFIXMul(right.vx, amp.vx);
            alongRight.vy = EGSMathFIXMul(right.vy, amp.vx);
            alongRight.vz = EGSMathFIXMul(right.vz, amp.vx);
            alongRight.vx = SHAKE_HALF(alongRight.vx);
            alongRight.vy = SHAKE_HALF(alongRight.vy);
            alongRight.vz = SHAKE_HALF(alongRight.vz);
            if (alongRight.vx == 0 && base.vx > 0) {
                SHAKE_SIGN(alongRight.vx, (int32_t)((uint32_t)right.vx * base.vx));
            }
            if (alongRight.vz == 0 && base.vx < 0) {
                SHAKE_SIGN(alongRight.vz, (int32_t)((uint32_t)right.vz * base.vx));
            }
            alongSide.vx = EGSMathFIXMul(side.vx, amp.vz);
            alongSide.vy = EGSMathFIXMul(side.vy, amp.vz);
            alongSide.vz = EGSMathFIXMul(side.vz, amp.vz);
            alongSide.vx = SHAKE_HALF(alongSide.vx);
            alongSide.vy = SHAKE_HALF(alongSide.vy);
            alongSide.vz = SHAKE_HALF(alongSide.vz);
            if (alongSide.vx == 0 && base.vz < 0) {
                SHAKE_SIGN(alongSide.vx, (int32_t)((uint32_t)right.vx * base.vz));
            }
            if (alongSide.vz == 0 && base.vz > 0) {
                SHAKE_SIGN(alongSide.vz, (int32_t)((uint32_t)right.vz * base.vz));
            }
            total.vx = (int32_t)((uint32_t)alongRight.vx + alongSide.vx);
            total.vy = (int32_t)((uint32_t)alongRight.vy + alongSide.vy);
            total.vz = (int32_t)((uint32_t)alongRight.vz + alongSide.vz);
            total.vy = SHAKE_HALF(amp.vy);
            if (total.vy == 0 && base.vy > 0)
                total.vy = 1;
            offset.v.vx = (int32_t)((uint32_t)offset.v.vx + total.vx);
            offset.v.vy = (int32_t)((uint32_t)offset.v.vy + total.vy);
            offset.v.vz = (int32_t)((uint32_t)offset.v.vz + total.vz);
            if (shake->magnitude > 0)
                shake->magnitude--;
            if (shake->magnitude == 0 && shake->axis.vx == 0 && shake->axis.vy == 0 &&
                shake->axis.vz == 0) {
                shake->active = 0;
                sf_stream_list_remove(&control.head, (uint32_t)(uintptr_t)node);
            }
            node = next;
        } while (node != NULL);
    }
    eye.v.vx = (int32_t)((uint32_t)eye.v.vx + offset.v.vx);
    eye.v.vy = (int32_t)((uint32_t)eye.v.vy + offset.v.vy);
    eye.v.vz = (int32_t)((uint32_t)eye.v.vz + offset.v.vz);
    if ((*camera->display)->node == 0) {
        (*camera->display)->pos.vx = eye.v.vx;
        (*camera->display)->pos.vy = (int32_t)(0u - (uint32_t)eye.v.vy);
        (*camera->display)->pos.vz = eye.v.vz;
    } else {
        EGSFrameSetPosition((SfFrame *)*camera->display, 0, &eye.position);
    }
    if (any) {
        offset.v.vx = ((uint32_t)offset.v.vx << 11) + ((uint32_t)offset.v.vx << 9) + ((uint32_t)offset.v.vx << 8);
        offset.v.vy = ((uint32_t)offset.v.vy << 11) + ((uint32_t)offset.v.vy << 9) + ((uint32_t)offset.v.vy << 8);
        offset.v.vz = ((uint32_t)offset.v.vz << 11) + ((uint32_t)offset.v.vz << 9) + ((uint32_t)offset.v.vz << 8);
        EGSMathINT_VectorModulus(offset.words, &len);
        r = (int32_t)sf_math_square_root0_provider((uint32_t)len);
        len = r;
        {
            uint8_t inRange = r < 0x100;
            if (!inRange || r >= 0x39) {
                v = inRange ? r : 0xFF;
            } else {
                v = 0x38;
            }
        }
        len = v;
        EGSDeviceControllerVibrate(1, (uint8_t)v, 2);
    }
    control.signs[0] = -control.signs[0];
    control.signs[1] = -control.signs[1];
    control.signs[2] = -control.signs[2];
#undef SHAKE_SIGN
#undef SHAKE_HALF
#undef SHAKE_FADE
}
#endif

/* SF1 unit: demo_map_matches part 133 of 270 */
/* 0x8001FB0C: GameCameraApplyView (authored name; the prototype counterpart func_8001F864 (gamecam.c) is unnamed in the prototype SIPHON.MAP). Applies a game-camera setup: projection angle, frame position from the eye vector and orientation toward the watch point, then runs GameCameraApplyShake and GameCameraUpdateScrim. Like the original, the non-scalar field-of-view path stores a 16-byte block into the 4-byte local, overrunning the saved-register slots. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t GameCameraApplyView(void *camera)
{
    typedef struct SfGcCam {
        uint8_t **display;
        uint8_t unknown_004[432];
        int32_t posMode; int32_t unknown_1B8; SfGteVector pos;
        uint8_t unknown_1CC[624];
        int32_t watchMode; int32_t unknown_440; SfGteVector watch;
        uint8_t unknown_454[300];
        int32_t eyeMode; int32_t unknown_584; SfGteVector eye;
        uint8_t unknown_598[1596];
        int32_t fovMode; int32_t unknown_BD8; SfGteVector fov;
    } SfGcCam;
    extern int32_t sfGcSetAngle(uint8_t **display, int32_t angle) __asm__("EGSCameraSetProjectionAngle");
    extern int32_t sfGcSetPos(uint8_t *frame, int32_t relative, SfGteVector *pos) __asm__("EGSFrameSetPosition");
    extern int32_t sfGcSetDir(uint8_t *frame, int32_t relative, SfGteVector *dir, int32_t up) __asm__("EGSFrameSetOrientation");
    extern void sfGcA(void) __asm__("GameCameraApplyShake");
    extern void sfGcB(void) __asm__("GameCameraUpdateScrim");
    SfGcCam *cam = camera;
    SfGteVector pos;
    SfGteVector eye;
    SfGteVector at;
    SfGteVector watch;
    SfGteVector dir;
    int32_t fov;
    uint8_t *frame;

    if (cam->fovMode == 0) {
        fov = cam->fov.vx;
    } else {
        *(SfGteVector *)&fov = cam->fov;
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


/* SF1 unit: camera_calls part 6 of 7 */
int32_t GameCameraActivate(uint8_t enabled, SfAddress object)
{
    int32_t result;
    if (enabled != 0) {
        if (object == 0) {
            result = (int32_t)sf_game_camera_control.activation_object;
            if (result == 0)
                goto finished;
        } else
            sf_game_camera_control.activation_object = object;
        if (sf_game_camera_control.mode_58 == -1)
            GameCameraSetModeDefault(1, object, 1);
    }
    result = CameraActivate(gCamera, enabled);
finished:
    return result;
}

int32_t GameCameraActivateAndDisplay(uint8_t enabled, SfAddress object)
{
    GameCameraActivate(enabled, object);
    return GameCameraDisplay(enabled);
}

int32_t GameCameraDisplay(uint8_t enabled)
{
    return CameraDisplay(gCamera, enabled);
}


/* SF1 unit: camera_cut */
#include "sf/recovered.h"

void GameCameraRequestCut(void)
{
    sf_game_camera_control.requested_cut_86 = 1;
}

void GameCameraRequestCutToBehind(void)
{
    sf_game_camera_control.requested_cut_86 = 1;
    sf_game_camera_control.action_60 = 5;
}

void GameCameraRequestGetBehind(void)
{
    sf_game_camera_control.action_60 = 5;
}

/* SF1 unit: main_a_retail part 192 of 278 */
/* GameCameraSetCollision: retail 0x80020224, 16 bytes; prototype 0x8001FED4 (SIPHON.MAP). */
int32_t GameCameraSetCollision(uint8_t collision)
{
    ((uint8_t *)&sf_game_camera_control)[0x84] = collision;
    return 1;
}

/* GameCameraToggleCollision: retail 0x80020234, 36 bytes; prototype 0x8001FEE4 (SIPHON.MAP). */
int32_t GameCameraToggleCollision(void)
{
    uint8_t *collision = (uint8_t *)&sf_game_camera_control + 0x84;
    *collision = *collision != 1;
    return 1;
}

/* GameCameraShakeStop: retail 0x800208CC, 8 bytes; prototype 0x80022254 (SIPHON.MAP). */
void GameCameraShakeStop(int32_t *shake)
{
    shake[1] = 0;
}

/* GameCameraGetTransitionTime: retail 0x800208D4, 16 bytes; prototype 0x8002225C (SIPHON.MAP). */
int32_t GameCameraGetTransitionTime(void)
{
    return *(int32_t *)(SF_MAIN_A_LAUNDER(&sf_game_camera_control) + 0x200);
}

/* GameCameraSetTransitionTime: retail 0x800208E4, 16 bytes; prototype 0x8002226C (SIPHON.MAP). */
void GameCameraSetTransitionTime(int32_t time)
{
    *(int32_t *)(SF_MAIN_A_LAUNDER(&sf_game_camera_control) + 0x200) = time;
}


/* SF1 unit: claude_main_r16_forced part 1 of 3 */
/* match-main round 16: FORCED rows (one routine per commit). Reconstructed from US retail SCUS_942.40. */
#include "sf/recovered.h"

/* 0x80020258: GameCameraClampCollision (prototype gamecam.c func_80021BA4, camera collision clamp). Reads the camera position target, and when collision is on and the mode allows it, takes the frame info, offsets the eye by 64 while the primary's CAS action is 8, casts from the eye along the angle's forward vector (GameCamCollide) and records the hit in unk085; then stores the clamped position and a unit scale and commits move info 3. FORCED (1 construct, asm_barrier): an empty asm after the cur copy keeps retail's sfGc_.primary load below the copy stores (natural 50/175, local/proto/cand/r15f01.c). PS1-only. */
#ifdef SF_PS1_MATCHING
int32_t GameCameraClampCollision(void)
{
    typedef struct SfGcParam { int32_t mode; uint8_t pad04[52]; SfJtVec target; } SfGcParam;
    typedef struct SfGcCamera {
        uint8_t pad000[0x1B4];
        SfGcParam pos;
        uint8_t pad1FC[0x94C - 0x1FC];
        SfGcParam angle;
        uint8_t pad994[0xD1C - 0x994];
        SfJtVec unkD1C;
        uint8_t padD2C[4];
        SfJtVec unkD30;
        uint8_t unkD40;
    } SfGcCamera;
    typedef struct SfGcState {
        SfJtGobj *primary;
        uint8_t pad004[0x54];
        int32_t mode;
        int32_t unk05C;
        uint8_t pad060[0x24];
        uint8_t collision;
        uint8_t unk085;
    } SfGcState;
    extern SfGcCamera *sfCamera_ __asm__("gCamera");
    extern SfGcState sfGc_ __asm__("sf_game_camera_control");
    extern void sfFrameInfo_(SfGcCamera *camera, int32_t frame, int32_t which, int32_t arg) __asm__("CameraAccessFrameInfo");
    extern void sfMoveInfo_(SfGcCamera *camera, int32_t op, int32_t index, int32_t arg) __asm__("CameraAccessMoveInfo");
    extern uint8_t sfCollide_(SfJtVec *from, SfJtVec *delta, SfJtVec *dir, SfJtVec *pos) __asm__("GameCamCollide");
    SfJtVec cur;
    SfJtVec pos;
    SfJtVec d;
    SfJtVec dir;
    SfJtVec angle;

    if (sfCamera_->pos.mode == 0) {
        pos.vx = sfCamera_->pos.target.vx;
    } else {
        pos = sfCamera_->pos.target;
    }
    sfGc_.unk085 = 0;
    if (sfGc_.collision && sfGc_.mode != 4 && sfGc_.mode != 11 && sfGc_.unk05C != 3) {
        int32_t which;
        int32_t frame;

        if (sfGc_.mode == 4 || sfGc_.mode == 10 || sfGc_.unk05C == 2) {
            frame = 0;
            which = 2;
        } else {
            frame = 0;
            which = 1;
        }
        sfFrameInfo_(sfCamera_, frame, which, 1);
        cur = sfCamera_->unkD1C;
        /* FORCED: asm_barrier - empty asm after the copy keeps the sfGc_.primary load below the cur stores (retail order);
           without it gcc hoists the load into the gCamera load delay slot (50/175, r15f01). */
        __asm__("");
        if (sfGc_.primary->cas->active == 8) {
            cur.vy += 64;
        }
        d.vx = pos.vx - cur.vx;
        d.vy = pos.vy - cur.vy;
        d.vz = pos.vz - cur.vz;
        if (sfCamera_->angle.mode == 0) {
            angle.vx = sfCamera_->angle.target.vx;
        } else {
            angle = sfCamera_->angle.target;
        }
        SfJoyAngleToForward(&angle, &dir);
        if (sfCollide_(&cur, &d, &dir, &pos)) {
            sfGc_.unk085 = 1;
        }
    }
    {
        SfJtVec scale;

        scale.vx = 1;
        scale.vy = 1;
        scale.vz = 1;
        sfCamera_->unkD1C = pos;
        sfCamera_->unkD30 = scale;
    }
    sfCamera_->unkD40 = 0;
    sfMoveInfo_(sfCamera_, 1, 3, 1);
    return 1;
}
#endif


/* SF1 unit: counterpart_matches part 36 of 128 */
/* 0x80020514: GameCameraModeGetDefaultLeadOffset (prototype MAP name). Copies the default lead offset vector for a camera mode: the mode table
   (60-byte entries) selects a lead-table entry (168-byte entries). */
void GameCameraModeGetDefaultLeadOffset(int32_t mode, void *out)
{
    typedef struct LeadMode {
        int32_t lead;
        uint8_t opaque04[56];
    } LeadMode;
    typedef struct LeadEntry {
        SfTransformVector4 offset;
        uint8_t opaque10[152];
    } LeadEntry;
    LeadEntry *leads = (LeadEntry *)(uintptr_t)*(uint32_t *)&sf_game_camera_control.unknown_70[0];
    LeadMode *modes = (LeadMode *)(uintptr_t)*(uint32_t *)&sf_game_camera_control.unknown_70[4];

    *(SfTransformVector4 *)out = leads[modes[mode].lead].offset;
}


/* SF1 unit: demo_map_matches part 78 of 270 */
/* 0x80020578: GameCameraModeGetDefaultWatchOffset (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Copies the default watch offset vector (lead-table entry +16) for a camera mode, as GameCameraModeGetDefaultLeadOffset does for the lead offset. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void GameCameraModeGetDefaultWatchOffset(int32_t mode, void *out)
{
    typedef struct LeadMode {
        int32_t lead;
        uint8_t opaque04[56];
    } LeadMode;
    typedef struct LeadEntry {
        SfTransformVector4 lead_offset;
        SfTransformVector4 watch_offset;
        uint8_t opaque20[32];
        int32_t distance;
        uint8_t opaque44[100];
    } LeadEntry;
    LeadEntry *leads = (LeadEntry *)(uintptr_t)*(uint32_t *)&sf_game_camera_control.unknown_70[0];
    LeadMode *modes = (LeadMode *)(uintptr_t)*(uint32_t *)&sf_game_camera_control.unknown_70[4];
    *(SfTransformVector4 *)out = leads[modes[mode].lead].watch_offset;
}
#endif

/* 0x800205E0: GameCameraModeGetDefaultDistance (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Stores the default distance word (lead-table entry +64) for a camera mode. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void GameCameraModeGetDefaultDistance(int32_t mode, int32_t *out)
{
    typedef struct LeadMode {
        int32_t lead;
        uint8_t opaque04[56];
    } LeadMode;
    typedef struct LeadEntry {
        SfTransformVector4 lead_offset;
        SfTransformVector4 watch_offset;
        uint8_t opaque20[32];
        int32_t distance;
        uint8_t opaque44[100];
    } LeadEntry;
    LeadEntry *leads = (LeadEntry *)(uintptr_t)*(uint32_t *)&sf_game_camera_control.unknown_70[0];
    LeadMode *modes = (LeadMode *)(uintptr_t)*(uint32_t *)&sf_game_camera_control.unknown_70[4];
    *out = leads[modes[mode].lead].distance;
}
#endif


/* SF1 unit: upstream_named_reuse part 14 of 30 */
sint32 GameCameraGetPrimaryGobj(void)
{
    FUNCTION_MARKER(0x80020714u, "SCUS_942.40");
    return (*SF_DRAFT_PTR(uint32, SF_UPSTREAM_PRIMARY_GOBJ_ADDR));
}


/* SF1 unit: main_a_retail part 180 of 278 */
/* GameCameraShakeStart: retail 0x80020724, 384 bytes; prototype 0x800220AC (SIPHON.MAP). */
void GameCameraShakeStart(uint8_t *shake, int32_t magnitude, int32_t duration, int32_t *amplitude, uint8_t *frame, int32_t *position)
{
    typedef struct { int32_t v[4]; } SfShakeVec4;
    typedef struct { uint8_t opaque_00[20]; int32_t x, y, z; } SfShakeFrameView;
    typedef struct {
        uint8_t active;
        uint8_t pad_01[3];
        int32_t magnitude;
        int32_t duration;
        SfShakeVec4 amplitude;
        uint8_t *frame;
        uint8_t own_frame[32];
        int32_t has_parent;
    } SfCameraShakeSlot;
    extern SfAddress SfCameraShakeList[];
    extern uint8_t SfCameraShakeTable[];
    SfCameraShakeSlot *s;
    int32_t i;
    if (magnitude == 0 || duration == 0 || amplitude == 0)
        return;
    if (magnitude < 0 && shake == 0)
        return;
    s = 0;
    if (shake != 0) {
        s = (SfCameraShakeSlot *)shake;
    } else {
        for (i = 0; i < 5; i++) {
            SfCameraShakeSlot *e = (SfCameraShakeSlot *)(SfCameraShakeTable + i * 68);
            if (!e->active) {
                s = e;
                break;
            }
            if (s == 0 || e->magnitude < s->magnitude)
                s = e;
        }
    }
    s->active = 1;
    s->magnitude = magnitude;
    s->duration = duration;
    s->amplitude = *(SfShakeVec4 *)amplitude;
    if (frame != 0) {
        s->frame = frame;
    } else if (position != 0) {
        s->frame = s->own_frame;
        if (s->has_parent == 0) {
            ((SfShakeFrameView *)s->frame)->x = position[0];
            ((SfShakeFrameView *)s->frame)->y = -position[1];
            ((SfShakeFrameView *)s->frame)->z = position[2];
        } else {
            EGSFrameSetPosition((SfFrame *)s->own_frame, 0, (const SfVector3 *)position);
        }
    } else {
        s->frame = 0;
    }
    if (!(uint8_t)EGSListFind(SfCameraShakeList, 0, (uint32_t)(uintptr_t)s))
        SfCameraShakeList[0] = EGSListAdd(SfCameraShakeList, (uint32_t)(uintptr_t)s);
}


/* SF1 unit: camera part 2 of 2 */
void GameCameraShakeModifyMagnitude(SfCameraShake *shake, const SfOffset4 *magnitude)
{
#ifdef SF_PS1_MATCHING
    shake->magnitude = *magnitude;
#else
    uint32_t x = magnitude->word[0];
    uint32_t y = magnitude->word[1];
    uint32_t z = magnitude->word[2];
    uint32_t fourth_word = magnitude->word[3];
    shake->magnitude.word[0] = x;
    shake->magnitude.word[1] = y;
    shake->magnitude.word[2] = z;
    shake->magnitude.word[3] = fourth_word;
#endif
}

/* SF1 unit: demo_map_matches part 71 of 270 */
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

/* 0x800208F4: GameCameraFindRequest (authored name; counterpart unnamed in both MAPs). Searches the inventory node list at 0x80119398 for a node whose entry is the given entry or, when no entry is given, whose id and three key words match; returns the node or 0. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void *GameCameraFindRequest(int32_t id, int32_t *key, void *entry)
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


/* SF1 unit: demo_map_matches part 92 of 270 */
/* 0x80020990: SfGameCameraModeRequest (authored name; counterpart unnamed in both MAPs). Requests camera mode `mode`: when enabled it asks GameCameraAddRequest, otherwise GameCameraRemoveRequest; on success while still disabled it walks the request list at SfData_80119398 and sets *enabled when an entry for `mode` exists. Returns 1 on success, 0 otherwise. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
int32_t SfGameCameraModeRequest(uint8_t *enabled, int32_t mode, SfVector3 *position, int32_t extra)
{
    extern uint8_t GameCameraAddRequest(int32_t mode, SfVector3 *position, int32_t extra);
    extern uint8_t GameCameraRemoveRequest(int32_t mode, SfVector3 *position, int32_t extra);
    extern int32_t **SfCameraRequestList[] __asm__("SfData_80119398");
    int32_t **node;

    if ((*enabled && GameCameraAddRequest(mode, position, extra)) || (!*enabled && GameCameraRemoveRequest(mode, position, extra))) {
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


/* SF1 unit: demo_map_matches part 147 of 270 */
/* 0x80020A8C: GameCameraAddRequest (placeholder name kept because src/xport host drafts reference it; the prototype counterpart func_80022414 (gamecam.c) is unnamed in the prototype SIPHON.MAP). Game camera request add: looks for an existing request with the same mode in the camera request table; when none is found it takes the first free slot, copies the mode and the four-word position into it and links it into the request list. Returns whether a slot was used. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint8_t GameCameraAddRequest(int32_t mode, int32_t *pos, void *slot)
{
    typedef struct SfInvPos { int32_t w[4]; } SfInvPos;
    typedef struct SfInvSlot { int32_t mode; SfInvPos pos; } SfInvSlot;
    typedef struct SfInvTable { void *list; SfInvSlot slots[4]; } SfInvTable;
    extern SfInvTable sfInvTable __asm__("SfData_80119398");
    extern void *sfInvFind(int32_t, int32_t *, void *) __asm__("GameCameraFindRequest");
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

/* 0x80020BC0: GameCameraFollowPlayerPath (placeholder name kept because src/xport host drafts reference it; the prototype counterpart func_80022548 (gamecam.c) is unnamed in the prototype SIPHON.MAP). Game camera path follow: places the camera behind the joystick player from the active view (lead, offset, angle and distance), rotating the offset by the view angle plus the player's heading, clips the back vector against the level, and snaps the camera to the nearest point of the player's level path when the player has one. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void GameCameraFollowPlayerPath(void *camArg)
{
    typedef struct SfGcPath { int32_t count; SfGteSVector *points; } SfGcPath;
    typedef struct SfGcView { SfGteVector lead; int32_t pad10[4]; SfGteVector offset; SfGteVector angle; int32_t distance; } SfGcView;
    typedef struct SfGcFrame { int32_t pad00[5]; int32_t pos[3]; } SfGcFrame;
    typedef struct SfGcAnim { int32_t pad00[3]; SfGcFrame *frame; } SfGcAnim;
    typedef struct SfGcMove { int32_t pad00[32]; SfGteVector rot; } SfGcMove;
    typedef struct SfGcObj { int16_t pad00; int16_t id; int32_t pad04; SfGcAnim *anim; SfGcMove *move; } SfGcObj;
    typedef struct SfGcInfo { int32_t pad00[12]; int32_t refId; SfGcObj *runtime; int32_t pad38[5]; } SfGcInfo;
    extern SfGcInfo *sfGcInfo __asm__("gameObjectsInfo");
    extern int32_t sfGcJoystick __asm__("gCASJoystickGobjID");
    extern SfGcView *sfGcViews __asm__("SfGameCamViews");
    extern void sfGcFrameXform(SfGteVector *, SfGcFrame *, void *, SfGteVector *) __asm__("EGSFrameTransformVector");
    extern void sfGcRotYXZ(SfGteSVector *, SfGteMatrix *) __asm__("RotMatrixYXZ");
    extern void sfGcApply(SfGteMatrix *, SfGteVector *, SfGteVector *) __asm__("ApplyMatrixLV");
    extern void sfGcNormal(SfGteVector *, SfGteVector *) __asm__("GTEMath_VectorNormal");
    extern void sfGcClip(SfGteVector *, SfGteVector *, SfGteVector *, SfGteVector *) __asm__("GameCamCollide");
    extern void sfGcPathInfo(int32_t, int32_t *, SfGcPath **) __asm__("LevelGetPathInfo");
    auto inline void angleMatrix(SfGteSVector *sv, SfGteVector *a, SfGteMatrix *mm);
    auto inline void angleMatrix(SfGteSVector *sv, SfGteVector *a, SfGteMatrix *mm)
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
    SfGteVector eye;
    SfGteVector watch;
    SfGteVector pos;
    SfGteVector lead;
    SfGteVector rot;
    SfGteVector angle;
    SfGteVector offset;
    SfGteVector back;
    SfGteVector base;
    SfGteMatrix m;
    SfGteSVector svec;
    SfGteVector d;
    SfGteVector dir;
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

/* 0x80020F48: GameCameraTrackPathPair (placeholder name kept because src/xport host drafts reference it; the prototype counterpart func_800228D0 (gamecam.c) is unnamed in the prototype SIPHON.MAP). Game camera path track: finds the eye object's current path segment, measures how far the eye has moved along it, and moves the watch object to the same fraction of its matching path segment through a pending move request. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void GameCameraTrackPathPair(void *eyeArg, void *watchArg)
{
    typedef struct SfGpFrame { int32_t pad00[5]; int32_t pos[3]; } SfGpFrame;
    typedef struct SfGpAnim { int32_t pad00[3]; SfGpFrame *frame; } SfGpAnim;
    typedef struct SfGpMove { uint8_t pad000[356]; int32_t point; int32_t pad168; int32_t reverse; uint8_t pad170[20]; SfGteVector pending; } SfGpMove;
    typedef struct SfGpObj { int32_t pad00[2]; SfGpAnim *anim; SfGpMove *move; } SfGpObj;
    extern int32_t sfGpNumPoints(SfGpObj *) __asm__("PathGetNumPoints");
    extern void sfGpPoint(SfGpObj *, int32_t, SfGteVector *) __asm__("PathGetPoint");
    extern int32_t sfGpDistance(SfGteVector *, SfGteVector *, int32_t *) __asm__("EGSGeometryINT_GetDistancePointToPoint");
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
    auto inline void objPos(SfGpObj *obj, SfGteVector *out);
    auto inline void objPos(SfGpObj *obj, SfGteVector *out)
    {
        out->vx = obj->anim->frame->pos[0];
        out->vy = obj->anim->frame->pos[1];
        out->vz = obj->anim->frame->pos[2];
        out->vy = -out->vy;
    }
    SfGpObj *eye = eyeArg;
    SfGpObj *watch = watchArg;
    SfGteVector a;
    SfGteVector b;
    SfGteVector pos;
    SfGteVector delta;
    SfGteVector diff;
    SfGteVector target;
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


/* SF1 unit: claude_main_r1 part 12 of 29 */
/* 0x80020B70: GameCameraRemoveRequest (retail inventory name). Takes an entry from GameCameraFindRequest, unlinks it from the list at 0x80119398 with EGSListRemove and marks its first word -1; returns 1, or 0 when none is available. Reconstructed from the US retail executable. */
int32_t GameCameraRemoveRequest(void)
{
    extern int32_t **GameCameraFindRequest(void);
    extern uint32_t SfData_80119398[];
    int32_t **node;

    node = GameCameraFindRequest();
    if (node == 0) {
        return 0;
    }
    EGSListRemove(SfData_80119398, (uint32_t)(uintptr_t)node);
    **node = -1;
    return 1;
}


/* SF1 unit: main_a_retail part 64 of 278 */
/* GameCamCheckScriptCamDoneCallback: retail 0x800212E4, 104 bytes; prototype 0x80022C6C (SIPHON.MAP). */
void GameCamCheckScriptCamDoneCallback(void * callback)
{
    extern int32_t gInterfaceCurrentMode[];
    extern int32_t SfScriptCamBusy;
    extern void SysExeTickQueueTimer(void *callback, int32_t ticks, int32_t argument);
    if (SfScriptCamBusy != 0 || gInterfaceCurrentMode[0] == 0 || gInterfaceCurrentMode[0] == 9)
        SysExeTickQueueTimer((void *)(uintptr_t)GameCamCheckScriptCamDoneCallback, 1, (int32_t)(uintptr_t)callback);
    else if (callback != 0)
        ((void (*)(void))(uintptr_t)callback)();
}


/* SF1 unit: counterpart_matches part 123 of 128 */
/* 0x8002134C: CAMERAObjDispatch (prototype MAP name). Scripted-camera object messages:
   18 starts the cut (letterbox, optional XA quip, rail camera on the object), 10 runs
   the path until the camera settles and the quip ends, 19 ends it, 2 sets it up. */
void CAMERAObjDispatch(uint8_t *message)
{
    typedef struct SfCamParam {
        int32_t mode;
        int32_t pad04;
        SfTransformVector4 value;
        uint8_t pad18[32];
        SfTransformVector4 target;
    } SfCamParam;
    typedef struct SfCamCtl {
        uint8_t pad000[1084];
        SfCamParam watch;
        uint8_t pad478[252];
        SfCamParam eye;
    } SfCamCtl;
    typedef struct SfCamPath {
        uint8_t done;
        uint8_t reachedEnd;
    } SfCamPath;
    typedef struct SfCamHealth {
        uint8_t pad00[8];
        int16_t health;
    } SfCamHealth;
    typedef struct SfCamAnim {
        uint8_t pad00[12];
        uint8_t *frame;
        int32_t model;
    } SfCamAnim;
    typedef struct SfCamObj {
        uint8_t scripted;
        uint8_t pad01;
        int16_t id;
        uint8_t pad04[4];
        SfCamAnim *anim;
        uint8_t *move;
        uint8_t pad10[8];
        SfCamHealth *health;
        uint8_t pad1c[6];
        uint8_t npcState;
        uint8_t flags23;
    } SfCamObj;
    typedef struct SfCamInfo {
        int32_t type;
        uint8_t matrix[32];
        int32_t flags24;
        int32_t pathStart;
        uint8_t pad2c[4];
        int32_t ref;
        SfCamObj *runtime;
        uint8_t pad38[20];
    } SfCamInfo;
    typedef struct SfCamModel {
        int16_t kind;
        uint8_t pad02[18];
    } SfCamModel;
    typedef struct SfCamMsg {
        uint16_t id;
        uint16_t priority;
        int32_t from;
        int32_t to;
    } SfCamMsg;
    extern int32_t gCASJoystickGobjID;
    extern uint8_t SfByte_80116AF0;
    extern void (*SfWord_80116B34)(void);
    extern uint8_t SfByte_801168D0;
    extern const char *SfWord_8011634C;
    extern void PickupSuspendUseMessages(void);
    extern void PickupResumeUseMessages(void);
    extern void GameCameraFollowPlayerPath(SfCamObj *gobj);
    extern void GameCameraTrackPathPair(SfCamObj *gobj, SfCamObj *target);
    extern void SfOvlEntry_8015389C(SfCamObj *gobj, int32_t mode);
    extern void GameSysSetLetterBoxMode(int32_t mode);
    extern void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
    extern uint32_t TextStatusMessage(const char *text, int32_t duration);
#ifdef SF_PS1_MATCHING
    extern SfCamInfo *sfCamInfos __asm__("gameObjectsInfo");
    extern SfCamModel *sfCamModels __asm__("gameObjectsModelInfo");
    extern SfCamCtl *sfCamCtl __asm__("gCamera");
    extern int32_t sfCamBusy __asm__("SfScriptCamBusy");
    extern uint32_t sfCamSniper __asm__("gSniperMode");
    extern int32_t sfCamPlayer __asm__("gPlayerOffset");
    extern int16_t sfCamSysInfo[] __asm__("gSysInfo");
    extern void sfCamSetMode(int32_t enabled, SfCamObj *object, SfCamObj *watch, int32_t option) __asm__("GameCameraSetModeRail");
    extern void sfCamAction(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern void sfCamQueueXA(int32_t level, int32_t xa) __asm__("SysSoundQueueXA");
    extern uint8_t sfCamPathOneWay(SfCamObj *gobj, int32_t speed, int32_t mode, uint8_t *done, uint8_t *reached) __asm__("PathHandleOneWay");
    extern uint8_t sfCamXAPlaying(void) __asm__("SysSoundIsXAPlaying");
    extern SfCamAnim *sfCamMalloc(int32_t size) __asm__("EGSMemMalloc");
    extern void sfCamFrameCreate(uint8_t **frame) __asm__("EGSFrameCreate");
    extern void sfCamFrameSetMatrix(uint8_t *frame, int32_t reference, uint8_t *matrix) __asm__("EGSFrameSetMatrix");
#define SF_CAM_INFOS sfCamInfos
#define SF_CAM_MODELS sfCamModels
#define SF_CAM_CTL sfCamCtl
#define SF_CAM_BUSY sfCamBusy
#define SF_CAM_SNIPER sfCamSniper
#define SF_CAM_PLAYER sfCamPlayer
#define SF_CAM_LEVEL sfCamSysInfo[0]
#define SF_CAM_SET_MODE(e, o, w, b) sfCamSetMode((e), (o), (w), (b))
#define SF_CAM_ACTION(id, a) sfCamAction((id), (a))
#define SF_CAM_QUEUE_XA(l, x) sfCamQueueXA((l), (x))
#define SF_CAM_PATH(g, d, r) sfCamPathOneWay((g), 0, 1, (d), (r))
#define SF_CAM_XA_PLAYING() sfCamXAPlaying()
#define SF_CAM_MALLOC(n) sfCamMalloc(n)
#define SF_CAM_FRAME_CREATE(f) sfCamFrameCreate(f)
#define SF_CAM_FRAME_SET_MATRIX(f, m) sfCamFrameSetMatrix((f), 0, (m))
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern SfLevelModelRecord20 *gameObjectsModelInfo;
    extern int32_t SfScriptCamBusy;
    extern uint32_t gSniperMode;
    extern uint16_t gSysInfo[];
    extern void GameCameraSetModeRail(uint8_t enabled, SfAddress object, SfAddress watch, int8_t option);
    extern void CASRequestAction(int32_t id, int32_t action);
    extern void SysSoundQueueXA(int32_t level, int32_t quip);
    extern uint8_t PathHandleOneWay(void *gobj, int32_t speed, int32_t mode, uint8_t *done, uint8_t *reached);
    extern int32_t SysSoundIsXAPlaying(void);
#define SF_CAM_INFOS ((SfCamInfo *)(void *)gameObjectsInfo)
#define SF_CAM_MODELS ((SfCamModel *)(void *)gameObjectsModelInfo)
#define SF_CAM_CTL ((SfCamCtl *)(void *)gCamera)
#define SF_CAM_BUSY SfScriptCamBusy
#define SF_CAM_SNIPER gSniperMode
#define SF_CAM_PLAYER gPlayerOffset
#define SF_CAM_LEVEL ((int16_t)gSysInfo[0])
#define SF_CAM_SET_MODE(e, o, w, b)                                                                                  \
    GameCameraSetModeRail((uint8_t)(e), (SfAddress)(uintptr_t)(o), (SfAddress)(uintptr_t)(w), (int8_t)(b))
#define SF_CAM_ACTION(id, a) CASRequestAction((id), (a))
#define SF_CAM_QUEUE_XA(l, x) SysSoundQueueXA((l), (x))
#define SF_CAM_PATH(g, d, r) PathHandleOneWay((g), 0, 1, (d), (r))
#define SF_CAM_XA_PLAYING() ((uint8_t)SysSoundIsXAPlaying())
#define SF_CAM_MALLOC(n) ((SfCamAnim *)EGSMemMalloc(n))
#define SF_CAM_FRAME_CREATE(f) EGSFrameCreate((void **)(void *)(f), 0)
#define SF_CAM_FRAME_SET_MATRIX(f, m) EGSFrameSetMatrix((SfFrame *)(void *)(f), 0, (SfMatrix32 *)(void *)(m))
#endif
#define SF_CAM_MSG ((SfCamMsg *)(void *)message)
#define SF_CAM_KIND(id) (SF_CAM_MODELS[SF_CAM_INFOS[id].type].kind)
#define SF_CAM_NEAR(a, b) ((a) - (b) >= -3 && (a) - (b) <= 3)
    SfCamPath path;
    SfCamObj *gobj = SF_CAM_INFOS[SF_CAM_MSG->to].runtime;
    SfCamObj *target;
    SfCamObj *player;
    int32_t ref;
    int32_t xa;
    int32_t kind;
    uint8_t behind;

    if (gobj == 0) {
        return;
    }
    switch (SF_CAM_MSG->id) {
    case 18:
        if (gobj->id == 666 || SF_CAM_KIND(gobj->id) != 8 || gobj->health->health <= 0 || SfByte_80116AF0 != 0) {
            break;
        }
        SF_CAM_BUSY = 1;
        PickupSuspendUseMessages();
        GameSysSetLetterBoxMode(2);
        if (SF_CAM_SNIPER != 0) {
            SF_CAM_ACTION(SF_CAM_PLAYER, 13);
        }
        ref = SF_CAM_INFOS[gobj->id].ref;
        if (ref == -1) {
            target = gobj;
        } else {
            xa = -1;
            target = SF_CAM_INFOS[ref].runtime;
            if (gobj->id != 666 && SF_CAM_KIND(gobj->id) == 93) {
                xa = SF_CAM_INFOS[ref].pathStart;
                target = gobj;
            } else {
                int32_t r2 = SF_CAM_INFOS[target->id].ref;

                if (r2 != -1 && r2 != 666 && SF_CAM_KIND(r2) == 93) {
                    xa = SF_CAM_INFOS[r2].pathStart;
                }
            }
            if (xa != -1) {
                SF_CAM_QUEUE_XA(SF_CAM_LEVEL, xa);
                if (SF_CAM_LEVEL == 0 || SF_CAM_LEVEL == 7) {
                    SF_CAM_ACTION(SF_CAM_PLAYER, 92);
                } else {
                    SF_CAM_ACTION(SF_CAM_PLAYER, 98);
                }
            } else if (SF_CAM_LEVEL == 19) {
                gobj->scripted = 1;
            }
        }
        SF_CAM_SET_MODE(1, gobj, target, 1);
        /* fall through */
    case 10: {
        SfTransformVector4 eye;
        SfTransformVector4 eyeTarget;
        SfTransformVector4 watch;
        SfTransformVector4 watchTarget;

        path.done = 1;
        path.reachedEnd = 0;
        if (gobj->scripted == 0) {
            FriendlyPreparePlayerAndCameraFaceListsBeforeUse(0);
            SF_SPAD_CALL1(GameCameraFollowPlayerPath, gobj);
            FriendlyRevertPlayerAndCameraFaceListsAfterUse();
        }
        if (gobj->health->health <= 0) {
            behind = 1;
        } else {
            if (gobj != 0 && gobj->move != 0) {
                SF_CAM_PATH(gobj, &path.done, &path.reachedEnd);
            }
            ref = SF_CAM_INFOS[gobj->id].ref;
            if (ref != -1) {
                target = SF_CAM_INFOS[ref].runtime;
                if (target != 0 && target->move != 0) {
                    GameCameraTrackPathPair(gobj, target);
                }
            }
            behind = 0;
        }
        if (SF_CAM_CTL->eye.mode == 0) {
            eye.x = SF_CAM_CTL->eye.value.x;
        } else {
            eye = SF_CAM_CTL->eye.value;
        }
        if (SF_CAM_CTL->eye.mode == 0) {
            eyeTarget.x = SF_CAM_CTL->eye.target.x;
        } else {
            eyeTarget = SF_CAM_CTL->eye.target;
        }
        if (SF_CAM_CTL->watch.mode == 0) {
            watch.x = SF_CAM_CTL->watch.value.x;
        } else {
            watch = SF_CAM_CTL->watch.value;
        }
        if (SF_CAM_CTL->watch.mode == 0) {
            watchTarget.x = SF_CAM_CTL->watch.target.x;
        } else {
            watchTarget = SF_CAM_CTL->watch.target;
        }
        if (path.done && !SF_CAM_XA_PLAYING() && SF_CAM_NEAR(eye.x, eyeTarget.x) && SF_CAM_NEAR(eye.y, eyeTarget.y) &&
            SF_CAM_NEAR(eye.z, eyeTarget.z) && SF_CAM_NEAR(watch.x, watchTarget.x) &&
            SF_CAM_NEAR(watch.y, watchTarget.y) && SF_CAM_NEAR(watch.z, watchTarget.z)) {
            gobj->health->health = 0;
        }
        if (gobj->health->health > 0) {
            SysPostMessage(10, 4, gobj->id, gobj->id, 0, 0, 0, 0);
        } else {
            player = SF_CAM_INFOS[gCASJoystickGobjID].runtime;
            if (gobj->scripted) {
                behind = 1;
            }
            SF_CAM_SET_MODE(0, player, player, behind);
            GameCameraRequestGetBehind();
            GameSysSetLetterBoxMode(0);
            SF_CAM_BUSY = 0;
            PickupResumeUseMessages();
            if (SfWord_80116B34 != 0) {
                SfWord_80116B34();
            }
            if (SfByte_801168D0) {
                TextStatusMessage(SfWord_8011634C, 80);
            }
        }
        break;
    }
    case 19:
        gobj->health->health = 0;
        break;
    case 2:
        if (gobj->id == 666) {
            break;
        }
        kind = SF_CAM_KIND(gobj->id);
        if (kind == 8) {
            goto setup;
        }
        if (kind != 9) {
            break;
        }
    setup:
        gobj->npcState = 0;
        gobj->health->health = 10;
        gobj->scripted = 0;
        gobj->flags23 |= 2;
        gobj->anim = SF_CAM_MALLOC(28);
        gobj->anim->model = 0;
        SF_CAM_FRAME_CREATE(&gobj->anim->frame);
        SF_CAM_INFOS[gobj->id].flags24 = 0;
        SF_CAM_FRAME_SET_MATRIX(gobj->anim->frame, SF_CAM_INFOS[gobj->id].matrix);
        SfOvlEntry_8015389C(gobj, 1);
        break;
    }
#undef SF_CAM_INFOS
#undef SF_CAM_MODELS
#undef SF_CAM_CTL
#undef SF_CAM_BUSY
#undef SF_CAM_SNIPER
#undef SF_CAM_PLAYER
#undef SF_CAM_LEVEL
#undef SF_CAM_SET_MODE
#undef SF_CAM_ACTION
#undef SF_CAM_QUEUE_XA
#undef SF_CAM_PATH
#undef SF_CAM_XA_PLAYING
#undef SF_CAM_MALLOC
#undef SF_CAM_FRAME_CREATE
#undef SF_CAM_FRAME_SET_MATRIX
#undef SF_CAM_MSG
#undef SF_CAM_KIND
#undef SF_CAM_NEAR
}


/* SF1 unit: counterpart_matches part 113 of 128 */
/* 0x80021B68: GameCamDeathViewCASAnimCB (prototype MAP name). Player death-animation callback: letterboxes the screen, takes a randomised side-on view direction from the player facing and, for the retail death animations 15-18, 77, 81 and 96, may place a close death camera (GameCameraSetModeDeath) looking back at the body. Retail adds animation 20 (forwarded to PlayerLandCASAnimCB, with a view unless the camera is in mode 12), takes the camera flag as a third argument, and either stops a playing XA, plays the forced track in SfWord_80116B4C, or picks a random quip from the D_80103E38, D_80103E7C or D_80103EC0 (prototype mQuipDeaths) tables. gameObjectsInfo, gPlayerOffset and SfWord_80116B4C are reached absolutely (--absolute-externs). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void GameCamDeathViewCASAnimCB(int16_t id, uint32_t anim, int32_t flag)
{
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern int32_t gPlayerOffset;
    extern void GameSysSetLetterBoxMode(int32_t mode);
    extern int rand(void);
    extern int32_t GameCameraSetCollision(uint8_t collision);
    extern int32_t SfWord_80116B4C;
    extern uint8_t SfData_80118438[];
    extern uint8_t D_80103E38[];
    extern uint8_t D_80103E7C[];
    extern uint8_t D_80103EC0[];
    extern void GameCameraSetModeDeath(int32_t mode, int32_t view, uint8_t *gobj, int32_t a3, SfTransformVector4 *eye, SfTransformVector4 *look,
                             uint8_t *slot, int32_t flag);
#ifdef SF_PS1_MATCHING
    extern void PlayerLandCASAnimCB(int16_t id, int32_t anim, int32_t flag);
#define SF_DEATH_LAND_CB PlayerLandCASAnimCB
#else
#define SF_DEATH_LAND_CB(i, a, f) ((void)(a), (void)(f), PlayerLandCASAnimCB(i))
#endif
    extern void SysStopXA(void);
    extern void SysSoundPlayRandXA(uint8_t *table);
    extern void SysPlayXA(int32_t track, int32_t a1, int32_t a2);
    uint8_t *gobj;
    SfTransformVector4 pos;
    SfTransformVector4 dir;
    SfTransformVector4 eye;
    SfTransformVector4 look;
    SfTransformVector4 side;
    int32_t view;

    gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[id] + 52);
    if (id != gPlayerOffset) {
        return;
    }
    GameSysSetLetterBoxMode(1);
    pos = **(SfTransformVector4 **)(gobj + 12);
    dir.x = (*(int16_t **)(*(uint8_t **)(gobj + 8) + 12))[2];
    dir.y = (*(int16_t **)(*(uint8_t **)(gobj + 8) + 12))[5];
    dir.z = (*(int16_t **)(*(uint8_t **)(gobj + 8) + 12))[8];
    dir.y = -dir.y;
    if (anim == 17 && (rand() & 1)) {
        dir.x = -dir.x;
        dir.y = dir.y;
        dir.z = -dir.z;
    }
    side.x = dir.z / 2;
    side.y = 0;
    side.z = -dir.x / 2;
    if (rand() & 1) {
        dir.x = dir.x + side.x;
        dir.y = dir.y + side.y;
        dir.z = dir.z + side.z;
    } else {
        dir.x = dir.x - side.x;
        dir.y = dir.y - side.y;
        dir.z = dir.z - side.z;
    }
    GTEMath_VectorNormal((uint32_t)(uintptr_t)&dir, (uint32_t)(uintptr_t)&dir);
    switch (anim) {
    case 15:
    case 16:
    case 17:
    case 18:
    case 77:
    case 81:
    case 96:
        if ((rand() & 1) || anim == 96) {
            view = 2;
            flag = 1;
            if (anim == 96) {
                eye.x = EGSMathFIXMul(dir.x, 0);
                eye.y = EGSMathFIXMul(dir.y, 0);
                eye.z = EGSMathFIXMul(dir.z, 0);
            } else {
                eye.x = EGSMathFIXMul(dir.x, 320);
                eye.y = EGSMathFIXMul(dir.y, 320);
                eye.z = EGSMathFIXMul(dir.z, 320);
            }
            eye.x += pos.x;
            eye.y += pos.y;
            eye.z += pos.z;
            if (anim == 96) {
                eye.y += 624;
            }
            look.x = pos.x - eye.x;
            look.y = pos.y - eye.y;
            look.z = pos.z - eye.z;
        } else {
            view = 9;
            flag = 0;
        }
        break;
    case 20:
        SF_DEATH_LAND_CB(id, 20, flag);
        flag = 0;
        view = sf_game_camera_control.mode_58 != 12 ? 9 : 0;
        break;
    case 19:
        view = 9;
        flag = 0;
        break;
    default:
        view = 0;
        flag = 0;
        break;
    }
    if (view != 0) {
        GameCameraSetModeDeath(1, view, gobj, 0, &eye, &look, SfData_80118438, flag);
    }
    if (anim == 96) {
        GameCameraSetCollision(0);
    }
    if (SysSoundIsXAPlaying() & 0xFF) {
        SysStopXA();
    } else if (SfWord_80116B4C == -1) {
        if (anim == 20) {
            SysSoundPlayRandXA(D_80103E7C);
        } else if (anim == 18) {
            SysSoundPlayRandXA(D_80103EC0);
        } else if (anim != 19) {
            SysSoundPlayRandXA(D_80103E38);
        }
    } else {
        SysPlayXA(SfWord_80116B4C, 0, 1);
    }
#undef SF_DEATH_LAND_CB
}


/* SF1 unit: main_a_retail part 68 of 278 */
/* iScrimRemoveVRAMScroll: retail 0x80021FC4, 96 bytes; prototype 0x80023C14 (SIPHON.MAP). */
void iScrimRemoveVRAMScroll(void)
{
    extern SfCamera * gCamera;
    typedef struct Poly { uint8_t opaque[32]; } Poly;
    extern Poly mPMI[13];
    SfAddress display;
    int32_t i;
    CameraGetDisplay(gCamera, &display);
    for (i = 0; i < 13; i++)
        EGSDisplayDeletePoly((void *)((void *)(uintptr_t)display), (void *)(&mPMI[i]));
}


/* SF1 unit: main_a_retail part 73 of 278 */
/* GameCameraSetScrimOnFlag: retail 0x80022024, 176 bytes; prototype 0x80023C74 (SIPHON.MAP). */
void GameCameraSetScrimOnFlag(uint8_t on)
{
    extern uint8_t * gLevData;
    typedef struct Scrim { uint32_t anim; int32_t state; int8_t flag; } Scrim;
    extern Scrim SfScrimState;
    extern int32_t GSDeleteAnim(uint32_t animation);
    if (SfScrimState.flag == -1)
        return;
    SfScrimState.flag = on;
    if (on) {
        GSAddAnim(SfScrimState.anim);
        if (*(int16_t *)(gLevData + 84))
            SfScrimState.state = -1;
    } else {
        GSDeleteAnim(SfScrimState.anim);
        if (SfScrimState.state > 0)
            iScrimRemoveVRAMScroll();
        SfScrimState.state = 0;
    }
}


/* SF1 unit: main_a_retail part 197 of 278 */
/* GameCameraSetScrimScrollRate: retail 0x800220D4, 76 bytes; prototype 0x80023D24 (SIPHON.MAP). */
void GameCameraSetScrimScrollRate(int32_t rate)
{
    extern void iScrimRemoveVRAMScroll(void);
    if (*(int32_t *)(SF_MAIN_A_LAUNDER(&sf_game_camera_control) + 0x9C) > 0 || rate == 0)
        iScrimRemoveVRAMScroll();
    *(int32_t *)(SF_MAIN_A_LAUNDER(&sf_game_camera_control) + 0x9C) = -rate;
}


/* SF1 unit: demo_map_matches part 206 of 270 */
/* 0x80022120: GameCameraUpdateScrim (authored name; the prototype counterpart func_80023D70 (gamecam.c) is unnamed in the prototype SIPHON.MAP and the demo MAP has no symbol at the aligned position). Scrim update: while the scrim is on, places the scrim frame 32 units along the camera's view axis from the camera position; when a scroll rate is pending, adds (negative rate) or deletes (positive rate) the 13 scrim polys on the camera display and flips the rate sign. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void GameCameraUpdateScrim(void)
{
    typedef struct SfScAnim { uint8_t pad00[12]; uint32_t frame; } SfScAnim;
    typedef struct SfScView { SfScAnim *anim; int32_t rate; uint8_t on; } SfScView;
    typedef struct SfScPoly { uint32_t w[8]; } SfScPoly;
    extern SfScView SfScrimState;
    extern SfScPoly mPMI[13];
    extern SfGteMatrix ***sfScCamera __asm__("gCamera");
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


