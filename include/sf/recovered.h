#ifndef SF_RECOVERED_H
#define SF_RECOVERED_H

#include <stddef.h>
#include <stdint.h>

#if defined(_WIN32) && defined(SF_HOST_TEST)
#define SF_API __declspec(dllexport)
#else
#define SF_API
#endif

/* Partial layouts recovered from memory accesses, not original type names.
 * Stored pointers retain the PlayStation's 32-bit representation on hosts.
 * Unknown fields are deliberately left opaque. */
typedef uint32_t SfAddress;

typedef struct SfOffset4 {
    uint32_t word[4];
} SfOffset4;

/* Authored layout; original type/field names unavailable. */
typedef struct SfPositionState {
    SfOffset4 value_00;
    SfOffset4 velocity_10;
    SfOffset4 acceleration_20;
} SfPositionState;
/* SF_PS1_MATCHING uses aggregate assignments for 16-byte copies: this GCC
 * expands them after scheduling, reproducing the retail delay slots. Host
 * reconstructions use explicit snapshots instead so partial overlap remains
 * defined there. Exact target bytes verify the PS1 path independently. */

typedef struct SfDisplay {
    uint8_t unknown_00[6];
    uint16_t flags;
    uint8_t priority;
    uint8_t unknown_09[3];
    SfAddress region;
} SfDisplay;

/* Authored movement-channel view. Field names describe observed offsets;
 * original declarations and names remain unavailable. */
typedef struct SfCameraMoveChannel {
    uint8_t active;
    uint8_t unknown_01[3];
    uint32_t word_04;
    uint8_t unknown_08[4];
    SfOffset4 value_0c;
    SfOffset4 state_1c;
    SfOffset4 state_2c;
    uint8_t unknown_3c[0x50];
    SfOffset4 value_8c, value_9c, value_ac, auxiliary_bc, auxiliary_cc;
    SfOffset4 value_dc, value_ec, value_fc;
    SfOffset4 auxiliary_10c, auxiliary_11c, auxiliary_12c;
    uint8_t unknown_13c[8];
} SfCameraMoveChannel;

typedef struct SfCameraMoveScratch {
    uint32_t unknown_00, unknown_04;
    SfOffset4 packet_08;
    SfAddress source_18;
    SfOffset4 components_1c;
    uint8_t enabled_2c;
    uint8_t unknown_2d[3];
} SfCameraMoveScratch;

typedef struct SfCamera {
    SfAddress display;
    uint8_t unknown_04[0x8c];
    SfAddress parent_frame;
    uint8_t unknown_94[4];
    SfAddress lead_frame;                    /* 0x098 */
    SfOffset4 lead_position_9c;
    SfOffset4 lead_state_ac;
    SfOffset4 lead_state_bc;
    SfOffset4 lead_state_cc;
    SfOffset4 lead_state_dc;
    SfOffset4 lead_state_ec;
    SfOffset4 lead_orientation_fc;
    SfOffset4 lead_offset;                   /* 0x10c */
    uint8_t unknown_11c[8];
    SfAddress watch_frame;                   /* 0x124 */
    SfOffset4 watch_position_128;
    SfOffset4 watch_state_138;
    SfOffset4 watch_state_148;
    SfOffset4 watch_state_158;
    SfOffset4 watch_state_168;
    SfOffset4 watch_state_178;
    SfOffset4 watch_orientation_188;
    SfOffset4 watch_offset;                  /* 0x198 */
    uint8_t unknown_1a8[8];
    SfCameraMoveChannel move_channels[9];
    SfCameraMoveScratch move_scratch;
} SfCamera;

typedef struct SfParentLink {
    uint8_t unknown_00[0x0c];
    SfAddress frame;
} SfParentLink;

typedef struct SfSprite {
    uint32_t flags;
    uint8_t unknown_04[4];
    uint16_t width;
    uint16_t height;
} SfSprite;

typedef struct SfAnim {
    uint8_t unknown_00[0x0c];
    SfAddress frame;
    SfAddress bounds;
} SfAnim;

typedef struct SfBounds {
    uint32_t word[8];
} SfBounds;

typedef struct SfFrame {
    uint8_t unknown_00[0x20];
    SfAddress node;
} SfFrame;

typedef struct SfFrameNode {
    uint8_t unknown_00[0x20];
    SfAddress parent;
    SfAddress next_sibling;
    SfAddress first_child;
} SfFrameNode;

typedef struct SfCameraShake {
    uint8_t unknown_00[0x0c];
    SfOffset4 magnitude;
} SfCameraShake;

typedef struct SfPhysicsGobj {
    uint8_t unknown_00[0x0c];
    SfAddress physics;
} SfPhysicsGobj;

typedef struct SfPhysicsState {
    uint8_t unknown_00[0x101];
    uint8_t mode;
    uint8_t unknown_102[2];
    uint32_t parameter_104;
} SfPhysicsState;

typedef struct SfTargetOwner {
    uint8_t unknown_00[0x14];
    SfAddress target_state;
} SfTargetOwner;

/* Offsets are known; the individual IDs/counters' original meanings are not. */
typedef struct SfTargetState {
    int16_t id_00;
    uint8_t unknown_02[2];
    uint32_t flags;
    uint8_t unknown_08[0x56];
    int16_t id_5e;
    uint8_t unknown_60[0x4c];
    uint32_t value_ac;
    uint32_t saved_value_b0;
    uint8_t unknown_b4[4];
    uint32_t counter_b8;
    int16_t id_bc;
    uint8_t unknown_be[2];
    uint32_t counter_c0;
    uint8_t unknown_c4[0x10];
    uint32_t counter_d4;
} SfTargetState;

typedef struct SfListNode {
    uint32_t value;
    uint8_t unknown_04[4];
    SfAddress next;
} SfListNode;

typedef struct SfFile {
    uint8_t unknown_00[4];
    uint32_t size;
    int32_t storage_08;
} SfFile;

typedef struct SfHog {
    SfAddress header;
} SfHog;

typedef struct SfHogHeader {
    uint8_t unknown_00[4];
    uint32_t block_count;
} SfHogHeader;

typedef struct SfVector3 {
    uint32_t word[3];
} SfVector3;

#ifndef SF_PS1_MATCHING
_Static_assert(offsetof(SfCamera, parent_frame) == 0x90, "camera parent offset");
_Static_assert(offsetof(SfCamera, lead_offset) == 0x10c, "camera lead offset");
_Static_assert(offsetof(SfCamera, watch_offset) == 0x198, "camera watch offset");
_Static_assert(sizeof(SfCameraMoveChannel) == 324, "camera move channel stride");
_Static_assert(offsetof(SfCameraMoveChannel, value_8c) == 0x8c, "camera move value offset");
_Static_assert(offsetof(SfCameraMoveChannel, auxiliary_12c) == 0x12c, "camera move auxiliary offset");
_Static_assert(sizeof(SfCameraMoveScratch) == 48, "camera move scratch view");
_Static_assert(offsetof(SfCameraMoveScratch, source_18) == 0x18, "camera scratch source pointer");
_Static_assert(offsetof(SfCamera, move_channels) == 0x1b0, "camera channel block offset");
_Static_assert(offsetof(SfCamera, move_scratch) == 0xd14, "camera command scratch offset");
_Static_assert(offsetof(SfCamera, lead_frame) == 0x98, "camera lead_frame offset");
_Static_assert(offsetof(SfCamera, lead_position_9c) == 0x9c, "camera lead_position_9c offset");
_Static_assert(offsetof(SfCamera, lead_orientation_fc) == 0xfc, "camera lead_orientation_fc offset");
_Static_assert(offsetof(SfCamera, watch_frame) == 0x124, "camera watch_frame offset");
_Static_assert(offsetof(SfCamera, watch_position_128) == 0x128, "camera watch_position_128 offset");
_Static_assert(offsetof(SfCamera, watch_orientation_188) == 0x188, "camera watch_orientation_188 offset");
_Static_assert(sizeof(SfPositionState) == 48 && offsetof(SfPositionState, velocity_10) == 16 && offsetof(SfPositionState, acceleration_20) == 32, "partial position-state view");
_Static_assert(offsetof(SfDisplay, region) == 0x0c, "display region offset");
_Static_assert(offsetof(SfSprite, width) == 8, "sprite width offset");
_Static_assert(offsetof(SfAnim, bounds) == 0x10, "animation bounds offset");
_Static_assert(offsetof(SfFrameNode, first_child) == 0x28, "node child-list offset");
_Static_assert(offsetof(SfPhysicsState, parameter_104) == 0x104, "physics parameter offset");
_Static_assert(offsetof(SfTargetState, id_5e) == 0x5e, "target second ID offset");
_Static_assert(offsetof(SfTargetState, value_ac) == 0xac, "target value offset");
_Static_assert(offsetof(SfTargetState, counter_d4) == 0xd4, "target final counter offset");
_Static_assert(offsetof(SfDisplay, flags) == 6, "display flags offset");
_Static_assert(offsetof(SfListNode, next) == 8, "list next offset");
_Static_assert(offsetof(SfFile, size) == 4, "file size offset");
_Static_assert(offsetof(SfFile, storage_08) == 8, "file storage field offset");
_Static_assert(offsetof(SfHogHeader, block_count) == 4, "archive count offset");
#endif

SF_API int32_t CameraGetDisplay(const SfCamera *camera, SfAddress *display);
SF_API int32_t CameraSetDisplayRegion(const SfCamera *camera, SfAddress region);
SF_API int32_t CameraSetDisplayPriority(const SfCamera *camera, uint32_t priority);
/* Authored call ABI; unnamed dependencies remain unintegrated. */
SF_API void CameraSetLeadFrame(SfCamera *camera, SfAddress frame, const SfOffset4 *offset);
SF_API void CameraSetWatchFrame(SfCamera *camera, SfAddress frame, const SfOffset4 *offset);
SF_API void sub_80019D60(SfCamera *camera);
SF_API void sub_80019DBC(SfCamera *camera);
SF_API void sub_80019B94(const SfOffset4 *offset, SfAddress frame, SfOffset4 *position);
SF_API void sub_80019A3C(SfPositionState *state, const SfOffset4 *input, uint8_t vector);
SF_API int32_t EGSFrameGetOrientation(SfAddress frame, SfAddress relative, SfOffset4 *orientation);
SF_API int32_t EGSFrameTransformPoint(const SfOffset4 *offset, SfAddress frame, SfAddress relative, SfOffset4 *position);
SF_API void CameraSetLeadFrameOffset(SfCamera *camera, const SfOffset4 *offset);
SF_API void CameraSetWatchFrameOffset(SfCamera *camera, const SfOffset4 *offset);
SF_API int32_t CameraSetParent(SfCamera *camera, const SfParentLink *parent);
SF_API int32_t CameraAccessMoveInfo(SfCamera *camera, int32_t command, int32_t index, int32_t operation);
SF_API int32_t sub_80018A70(int32_t command, SfCameraMoveChannel *channel, int32_t operation, SfCameraMoveScratch *scratch);
SF_API int32_t sub_80018BCC(int32_t command, SfOffset4 *value, SfOffset4 *auxiliary, uint32_t word, SfCameraMoveScratch *scratch);
SF_API int32_t sub_80018C0C(int32_t command, SfOffset4 *value, SfOffset4 *auxiliary, uint32_t word, SfCameraMoveScratch *scratch);
/* Address-based internal names; original identifiers are unavailable. */
SF_API int32_t sub_80018C6C(int32_t command, SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch);
SF_API int32_t sub_80018E78(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch);
SF_API int32_t sub_80018EF4(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch);
SF_API int32_t sub_80018F3C(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch);
SF_API int32_t sub_80018FB8(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch);
SF_API int32_t sub_80019550(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch);
SF_API int32_t sub_80019580(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch);
SF_API int32_t sub_800195D8(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch);
SF_API int32_t sub_800196E4(SfCameraMoveChannel *channel, SfOffset4 *components);
/* Explicit unverified setters, not counted as reconstructed code. */
int32_t sub_8001902C(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch);
int32_t sub_800191F0(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch);
int32_t sub_800193EC(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch);
SF_API int32_t sub_80018CFC(SfOffset4 *value, SfOffset4 *auxiliary, uint32_t word, SfCameraMoveScratch *scratch);
SF_API int32_t sub_80018D68(SfOffset4 *value, SfOffset4 *auxiliary, uint32_t word, SfCameraMoveScratch *scratch);
SF_API int32_t EGSTextureSetSpriteDimensions(SfSprite *sprite, uint32_t width, uint32_t height);
SF_API int32_t EGSTextureSetSpriteTransparency(SfSprite *sprite, uint32_t mode);
SF_API int32_t EGSAnimGetFrame(const SfAnim *animation, SfAddress *frame);
SF_API int32_t EGSAnimGetBox(const SfAnim *animation, uint32_t reserved, SfBounds *output);
SF_API int32_t EGSAnimSetBox(const SfAnim *animation, uint32_t reserved, const SfBounds *input);
SF_API int32_t EGSFrameLinkParent(SfFrame *frame, SfFrame *parent);
SF_API uint32_t TextComputeChecksum(const uint8_t *text);
SF_API uint32_t PickupSetDataIDs(uint32_t packed_id, uint16_t *category_id, uint16_t *item_id);
SF_API void GameCameraShakeModifyMagnitude(SfCameraShake *shake, const SfOffset4 *magnitude);
SF_API int32_t PhysicsGobjBasicInit(const SfPhysicsGobj *object, uint32_t parameter, uint32_t mode);
SF_API void TargetClear(const SfTargetOwner *owner);
SF_API int32_t CameraDisplay(const SfCamera *camera, uint32_t enabled);
SF_API uint32_t EGSListCount(const SfListNode *node);
SF_API int32_t EGSListFind(const SfAddress *head, const SfListNode *wanted_node, uint32_t value);
SF_API void EGSMiscMemset(uint32_t *destination, uint32_t reserved, uint32_t byte_count);
SF_API int32_t EGSFileGetFileSize(const SfFile *file, uint32_t *size);
SF_API int32_t EGSFileGetBufferSize(const SfFile *file, uint32_t *size);
SF_API uint32_t EGSHogGetBlockCount(const SfHog *hog);
SF_API uint32_t EGSMath_VectorINTtoFIX(const uint32_t *input, uint32_t *output);
SF_API int32_t EGSMath_VectorNegate(const SfVector3 *source, SfVector3 *output);
SF_API uint32_t CameraActivateAndDisplay(SfCamera *camera, uint8_t enabled);

SF_API int32_t CameraActivate(SfCamera *camera, uint8_t enabled);
/* Original symbol name; two stored PS1 pointers inferred from its accesses. */
extern SfAddress gCameraList[2];

/* Original name from the prototype map; pointer type inferred from its uses. */
extern SfCamera *gCamera;
SF_API int32_t GameCameraDisplay(uint8_t enabled);

/* View from the first observed control word, not an original declaration.
 * The original global/type/field names are unavailable for this state block. */
typedef struct SfGameCameraControl {
    SfAddress activation_object;
    uint8_t unknown_04[0x54];
    int32_t mode_58;
    uint8_t unknown_5c[4];
    int32_t action_60;
    uint32_t requested_modes_64;
    int32_t joystick_mode_68;
    uint32_t joystick_requests_6c;
    uint8_t unknown_70[8];
    SfAddress mode_contexts_78;
    SfAddress joystick_priorities_7c;
    SfAddress joystick_modes_80;
} SfGameCameraControl;
#ifndef SF_PS1_MATCHING
_Static_assert(offsetof(SfGameCameraControl, mode_58) == 0x58, "camera control mode offset");
_Static_assert(offsetof(SfGameCameraControl, requested_modes_64) == 0x64, "requested mode mask offset");
_Static_assert(offsetof(SfGameCameraControl, mode_contexts_78) == 0x78, "mode context table offset");
_Static_assert(offsetof(SfGameCameraControl, action_60) == 0x60, "camera action offset");
_Static_assert(offsetof(SfGameCameraControl, joystick_requests_6c) == 0x6c, "joystick request mask offset");
_Static_assert(offsetof(SfGameCameraControl, joystick_modes_80) == 0x80, "joystick mode table offset");
_Static_assert(sizeof(SfGameCameraControl) == 0x84, "partial camera control size");
#endif
extern SfGameCameraControl sf_game_camera_control;
SF_API int32_t GameCameraActivate(uint8_t enabled, SfAddress object);
SF_API int32_t GameCameraActivateAndDisplay(uint8_t enabled, SfAddress object);
SF_API int32_t GameCameraSetModeDefault(uint8_t enabled, SfAddress object, int8_t option);
/* Original name unavailable. Address-based name retained for this internal
 * requested-mode selector; the third argument is unused in both known builds. */
SF_API int32_t sub_8001C780(int32_t mode, uint8_t enabled, uint8_t *unused_option, uint32_t *context);
int32_t sub_8001B584(uint32_t context, uint8_t enabled, uint8_t option);
SF_API int32_t sub_8001C838(int32_t mode, uint8_t enabled);
SF_API int32_t GameCameraGetMode(void);
SF_API int32_t GameCameraGetAction(void);

/* Partial authored joystick views. Only the transferred table name is original;
 * record/type/field names and the control-view name are reconstructed. */
typedef struct SfJoystickBinding {
#ifdef SF_PROTOTYPE_19981111
    uint8_t unknown_00[0x14];
#else
    uint8_t unknown_00[0x10];
#endif
    uint32_t state_word;
    uint8_t unknown_tail[4];
} SfJoystickBinding;
typedef struct SfJoystickControl {
    int32_t mode;
    uint32_t unknown_04;
    SfAddress bindings;
} SfJoystickControl;
#ifndef SF_PS1_MATCHING
_Static_assert(sizeof(SfJoystickControl) == 12, "partial joystick control size");
#ifdef SF_PROTOTYPE_19981111
_Static_assert(sizeof(SfJoystickBinding) == 28 && offsetof(SfJoystickBinding, state_word) == 0x14, "prototype joystick record");
#else
_Static_assert(sizeof(SfJoystickBinding) == 24 && offsetof(SfJoystickBinding, state_word) == 0x10, "retail joystick record");
#endif
#endif
extern SfJoystickControl sf_joystick_control;
#ifdef SF_PS1_MATCHING
extern SfJoystickBinding mJoyBtnInfo[][16];
#else
/* Host tests bind the table to low-address authored memory so stored PS1
 * pointers stay 32-bit. The PS1 build binds the actual array symbol above. */
extern SfJoystickBinding (*mJoyBtnInfo)[16];
#endif
SF_API int32_t GameSysJoystickSetMode(int32_t mode);
SF_API int32_t GameSysJoystickGetMode(void);

/* R3000 variable shifts use the low five bits. The PS1 source retains the
 * original shift expression; the host form makes out-of-range shifts defined.
 * Exact linked bytes verify the PS1 machine behavior independently. */
#ifdef SF_PS1_MATCHING
#define SF_CAMERA_MODE_BIT(mode) (1u << (mode))
#else
#define SF_CAMERA_MODE_BIT(mode) (1u << ((uint32_t)(mode) & 31u))
#endif
#ifdef SF_PROTOTYPE_19981111
#define SF_CAMERA_MAX_REQUESTED_MODE 20
#else
#define SF_CAMERA_MAX_REQUESTED_MODE 12
#endif

#endif
