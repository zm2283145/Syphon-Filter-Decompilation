#ifndef SF_RECOVERED_H
#define SF_RECOVERED_H

#include <stddef.h>
#include <stdint.h>
#include "sf/joystick_direction.h"
#include "sf/regional_source_lines.h"
#include "sf/regional_geometry.h"
#include "sf/regional_overlay_values.h"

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
    uint8_t unknown_00[0x14];
    uint32_t x_14, y_18, z_1c;
    SfAddress node;
} SfFrame;

typedef struct SfFrameNode {
    uint8_t unknown_00[0x14];
    uint32_t x_14, y_18, z_1c;
    SfAddress parent;
    SfAddress next_sibling;
    SfAddress first_child;
    uint8_t dirty_2c, unknown_2d[3];
} SfFrameNode;

#include "sf/matrix32.h"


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

extern SfMatrix32 gEGSIdentityMatrix;
#ifdef SF_PS1_MATCHING
#define SF_GET_POSITION_ACCESS(type,pointer) ((type *)(pointer))
#define SF_POSITION_PTR(address) ((SfFrameNode *)(uintptr_t)(address))
#define SF_POSITION_NODE(frame) ((frame)->node)
#define SF_ROTATION_ACCESS(pointer) (pointer)
#define SF_ROTATION_FINAL_ACCESS(pointer) (pointer)
#else
#define SF_GET_POSITION_ACCESS(type,pointer) ((volatile type *)(pointer))
#define SF_POSITION_PTR(address) ((volatile SfFrameNode *)(uintptr_t)(address))
#define SF_POSITION_NODE(frame) (((volatile SfFrame *)(frame))->node)
#define SF_ROTATION_ACCESS(pointer) ((volatile SfMatrix32 *)(pointer))
#define SF_ROTATION_FINAL_ACCESS(pointer) ((volatile SfMatrix32 *)(pointer))
_Static_assert(sizeof(SfFrame)==0x24,"existing frame extent");
_Static_assert(offsetof(SfFrame,node)==0x20,"existing frame node offset");
_Static_assert(sizeof(SfFrameNode)==0x30,"node view extent");
_Static_assert(offsetof(SfFrameNode,parent)==0x20,"existing node parent offset");
_Static_assert(offsetof(SfFrameNode,dirty_2c)==0x2c,"node dirty offset");
_Static_assert(sizeof(SfMatrix32)==32 && offsetof(SfMatrix32,translation)==20,"matrix layout");
_Static_assert(sizeof(SfVector3)==12,"XYZ extent");
#endif

SF_API int32_t EGSFrameGetPosition(const SfFrame *frame,const SfFrame *relative,SfVector3 *position);
SF_API int32_t EGSFrameSetPosition(SfFrame *frame,SfAddress relative,const SfVector3 *position);
SF_API int32_t EGSFrameGetOrientation(SfAddress frame,SfAddress relative,SfVector3 *orientation);
SF_API int32_t EGSFrameGetRotationMatrix(SfMatrix32 *frame,SfMatrix32 *relative,SfMatrix32 *output);
SF_API int32_t EGSFrameTransformPoint(const SfVector3 *input,SfAddress from,SfAddress to,SfVector3 *output);
SF_API int32_t EGSMath_MatrixInvert(const SfFrame *input,SfMatrix32 *output);
int32_t ApplyMatrixLV(SfMatrix32 *matrix,const SfVector3 *input,SfVector3 *output);
int32_t TransposeMatrix(SfMatrix32 *input,SfMatrix32 *output);
int32_t MulMatrix0(SfMatrix32 *left,SfMatrix32 *right,SfMatrix32 *output);

SF_API int32_t CameraGetDisplay(const SfCamera *camera, SfAddress *display);
SF_API int32_t CameraSetDisplayRegion(const SfCamera *camera, SfAddress region);
SF_API int32_t CameraSetDisplayPriority(const SfCamera *camera, uint32_t priority);
/* Authored call ABI; unnamed dependencies remain unintegrated. */
SF_API void CameraSetLeadFrame(SfCamera *camera, SfAddress frame, const SfOffset4 *offset);
SF_API void CameraSetWatchFrame(SfCamera *camera, SfAddress frame, const SfOffset4 *offset);
SF_API void CameraUpdateLeadPosition(SfCamera *camera);
SF_API void CameraUpdateWatchPosition(SfCamera *camera);
SF_API void CameraUpdatePositionState(SfPositionState *state, const SfOffset4 *input, uint8_t vector);
SF_API void CameraSetLeadFrameOffset(SfCamera *camera, const SfOffset4 *offset);
SF_API void CameraSetWatchFrameOffset(SfCamera *camera, const SfOffset4 *offset);
SF_API int32_t CameraSetParent(SfCamera *camera, const SfParentLink *parent);
SF_API int32_t CameraAccessMoveInfo(SfCamera *camera, int32_t command, int32_t index, int32_t operation);
SF_API int32_t CameraMoveChannelAccess(int32_t command, SfCameraMoveChannel *channel, int32_t operation, SfCameraMoveScratch *scratch);
SF_API int32_t sub_80018BCC(int32_t command, SfOffset4 *value, SfOffset4 *auxiliary, uint32_t word, SfCameraMoveScratch *scratch);
SF_API int32_t CameraMoveAccessValue(int32_t command, SfOffset4 *value, SfOffset4 *auxiliary, uint32_t word, SfCameraMoveScratch *scratch);
/* Address-based internal names; original identifiers are unavailable. */
SF_API int32_t sub_80018C6C(int32_t command, SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch);
SF_API int32_t CameraMoveSetTarget(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch);
SF_API int32_t CameraMoveSetDirection(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch);
SF_API int32_t CameraMoveAddTarget(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch);
SF_API int32_t CameraMoveSetScalarClamped(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch);
SF_API int32_t CameraMoveAddScalar(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch);
SF_API int32_t CameraMoveAddVector(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch);
SF_API int32_t CameraMoveAddAngle(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch);
SF_API int32_t CameraMoveSnapToTarget(SfCameraMoveChannel *channel, SfOffset4 *components);
/* Explicit unverified setters, not counted as reconstructed code. */
SF_API int32_t CameraMoveReadValue(SfOffset4 *value, SfOffset4 *auxiliary, uint32_t word, SfCameraMoveScratch *scratch);
SF_API int32_t CameraMoveWriteValue(SfOffset4 *value, SfOffset4 *auxiliary, uint32_t word, SfCameraMoveScratch *scratch);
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
    uint8_t unknown_84[2];
    uint8_t requested_cut_86;
    uint8_t unknown_87;
} SfGameCameraControl;
#ifndef SF_PS1_MATCHING
_Static_assert(offsetof(SfGameCameraControl, mode_58) == 0x58, "camera control mode offset");
_Static_assert(offsetof(SfGameCameraControl, requested_modes_64) == 0x64, "requested mode mask offset");
_Static_assert(offsetof(SfGameCameraControl, mode_contexts_78) == 0x78, "mode context table offset");
_Static_assert(offsetof(SfGameCameraControl, action_60) == 0x60, "camera action offset");
_Static_assert(offsetof(SfGameCameraControl, joystick_requests_6c) == 0x6c, "joystick request mask offset");
_Static_assert(offsetof(SfGameCameraControl, joystick_modes_80) == 0x80, "joystick mode table offset");
_Static_assert(offsetof(SfGameCameraControl, requested_cut_86) == 0x86, "cut request offset");
_Static_assert(sizeof(SfGameCameraControl) == 0x88, "partial camera control size");
#endif
extern SfGameCameraControl sf_game_camera_control;
SF_API int32_t GameCameraActivate(uint8_t enabled, SfAddress object);
SF_API int32_t GameCameraActivateAndDisplay(uint8_t enabled, SfAddress object);
SF_API int32_t GameCameraSetModeDefault(uint8_t enabled, SfAddress object, int8_t option);
/* Original name unavailable. Address-based name retained for this internal
 * requested-mode selector; the third argument is unused in both known builds. */
SF_API int32_t GameCameraRequestModeBit(int32_t mode, uint8_t enabled, uint8_t *unused_option, uint32_t *context);
int32_t GameCameraApplyMode(uint32_t context, uint8_t enabled, uint8_t option);
SF_API int32_t GameCameraRequestJoystickMode(int32_t mode, uint8_t enabled);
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
#ifndef SF_PROTOTYPE_19981111
SF_API void JoystickSetDirectionalInputType(uint32_t index, uint32_t value);
#endif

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


SF_API int32_t CameraMoveSetVectorClamped(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch);
SF_API int32_t CameraMoveSetAngleClamped(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch);
SF_API int32_t CameraMoveSetAngleFromDirection(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch);
SF_API int32_t EGSFrameGetMatrix(SfAddress frame, SfAddress relative, uint32_t *matrix);
SF_API int32_t EGSGeometry_ReverseTransformVector(SfOffset4 *input, uint32_t *matrix, SfOffset4 *output);
SF_API int32_t EGSGeometryFIX_VectorGetAngleFromXZPlane(SfOffset4 *input, uint32_t *output);
SF_API int32_t EGSGeometry_VectorGetXZAngleFromZAxis(SfOffset4 *input, uint32_t *output);
SF_API void CameraWrapAngle(int32_t value, uint32_t *output);
SF_API void CameraUnwrapAngleNear(int32_t position, int32_t orientation, uint32_t *output);
SfOffset4 *ApplyTransposeMatrixLV(uint32_t *matrix, SfOffset4 *input, SfOffset4 *output);
SF_API int32_t EGSGeometryFIX_VectorGetAngleFromXZPlane(SfOffset4 *input,uint32_t *output);
SF_API int32_t EGSGeometry_VectorGetXZAngleFromZAxis(SfOffset4 *input,uint32_t *output);
SF_API int32_t EGSMathFIX_VectorGetXZComponent(SfOffset4 *input,int32_t *output);
int32_t ratan2(int32_t first,int32_t second);
SF_API void GameCameraRequestCut(void);
SF_API void GameCameraRequestCutToBehind(void);
SF_API void GameCameraRequestGetBehind(void);
typedef struct SfUiSprite44 { uint32_t word[11]; } SfUiSprite44;
typedef struct SfUiDescription { uint8_t sprite_id, count; } SfUiDescription;
#ifdef SF_PROTOTYPE_19981111
typedef struct SfUiMulti { uint32_t word[2]; } SfUiMulti;
#else
typedef struct SfUiMulti { uint32_t word[3]; } SfUiMulti;
#endif
extern uint8_t sf_ui_weapon_view[];
extern SfUiDescription sf_ui_descriptions[];
extern SfUiMulti sf_ui_groups[7];
extern uint32_t sf_ui_window;
uint32_t sf_ui_previous_id(uint32_t weapon);
uint32_t sf_ui_next_id(uint32_t weapon);
uint32_t *sf_ui_allocate(int32_t count);
uint32_t *sf_ui_sprite_get(uint32_t sprite);
void sf_ui_assert(uint8_t failed, const char *message, const char *filename, int32_t line);
int32_t sf_ui_multi_create(SfUiMulti *multi, int32_t count, uint32_t *sprites);
int32_t sf_ui_multi_show(uint32_t window, SfUiMulti *multi);
int32_t sf_ui_multi_set_xy(SfUiMulti *multi, int32_t x, int32_t y);
SF_API void InterfaceBuildWeaponStrip(uint32_t weapon);

typedef union SfUiDirectionSprite {
    uint32_t word[11];
    struct {
        uint32_t opaque_00;
        int16_t x, y;
        uint32_t opaque_08[8];
        uint32_t link;
    } field;
} SfUiDirectionSprite;
typedef struct SfUiDirectionView {
    int16_t x, y, width, height;
} SfUiDirectionView;
extern SfUiDirectionView sf_ui_direction_view;
extern SfUiDirectionSprite *sf_ui_direction_first;
extern SfUiDirectionSprite *sf_ui_direction_second;
uint32_t sf_ui_list_add(uint32_t list, SfUiDirectionSprite *sprite);
SF_API void iSetupDirectionSprites(int32_t mode);

SF_API int32_t EGSMath_ValueModulus(int32_t value, int32_t period, int32_t *output);
SF_API int32_t EGSMath_ValueTan(int32_t value,int32_t *output);
int32_t sf_rsin(int32_t value);
int32_t sub_800EA474(int32_t value);
int32_t sf_EGSMathFIXDiv(int32_t dividend,uint32_t divisor_word);
#ifdef SF_PS1_MATCHING
int abs(int value);
#endif
typedef struct SfTransformVector4 { int32_t x, y, z, pad; } SfTransformVector4;
/* Same layouts as PsyQ libgte VECTOR, SVECTOR and MATRIX. Matched bodies
 * used to repeat these as block-scope typedefs; a typedef emits no code. */
typedef struct SfGteVector { int32_t vx, vy, vz, pad; } SfGteVector;
typedef struct SfGteSVector { int16_t vx, vy, vz, pad; } SfGteSVector;
typedef struct SfGteMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfGteMatrix;
typedef struct SfTransformMatrix { int16_t m[3][3]; int16_t pad; uint32_t t[3]; } SfTransformMatrix;
uint32_t sf_transform_normalize(SfTransformVector4 *input, SfTransformVector4 *output);
uint32_t sf_transform_apply_matrix(const SfTransformMatrix *matrix, const SfOffset4 *point, SfOffset4 *output);
/* Replace the previous void/SfAddress contract declaration, do not duplicate it. */
SF_API uint32_t CameraTransformPointLevel(const SfOffset4 *point, uintptr_t frame_address, SfOffset4 *output);

#ifndef SF_PS1_MATCHING
_Static_assert(sizeof(SfTransformMatrix)==32 && offsetof(SfTransformMatrix,t)==20,"transform matrix view");
_Static_assert(sizeof(SfTransformVector4)==16,"transform vector view");
#endif

typedef struct SfSpriteRecord44 { uint32_t word[11]; } SfSpriteRecord44;
extern SfSpriteRecord44 sf_sprite_templates[];
extern SfSpriteRecord44 sf_sprite_temporary[];
#ifdef SF_PS1_MATCHING
extern int32_t sf_sprite_temporary_lengths[42];
#else
/* Logical capacity42; word42 is an unknown external boundary read. */
extern int32_t sf_sprite_temporary_lengths[43];
#endif
SF_API SfSpriteRecord44 *SpriteGet(uint32_t sprite);
SF_API SfSpriteRecord44 *SpriteGetTemporary(int32_t count);

typedef struct SfMultiXY { int16_t x,y; } SfMultiXY;
typedef union SfMultiRecord44 {
    uint32_t word[11];
    struct { uint32_t opaque_00; int16_t x,y; uint32_t opaque_08[8],link; } field;
} SfMultiRecord44;
typedef struct SfMultiNode32 { uint32_t data,previous,next; } SfMultiNode32;
typedef struct SfSpriteMulti {
    int16_t x,y;
#ifdef SF_PROTOTYPE_19981111
    uint32_t head;
#else
    int32_t count;
    uint32_t sprites;
#endif
} SfSpriteMulti;
#ifdef SF_PS1_MATCHING
extern SfMultiXY sf_multi_origin;
#else
extern uint8_t sf_multi_origin_storage[0x80];
#define sf_multi_origin (*(SfMultiXY *)(void *)(sf_multi_origin_storage+0x40))
#endif
uint32_t sf_multi_get_xy(SfMultiRecord44 *sprite,SfMultiXY *output);
uint32_t sf_multi_list_add(uint32_t *head,SfMultiRecord44 *sprite);
void sf_multi_zero_count_trap(void);
SF_API void SpriteCreateMulti(SfSpriteMulti *multi,int32_t count,SfMultiRecord44 *sprites);
SF_API void SpriteSetMultiXY(SfSpriteMulti *multi,int32_t x,int32_t y);
SF_API void SpriteShowMulti(uint32_t window,SfSpriteMulti *multi);
#ifdef SF_PS1_MATCHING
typedef int32_t SfMultiDelta;
typedef int32_t SfMultiCounter;
#define SF_MULTI_ACCESS(pointer) (pointer)
#define SF_MULTI_SPRITE(pointer) (pointer)
#define SF_MULTI_NODE(pointer) (pointer)
#else
typedef uint32_t SfMultiDelta;
typedef uint32_t SfMultiCounter;
#define SF_MULTI_ACCESS(pointer) ((volatile SfSpriteMulti *)(pointer))
#define SF_MULTI_SPRITE(pointer) ((volatile SfMultiRecord44 *)(pointer))
#define SF_MULTI_NODE(pointer) ((volatile SfMultiNode32 *)(pointer))
#endif

#ifndef SF_PS1_MATCHING
_Static_assert(sizeof(SfSpriteRecord44)==44,"sprite record view");
_Static_assert(sizeof(SfMultiRecord44)==44 && offsetof(SfMultiRecord44,field.link)==40,"multi packet link");
#ifdef SF_PROTOTYPE_19981111
_Static_assert(sizeof(SfSpriteMulti)==8,"prototype multi view");
#else
_Static_assert(sizeof(SfSpriteMulti)==12,"retail multi view");
#endif
#endif

typedef struct SfListAddNode32 { uint32_t value,previous,next; } SfListAddNode32;
typedef struct SfListAddState { uint32_t free_head; uint16_t count,padding; } SfListAddState;
void sf_list_add_assert(uint8_t failed,const char *message,const char *filename,int32_t line);
#ifdef SF_PS1_MATCHING
extern SfListAddState sf_list_state;
#define SF_LIST_NODE(address) ((SfListAddNode32 *)(uintptr_t)(address))
#define SF_LIST_HEAD(pointer) (pointer)
#else
/* Explicit host views preserve PS1 word layout and aliases into state/RAM0. */
extern uint8_t sf_list_native_state_storage[0x100];
void *sf_list_native_pointer(uintptr_t address);
#define sf_list_state (*(volatile SfListAddState *)(void *)(sf_list_native_state_storage+0x40))
#define SF_LIST_NODE(address) ((volatile SfListAddNode32 *)sf_list_native_pointer((uint32_t)(address)))
#define SF_LIST_HEAD(pointer) ((volatile uint32_t *)sf_list_native_pointer((uintptr_t)(pointer)))
#endif
SF_API uint32_t EGSListAdd(uint32_t *head,uint32_t data);

#ifndef SF_PS1_MATCHING
_Static_assert(sizeof(SfListAddNode32)==12 && offsetof(SfListAddNode32,next)==8,"list-add node view");
_Static_assert(sizeof(SfListAddState)==8 && offsetof(SfListAddState,count)==4,"list-add state view");
#endif

SF_API uint32_t EGSListAddToEnd(uint32_t *head,uint32_t after,uint32_t data);
SF_API void EGSListFlush(uint32_t *head);
void sf_list_remove(uint32_t *head,uint32_t node);

typedef signed long long SfVectorProduct64;
typedef signed long long SfNumericInt64;
typedef unsigned long long SfNumericUInt64;
SF_API int32_t EGSMathINT_VectorGetXZComponent(SfOffset4 *input,int32_t *output);
SF_API int32_t EGSMathFIX_VectorGetXYComponent(SfOffset4 *input,int32_t *output);
SF_API int32_t EGSMathFIX_VectorGetYZComponent(SfOffset4 *input,int32_t *output);
SF_API int32_t EGSMathFIXMul(int32_t first,int32_t second);
SF_API int32_t SquareRoot12(int32_t value);
SF_API int32_t SquareRoot0(int32_t value);
int16_t sf_numeric_square_root12_view(int32_t index);
SF_API int32_t EGSMathINT_VectorGetXYComponent(SfOffset4 *input,int32_t *output);
SF_API int32_t EGSMathINT_VectorGetYZComponent(SfOffset4 *input,int32_t *output);
#if defined(_MSC_VER)
__declspec(noreturn) void sf_numeric_arithmetic_overflow(void);
__declspec(noreturn) void sf_numeric_view_unavailable(void);
#elif defined(__GNUC__)
void sf_numeric_arithmetic_overflow(void) __attribute__((noreturn));
void sf_numeric_view_unavailable(void) __attribute__((noreturn));
#else
_Noreturn void sf_numeric_arithmetic_overflow(void);
_Noreturn void sf_numeric_view_unavailable(void);
#endif

extern uint32_t sf_bullet_texture_ids[26];
extern SfSpriteRecord44 sf_bullet_textures[];
extern SfSpriteRecord44 sf_footfx_textures[];
SF_API SfSpriteRecord44 *BulletTextureGet(uint32_t type);
SF_API SfSpriteRecord44 *SpriteFootFxTextureGet(uint32_t index);
SF_API void SpriteInitTemporary(void);
SF_API int32_t SpriteDisposeTemporary(SfSpriteRecord44 *sprite);

SF_API uint32_t EGSTextureGetSpriteXY(SfMultiRecord44 *sprite,SfMultiXY *output);
SF_API void SpriteDestroyMulti(SfSpriteMulti *multi);
SF_API void SpriteHideMulti(uint32_t window,SfSpriteMulti *multi);
void sf_texture_list_remove(uint32_t *head,uint32_t node);
void sf_texture_delete_sprite(uint32_t window,SfMultiRecord44 *sprite);
#ifdef SF_PS1_MATCHING
#define SF_TEXTURE_OUTPUT(pointer) (pointer)
#define SF_TEXTURE_SPRITE(pointer) (pointer)
#define SF_TEXTURE_MULTI(pointer) (pointer)
#define SF_TEXTURE_NODE(pointer) (pointer)
#define SF_TEXTURE_OFFSET(pointer,offset) ((uintptr_t)(pointer)+(offset))
#define SF_TEXTURE_ELEMENT(address,index) ((SfMultiRecord44 *)(uintptr_t)(address)+(index))
#define SF_TEXTURE_ORIGIN sf_multi_origin
#else
/* Host-only: existing4B origin view inside authored neighboring bytes. */
void *sf_texture_pointer(uintptr_t address);
#define SF_TEXTURE_OUTPUT(pointer) ((volatile SfMultiXY *)sf_texture_pointer((uintptr_t)(pointer)))
#define SF_TEXTURE_SPRITE(pointer) ((volatile SfMultiRecord44 *)sf_texture_pointer((uintptr_t)(pointer)))
#define SF_TEXTURE_MULTI(pointer) ((volatile SfSpriteMulti *)sf_texture_pointer((uintptr_t)(pointer)))
#define SF_TEXTURE_NODE(pointer) ((volatile SfMultiNode32 *)sf_texture_pointer((uintptr_t)(pointer)))
#define SF_TEXTURE_OFFSET(pointer,offset) ((uintptr_t)(pointer)>0xffffffffu ? (uintptr_t)(pointer)+(offset) : (uintptr_t)(uint32_t)((uint32_t)(uintptr_t)(pointer)+(offset)))
#define SF_TEXTURE_ELEMENT(address,index) ((SfMultiRecord44 *)(uintptr_t)((uint32_t)(address)+44u*(uint32_t)(index)))
#define SF_TEXTURE_ORIGIN (*(volatile SfMultiXY *)(void *)&sf_multi_origin)
#endif

#ifndef SF_PS1_MATCHING
_Static_assert(sizeof(SfMultiXY)==4,"origin view stays4B");
#endif

SF_API void EGSListRemove(uint32_t *head,uint32_t node);
#define SF_REMOVE_FREE sf_list_state.free_head
#define SF_REMOVE_COUNT sf_list_state.count

typedef struct SfPointControlPrefix {
    uint32_t node,frame;
} SfPointControlPrefix;
#ifdef SF_PS1_MATCHING
/* Existing head address only; its complete declaration/extent is unknown. */
extern uint32_t gPointSourceList[];
#define SF_POINT_CONTROL(address) ((SfPointControlPrefix *)(uintptr_t)(address))
#else
#ifdef SF_PROTOTYPE_19981111
#define SF_POINT_SOURCE_LIST_ADDRESS 0x8010FDD0u
#else
#define SF_POINT_SOURCE_LIST_ADDRESS 0x80116478u
#endif
#define gPointSourceList ((uint32_t *)sf_list_native_pointer(SF_POINT_SOURCE_LIST_ADDRESS))
#define SF_POINT_CONTROL(address) ((volatile SfPointControlPrefix *)sf_list_native_pointer((uint32_t)(address)))
#endif
SF_API uint32_t EGSDisplayPointSourceOn(uint32_t slot);
SF_API uint32_t EGSDisplayPointSourceOff(uint32_t slot);


/* Authored frame caller context; prototype names do not recover formal types. */
SF_API int32_t EGSFrameGetLocalAxes(SfAddress frame,SfAddress relative,SfVector3 *x_axis,SfVector3 *y_axis,SfVector3 *z_axis);
SF_API int32_t EGSFrameTransformVector(const SfVector3 *point,SfAddress frame,SfAddress relative,SfVector3 *output);
#ifdef SF_PS1_MATCHING
#define SF_FRAME_ROTATION(frame,relative,matrix) EGSFrameGetRotationMatrix((SfMatrix32 *)(uintptr_t)(frame),(SfMatrix32 *)(uintptr_t)(relative),(matrix))
#define SF_FRAME_R32(pointer,index) (((const uint32_t *)(pointer))[index])
#define SF_FRAME_W32(pointer,index,value) (((uint32_t *)(pointer))[index]=(uint32_t)(value))
#else
#define SF_FRAME_ROTATION(frame,relative,matrix) EGSFrameGetRotationMatrix(SF_DRAFT_PTR(SfMatrix32,(frame)),SF_DRAFT_PTR(SfMatrix32,(relative)),(matrix))
#define SF_FRAME_R32(pointer,index) sf_get_matrix_read_word((const uint8_t *)(pointer)+4u*(index))
#define SF_FRAME_W32(pointer,index,value) sf_get_matrix_write_word((uint8_t *)(pointer)+4u*(index),(value))
#endif

SF_API int32_t EGSFrameGetLocalX(SfMatrix32*,SfMatrix32*,SfVector3*);
SF_API int32_t EGSFrameGetLocalY(SfMatrix32*,SfMatrix32*,SfVector3*);
SF_API int32_t EGSFrameGetLocalZ(SfMatrix32*,SfMatrix32*,SfVector3*);
#ifdef SF_PS1_MATCHING
#define SF_AXIS_MATRIX(pointer) (pointer)
#define SF_AXIS_VECTOR(pointer) (pointer)
#else
/* Original loads and stores are sequential, including overlapping outputs. */
#define SF_AXIS_MATRIX(pointer) ((volatile SfMatrix32 *)(pointer))
#define SF_AXIS_VECTOR(pointer) ((volatile SfVector3 *)(pointer))
#endif

#ifdef SF_PS1_MATCHING
#define SF_STREAM_VOLATILE
#else
#define SF_STREAM_VOLATILE volatile
#endif
typedef struct SfStreamRequestView32 {
    uint32_t opaque00[4];
    SF_STREAM_VOLATILE uint32_t callback_10,opaque14,owner_18,status_1c;
} SfStreamRequestView32;
typedef struct SfStreamActiveView8 {
    uint32_t node;
    uint8_t terrain_pause,opaque05[3];
} SfStreamActiveView8;
#ifdef SF_PS1_MATCHING
extern uint32_t sf_stream_system_state[];
extern uint32_t sf_stream_run,sf_stream_pause;
extern uint32_t sf_stream_run_address[],sf_stream_pause_address[];
extern uint8_t sf_stream_protected_callback[],sf_stream_flushed_callback[];
extern SfStreamActiveView8 sf_stream_active;
#define SF_STREAM_HEAD(p) (p)
#define SF_STREAM_NODE(p) ((SfListAddNode32 *)(uintptr_t)(p))
#define SF_STREAM_REQ(p) ((SfStreamRequestView32 *)(uintptr_t)(p))
#define SF_STREAM_PROTECTED_CALLBACK ((uint32_t)(uintptr_t)sf_stream_protected_callback)
#define SF_STREAM_FLUSHED_CALLBACK ((uint32_t)(uintptr_t)sf_stream_flushed_callback)
#else
void *sf_stream_native_pointer(uintptr_t address);
#define SF_STREAM_HEAD(p) ((volatile uint32_t *)sf_stream_native_pointer((uintptr_t)(p)))
#define SF_STREAM_NODE(p) ((volatile SfListAddNode32 *)sf_stream_native_pointer((uintptr_t)(p)))
#define SF_STREAM_REQ(p) ((SfStreamRequestView32 *)sf_stream_native_pointer((uintptr_t)(p)))
#ifdef SF_PROTOTYPE_19981111
#define SF_STREAM_STATE_ADDRESS 0x8010f610u
#define SF_STREAM_RUN_ADDRESS 0x80110338u
#define SF_STREAM_PAUSE_ADDRESS 0x80110448u
#define SF_STREAM_ACTIVE_ADDRESS 0x8010fa0cu
#define SF_STREAM_PROTECTED_CALLBACK 0x8007efc8u
#define SF_STREAM_FLUSHED_CALLBACK 0x8007fed0u
#else
#define SF_STREAM_STATE_ADDRESS 0x80115c78u
#define SF_STREAM_RUN_ADDRESS 0x80116a08u
#define SF_STREAM_PAUSE_ADDRESS 0x80116b3cu
#define SF_STREAM_ACTIVE_ADDRESS 0x8011609cu
#define SF_STREAM_PROTECTED_CALLBACK 0x80152d58u
#define SF_STREAM_FLUSHED_CALLBACK 0x80080750u
#endif
#define sf_stream_system_state SF_STREAM_HEAD(SF_STREAM_STATE_ADDRESS)
#define sf_stream_run (*SF_STREAM_HEAD(SF_STREAM_RUN_ADDRESS))
#define sf_stream_pause (*SF_STREAM_HEAD(SF_STREAM_PAUSE_ADDRESS))
#define sf_stream_active (*(volatile SfStreamActiveView8 *)sf_stream_native_pointer(SF_STREAM_ACTIVE_ADDRESS))
#define sf_stream_run_address ((uint32_t *)sf_stream_native_pointer(SF_STREAM_RUN_ADDRESS))
#define sf_stream_pause_address ((uint32_t *)sf_stream_native_pointer(SF_STREAM_PAUSE_ADDRESS))
#endif
SF_API void FlushStreamReqList(uint32_t *head);
SF_API void FlushAllStreamRequests(void);
SF_API void FlushStreamRequests(uint32_t owner);
void sf_stream_list_remove(uint32_t *head,uint32_t node);
int32_t sf_stream_cd_control(uint32_t command,uint32_t parameter);

#ifndef SF_PS1_MATCHING
_Static_assert(sizeof(SfStreamRequestView32)==32 && offsetof(SfStreamRequestView32,owner_18)==24,"stream request view");
_Static_assert(sizeof(SfStreamActiveView8)==8 && offsetof(SfStreamActiveView8,terrain_pause)==4,"stream active view");
#endif

SF_API int32_t EGSFrameSetPositionLocal(SfFrame*,const SfVector3*);
SF_API int32_t EGSFrameMove(SfFrame*,SfAddress,const SfVector3*);
SF_API int32_t EGSFrameMoveLocal(SfFrame*,const SfVector3*);
#ifdef SF_PS1_MATCHING
#define SF_MOVE_ACCESS(type,pointer) ((type *)(pointer))
#else
#define SF_MOVE_ACCESS(type,pointer) ((volatile type *)(pointer))
#endif

/* Observed prefix of gCameraArray, including flags at offset 6 in its second
 * 244-byte camera record. The extent of the full array is unknown. */
typedef struct SfDefaultCameraPrefix {
    SfAddress frame_00;
    uint8_t opaque_04[0x98];
    uint32_t reference_animation_9c;
    uint8_t opaque_a0[0x5a];
    uint16_t second_camera_flags_fa;
} SfDefaultCameraPrefix;
extern SfDefaultCameraPrefix gCameraArray;
extern uint32_t gScrimModel;
extern uint32_t gAmbientLight;
SF_API int32_t EGSCameraGetFrame(SfAddress *frame);
SF_API void EGSDisplaySetAmbientLight(uint32_t red, uint32_t green, uint32_t blue);
SF_API void EGSAnimSetReferenceAnim(uint32_t reference_animation);
SF_API SfDefaultCameraPrefix *EGSDisplayGetDefaultCamera(void);
SF_API void EGSDisplayRegisterScrimModel(uint32_t model);
#ifndef SF_PS1_MATCHING
_Static_assert(offsetof(SfDefaultCameraPrefix,second_camera_flags_fa)==0xfa && offsetof(SfDefaultCameraPrefix,reference_animation_9c)==0x9c,"bounded camera-array prefix view");
#endif

/* Authored bounded offset views, not original game object/type names. */
typedef struct SfCollisionBoxOwner12 {
    uint32_t opaque_00[2];
    uint32_t pointer_08;
} SfCollisionBoxOwner12;
typedef struct SfCollisionBoxFlags12 {
    uint8_t opaque_00[11];
    uint8_t flags_0b;
} SfCollisionBoxFlags12;
SF_API int32_t CobjAddCollisionBoxGobj(SfCollisionBoxOwner12 *owner,uint32_t unused_1,uint32_t unused_2,uint8_t enable_bit_1,uint8_t enable_bit_2);
SF_API int32_t CobjRemoveCollisionBoxGobj(SfCollisionBoxOwner12 *owner);
#ifdef SF_PS1_MATCHING
#define SF_COBJ_FLAGS(owner) ((SfCollisionBoxFlags12 *)(uintptr_t)((owner)->pointer_08))
#else
void *sf_collision_box_pointer(uint32_t address);
#define SF_COBJ_FLAGS(owner) ((volatile SfCollisionBoxFlags12 *)sf_collision_box_pointer(((volatile SfCollisionBoxOwner12 *)(owner))->pointer_08))
_Static_assert(sizeof(SfCollisionBoxOwner12)==12 && offsetof(SfCollisionBoxOwner12,pointer_08)==8,"collision owner prefix");
_Static_assert(sizeof(SfCollisionBoxFlags12)==12 && offsetof(SfCollisionBoxFlags12,flags_0b)==11,"collision flags prefix");
#endif

typedef struct SfHogHandleView4 {uint32_t image;} SfHogHandleView4;
typedef struct SfHogHeaderView20 {
    uint32_t opaque00;
    int32_t count;
    uint32_t entries,names,payload;
} SfHogHeaderView20;
SF_API uint32_t EGSHogGetBlock(SfHogHandleView4 *handle,int32_t index,uint32_t *output);
SF_API uint32_t EGSHogGetBlockByName(SfHogHandleView4 *handle,const char *name,uint32_t *output);
int32_t sf_hog_compare(const char *name,const char *entry);
#ifdef SF_PS1_MATCHING
#define SF_HOG_HANDLE(p) (p)
#define SF_HOG_HEADER(a) ((SfHogHeaderView20 *)(uintptr_t)(a))
#define SF_HOG_WORD(a) ((uint32_t *)(uintptr_t)(a))
#define SF_HOG_BYTE(a) ((uint8_t *)(uintptr_t)(a))
#define SF_HOG_OUTPUT(p) (p)
#else
void *sf_hog_pointer(uintptr_t address);
#define SF_HOG_HANDLE(p) ((volatile SfHogHandleView4 *)sf_hog_pointer((uintptr_t)(p)))
#define SF_HOG_HEADER(a) ((volatile SfHogHeaderView20 *)sf_hog_pointer((uintptr_t)(a)))
#define SF_HOG_WORD(a) ((volatile uint32_t *)sf_hog_pointer((uintptr_t)(a)))
#define SF_HOG_BYTE(a) ((volatile uint8_t *)sf_hog_pointer((uintptr_t)(a)))
#define SF_HOG_OUTPUT(p) ((volatile uint32_t *)sf_hog_pointer((uintptr_t)(p)))
#endif

#ifndef SF_PS1_MATCHING
_Static_assert(sizeof(SfHogHandleView4)==4,"archive handle prefix");
_Static_assert(sizeof(SfHogHeaderView20)==20 && offsetof(SfHogHeaderView20,count)==4,"archive header prefix");
#endif

SF_API uint32_t SpriteInitTextureRam(uint32_t archive,uint32_t name,SfSpriteRecord44 *output);
SF_API uint32_t SpriteCreateFootFx(uint32_t archive);
SF_API uint32_t EGSTextureCreate(SfSpriteRecord44 *texture);
uint32_t sf_create_hog_block(uint32_t archive,uint32_t name,SfSpriteRecord44 *output);
void sf_create_tim_info(uint32_t *data,uint32_t *output);
#ifdef SF_PS1_MATCHING
extern uint32_t sf_footfx_first_name,sf_footfx_second_name;
#define SF_CREATE_RECORD(p) (p)
#define SF_CREATE_WORD(p) ((uint32_t *)(uintptr_t)(p))
#define SF_CREATE_BYTE(p) ((uint8_t *)(p))
#define SF_CREATE_INFO(p) (&(p)->word[3])
#define SF_CREATE_DATA_NEXT(p) ((p)+1)
#else
void *sf_create_pointer(uintptr_t address);
#define SF_CREATE_RECORD(p) ((volatile SfSpriteRecord44 *)sf_create_pointer((uintptr_t)(p)))
#define SF_CREATE_WORD(p) ((volatile uint32_t *)sf_create_pointer((uintptr_t)(p)))
#define SF_CREATE_BYTE(p) ((volatile uint8_t *)sf_create_pointer((uintptr_t)(p)))
#define SF_CREATE_INFO(p) ((uint32_t *)((uintptr_t)(p)+12u))
#define SF_CREATE_DATA_NEXT(p) ((uint32_t *)(uintptr_t)((uint32_t)(uintptr_t)(p)+4u))
#ifdef SF_PROTOTYPE_19981111
#define SF_CREATE_NAMES_ADDRESS 0x8010f864u
#else
#define SF_CREATE_NAMES_ADDRESS 0x80115ef4u
#endif
#define sf_footfx_first_name (*SF_CREATE_WORD(SF_CREATE_NAMES_ADDRESS))
#define sf_footfx_second_name (*SF_CREATE_WORD(SF_CREATE_NAMES_ADDRESS+4u))
#endif

#ifdef SF_PROTOTYPE_19981111
#define SF_PARTICLE_POINT_ADDR 0x8011d150u
#define SF_PARTICLE_DIRECTION_ADDR 0x8011d180u
#define SF_PARTICLE_KIND_ADDR 0x801100a4u
#define SF_PARTICLE_LIFE_ADDR 0x801100b8u
#define SF_PARTICLE_COLOR_ADDR 0x801100bcu
#define SF_PARTICLE_FADE_ADDR 0x801100c0u
#define SF_PARTICLE_SPREAD_ADDR 0x801100c4u
#define SF_PARTICLE_MODE_ADDR 0x801100c8u
#else
#define SF_PARTICLE_POINT_ADDR 0x8011ce48u
#define SF_PARTICLE_DIRECTION_ADDR 0x8011ce78u
#define SF_PARTICLE_KIND_ADDR 0x80116714u
#define SF_PARTICLE_LIFE_ADDR 0x801166d0u
#define SF_PARTICLE_COLOR_ADDR 0x801166d4u
#define SF_PARTICLE_FADE_ADDR 0x801166d8u
#define SF_PARTICLE_SPREAD_ADDR 0x80116724u
#define SF_PARTICLE_MODE_ADDR 0x80116728u
#endif
/* Authored global names and word views; original data symbols/types unknown. */
#ifdef SF_PS1_MATCHING
extern SfOffset4 sf_particle_emitter_point;
extern SfVector3 sf_particle_direction;
extern uint32_t sf_particle_emitter_kind;
extern uint32_t sf_particle_life_word,sf_particle_color_word,sf_particle_fade_word;
extern uint32_t sf_particle_spread_word,sf_particle_direction_mode;
#define PARTICLE_POINT(i) sf_particle_emitter_point.word[i]
#define PARTICLE_DIRECTION(i) sf_particle_direction.word[i]
#define PARTICLE_INPUT(type,pointer) ((type *)(pointer))
#define PARTICLE_SRA(value,bits) ((uint32_t)((int32_t)(value)>>(bits)))
#else
/* One authored host address backing preserves sparse original aliases. This
 * arena is compatibility storage, not an original allocation/ownership claim. */
extern uint32_t sf_particle_host_words[0x8000];
#define PARTICLE_HOST_WORD(address) (((volatile uint32_t *)sf_particle_host_words)[((address)-0x80100000u)/4u])
#define PARTICLE_POINT(i) PARTICLE_HOST_WORD(SF_PARTICLE_POINT_ADDR+4u*(i))
#define PARTICLE_DIRECTION(i) PARTICLE_HOST_WORD(SF_PARTICLE_DIRECTION_ADDR+4u*(i))
#define sf_particle_emitter_kind PARTICLE_HOST_WORD(SF_PARTICLE_KIND_ADDR)
#define sf_particle_life_word PARTICLE_HOST_WORD(SF_PARTICLE_LIFE_ADDR)
#define sf_particle_color_word PARTICLE_HOST_WORD(SF_PARTICLE_COLOR_ADDR)
#define sf_particle_fade_word PARTICLE_HOST_WORD(SF_PARTICLE_FADE_ADDR)
#define sf_particle_spread_word PARTICLE_HOST_WORD(SF_PARTICLE_SPREAD_ADDR)
#define sf_particle_direction_mode PARTICLE_HOST_WORD(SF_PARTICLE_MODE_ADDR)
#define PARTICLE_INPUT(type,pointer) ((volatile type *)(pointer))
static inline uint32_t sf_particle_sra(uint32_t word,uint32_t bits)
{
    return(word>>bits)|((0u-(word>>31))<<(32u-bits));
}
#define PARTICLE_SRA(value,bits) sf_particle_sra((uint32_t)(value),(bits))
#endif
SF_API void ParticleInitEmitterPoint(const SfOffset4 *point);
SF_API void ParticleInitLifeColorNoInfrared(uint32_t life,uint32_t color);
SF_API void ParticleInitDirection(const SfVector3 *direction,int32_t spread,uint32_t mode);
SF_API void ParticleInitNegativeDirection(const SfVector3 *direction,int32_t spread,uint32_t mode);

typedef struct SfNpcGeneratorRecord16 {uint16_t flags;uint8_t opaque02[14];} SfNpcGeneratorRecord16;
typedef struct SfNpcInitializedCounterView4 {uint16_t opaque00,count02;} SfNpcInitializedCounterView4;
SF_API uint32_t NPCInitTerrainGenerator(uint32_t index);
SF_API uint32_t NPCDisableGenerator(uint32_t index);
SF_API uint32_t NPCEnableGenerator(uint32_t index);
#ifdef SF_PS1_MATCHING
extern uint32_t generatorInfo[];
extern SfNpcInitializedCounterView4 sf_npc_initialized_view;
#define npcNumGenerators sf_npc_initialized_view.count02
extern uint32_t sf_npc_enabled_count;
#define SF_NPC_RECORD(a) ((SfNpcGeneratorRecord16 *)(uintptr_t)(a))
#else
void *sf_npc_pointer(uintptr_t address);
#define SF_NPC_RECORD(a) ((volatile SfNpcGeneratorRecord16 *)sf_npc_pointer((uintptr_t)(a)))
#ifdef SF_PROTOTYPE_19981111
#define SF_NPC_TABLE_ADDRESS 0x801103f4u
#define SF_NPC_INITIALIZED_ADDRESS 0x801102f6u
#define SF_NPC_ENABLED_ADDRESS 0x80110168u
#else
#define SF_NPC_TABLE_ADDRESS 0x80116adcu
#define SF_NPC_INITIALIZED_ADDRESS 0x801169bau
#define SF_NPC_ENABLED_ADDRESS 0x801167ccu
#endif
#define generatorInfo ((volatile uint32_t *)sf_npc_pointer(SF_NPC_TABLE_ADDRESS))
#define npcNumGenerators (*(volatile uint16_t *)sf_npc_pointer(SF_NPC_INITIALIZED_ADDRESS))
#define sf_npc_enabled_count (*(volatile uint32_t *)sf_npc_pointer(SF_NPC_ENABLED_ADDRESS))
#endif

#ifndef SF_PS1_MATCHING
_Static_assert(sizeof(SfNpcGeneratorRecord16)==16,"authored generator stride view");
_Static_assert(sizeof(SfNpcInitializedCounterView4)==4 && offsetof(SfNpcInitializedCounterView4,count02)==2,"counter subview");
#endif


SF_API uint32_t NPCCombatModeCallback(uint32_t callback_word);
SF_API uint32_t NPCSetCopDeactivateCallback(uint32_t callback_word);
SF_API uint32_t NPCSetInteractEnteredRangeCallback(uint32_t callback_word);
SF_API uint32_t NPCSetInteractExitedRangeCallback(uint32_t callback_word);
SF_API uint32_t NPCSetInteractOtherCallback(uint32_t callback_word);
SF_API uint32_t NPCInitData(void);

#ifdef SF_PS1_MATCHING
extern uint32_t sf_npc_combat_callback_word;
extern uint32_t sf_npc_cop_deactivate_callback_word;
extern uint32_t sf_npc_entered_callback_word;
extern uint32_t sf_npc_exited_callback_word;
extern uint32_t sf_npc_other_callback_word;
#else
#ifdef SF_PROTOTYPE_19981111
#define sf_npc_combat_callback_word (*(volatile uint32_t *)sf_draft_guest_ptr(0x8010f94cu))
#define sf_npc_cop_deactivate_callback_word (*(volatile uint32_t *)sf_draft_guest_ptr(0x8010f950u))
#define sf_npc_entered_callback_word (*(volatile uint32_t *)sf_draft_guest_ptr(0x8011011cu))
#define sf_npc_exited_callback_word (*(volatile uint32_t *)sf_draft_guest_ptr(0x80110120u))
#define sf_npc_other_callback_word (*(volatile uint32_t *)sf_draft_guest_ptr(0x80110124u))
#else
#define sf_npc_combat_callback_word (*(volatile uint32_t *)sf_draft_guest_ptr(0x80115fe0u))
#define sf_npc_cop_deactivate_callback_word (*(volatile uint32_t *)sf_draft_guest_ptr(0x80115fe4u))
#define sf_npc_entered_callback_word (*(volatile uint32_t *)sf_draft_guest_ptr(0x80116780u))
#define sf_npc_exited_callback_word (*(volatile uint32_t *)sf_draft_guest_ptr(0x80116784u))
#define sf_npc_other_callback_word (*(volatile uint32_t *)sf_draft_guest_ptr(0x80116788u))
#endif
#endif

#ifndef SF_PS1_MATCHING
#endif


/* Authored partial view and field labels; original declaration unknown. */
typedef struct SfMidiVolPanView4 {uint16_t volume_word,pan_word;} SfMidiVolPanView4;
SF_API void SetMIDIVolPan(uint32_t volume_word,uint32_t pan_word);
SF_API uint32_t GetVideoMode(void);
#ifdef SF_PS1_MATCHING
extern SfMidiVolPanView4 sf_midi_volume_pan_view;
extern uint32_t sf_video_mode_word[];
#else
#ifdef SF_PROTOTYPE_19981111
#define sf_midi_volume_pan_view (*(volatile SfMidiVolPanView4 *)sf_draft_guest_ptr(0x8010fd7cu))
#define sf_video_mode_word ((volatile uint32_t *)sf_draft_guest_ptr(0x80108d50u))
#else
#define sf_midi_volume_pan_view (*(volatile SfMidiVolPanView4 *)sf_draft_guest_ptr(0x8011641cu))
#define sf_video_mode_word ((volatile uint32_t *)sf_draft_guest_ptr(0x8010f3b8u))
#endif
#endif

#ifndef SF_PS1_MATCHING
SF_API void *sf_draft_guest_ptr(uint32_t address);
_Static_assert(sizeof(SfMidiVolPanView4)==4 && offsetof(SfMidiVolPanView4,pan_word)==2,"MIDI halfword subviews");
#endif

/* The prototype uses slot indices. Retail encodes a generation in the high byte. */
SF_API SfAddress SfTextLookupStringHandle(uint16_t handle);
SF_API uint32_t TextStringMakeNoise(uint16_t handle, uint8_t enabled);
SF_API uint32_t TextSetStringSpeed(uint16_t handle, uint16_t speed);
SF_API uint32_t TextStringLength(uint16_t handle, int32_t include_chain);
#ifdef SF_PS1_MATCHING
extern uint8_t sf_text_string_records[];
#define SF_TEXT_RECORD_BASE ((SfAddress)(uintptr_t)sf_text_string_records)
#define SF_TEXT_BYTE(address) (*(uint8_t *)(uintptr_t)(address))
#define SF_TEXT_HALF(address) (*(uint16_t *)(uintptr_t)(address))
#define SF_TEXT_WORD(address) (*(SfAddress *)(uintptr_t)(address))
#else
#ifdef SF_PROTOTYPE_19981111
#define SF_TEXT_RECORD_BASE 0x80120be0u
#else
#define SF_TEXT_RECORD_BASE 0x80120a98u
#endif
#define SF_TEXT_BYTE(address) (*(uint8_t *)sf_draft_guest_ptr(address))
#define SF_TEXT_HALF(address) (*(uint16_t *)sf_draft_guest_ptr(address))
#define SF_TEXT_WORD(address) (*(SfAddress *)sf_draft_guest_ptr(address))
#endif

SF_API uint32_t SetVideoMode(uint32_t value);
SF_API uint32_t EGSDeviceSetVideoType(uint32_t value);
SF_API int32_t EGSDeviceGetVideoType(void);
/* Authored word views; confirmed original text/point-source data names are
 * recorded in reconstruction_batch21.json. Full declarations, local names and
 * source ownership remain unknown. Helpers receive/return whole machine words. */
SF_API uint32_t SetNextTickAllowMsgLongText(uint32_t tick_word);
SF_API uint32_t EGSDisplayRegisterFaceCollisionAnim(uint32_t animation_word);
#ifdef SF_PROTOTYPE_19981111
#define SF_MSG_NEXT_TICK_ADDR 0x8011023cu
#define SF_FACE_COLLISION_ENABLE_ADDR 0x8010fe18u
#define SF_FACE_COLLISION_A_ADDR 0x8012fbc8u
#define SF_FACE_COLLISION_B_ADDR 0x8012fbe8u
#else
#define SF_MSG_NEXT_TICK_ADDR 0x801168c8u
#define SF_FACE_COLLISION_ENABLE_ADDR 0x801164c4u
#define SF_FACE_COLLISION_A_ADDR 0x8012fa40u
#define SF_FACE_COLLISION_B_ADDR 0x8012fa60u
#endif
#ifdef SF_PS1_MATCHING
extern uint32_t gNextTickAllowMsgLongText,gPointSourceCount;
extern uint32_t sf_face_collision_animation_a[],sf_face_collision_animation_b[];
#else
#define gNextTickAllowMsgLongText (*(volatile uint32_t *)sf_draft_guest_ptr(SF_MSG_NEXT_TICK_ADDR))
#define gPointSourceCount (*(volatile uint32_t *)sf_draft_guest_ptr(SF_FACE_COLLISION_ENABLE_ADDR))
#define sf_face_collision_animation_a ((volatile uint32_t *)sf_draft_guest_ptr(SF_FACE_COLLISION_A_ADDR))
#define sf_face_collision_animation_b ((volatile uint32_t *)sf_draft_guest_ptr(SF_FACE_COLLISION_B_ADDR))
#endif

/* Original MAP name; authored minimum4B word view, not an original declaration. */
SF_API void EGSDisplayRegisterSnifferAnim(uint32_t animation_word);
#ifdef SF_PS1_MATCHING
extern uint32_t gSnifferAnim;
#else
#ifdef SF_PROTOTYPE_19981111
#define SF_SNIFFER_ANIM_ADDR 0x8010fe78u
#else
#define SF_SNIFFER_ANIM_ADDR 0x80116524u
#endif
#define gSnifferAnim (*(volatile uint32_t *)sf_draft_guest_ptr(SF_SNIFFER_ANIM_ADDR))
#endif

/* Authored minimum views, not original SDK declarations or allocation extents. */
typedef struct SfGsMatrixWords32 {
    uint32_t words[8];
} SfGsMatrixWords32;
typedef struct SfGsCoordinate80 {
    uint32_t flags00;
    SfGsMatrixWords32 matrix04;
    uint32_t opaque36[9];
    uint32_t parent72;
    uint32_t child76;
} SfGsCoordinate80;
SF_API void GsInitCoordinate2(uint32_t parent,uint32_t output_word);
#ifdef SF_PS1_MATCHING
extern SfGsMatrixWords32 GsIDMATRIX;
#define SF_GS_COORDINATE(word) ((SfGsCoordinate80 *)(word))
#else
#ifdef SF_PROTOTYPE_19981111
#define SF_GS_IDENTITY_ADDR 0x80130208u
#else
#define SF_GS_IDENTITY_ADDR 0x80130110u
#endif
#define GsIDMATRIX (*(volatile SfGsMatrixWords32 *)sf_draft_guest_ptr(SF_GS_IDENTITY_ADDR))
#define SF_GS_COORDINATE(word) ((volatile SfGsCoordinate80 *)sf_draft_guest_ptr(word))
_Static_assert(sizeof(SfGsMatrixWords32)==32,"coordinate matrix view");
_Static_assert(sizeof(SfGsCoordinate80)==80 && offsetof(SfGsCoordinate80,matrix04)==4 &&
    offsetof(SfGsCoordinate80,parent72)==72 && offsetof(SfGsCoordinate80,child76)==76,
    "coordinate minimum view");
#endif

/* Authored halfword views; original global names/full declarations unknown. */
SF_API uint32_t EGSDeviceGraphicsGetResolution(uint16_t *width_output,uint16_t *height_output);
#ifdef SF_PS1_MATCHING
extern uint16_t sf_device_resolution_width,sf_device_resolution_height;
#else
#ifdef SF_PROTOTYPE_19981111
#define SF_RES_WIDTH_ADDR 0x80110208u
#define SF_RES_HEIGHT_ADDR 0x8011020cu
#else
#define SF_RES_WIDTH_ADDR 0x80116890u
#define SF_RES_HEIGHT_ADDR 0x80116894u
#endif
#define sf_device_resolution_width (*(volatile uint16_t *)sf_draft_guest_ptr(SF_RES_WIDTH_ADDR))
#define sf_device_resolution_height (*(volatile uint16_t *)sf_draft_guest_ptr(SF_RES_HEIGHT_ADDR))
#endif

SF_API uint32_t EGSDeviceCounterInitSystemClock(void);
SF_API int32_t EGSDeviceGraphicsGetDrawingEnvironment(uint32_t *output);
SF_API uint32_t EGSDeviceCdInit(void);
SF_API uint32_t SysSoundIsXAQueued(void);
/* Anonymous minimum4B word view, not an original declaration or queue model. */
#ifdef SF_PS1_MATCHING
extern uint32_t sf_engine_xa_queue_word;
#define SF_ENGINE_XA_QUEUE_WORD sf_engine_xa_queue_word
#else
#ifdef SF_PROTOTYPE_19981111
#define SF_ENGINE_XA_QUEUE_WORD_ADDR 0x8011EB30u
#else
#define SF_ENGINE_XA_QUEUE_WORD_ADDR 0x80128DACu
#endif
#define SF_ENGINE_XA_QUEUE_WORD (*(uint32_t *)sf_draft_guest_ptr(SF_ENGINE_XA_QUEUE_WORD_ADDR))
#endif
int32_t CdInit(void);
int32_t sf_CdControl(uint8_t command,int32_t parameter,int32_t result);
#ifdef SF_PS1_MATCHING
/* Address-only SDK label; no complete SDK data type is recovered. */
extern uint8_t GsDRAWENV[];
#define SF_DRAWENV_WORD ((uint32_t)(uintptr_t)GsDRAWENV)
#elif defined(SF_PROTOTYPE_19981111)
#define SF_DRAWENV_WORD 0x8012F1E0u
#else
#define SF_DRAWENV_WORD 0x8012F038u
#endif
void sf_native_set_vsync(uint32_t callback_word);
#ifdef SF_PS1_MATCHING
extern volatile uint32_t sf_clock_opaque_word0,sf_clock_opaque_word1;
extern volatile uint8_t sf_clock_opaque_byte8;
/* Address-only code label; this declares no callback interface. */
extern uint8_t sf_clock_service_address[];
#define SF_CLOCK_SERVICE_WORD ((uint32_t)(uintptr_t)sf_clock_service_address)
#else
#ifdef SF_PROTOTYPE_19981111
#define SF_CLOCK_ZERO_BASE 0x80110214u
#define SF_CLOCK_SERVICE_WORD 0x800D2028u
#else
#define SF_CLOCK_ZERO_BASE 0x8011689Cu
#define SF_CLOCK_SERVICE_WORD 0x800D87E0u
#endif
#define sf_clock_opaque_word0 (*(volatile uint32_t *)sf_draft_guest_ptr(SF_CLOCK_ZERO_BASE))
#define sf_clock_opaque_word1 (*(volatile uint32_t *)sf_draft_guest_ptr(SF_CLOCK_ZERO_BASE+4u))
#define sf_clock_opaque_byte8 (*(volatile uint8_t *)sf_draft_guest_ptr(SF_CLOCK_ZERO_BASE+8u))
#endif

SF_API int32_t CompMatrixLV(SfMatrix32 *left,const SfFrame *right,SfMatrix32 *output);
#ifdef SF_PS1_MATCHING
#define SF_MATRIX_ACCESS(pointer) (pointer)
#define SF_MATRIX_FRAME(address) ((const SfFrame *)(uintptr_t)(address))
#else
#define SF_MATRIX_ACCESS(pointer) ((volatile SfMatrix32 *)(pointer))
#define SF_MATRIX_FRAME(address) ((const SfFrame *)sf_draft_guest_ptr(address))
#endif


SF_API uint32_t EGSHogOpen_Common(uint32_t file,uint32_t unused_word,uint32_t *output,uint32_t buffer_word,uint32_t capacity);
SF_API uint32_t EGSHogOpenWithBuffer(const char *name,uint32_t passthrough_word,uint32_t *output,uint32_t buffer_word,uint32_t capacity);
SF_API uint32_t EGSHogOpen(const char *name,uint32_t passthrough_word,uint32_t *output);
uint32_t sf_hog_open_malloc(uint32_t bytes);
void sf_hog_open_free(uint32_t address_word);
uint32_t sf_hog_open_file_size(uint32_t file,uint32_t *size_output);
uint32_t sf_hog_open_file_read(uint32_t file,uint32_t buffer_word,uint32_t bytes,uint32_t *read_output);
uint32_t sf_hog_open_file_close(uint32_t *file);
uint32_t sf_hog_open_file_open(const char *name,uint32_t *file_output);
void sf_hog_open_assert(uint32_t first,uint32_t zero,const char *filename,uint32_t line);
#ifdef SF_PS1_MATCHING
extern const char sf_hog_open_invalid_name[];
#else
#ifdef SF_PROTOTYPE_19981111
#define sf_hog_open_invalid_name ((const char *)(uintptr_t)0x8010ff64u)
#else
#define sf_hog_open_invalid_name ((const char *)(uintptr_t)0x80116624u)
#endif
#endif

SF_API uint32_t EGSHogClose(uint32_t *output);

void sf_hog_close_free(uint32_t word);
/* Authored minimum stride views; original record types/members unknown. */
/* Replace the existing descriptive minimum-view declaration only.
 * This keeps definition_00 offset0 and total size76 unchanged. */
typedef struct SfLevelObjectRecord76 {
    uint32_t definition_00;
    SfMatrix32 matrix_04;
    uint8_t opaque24[40];
} SfLevelObjectRecord76;

typedef struct SfLevelModelRecord20 {int16_t class_00;uint8_t opaque02[18];} SfLevelModelRecord20;
SF_API uint32_t LevelGameObjectIsInvisibleClass(int16_t index);
#ifdef SF_PS1_MATCHING
extern SfLevelObjectRecord76 *gameObjectsInfo;
extern SfLevelModelRecord20 *gameObjectsModelInfo;
#define SF_LEVEL_INVISIBLE_OBJECT(index) (&gameObjectsInfo[(int32_t)(index)])
#define SF_LEVEL_INVISIBLE_MODEL(index) (&gameObjectsModelInfo[(uint32_t)(index)])
#else
#ifdef SF_PROTOTYPE_19981111
#define SF_LEVEL_OBJECT_WORD_ADDRESS 0x8010f660u
#define SF_LEVEL_MODEL_WORD_ADDRESS 0x80110490u
#else
#define SF_LEVEL_OBJECT_WORD_ADDRESS 0x80115cccu
#define SF_LEVEL_MODEL_WORD_ADDRESS 0x80116b98u
#endif
static __inline uint32_t sf_level_invisible_ram(uint32_t address)
{return address<0x200000u?(address|0x80000000u):address;}
#define SF_LEVEL_INVISIBLE_RAM(a) sf_level_invisible_ram((uint32_t)(a))
#define SF_LEVEL_INVISIBLE_POINTER(type,a) ((volatile type *)sf_draft_guest_ptr(SF_LEVEL_INVISIBLE_RAM(a)))
#define SF_LEVEL_INVISIBLE_OBJECT(index) SF_LEVEL_INVISIBLE_POINTER(SfLevelObjectRecord76,*SF_LEVEL_INVISIBLE_POINTER(uint32_t,SF_LEVEL_OBJECT_WORD_ADDRESS)+76u*(uint32_t)(int32_t)(index))
#define SF_LEVEL_INVISIBLE_MODEL(index) SF_LEVEL_INVISIBLE_POINTER(SfLevelModelRecord20,*SF_LEVEL_INVISIBLE_POINTER(uint32_t,SF_LEVEL_MODEL_WORD_ADDRESS)+20u*(uint32_t)(index))
_Static_assert(sizeof(SfLevelObjectRecord76)==76 && offsetof(SfLevelObjectRecord76,definition_00)==0,"observed object stride/word");
_Static_assert(sizeof(SfLevelModelRecord20)==20 && offsetof(SfLevelModelRecord20,class_00)==0,"observed model stride/halfword");
#endif

/* Authored ABI/context; original source declarations and field names unknown. */
#include "integer_math.h"
SF_API int32_t EGSMathINT_Solve2LinearEquationsIn2Unknowns(const int32_t *input,uint32_t *output);
SF_API int32_t EGSMathINT_ValueGetScaleForMultiplication(int32_t value,uint32_t *output);
/* Authored caller views; the different original providers remain reference-only. */
SF_API uint32_t EGSMathINT_SolveLinear3VectorEquationForParameters(const uint32_t *records,uint32_t forwarded_word);
SF_API uint32_t sf_math_linear3_provider(uint32_t *coefficients,uint32_t forwarded_word);
/* Authored fullword caller views, not original SDK or output declarations. */
SF_API uint32_t EGSMathFIX_ValueSquareRoot(uint32_t value,uint32_t *result);
SF_API uint32_t EGSMathINT_ValueSquareRoot(uint32_t value,uint32_t *result);
SF_API uint32_t sf_math_square_root12_provider(uint32_t value);
SF_API uint32_t sf_math_square_root0_provider(uint32_t value);
SF_API uint32_t EGSMath_ValueArctan(uint32_t first,uint32_t second,uint32_t *result);
SF_API uint32_t EGSMath_ValueSin(uint32_t value,uint32_t *result);
SF_API uint32_t EGSMath_ValueCos(uint32_t value,uint32_t *result);
SF_API uint32_t sf_math_arctan_provider(uint32_t first,uint32_t second);
SF_API uint32_t sf_math_sin_provider(uint32_t value);
SF_API uint32_t sf_math_cos_provider(uint32_t value);
#ifdef SF_PS1_MATCHING
#define SF_MATH_VALUE_STORE(a,v) (*(uint32_t *)(uint32_t)(a)=(uint32_t)(v))
#else
void sf_character_event_write(uint32_t address,uint32_t value,uint32_t width);
#define SF_MATH_VALUE_STORE(a,v) sf_character_event_write((a),(v),4u)
#endif
#ifdef SF_PS1_MATCHING
#define SF_LINEAR_READ(p,i) ((p)[i])
#define SF_LINEAR_WRITE(p,i,v) ((p)[i]=(v))
#else
#define SF_LINEAR_READ(p,i) ((int32_t)sf_get_matrix_read_word((const uint8_t *)(p)+4u*(i)))
#define SF_LINEAR_WRITE(p,i,v) sf_get_matrix_write_word((uint8_t *)(p)+4u*(i),(v))
#endif



/* Extend the existing SfLevelObjectRecord76 type before this block as noted
 * in INTEGRATION.md; do not declare a second gameObjectsInfo pointer type. */
SF_API int32_t LevelGetGameObjectMatrix(int32_t index,SfMatrix32 *output);
#ifdef SF_PS1_MATCHING
extern int32_t gLevelGameObjCount;
#define SF_LEVEL_MATRIX_COUNT gLevelGameObjCount
#define SF_LEVEL_MATRIX_RECORD(index) (&gameObjectsInfo[(index)])
#else
#ifdef SF_PROTOTYPE_19981111
#define SF_LEVEL_MATRIX_COUNT_ADDR 0x80110388u
#else
#define SF_LEVEL_MATRIX_COUNT_ADDR 0x80116a5cu
#endif
#define SF_LEVEL_MATRIX_COUNT (*(volatile int32_t *)sf_draft_guest_ptr(SF_LEVEL_MATRIX_COUNT_ADDR))
#define SF_LEVEL_MATRIX_RECORD(index) SF_LEVEL_INVISIBLE_POINTER(SfLevelObjectRecord76, *SF_LEVEL_INVISIBLE_POINTER(uint32_t,SF_LEVEL_OBJECT_WORD_ADDRESS)+76u*(uint32_t)(index))
_Static_assert(sizeof(SfLevelObjectRecord76)==76 && offsetof(SfLevelObjectRecord76,matrix_04)==4,"observed object matrix offset/stride");
#endif


SF_API uint32_t LevelGetModel(const char *name,uint32_t *output);
#ifdef SF_PS1_MATCHING
extern SfHogHandleView4 *gPermHogFile;
#define SF_LEVEL_PERM_HOG gPermHogFile
#else
#ifdef SF_PROTOTYPE_19981111
#define SF_LEVEL_PERM_HOG_ADDR 0x801102fcu
#else
#define SF_LEVEL_PERM_HOG_ADDR 0x801169c8u
#endif
#define SF_LEVEL_PERM_HOG ((SfHogHandleView4 *)(uintptr_t)(*(volatile uint32_t *)sf_draft_guest_ptr(SF_LEVEL_PERM_HOG_ADDR)))
#endif


SF_API uint32_t LevelGetHMDModel(const char *name,uint32_t *output);

/* Authored minimum views, not recovered original full declarations. */
SF_API uint32_t CheckCallback(void);
SF_API uint32_t CdStatus(void);
#ifdef SF_PS1_MATCHING
extern uint16_t sf_sdk_callback_state_word_view[];
extern uint8_t CD_status[];
#define SF_SDK_CALLBACK_HALF sf_sdk_callback_state_word_view[1]
#define SF_SDK_CD_STATUS CD_status[0]
#else
#ifdef SF_PROTOTYPE_19981111
#define SF_SDK_CALLBACK_HALF_ADDR 0x80107c4au
#define SF_SDK_CD_STATUS_ADDR 0x8010e664u
#else
#define SF_SDK_CALLBACK_HALF_ADDR 0x8010e2b2u
#define SF_SDK_CD_STATUS_ADDR 0x80114cccu
#endif
#define SF_SDK_CALLBACK_HALF (*(volatile uint16_t *)sf_draft_guest_ptr(SF_SDK_CALLBACK_HALF_ADDR))
#define SF_SDK_CD_STATUS (*(volatile uint8_t *)sf_draft_guest_ptr(SF_SDK_CD_STATUS_ADDR))
#endif

/* Opaque guest callback word; no native function-pointer conversion. */
SF_API uint32_t CdSyncCallback(uint32_t callback_word);
#ifdef SF_PS1_MATCHING
extern uint32_t CD_cbsync[];
#define SF_SDK_CD_SYNC CD_cbsync[0]
#else
#ifdef SF_PROTOTYPE_19981111
#define SF_SDK_CD_SYNC_ADDR 0x8010e658u
#else
#define SF_SDK_CD_SYNC_ADDR 0x80114cc0u
#endif
#define SF_SDK_CD_SYNC (*(volatile uint32_t *)sf_draft_guest_ptr(SF_SDK_CD_SYNC_ADDR))
#endif


/* Include the standalone stdint-only arithmetic context from recovered.h.
 * Host selected_bridge also includes recovered.h, retaining its guest macro.
 * Production guest includes this small header directly, never recovered.h. */
#include "sf/vector_reduce_ops.h"
SF_API int32_t EGSMath_VectorFIXtoINT(const SfVector3 *input,SfVector3 *output);
SF_API int32_t EGSMath_VectorHalf(const SfVector3 *input,SfVector3 *output);
#ifdef SF_PS1_MATCHING
#define SF_REDUCE_READ(p,i) ((p)->word[i])
#define SF_REDUCE_WRITE(p,i,v) ((p)->word[i]=(v))
#else
#define SF_REDUCE_READ(p,i) sf_get_matrix_read_word((const uint8_t *)(p)+4u*(i))
#define SF_REDUCE_WRITE(p,i,v) sf_get_matrix_write_word((uint8_t *)(p)+4u*(i),(v))
#endif


/* Existing upstream algorithms; address-word ABI and scoped RAM views. */
SF_API uint32_t sf_EGSDisplayAddMovie(uint32_t display);
/* Authored address-word API; original object declarations remain unknown. */
SF_API int32_t NPCPathDeltaToAction(uint32_t unused, uint32_t context,
                                  uint32_t point, uint32_t output);
SF_API int32_t sf_NPCPathDeltaToAction(uint32_t unused, uint32_t context,
                                     uint32_t point, uint32_t output);
/* Opaque original GTE provider boundary; no normalization implementation credit. */
SF_API int32_t GTEMath_VectorNormal(uint32_t vector, uint32_t output);

#include "sf/game_control_callers.h"
#include "sf/damage_controls.h"

SF_API void CASGetCurrentAnim(int32_t index, int32_t *animation, uint32_t *frame);
SF_API uint32_t PlayerRightFootCASAnimCB(int16_t first, uint32_t second, uint32_t third);
SF_API uint32_t PlayerLeftFootCASAnimCB(int16_t first, uint32_t second, uint32_t third);
SF_API uint32_t PlayerJumpCASAnimCB(int16_t index, uint32_t first, uint32_t second, uint32_t third);
SF_API uint32_t DamageDestroyImmediately(int32_t reason, int32_t index);
#ifdef SF_PS1_MATCHING
#define SF_CAS_OBJECT_STATE(index) (*(uint32_t *)((uint8_t *)&gameObjectsInfo[(index)] + 0x34u))
#else
#define SF_CAS_OBJECT_STATE(index) (*(volatile uint32_t *)((volatile uint8_t *)SF_LEVEL_MATRIX_RECORD(index) + 0x34u))
#endif

/* Authored minimum display-word view, not the original object's full layout. */
typedef struct SfGsCameraDisplayHead {
    SfAddress display;
} SfGsCameraDisplayHead;
extern SfGsCameraDisplayHead gSniperCam;
extern uint32_t gSniperMode;
int32_t EGSDisplayAddAnim(uint32_t display, uint32_t animation);
SF_API int32_t GSAddAnim(uint32_t animation);
SF_API uint32_t SniperToggleMode(void);
SF_API uint32_t iElectronicStopShockSnd(uint32_t channel);
SF_API uint32_t InterfaceRadarTurnOff(void);
SF_API uint32_t InterfaceRadarTurnOn(void);
#include "sf/upstream_named_native_api.h"
#ifdef SF_PS1_MATCHING
#include "sf/upstream_reuse_context.h"
#endif
#include "sf/path_point.h"
#include "sf/sprite_super_xy.h"
#include "sf/collision_face_y.h"
#include "sf/main_a_inline.h"

#include "sf/main_b.h"
#include "sf/sort_gs.h"

/* A guest-memory view of one named object. PS1 builds bind the symbol, so each
 * release links its own address; the host maps the US address. */
#ifdef SF_PS1_MATCHING
#define SF_GUEST_VIEW(type,address,symbol) ((type *)&(symbol))
#else
#define SF_GUEST_VIEW(type,address,symbol) SF_DRAFT_PTR(type,address)
#ifdef __GNUC__
/* MovieSetLoopFlag declares this name itself, and only the PS1 view uses it. */
#define SfMovieLoopFlag SfMovieLoopFlag __attribute__((unused))
#endif
#endif
#endif
