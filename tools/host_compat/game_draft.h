#ifndef SF_TEST_GAME_DRAFT_H
#define SF_TEST_GAME_DRAFT_H
#include "frame_matrix_dependencies.h"
#include "hog_sdk_dependencies.h"
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include "sf/game_control_callers.h"
#include "../../src/xport/symbol_addresses.h"
#include "../../src/xport/recovered_addresses.h"
typedef uint8_t uint8;
typedef uint16_t uint16;
typedef uint32_t uint32;
typedef int32_t sint32;
typedef int8_t sint8;
#define SF_DRAFT_PTR(type, address) ((type *)sf_draft_guest_ptr((uint32)(address)))
#define SF_DRAFT_GP 0x80115C68u
#define r_u32(address) (*SF_DRAFT_PTR(uint32, (address)))
#define FUNCTION_MARKER(address, binary) ((void)0)
#if defined(_WIN32)
#define SF_TEST_EXPORT __declspec(dllexport)
#else
#define SF_TEST_EXPORT
#endif
SF_TEST_EXPORT void sf_CASGetCurrentAnim(sint32 index, uint32 animation, uint32 frame);
SF_TEST_EXPORT sint32 sf_PlayerRightFootCASAnimCB(int16_t first, sint32 second, sint32 third);
SF_TEST_EXPORT sint32 sf_PlayerLeftFootCASAnimCB(int16_t first, sint32 second, sint32 third);
SF_TEST_EXPORT uint32 sf_PlayerJumpCASAnimCB(int16_t index, uint32 first, uint32 second, uint32 third);
SF_TEST_EXPORT uint32 sf_DamageDestroyImmediately(sint32 reason, sint32 index);
SF_TEST_EXPORT sint32 sf_GSAddAnim(uint32 animation);
SF_TEST_EXPORT uint32 sf_SniperToggleMode(void);
SF_TEST_EXPORT uint32 sf_iElectronicStopShockSnd(uint32 channel);
SF_TEST_EXPORT uint32 sf_InterfaceRadarTurnOff(void);
SF_TEST_EXPORT uint32 sf_InterfaceRadarTurnOn(void);
SF_TEST_EXPORT sint32 sf_CameraGetDisplay(uint32 camera, uint32 output);
SF_TEST_EXPORT sint32 sf_CameraSetDisplayRegion(uint32 camera, uint32 region);
SF_TEST_EXPORT sint32 sf_CameraSetDisplayPriority(uint32 camera, uint32 priority);
SF_TEST_EXPORT void sf_CameraSetLeadFrameOffset(uint32 camera, uint32 offset);
SF_TEST_EXPORT void sf_CameraSetWatchFrameOffset(uint32 camera, uint32 offset);
SF_TEST_EXPORT sint32 sf_CameraSetParent(sint32 camera, sint32 parent);
SF_TEST_EXPORT sint32 sf_EGSTextureSetSpriteDimensions(uint32 sprite, uint32 width, uint32 height);
SF_TEST_EXPORT sint32 sf_EGSTextureSetSpriteTransparency(uint32 sprite, sint32 mode);
SF_TEST_EXPORT uint32 sf_EGSAnimGetFrame(uint32 animation, uint32 output);
SF_TEST_EXPORT uint32 sf_EGSAnimGetBox(uint32 animation, uint32 reserved, uint32 output);
SF_TEST_EXPORT uint32 sf_EGSAnimSetBox(uint32 animation, uint32 reserved, uint32 input);
SF_TEST_EXPORT sint32 sf_EGSFrameLinkParent(sint32 frame, sint32 parent);
SF_TEST_EXPORT sint32 sf_recovered_callbacks(uint32 target, uint32 argc, const uint32 *args, uint32 *result);
SF_TEST_EXPORT sint32 sf_EGSCameraGetFrame(uint32 frame);
SF_TEST_EXPORT void sf_EGSDisplaySetAmbientLight(uint32 red, uint32 green, uint32 blue);
SF_TEST_EXPORT uint32 sf_SysSoundIsXAQueued(void);
SF_TEST_EXPORT uint32 sf_EGSMathINT_SolveLinear3VectorEquationForParameters(uint32 input, uint32 forwarded_word);
SF_TEST_EXPORT uint32 sf_math_linear3_provider(uint32 *coefficients, uint32 forwarded_word);
SF_TEST_EXPORT uint32 sf_EGSMathFIX_ValueSquareRoot(uint32 value, uint32 result);
SF_TEST_EXPORT uint32 sf_EGSMathINT_ValueSquareRoot(uint32 value, uint32 result);
SF_TEST_EXPORT uint32 sf_math_square_root12_provider(uint32 value);
SF_TEST_EXPORT uint32 sf_math_square_root0_provider(uint32 value);
SF_TEST_EXPORT uint32 sf_EGSMath_ValueArctan(uint32 first,uint32 second,uint32 result);
SF_TEST_EXPORT uint32 sf_EGSMath_ValueSin(uint32 value,uint32 result);
SF_TEST_EXPORT uint32 sf_EGSMath_ValueCos(uint32 value,uint32 result);
SF_TEST_EXPORT uint32 sf_math_arctan_provider(uint32 first,uint32 second);
SF_TEST_EXPORT uint32 sf_math_sin_provider(uint32 value);
SF_TEST_EXPORT uint32 sf_math_cos_provider(uint32 value);
uint32 sf_character_event_read(uint32 address, uint32 width);
void sf_character_event_write(uint32 address, uint32 value, uint32 width);
SF_TEST_EXPORT sint32 sf_TextComputeChecksum(uint32 text);
SF_TEST_EXPORT sint32 sf_PickupSetDataIDs(uint32 packed_id, uint32 category_id, uint32 item_id);
SF_TEST_EXPORT sint32 sf_PhysicsGobjBasicInit(sint32 object, sint32 parameter, sint8 mode);
SF_TEST_EXPORT void sf_TargetClear(uint32 owner);
SF_TEST_EXPORT void sf_GameCameraShakeModifyMagnitude(uint32 shake, uint32 magnitude);
SF_TEST_EXPORT sint32 sf_CameraDisplay(uint32 camera, uint32 enabled);
SF_TEST_EXPORT uint32 sf_EGSListCount(uint32 node);
SF_TEST_EXPORT sint32 sf_EGSListFind(uint32 head, uint32 wanted_node, sint32 value);
SF_TEST_EXPORT void sf_EGSMiscMemset(uint32 destination, uint32 reserved, uint32 byte_count);
SF_TEST_EXPORT sint32 sf_EGSFileGetFileSize(uint32 file, uint32 size);
SF_TEST_EXPORT sint32 sf_EGSFileGetBufferSize(sint32 file, uint32 size);
SF_TEST_EXPORT sint32 sf_EGSHogGetBlockCount(uint32 hog);
SF_TEST_EXPORT sint32 sf_EGSMath_VectorNegate(uint32 source, uint32 output);
SF_TEST_EXPORT uint32 sf_CameraActivateAndDisplay(uint32 camera, uint8 enabled);
SF_TEST_EXPORT sint32 sf_CameraActivate(sint32 camera, uint8 enabled);
SF_TEST_EXPORT void sf_test_configure_activation(uint32 result, uint32 replace_display, uint32 display);
SF_TEST_EXPORT uint32 sf_test_activation_calls(void);
SF_TEST_EXPORT uint32 sf_test_activation_camera(void);
SF_TEST_EXPORT uint32 sf_test_activation_mode(void);
SF_TEST_EXPORT sint32 sf_GameCameraDisplay(sint8 enabled);
SF_TEST_EXPORT void sf_test_set_camera(uint32 camera);
SF_TEST_EXPORT uint32 sf_test_get_camera(void);
SF_TEST_EXPORT uintptr_t sf_test_camera_control_address(void);
SF_TEST_EXPORT uintptr_t sf_test_camera_list_address(void);
SF_TEST_EXPORT void sf_test_configure_default_mode(uint32 replace, uint32 camera, sint32 mode);
SF_TEST_EXPORT uint32 sf_test_default_mode_calls(void);
SF_TEST_EXPORT uint32 sf_test_default_mode_argument(uint32 index);
SF_TEST_EXPORT sint32 sf_GameCameraActivate(uint8 enabled, sint32 object);
SF_TEST_EXPORT sint32 sf_GameCameraActivateAndDisplay(sint8 enabled, sint32 object);
SF_TEST_EXPORT sint32 sf_GameCameraSetModeDefault(uint8 enabled, sint32 object, sint8 option);
SF_TEST_EXPORT sint32 sf_sub_8001C780(sint32 mode, sint8 enabled, sint32 unused_option, uint32 context);
SF_TEST_EXPORT void *sf_draft_guest_ptr(uint32 address);
sint32 sf_sub_8001B584(sint32 context, sint32 enabled, sint8 option);
SF_TEST_EXPORT sint32 sf_sub_8001C838(sint32 mode, sint8 enabled);
SF_TEST_EXPORT sint32 sf_GameSysJoystickSetMode(sint32 mode);
SF_TEST_EXPORT sint32 sf_GameSysJoystickGetMode(void);
SF_TEST_EXPORT sint32 sf_PathSetPositionToPoint(sint32 actor, sint32 point);
SF_TEST_EXPORT sint32 sf_SpriteSuperSetXY(uint32 sprites, sint32 count, sint32 x, int16_t y);
SF_TEST_EXPORT sint32 sf_CollisionNegateYValues(uint32 source, uint32 mode);
SF_TEST_EXPORT sint32 sf_InterfaceCountdownPause(uint32 paused_);
SF_TEST_EXPORT sint32 sf_NPCGetCamera(uint32 id_);
SF_TEST_EXPORT sint32 sf_CobjHandleHotBoxXZ(uint32 cobj_, uint32 unused_, uint32 out_);
SF_TEST_EXPORT sint32 sf_ParticleHitWallChopper(uint32 first_, uint32 second_);
SF_TEST_EXPORT sint32 sf_CollisionInit(void);
SF_TEST_EXPORT sint32 sf_SysSoundSetMasterVolume(uint32 index_, uint32 volume_);
SF_TEST_EXPORT sint32 sf_MovementGobjRotationInfoUpdate(uint32 gobj_view_, uint32 position_);
SF_TEST_EXPORT sint32 sf_MovementGobjTranslationInfoUpdate(uint32 gobj_view_, uint32 position_);
SF_TEST_EXPORT sint32 sf_MovementGobjRotationInfoUpdateCurrent(uint32 gobj_view_);
SF_TEST_EXPORT sint32 sf_MovementGobjTranslationInfoUpdateCurrent(uint32 gobj_view_);
SF_TEST_EXPORT sint32 sf_MovementGobjRotationInfoReset(uint32 gobj_view_, uint32 passthrough_);
SF_TEST_EXPORT sint32 sf_MovementGobjTranslationInfoReset(uint32 gobj_view_, uint32 passthrough_);
SF_TEST_EXPORT sint32 sf_TextRemoveWindow(uint32 index_);
SF_TEST_EXPORT sint32 sf_LevelRemoveContactMeiXingMsgForRadio(void);
SF_TEST_EXPORT sint32 sf_CollisionDetectorRemoveFromList(uint32 node_view_, uint32 head_view_);
SF_TEST_EXPORT sint32 sf_WeaponGetDeathAction(uint32 weapon_);
SF_TEST_EXPORT sint32 sf_SysSoundGetMasterVolume(uint32 index_);
SF_TEST_EXPORT sint32 sf_ParticleInitAngle(uint32 x_, uint32 y_, uint32 z_);
SF_TEST_EXPORT sint32 sf_JoystickDeactivate(void);
SF_TEST_EXPORT sint32 sf_CollisionClearFakeFaces(void);
SF_TEST_EXPORT sint32 sf_JoystickSetFlightControls(uint32 value_);
SF_TEST_EXPORT sint32 sf_SfObjectSetCallback8002D57C(uint32 callback_);
SF_TEST_EXPORT sint32 sf_SfObjectSetCallback8002D56C(uint32 callback_);
SF_TEST_EXPORT sint32 sf_DamageSetDamagedCallback(uint32 callback_);
SF_TEST_EXPORT sint32 sf_WeaponSetTaserHitNpcCallback(uint32 callback_);
SF_TEST_EXPORT sint32 sf_WeaponSetWeaponFiredCallback(uint32 callback_);
SF_TEST_EXPORT sint32 sf_InterfaceSetAddLevelSpecificNPCCallback(uint32 callback_);
SF_TEST_EXPORT sint32 sf_GameCameraSetAction(uint32 action_);
SF_TEST_EXPORT sint32 sf_MovementGobjUpdateVelocity(sint32 a1, sint8 a2, uint8 a3);
SF_TEST_EXPORT sint32 sf_SfSelectLinkedEntry(uint32 actor_view_, uint32 mode_);
SF_TEST_EXPORT sint32 sf_SfListPrependUnique(uint32 node_view_, uint32 head_view_);
SF_TEST_EXPORT sint32 sf_iSndExciteShootCB(void);
SF_TEST_EXPORT sint32 sf_NPCDebugGetNoDamageFlag(void);
SF_TEST_EXPORT sint32 sf_SYSMovementInit(void);
SF_TEST_EXPORT sint32 sf_ObjectSetSpecialAmbientCallback(uint32 callback_);
SF_TEST_EXPORT sint32 sf_ObjectSetSpecialObjectCallback(uint32 callback_);
SF_TEST_EXPORT sint32 sf_ObjectSetQuipObjectCallback(uint32 callback_);
SF_TEST_EXPORT sint32 sf_ObjectSetMovieDoneCallback(uint32 callback_);
SF_TEST_EXPORT sint32 sf_LevelSetObjectiveInstructionsCallback(uint32 callback_);
SF_TEST_EXPORT sint32 sf_LevelSetEOLCallback(uint32 callback_);
SF_TEST_EXPORT sint32 sf_SYSCameraInit(void);
SF_TEST_EXPORT sint32 sf_SYSGameInit(void);
sint32 sub_800229F0(sint32 actor, sint32 point, uint32 output);
#ifndef SF_PROTOTYPE_19981111
SF_TEST_EXPORT void sf_JoystickSetDirectionalInputType(uint32 index, uint32 value);
#endif
SF_TEST_EXPORT sint32 sf_GameCameraGetMode(void);
SF_TEST_EXPORT sint32 sf_GameCameraGetAction(void);
SF_TEST_EXPORT uintptr_t sf_test_joystick_control_address(void);
SF_TEST_EXPORT void sf_test_set_joystick_table(uint32 address);
SF_TEST_EXPORT uint32 sf_test_joystick_record_stride(void);
SF_TEST_EXPORT uint32 sf_test_joystick_state_offset(void);
SF_TEST_EXPORT void sf_test_configure_mode_dependencies(uint32 mutation_flags, uint32 camera, sint32 mode, uint32 apply_result, uint32 finish_result);
SF_TEST_EXPORT uint32 sf_test_mode_event_count(void);
SF_TEST_EXPORT uint32 sf_test_mode_event_field(uint32 index, uint32 field);
SF_TEST_EXPORT sint32 sf_CameraAccessMoveInfo(sint32 camera, sint32 command, sint32 index, sint32 operation);
SF_TEST_EXPORT sint32 sf_sub_80018A70(sint32 command, uint32 channel, sint32 operation, uint32 scratch);
SF_TEST_EXPORT sint32 sf_sub_80018BCC(sint32 command, uint32 value, uint32 auxiliary, uint32 word, uint32 scratch);
SF_TEST_EXPORT sint32 sf_sub_80018C0C(sint32 command, uint32 value, uint32 auxiliary, uint32 word, uint32 scratch);
SF_TEST_EXPORT sint32 sf_sub_80018CFC(uint32 value, sint32 auxiliary, uint32 word, uint32 scratch);
SF_TEST_EXPORT sint32 sf_sub_80018D68(uint32 value, uint32 auxiliary, uint32 word, sint32 scratch);
SF_TEST_EXPORT sint32 sf_sub_80018C6C(sint32 command, sint32 channel, sint32 scratch);
SF_TEST_EXPORT void sf_test_configure_move_callees(uint32 read_result, uint32 write_result, uint32 other_result, uint32 mutation_seed, uint32 mutate);
SF_TEST_EXPORT uint32 sf_test_move_event_count(void);
SF_TEST_EXPORT uint32 sf_test_move_event_arg(uint32 index, uint32 field);
SF_TEST_EXPORT sint32 sf_sub_80018E78(uint32 channel, uint32 scratch);
SF_TEST_EXPORT sint32 sf_sub_80018EF4(uint32 channel, uint32 scratch);
SF_TEST_EXPORT sint32 sf_sub_80018F3C(uint32 channel, uint32 scratch);
SF_TEST_EXPORT sint32 sf_sub_80018FB8(uint32 channel, uint32 scratch);
SF_TEST_EXPORT sint32 sf_sub_80019550(uint32 channel, uint32 scratch);
SF_TEST_EXPORT sint32 sf_sub_80019580(uint32 channel, uint32 scratch);
SF_TEST_EXPORT sint32 sf_sub_800195D8(uint32 channel, uint32 scratch);
SF_TEST_EXPORT sint32 sf_sub_800196E4(uint32 channel, uint32 scratch);
SF_TEST_EXPORT void sf_test_orientation_configure(uint32 result);
SF_TEST_EXPORT uint32 sf_test_orientation_count(void);
SF_TEST_EXPORT uint32 sf_test_orientation_event(uint32 index, uint32 field);
SF_TEST_EXPORT void sf_CameraSetLeadFrame(uint32 camera, uint32 frame, uint32 offset);
SF_TEST_EXPORT void sf_CameraSetWatchFrame(uint32 camera, uint32 frame, uint32 offset);
SF_TEST_EXPORT void sf_sub_80019D60(uint32 camera);
SF_TEST_EXPORT void sf_sub_80019DBC(uint32 camera);
SF_TEST_EXPORT void sf_test_frame_configure(uint32 camera,uint32 frame_offset,uint32 after_transform,uint32 after_copy,uint32 seed,uint32 mutation_flags);
SF_TEST_EXPORT uint32 sf_test_frame_event_count(void);
SF_TEST_EXPORT uintptr_t sf_test_frame_event(uint32 index,uint32 field);
SF_TEST_EXPORT sint32 sf_sub_80019A3C(uint32 state, uint32 input, uint32 vector);
SF_TEST_EXPORT sint32 sf_EGSMath_VectorINTtoFIX(uint32 input, uint32 output);
SF_TEST_EXPORT sint32 sf_EGSFrameGetPosition(uint32 frame,uint32 relative,uint32 position);
SF_TEST_EXPORT sint32 sf_EGSFrameSetPosition(uint32 frame,uint32 relative,uint32 position);
SF_TEST_EXPORT sint32 sf_EGSFrameGetOrientation(uint32 frame,uint32 relative,uint32 orientation);
SF_TEST_EXPORT sint32 sf_EGSFrameGetRotationMatrix(uint32 frame,uint32 relative,uint32 output);
SF_TEST_EXPORT sint32 sf_EGSFrameTransformPoint(sint32 input,uint32 from,uint32 to,uint32 output);
SF_TEST_EXPORT sint32 sf_EGSMath_MatrixInvert(uint32 input,uint32 output);
SF_TEST_EXPORT uint32 sf_ApplyMatrixLV(uint32 matrix,uint32 input,uint32 output);
SF_TEST_EXPORT sint32 sf_TransposeMatrix(uint32 input,sint32 output);
SF_TEST_EXPORT uint32 sf_MulMatrix0(uint32 left,uint32 right,uint32 output);
/* Host-only declarations after the SDK types/profiles have been integrated. */
SF_TEST_EXPORT void sf_test_sdk_set_position_configure(const uint32_t *values);
SF_TEST_EXPORT uint32_t sf_test_sdk_set_position_count(void);
SF_TEST_EXPORT uintptr_t sf_test_sdk_set_position_event(uint32_t field);
SF_TEST_EXPORT void sf_test_sdk_get_position_configure(uint32_t frame,uint32_t relative,uint32_t output,uint32_t seed,uint32_t mutations,uint32_t inverse_return,uint32_t apply_return);
SF_TEST_EXPORT uint32_t sf_test_sdk_get_position_count(void);
SF_TEST_EXPORT uintptr_t sf_test_sdk_get_position_event(uint32_t index,uint32_t field);
SF_TEST_EXPORT uintptr_t sf_test_sdk_rotation_identity_address(void);
SF_TEST_EXPORT void sf_test_sdk_rotation_configure(void *frame,void *relative,void *output,uint32_t seed,uint32_t mutations,uint32_t transpose_return,uint32_t multiply_return);
SF_TEST_EXPORT uint32_t sf_test_sdk_rotation_count(void);
SF_TEST_EXPORT uintptr_t sf_test_sdk_rotation_event(uint32_t index,uint32_t field);
SF_TEST_EXPORT uintptr_t sf_test_sdk_window_buffer_address(void);

/* Host pointer registration reads address bits, not the pointed-to object.
 * This prevents a false GCC diagnostic for deliberately uninitialized SDK
 * output scratch while retaining its unspecified padding. Runtime unchanged. */
SF_TEST_EXPORT sint32 sf_sub_8001902C(uint32 channel, sint32 scratch);
SF_TEST_EXPORT sint32 sf_sub_800191F0(uint32 channel, sint32 scratch);
SF_TEST_EXPORT sint32 sf_sub_800193EC(uint32 channel, uint32 scratch);
SF_TEST_EXPORT sint32 sf_EGSFrameGetMatrix(uint32 frame, uint32 relative, sint32 matrix);
SF_TEST_EXPORT sint32 sf_EGSGeometry_ReverseTransformVector(sint32 input, sint32 matrix, uint32 output);
SF_TEST_EXPORT sint32 sf_EGSGeometryFIX_VectorGetAngleFromXZPlane(uint32 input, uint32 output);
SF_TEST_EXPORT sint32 sf_EGSGeometry_VectorGetXZAngleFromZAxis(uint32 input, uint32 output);
SF_TEST_EXPORT void sf_sub_80019630(sint32 value, uint32 output);
SF_TEST_EXPORT void sf_sub_800196AC(sint32 position, sint32 orientation, uint32 output);
SF_TEST_EXPORT uint32 sf_ApplyTransposeMatrixLV(uint32 matrix, uint32 input, uint32 output);
SF_TEST_EXPORT sint32 sf_EGSMathFIX_VectorGetXZComponent(uint32 input,uint32 output);
SF_TEST_EXPORT sint32 sf_ratan2(sint32 first,sint32 second);
SF_TEST_EXPORT void sf_GameCameraRequestCut(void);
SF_TEST_EXPORT void sf_GameCameraRequestCutToBehind(void);
SF_TEST_EXPORT void sf_GameCameraRequestGetBehind(void);
#if defined(__GNUC__) && __GNUC__ >= 10
SF_TEST_EXPORT uint32 sf_draft_guest_address(const void *pointer) __attribute__((access(none,1)));
#else
SF_TEST_EXPORT uint32 sf_draft_guest_address(const void *pointer);
#endif
SF_TEST_EXPORT sint32 sf_sub_80040328(uint32 weapon);
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
typedef uint32 (*SfActorCallHook)(uint32, uint32, const uint32 *);
SF_TEST_EXPORT void sf_test_actor_set_hook(SfActorCallHook hook);
typedef uintptr_t (*SfInterfaceTestHook)(uint32, uintptr_t, uintptr_t, uintptr_t, uintptr_t);
SF_TEST_EXPORT void sf_test_interface_set_hook(SfInterfaceTestHook hook);
SF_TEST_EXPORT uintptr_t sf_test_interface_global(uint32 index);
SF_TEST_EXPORT uint32 sf_test_interface_errors(void);

/* Add sint16 only if the host header still lacks it. Production already has it. */
typedef int16_t sint16;
SF_TEST_EXPORT sint32 sf_iSetupDirectionSprites(sint32 mode);
SF_TEST_EXPORT uintptr_t sf_test_direction_global(uint32 index);
/* Retain the previous bundle's sf_test_interface_* hook/export declarations. */

SF_TEST_EXPORT sint32 sf_EGSMath_ValueModulus(sint32 value,sint32 period,uint32 output);
SF_TEST_EXPORT sint32 sf_EGSMath_ValueTan(sint32 value,uint32 output);
SF_TEST_EXPORT sint32 sf_sub_80019B94(sint32 point, sint32 frame, uint32 output);
uint32 sf_transform_normalize_guest(uint32 input, uint32 output);
uint32 sf_transform_apply_matrix_guest(uint32 matrix, uint32 point, uint32 output);
typedef uint32_t (*SfTransformHook)(uint32_t kind, uintptr_t a, uintptr_t b, uintptr_t c);
SF_TEST_EXPORT void sf_test_transform_set_hook(SfTransformHook hook);
SF_TEST_EXPORT uint32_t sf_test_transform_errors(void);
SF_TEST_EXPORT uintptr_t sf_test_transform_window_buffer(void);

SF_TEST_EXPORT uint32 sf_SpriteGet(uint32 sprite);
SF_TEST_EXPORT uint32 sf_SpriteGetTemporary(sint32 count);
SF_TEST_EXPORT uintptr_t sf_test_sprite_global(uint32 index);

SF_TEST_EXPORT void sf_SpriteCreateMulti(uint32 multi,sint32 count,uint32 sprites);
SF_TEST_EXPORT void sf_SpriteSetMultiXY(uint32 multi,sint32 x,sint32 y);
SF_TEST_EXPORT void sf_SpriteShowMulti(uint32 window,uint32 multi);
uint32 sf_multi_get_xy_guest(uint32 sprite,uint32 output);
uint32 sf_multi_list_add_guest(uint32 head,uint32 sprite);
void sf_multi_arithmetic_trap_guest(uint32 owner,uint32 site);
typedef uint32_t (*SfMultiHook)(uint32_t kind,uintptr_t a,uintptr_t b);
SF_TEST_EXPORT void sf_test_multi_set_hook(SfMultiHook hook);
SF_TEST_EXPORT uint32_t sf_test_multi_errors(void);
SF_TEST_EXPORT uintptr_t sf_test_multi_origin_address(void);

SF_TEST_EXPORT uint32 sf_EGSListAdd(uint32 head,uint32 data);
void sf_list_add_assert_guest(uint32 failed,uint32 message,uint32 filename,sint32 line);

typedef void (*SfListAssertHook)(uint32_t,uintptr_t,uintptr_t,int32_t);
SF_TEST_EXPORT uintptr_t sf_test_list_state_address(void);
SF_TEST_EXPORT uint32_t sf_test_list_assert_errors(void);
SF_TEST_EXPORT void sf_test_list_set_assert_hook(SfListAssertHook hook);

SF_TEST_EXPORT uint32 sf_EGSListAddToEnd(uint32 head,uint32 after,uint32 data);
SF_TEST_EXPORT void sf_EGSListFlush(uint32 head);
void sf_list_remove_guest(uint32 head,uint32 node);
typedef void (*SfListRemoveHook)(uintptr_t,uint32_t);
SF_TEST_EXPORT void sf_test_list_set_remove_hook(SfListRemoveHook hook);
SF_TEST_EXPORT uint32_t sf_test_list_remove_errors(void);

SF_TEST_EXPORT sint32 sf_EGSMathINT_VectorGetXZComponent(uint32 input,uint32 output);
SF_TEST_EXPORT sint32 sf_EGSMathFIX_VectorGetXYComponent(uint32 input,uint32 output);
SF_TEST_EXPORT sint32 sf_EGSMathFIX_VectorGetYZComponent(uint32 input,uint32 output);
SF_TEST_EXPORT sint32 sf_EGSMathINT_VectorGetXYComponent(uint32 input,uint32 output);
SF_TEST_EXPORT sint32 sf_EGSMathINT_VectorGetYZComponent(uint32 input,uint32 output);
SF_TEST_EXPORT sint32 sf_SquareRoot0(sint32 value);
SF_TEST_EXPORT sint32 sf_SquareRoot12(sint32 value);
typedef signed long long SfGuestNumericInt64;
typedef unsigned long long SfGuestNumericUInt64;
SF_TEST_EXPORT sint32 sf_EGSMathFIXMul(sint32 first,sint32 second);
sint16 sf_numeric_guest_square_root12_view(sint32 index);
SF_TEST_EXPORT uint32 sf_numeric_bind_square_root12_view(const void *data,sint32 first,uint32 count);
SF_TEST_EXPORT void sf_numeric_unbind_square_root12_view(void);
SF_TEST_EXPORT void sf_test_numeric_bind_view(const void *data,sint32 first,uint32 count);
SF_TEST_EXPORT void sf_test_numeric_reset_trace(void);
SF_TEST_EXPORT uint32 sf_test_numeric_lookup_count(void);
SF_TEST_EXPORT sint32 sf_test_numeric_lookup_index(void);
SF_TEST_EXPORT uint32 sf_test_numeric_invoke(uint32 which,uint32 implementation,sint32 first,sint32 second,uint32 *result);
SF_TEST_EXPORT uint32 sf_test_combined_vector_invoke(uint32 which,uint32 implementation,uint32 input,uint32 output,uint32 *result);
SF_TEST_EXPORT void sf_test_vector_math_configure(uint32 which,uint32 input,uint32 output,uint32 first,uint32 second,uint32 root0,uint32 root12,uint32 seed,uint32 flags);
SF_TEST_EXPORT uint32 sf_test_vector_math_event_count(void);
SF_TEST_EXPORT uint32 sf_test_vector_math_event(uint32 index,uint32 field);
SF_TEST_EXPORT void sf_test_xz_configure(uint32 input,uint32 output,uint32 first,uint32 second,uint32 root,uint32 seed,uint32 flags);
SF_TEST_EXPORT uint32 sf_test_xz_event_count(void);
SF_TEST_EXPORT uint32 sf_test_xz_event(uint32 index,uint32 field);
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

SF_TEST_EXPORT uint32 sf_BulletTextureGet(uint32 type);
SF_TEST_EXPORT uint32 sf_SpriteFootFxTextureGet(uint32 index);
SF_TEST_EXPORT void sf_SpriteInitTemporary(void);
SF_TEST_EXPORT sint32 sf_SpriteDisposeTemporary(uint32 sprite);
SF_TEST_EXPORT uintptr_t sf_test_sprite_followup_global(uint32 index);

SF_TEST_EXPORT uint32 sf_EGSTextureGetSpriteXY(uint32 sprite,uint32 output);
SF_TEST_EXPORT void sf_SpriteDestroyMulti(uint32 multi);
SF_TEST_EXPORT void sf_SpriteHideMulti(uint32 window,uint32 multi);
void sf_texture_list_remove_guest(uint32 head,uint32 node);
void sf_texture_delete_sprite_guest(uint32 window,uint32 sprite);
typedef uint32_t (*SfTextureHook)(uint32_t,uintptr_t,uintptr_t);
SF_TEST_EXPORT void sf_test_texture_set_hook(SfTextureHook hook);
SF_TEST_EXPORT uint32_t sf_test_texture_errors(void);

void sf_gte_write_data(uint32 index,uint32 value);
uint32 sf_gte_read_data(uint32 index);
SF_TEST_EXPORT void sf_test_root0_configure(uint32 seed,uint32 force,uint32 count);
SF_TEST_EXPORT uint32 sf_test_root0_register(uint32 index);
SF_TEST_EXPORT uint32 sf_test_root0_event_count(void);
SF_TEST_EXPORT uint32 sf_test_root0_event(uint32 index,uint32 field);
SF_TEST_EXPORT uint32 sf_test_root0_guest_address(const void *pointer);
SF_TEST_EXPORT uint32 sf_test_root0_invoke(uint32 kind,uint32 implementation,uint32 input,uint32 output,uint32 *result);
#if defined(_MSC_VER)
__declspec(noreturn) void sf_numeric_gte_contract_failure(void);
#elif defined(__GNUC__)
void sf_numeric_gte_contract_failure(void) __attribute__((noreturn));
#else
_Noreturn void sf_numeric_gte_contract_failure(void);
#endif

SF_TEST_EXPORT void sf_EGSListRemove(uint32 head,uint32 node);
SF_TEST_EXPORT uint32 sf_list_remove_legacy_result(uint32 head,uint32 node);
SF_TEST_EXPORT uint32 sf_list_remove_check_stream_requests(uint32 head,uint32 node);
typedef uint32_t (*SfRemoveAmbientHook)(uint32_t);
SF_TEST_EXPORT void sf_test_remove_set_ambient_hook(SfRemoveAmbientHook hook);
SF_TEST_EXPORT uint32_t sf_test_remove_ambient_calls(void);
SF_TEST_EXPORT uint32_t sf_test_remove_ambient_errors(void);
uint32 sf_native_list_release_noop_result(uint32 head);

SF_TEST_EXPORT sint32 sf_EGSFrameGetLocalX(uint32 frame,uint32 relative,uint32 output);
SF_TEST_EXPORT sint32 sf_EGSFrameGetLocalY(uint32 frame,uint32 relative,uint32 output);
SF_TEST_EXPORT sint32 sf_EGSFrameGetLocalZ(uint32 frame,uint32 relative,uint32 output);

SF_TEST_EXPORT void sf_FlushStreamReqList(uint32 head);
SF_TEST_EXPORT void sf_FlushAllStreamRequests(void);
SF_TEST_EXPORT void sf_FlushStreamRequests(uint32 owner);
void sf_stream_list_remove_guest(uint32 head,uint32 node);
sint32 sf_stream_cd_control(uint32 command,uint32 parameter);
typedef uint32 (*SfStreamHook)(uint32,uint32);
SF_TEST_EXPORT void sf_test_stream_hooks(SfStreamHook remove,SfStreamHook cd);
SF_TEST_EXPORT uint32 sf_test_stream_errors(void);

SF_TEST_EXPORT sint32 sf_EGSFrameSetPositionLocal(uint32 frame,uint32 position);
SF_TEST_EXPORT sint32 sf_EGSFrameMove(uint32 frame,uint32 relative,uint32 delta);
SF_TEST_EXPORT sint32 sf_EGSFrameMoveLocal(uint32 frame,uint32 delta);

/* Merge into production game_draft_signatures.h and host game_draft.h.
 * Host declarations additionally use existing SF_TEST_EXPORT. */
SF_TEST_EXPORT void sf_EGSAnimSetReferenceAnim(uint32 reference_animation);
SF_TEST_EXPORT uint32 sf_EGSDisplayGetDefaultCamera(void);
SF_TEST_EXPORT void sf_EGSDisplayRegisterScrimModel(uint32 model);

/* Production declarations already exist with this exact word/byte ABI.
 * Add these to the host game_draft.h with existing SF_TEST_EXPORT prefix. */
SF_TEST_EXPORT sint32 sf_CobjAddCollisionBoxGobj(sint32 owner,sint32 unused_1,sint32 unused_2,sint8 enable_bit_1,sint8 enable_bit_2);
SF_TEST_EXPORT sint32 sf_CobjRemoveCollisionBoxGobj(sint32 owner);

SF_TEST_EXPORT sint32 sf_EGSHogGetBlock(uint32 handle,sint32 index,uint32 output);
SF_TEST_EXPORT sint32 sf_EGSHogGetBlockByName(sint32 handle,sint32 name,uint32 output);
typedef uint32_t (*SfHogHook)(uint32_t,uint32_t);
SF_TEST_EXPORT void sf_test_hog_hook(SfHogHook value);
SF_TEST_EXPORT uint32_t sf_test_hog_errors(void);
sint32 sf_strcmp(uint32 left,uint32 right);

SF_TEST_EXPORT uint32 sf_SpriteInitTextureRam(uint32 archive,uint32 name,uint32 output);
SF_TEST_EXPORT uint32 sf_SpriteCreateFootFx(uint32 archive);
SF_TEST_EXPORT uint32 sf_EGSTextureCreate(uint32 texture);
sint32 sf_texture_hog_get_block_by_name_guest(sint32 archive,sint32 name,uint32 output);
typedef uint32_t (*SfCreationHook)(uint32_t,uint32_t,uint32_t,uint32_t);
SF_TEST_EXPORT void sf_test_creation_hook(SfCreationHook value);
SF_TEST_EXPORT uint32_t sf_test_creation_errors(void);
uint32 sf_GsGetTimInfo(uint32 data,uint32 descriptor);

SF_TEST_EXPORT sint32 sf_ParticleInitEmitterPoint(uint32 point);
SF_TEST_EXPORT void sf_ParticleInitLifeColorNoInfrared(uint32 life,uint32 color);
SF_TEST_EXPORT sint32 sf_ParticleInitDirection(uint32 direction,sint32 spread,sint32 mode);
SF_TEST_EXPORT sint32 sf_ParticleInitNegativeDirection(uint32 direction,sint32 spread,sint32 mode);

SF_TEST_EXPORT uint32 sf_NPCInitTerrainGenerator(uint32 index);
SF_TEST_EXPORT sint32 sf_NPCDisableGenerator(sint32 index_word);
SF_TEST_EXPORT sint32 sf_NPCEnableGenerator(sint32 index_word);
SF_TEST_EXPORT sint32 sf_NPCCombatModeCallback(sint32 callback_word);
SF_TEST_EXPORT sint32 sf_NPCSetCopDeactivateCallback(sint32 callback_word);
SF_TEST_EXPORT sint32 sf_NPCSetInteractEnteredRangeCallback(sint32 callback_word);
SF_TEST_EXPORT sint32 sf_NPCSetInteractExitedRangeCallback(sint32 callback_word);
SF_TEST_EXPORT sint32 sf_NPCSetInteractOtherCallback(sint32 callback_word);
SF_TEST_EXPORT sint32 sf_NPCInitData(void);
SF_TEST_EXPORT void sf_SetMIDIVolPan(uint32 volume_word,uint32 pan_word);
SF_TEST_EXPORT uint32 sf_GetVideoMode(void);
SF_TEST_EXPORT uint32 sf_SetVideoMode(uint32 value);
SF_TEST_EXPORT uint32 sf_EGSDeviceSetVideoType(uint32 value);
SF_TEST_EXPORT sint32 sf_EGSDeviceGetVideoType(void);
SF_TEST_EXPORT uint32 sf_SetNextTickAllowMsgLongText(uint32 tick_word);
SF_TEST_EXPORT uint32 sf_EGSDisplayRegisterFaceCollisionAnim(uint32 animation_word);
SF_TEST_EXPORT void sf_EGSDisplayRegisterSnifferAnim(uint32 animation_word);
SF_TEST_EXPORT uint32 sf_EGSDeviceGraphicsGetResolution(uint16 *width_output,uint16 *height_output);

SF_TEST_EXPORT sint32 sf_EGSHogOpen_Common(sint32 file,sint32 unused_word,uint32 output,sint32 buffer_word,sint32 capacity);
SF_TEST_EXPORT sint32 sf_EGSHogOpenWithBuffer(sint32 name,sint32 passthrough_word,uint32 output,sint32 buffer_word,sint32 capacity);
SF_TEST_EXPORT sint32 sf_EGSHogOpen(uint32 name,sint32 passthrough_word,uint32 output);

SF_TEST_EXPORT uint32 sf_hog_open_malloc_guest(uint32 bytes);
SF_TEST_EXPORT void sf_hog_open_free_guest(uint32 address_word);
SF_TEST_EXPORT uint32 sf_hog_open_file_size_guest(uint32 file,uint32 size_output);
SF_TEST_EXPORT uint32 sf_hog_open_file_read_guest(uint32 file,uint32 buffer_word,uint32 bytes,uint32 read_output);
SF_TEST_EXPORT uint32 sf_hog_open_file_close_guest(uint32 file_pointer);
SF_TEST_EXPORT uint32 sf_hog_open_file_open_guest(uint32 name,uint32 file_output);
SF_TEST_EXPORT void sf_hog_open_assert_guest(uint32 first,uint32 zero,uint32 filename,uint32 line);
SF_TEST_EXPORT void sf_hog_close_free_guest(uint32 word);
typedef uint32 (*SfHogOpenHook)(uint32,uint32,uint32,uint32,uint32);
SF_TEST_EXPORT void sf_test_hog_open_hook(SfHogOpenHook hook);
SF_TEST_EXPORT uint32 sf_test_hog_open_errors(void);
SF_TEST_EXPORT sint32 sf_EGSHogClose(uint32 output);
SF_TEST_EXPORT uint32 sf_LevelGameObjectIsInvisibleClass(sint16 index);

/* Authoritative scalar guest ABIs; place after host aliases/export macro. */
SF_TEST_EXPORT sint32 sf_EGSMathINT_Solve2LinearEquationsIn2Unknowns(uint32 input,uint32 output);
SF_TEST_EXPORT sint32 sf_EGSMathINT_ValueGetScaleForMultiplication(sint32 value,uint32 output);

SF_TEST_EXPORT sint32 sf_LevelGetGameObjectMatrix(sint32 index,uint32 output);

SF_TEST_EXPORT sint32 sf_LevelGetModel(sint32 name,uint32 output);


SF_TEST_EXPORT sint32 sf_LevelGetHMDModel(sint32 name,sint32 output);

SF_TEST_EXPORT uint32 sf_CheckCallback(void);
SF_TEST_EXPORT uint32 sf_CdStatus(void);
SF_TEST_EXPORT uint32 sf_CdSyncCallback(uint32 callback_word);
SF_TEST_EXPORT uint32 sf_GsInitCoordinate2(uint32 parent,uint32 output);
SF_TEST_EXPORT uint32 sf_EGSDeviceCounterInitSystemClock(void);
SF_TEST_EXPORT sint32 sf_EGSDeviceGraphicsGetDrawingEnvironment(uint32 *output);
SF_TEST_EXPORT uint32 sf_EGSDeviceCdInit(void);
void sf_native_set_vsync(uint32 callback_word);


SF_TEST_EXPORT sint32 sf_EGSMath_VectorFIXtoINT(uint32 input,uint32 output);
SF_TEST_EXPORT sint32 sf_EGSMath_VectorHalf(uint32 input,uint32 output);


/* Existing upstream reuse bodies with declared machine-word address ABI. */
SF_TEST_EXPORT sint32 sf_SetGlobalExcite(uint8 a1);
SF_TEST_EXPORT sint32 sf_GetGlobalExcite(void);
SF_TEST_EXPORT sint32 sf_SysSetMusicExciteLevel(uint8 a1);
SF_TEST_EXPORT sint32 sf_SysUpdateMusicExciteLevel(sint32 a1);
SF_TEST_EXPORT uint32 sf_EGSMemAvail(void);
SF_TEST_EXPORT uint32 sf_EGSMemInit(uint32 address);
SF_TEST_EXPORT uint32 sf_FindSoundBlockByID(sint32 key);
SF_TEST_EXPORT sint32 sf_FindSoundBlockByNum(sint32 key);
SF_TEST_EXPORT sint32 sf_FindMIDIByID(sint16 sequence_id);
SF_TEST_EXPORT uint32 sf_FindMIDIDesc(sint32 key);
SF_TEST_EXPORT sint32 sf_GetVoiceFromField(sint32 mask,uint32 selector);
SF_TEST_EXPORT sint32 sf_SysSoundIsXAPlaying(void);
SF_TEST_EXPORT sint32 sf_EGSGeometry_GetFuzzyDistancePoint2Point(uint32 a1, uint32 a2, uint32 a3);
SF_TEST_EXPORT sint32 sf_MovementGobjUpdateMovement(sint32 a1, uint32 a2, uint32 a3);
SF_TEST_EXPORT sint32 sf_MovementBasicInfoUpdateCurrent(uint32 a1);
SF_TEST_EXPORT sint32 sf_EGSDisplayGetHA(sint32 a1, sint32 a2);
SF_TEST_EXPORT uint32 sf_EGSDisplayHAGetHipMotionArray(sint32 a1);
SF_TEST_EXPORT sint32 sf_EGSDisplayHAStop(sint32 a1, sint32 a2);
SF_TEST_EXPORT uint32 sf_TextSetWindowColor(uint8 index,sint8 red,sint8 green,sint8 blue);
SF_TEST_EXPORT void sf_EGSDisplayRegisterInfraredModel(uint32 model);
SF_TEST_EXPORT sint32 sf_InterfaceSetRadarWorldRadius(sint32 a1);
SF_TEST_EXPORT sint32 sf_JoystickIsDirInputDeactivated(void);
SF_TEST_EXPORT void sf_UnpauseTerrainStream(void);
SF_TEST_EXPORT uint32 sf_ClearMIDIMuteStatus(void);
SF_TEST_EXPORT sint32 sf_EGSDisplayGetPointSector(uint32 a1);
SF_TEST_EXPORT sint32 sf_EGSDisplayGetHMDSector(sint32 a1);
SF_TEST_EXPORT sint32 sf_GameCameraGetPrimaryGobj(void);
SF_TEST_EXPORT void sf_JoystickActivate(void);
SF_TEST_EXPORT void sf_JoystickDeactivateMenu(sint8 value);
SF_TEST_EXPORT sint32 sf_MovementBasicInfoReset(uint32 a1, uint32 a2);
SF_TEST_EXPORT sint32 sf_GameSysIsTime(sint32 a1, uint32 a2);
SF_TEST_EXPORT sint32 sf_getShift(sint32 a1);
SF_TEST_EXPORT void sf_JoystickDirInputDeactivate(uint32 value, sint8 flag);
SF_TEST_EXPORT uint32 sf__spu_getInTransfer(void);
SF_TEST_EXPORT void sf_EGSDisplayPointSourceFrame(sint32 a1, sint32 a2);
SF_TEST_EXPORT void sf_EGSDisplayFlashlightFrame(sint32 a1, sint32 a2, uint32 a3);
SF_TEST_EXPORT sint32 sf_EGSDisplayDeleteMovie(sint32 a1);
SF_TEST_EXPORT sint32 sf_EGSDisplayFogOn(sint32 a1);
SF_TEST_EXPORT void sf_EGSDisplayPointSourceInit(sint32 a1);
SF_TEST_EXPORT void sf_EGSDisplayPointSourceParams(sint32 a1, sint16 a2, sint32 a3);
SF_TEST_EXPORT uint32 sf_EGSDisplayPointSourceOn(uint32 slot);
SF_TEST_EXPORT uint32 sf_EGSDisplayPointSourceOff(uint32 slot);
SF_TEST_EXPORT void sf_EGSDisplayFlashlightParams(uint32 a1, sint32 a2, sint32 a3, sint32 a4);
SF_TEST_EXPORT sint32 sf_EndFlash(sint32 a1);
SF_TEST_EXPORT sint32 sf_EGSDisplayBuildLineF(uint32 a1, sint32 a2, sint32 a3, sint32 a4);
SF_TEST_EXPORT sint32 sf_EGSDisplayBuildPoly3F(uint32 a1, sint32 a2, sint32 a3, sint32 a4, sint32 a9);
SF_TEST_EXPORT sint32 sf_EGSDisplayBuildLineG(uint32 a1, sint32 a2, sint32 a3, sint32 a4, sint32 a9);
SF_TEST_EXPORT sint32 sf_JoystickGobjIsInFullRetreat(sint32 a1);
SF_TEST_EXPORT sint32 sf_EGSDisplaySetFogColor(uint32 a1, uint32 a2);
SF_TEST_EXPORT sint32 sf_EGSDisplayFlashlightInit(uint32 a1);
SF_TEST_EXPORT sint32 sf_EGSDisplayBuildPoly3G(uint32 a1, sint32 a2, sint32 a3, sint32 a4, sint32 a9, sint32 a10, sint32 a11);
SF_TEST_EXPORT sint32 sf_EGSDisplayBuildPoly4F(uint32 a1, sint32 a2, sint32 a3, sint32 a4, sint32 a9, sint32 a10);
SF_TEST_EXPORT sint32 sf_AddFaceToFaceList(uint32 object, uint32 node);
SF_TEST_EXPORT sint32 sf_EGSDisplayGetHAWithType(sint32 a1, sint32 a2);
SF_TEST_EXPORT void sf_SaveObjectivesNTimersClear(void);
SF_TEST_EXPORT sint32 sf_EGSDisplayBuildPoly4G(uint32 a1, sint32 a2, sint32 a3, sint32 a4, sint32 a9, sint32 a10, sint32 a11, sint32 a12, sint32 a13);

/* main-b guest entries and their guest callees (src/xport/recovered/main_b_guest.c). */
void sf_EGSDisplayBuildTile1(uint32 packet, uint32 color, uint32 xy);
uint32 sf_EGSDisplayNoSort(void);
uint32 sf_EGSDisplayHAStart2(uint32 a1, uint32 a2, uint32 a3, uint32 a4);
uint32 sf_EGSDisplayHAStart(uint32 a1, uint32 a2, uint32 a3);
void sf_EGSFastInitFaceList(void);
uint32 sf_EGSFrameRotateLocalYXZ(uint32 frame, uint32 angles);
uint32 sf_EGSFrameSetRotationLocalYXZ(uint32 frame, uint32 angles);
uint32 sf_EGSFrameSetIdentityRotationMatrix(uint32 frame, uint32 reference);
uint32 sf_EGSFrameSetIdentityMatrix(uint32 frame, uint32 reference);
sint32 sf_EGSGeometry_ReverseTransformPoint(sint32 a1, sint32 a2, uint32 a3);
uint32 sf_EGSGeometry_TransformVector(uint32 input, uint32 matrix, uint32 output);
uint32 sf_EGSDeviceControllerStop(void);
sint32 sf_ResetMIDICallback(void);
sint32 sf_ReverbOff(void);
sint32 sf_ReverbOn(void);
sint32 sf_DrawSync(sint32 mode);
sint32 sf_EGSMath_VectorApplyReverseMatrix(sint32 a1, sint32 a2, uint32 a3);
sint32 sf_SsUtSetReverbDepth(sint16 left, sint16 right);
sint32 sf_EGSFrameSetRotationYXZ(sint32 a1, sint32 a2, sint32 a3);
sint32 sf_EGSFrameSetRotationMatrix(sint32 a1, uint32 a2, uint32 a3);
sint32 sf_EGSFrameSetMatrix(uint32 a1, uint32 a2, sint32 a3);
void sf_EGSFaceListInit(sint32 a1, sint16 a2);
sint32 sub_800C4B1C(sint16 a1, sint32 a2, sint32 a3);
uint32 sub_800CB7B0(sint32 a1, sint32 a2, sint32 a3, sint32 a4, sint16 a9);

void sf_EGSDisplayGetLoad(uint32 c, uint32 g, uint32 p, uint32 error);
sint32 sf_FileCloseFog(void);
sint32 sf_NextFreeVAB(void);
sint32 sf_NextFreeMIDI(void);
sint32 sf_NextFreeXA(void);
uint32 sf_EGSDisplayAddGLine(uint32 owner, uint32 line);
sint32 sf_EGSAnimHideDetailDef(sint32 a1);
uint32 sf_EGSMath_VectorScaleByPowerOf2(uint32 input, uint32 shift, uint32 output);
uint32 sf_EGSFrameRotateParentYXZ(uint32 frame, uint32 value);
uint32 sf_EGSFrameRevolveParentYXZ(uint32 frame, uint32 value);
sint32 sf_EGSFrameSetRotationParentYXZ(sint32 a1, sint32 a2);
sint32 sf_EGSFrameSetRotationMatrixParent(sint32 object, uint32 vector);
sint32 sf_EGSFrameSetMatrixParent(sint32 a1, sint32 a2);
sint32 sf_EGSFrameSetPositionParent(uint32 object, uint32 vector);
uint32 sf_EGSFrameMoveParent(uint32 frame, uint32 value);
uint32 sf_EGSGeometry_VectorGetXZAngleFromXAxis(uint32 vector, uint32 angle);
uint32 sf_EGSGeometry_VectorGetXYAngleFromYAxis(uint32 vector, uint32 angle);
uint32 sf_EGSGeometry_VectorGetYZAngleFromZAxis(uint32 vector, uint32 angle);
uint32 sf_EGSGeometry_VectorGetXYAngleFromXAxis(uint32 vector, uint32 angle);
uint32 sf_EGSGeometry_VectorGetYZAngleFromYAxis(uint32 vector, uint32 angle);
void sf_EGSHAnimationInit(void);
void sf_InitDamagePolys(void);
void sf_InitImages(void);
sint32 sf_EGSDisplayDeleteGLine(uint32 view, uint32 line);
sint32 sf_EGSDisplayAddSprite(sint32 a1, sint32 a2);
sint32 sf_EGSDisplayDeleteSprite(sint32 a1, sint32 a2);
sint32 sf_EGSDisplayAddPoly(sint32 a1, uint32 a2);
sint32 sf_EGSDisplayDeletePoly(sint32 a1, uint32 a2);
sint32 sf_EGSDisplayStopTextureAnimation(uint32 animation);
void sf_EGSDisplayFlushCamera(uint32 view);
sint32 sf_EGSAnimGetTransformedZ(uint32 animation);
uint32 sf_EGSDisplayBuildPoly3FT(uint32 packet, uint32 colour, uint32 xy0, uint32 uv0, uint32 xy1, uint32 uv1, uint32 xy2, uint32 uv2);
sint32 sf_EGSAnimGunFlash2(sint32 a1, sint32 a2, sint32 a3);
uint32 sf_FindXAByID(sint32 id);
uint32 sf_FindFreeHAnimation(void);
void sf_EGSDisplayResetOTs(void);
void sf_ReleaseOneSoundBlock(uint32 block);
sint32 sf_EGSAnimOnScreen(uint32 anim);
sint32 sf_EGSGeometry_VectorToRotationMatrix(uint32 a1, sint32 a2, uint32 a3);
sint32 sf_EGSDisplayGetAnimSector(sint32 a1);
sint32 sf_EGSGeometryFIX_VectorGetAngleFromYZPlane(uint32 vector, uint32 angle);
sint32 sf_EGSGeometry_FaceGetUnitNormal(uint32 face);
sint32 sf_EGSGeometryINT_VectorToAngleYX(uint32 vector, uint32 angles);
sint32 sf_EGSFrameCreateWithNode(uint32 a1, sint32 a2);
sint32 sf_EGSGeometryINT_GetDistancePointToPoint(uint32 a1, uint32 a2, uint32 a3);
sint32 sf_EGSGeometryINT_GetXZDistancePoint2Point(uint32 first, uint32 second, uint32 output);
void sf_PlayMusicUnderscoreVolPanByID(sint32 id, sint32 a, sint32 b, sint32 c);
void sf_EGSDisplayBuildPoly4FTrans(uint32 packet, uint32 color, uint32 a2, uint32 a3, uint32 a4, uint32 a5, uint32 mode);
sint32 sf_EGSGeometry_IsIntersectPoint2BoundingBox(uint32 point, uint32 a, uint32 b, uint32 c, uint32 d);
sint32 sf_EGSGeometry_IsIntersectXZPoint2BoundingBox(uint32 point, uint32 a, uint32 b, uint32 c, uint32 d);
void sf_PrepareMovieSound(void);
sint32 sf_EGSFrameRotationMatrixOrthonormalizeYXZ(uint32 frame);
sint32 sf_EGSFrameRotationMatrixOrthonormalize(uint32 frame);
void sf_ShutdownSound(void);
uint32 sf_SoundRegisterXA(uint32 xa);
void sf_StopAllSoundsInBlock(uint32 resource);
void sf_SetSoundNoteByNum(uint32 num, sint32 a, sint32 b, sint32 c, sint32 d);
uint32 sf_EGSCollideGetUntransformedBox(uint32 object, uint32 output);
sint32 sf_EGSDisplayStartTextureAnimation(uint32 animation);
void sf_iSwitchReactivate(uint32 sw);
uint32 sf_EGSDisplayHAStartUnique(uint32 frame, uint32 anim, uint32 loop);
uint32 sf_EGSAnimCreateMasterAnim(uint32 a1, sint32 a2);
void sf_EGSDisplayBuildPoly4GTrans(uint32 packet, uint32 c0, uint32 xy0, uint32 c1, uint32 xy1, uint32 c2, uint32 xy2, uint32 c3, uint32 xy3, uint32 mode);
sint32 sf_EGSGeometry_RayToMatrix(uint32 ray, uint32 a1, uint32 matrix);
sint32 sf_EGSGeometry_TransformPoint(uint32 point, uint32 matrix, uint32 output);
sint32 sf_EGSGeometry_IsIntersectBoundingBox2BoundingBox(uint32 a, uint32 b, uint32 c, uint32 d, uint32 margin, uint32 hit);
sint32 sf_EGSGeometry_IsIntersectXZUnrotBox2UnrotBox(uint32 a, uint32 b, sint32 margin, uint32 hit);
sint32 sf_EGSGeometry_IsIntersectXZPoint2UnrotBox(uint32 point, uint32 box, sint32 margin, uint32 hit);
sint32 sf_EGSGeometry_IsIntersectXZBoundingBox2BoundingBox(uint32 a, uint32 b, uint32 c, uint32 d, uint32 margin, uint32 hit);
sint32 sf_EGSAnimInitBox(uint32 a1, uint32 a2);

uint32 sf_EGSMath_VectorScaleDownByPowerOf2(uint32 input, uint32 shift, uint32 output);
sint32 sf_EGSGeometry_TransformSegment(uint32 segment, uint32 matrix, uint32 output);
sint32 sf_HMDInitOT(void);
void sf_EGSDisplaySetupTransformWorldToScreen(sint32 a1);
sint32 sf_EGSFileRewind(uint32 a1);
sint32 sf_EGSGeometry_IsIntersectUnrotBox2UnrotBox(uint32 a, uint32 b, sint32 margin, uint32 hit);
sint32 sf_EGSGeometry_IsIntersectPoint2UnrotBox(uint32 point, uint32 box, sint32 margin, uint32 hit);
sint32 sf_EGSFrameLookAtPoint(uint32 frame, uint32 relative, uint32 point, uint32 a3);
sint32 sf_EGSDeviceCounterSetPeriodicCallback(sint32 a1, sint32 a2, uint32 a3);
sint32 sf_EGSGeometry_GetDistancePoint2Plane(uint32 point, uint32 plane, uint32 distance);
sint32 sf_EGSGeometry_GetDistancePointToPlane(uint32 point, uint32 origin, uint32 normal, uint32 distance);
sint32 sf_EGSGeometry_ScalarInterpolate(sint32 from, sint32 to, sint32 step, uint32 linear, uint32 out, uint32 remain);
sint32 sf_EGSGeometry_VectorInterpolate(uint32 from, uint32 to, uint32 step, uint32 linear, uint32 out, uint32 remain);
sint32 sf_EGSFrameLookAt(uint32 frame, uint32 target, uint32 a2);
sint32 sf_EGSDisplayFindSectorWithLight(uint32 object, sint32 identity);
void sf_nullsub_9(void);
void sf_nullsub_10(void);
sint32 sf_sub_8008A3BC(sint32 a0, sint32 a1);
sint32 sf_sub_8008A3DC(sint32 a0, sint32 a1);
sint32 sf_sub_8008A3FC(sint32 a0, sint32 a1);
void sf_FriendlyGobjCollectGameObjectBoxFaces(void);
sint32 sf_FriendlyGobjNegateFaceListYs(sint32 a1);
sint32 sf_FriendlyGobjUnNegateFaceListYs(sint32 a1);
void sf_sub_8008B410(void);
uint32 sf_SetLockedStringCallback(uint32 callback);
uint32 sf_SetUseStringCallback(uint32 callback);
uint32 sf_PickupSetKeyCallback(uint32 callback);
uint32 sf_UseSetBombCallback(uint32 callback);
uint32 sf_UseSetLevSpecObjCallback(uint32 callback);
uint32 sf_UseSetComputerCallback(uint32 callback);
uint32 sf_UseSetSwitchCallback(uint32 callback);
sint32 sf_SaveIsPlayerVirginal(void);
sint32 sf_ShadowRequestDraw(sint32 a1);
sint32 sf_sub_800BED04(sint32 a0, sint32 a1);
void sf_sub_800CA6EC(void);
sint32 sf_EGSDeviceGraphicsSetResolution(sint32 width, sint32 height);
void sf_sub_800D85A8(sint32 index);
sint32 sf_EGSFrameUpdateNode(void);
void sf_sub_800DF43C(void);
sint32 sf_sub_80088244(sint32 a1);
void sf_sub_8008B44C(sint32 a1);
void sf_sub_800CA750(void);
sint32 sf_sub_800D0028(sint32 a1);
void sf_sub_800C6264(void);
sint32 sf_iFriendlySolveForYOn2dLine(sint32 x1, sint32 y1, sint32 dx, sint32 dy, sint32 x);
void sf_EGSAnimGunFlash(uint32 anim, sint32 type, uint32 unused);
void sf_EGSDisplayRemoveDamage(uint32 object);
sint32 sf_FuzzyXZDistancePoint2Point(uint32 left, uint32 right);
void sf_EGSDisplaySetGTEAmbient(sint32 red, sint32 green, sint32 blue);
sint32 sf_EGSDeviceGraphicsReInit(sint32 width, sint32 height, sint32 mode);
sint32 sf_iEGSFrameUpdateHierarchyAbove(uint32 frame);
sint32 sf_EGSGeometry_PointProjectOnPlane(uint32 point, uint32 plane, uint32 out);
sint32 sf_EGSDisplaySetupTransformLocalToScreen(sint32 a1, sint32 a2);
uint32 sf_EGSDisplayAnimateHMD(uint32 arg0);
uint32 sf_EGSDeviceGraphicsInit(uint32 width, uint32 height, uint32 mode);
uint32 sf_EGSDeviceRender(void);
sint32 sf_EGSDeviceUnhang(void);
void sf_SetSoundVolByID(sint32 id, sint32 a, sint32 b, sint32 c, sint32 d);
void sf_SetSoundVolByNum(uint32 num, sint32 a, sint32 b, sint32 c, sint32 d);
void sf_SetSoundPanByID(sint32 id, sint32 a, sint32 b, sint32 c, sint32 d);
void sf_SetSoundPanByNum(uint32 num, sint32 a, sint32 b, sint32 c, sint32 d);
sint32 sf_GetSoundVolByID(sint32 id, sint32 a, sint32 b);
sint32 sf_GetSoundVolByNum(uint32 num, sint32 a, sint32 b);
sint32 sf_GetSoundVol(sint32 block, uint32 input_index, sint32 selector);
sint32 sf_SetStereoMode(sint16 mode);
sint32 sf_GetStereoMode(void);
void sf_EGSMemFree(sint32 a1);
void sf_EGSMemRegisterVariableOverlayEnd(sint32 a1);
sint32 sf_ReleaseXA(sint32 block);
sint32 sf_EGSDeviceGraphicsReset(sint32 mode);
uint32 sf_EGSDeviceControllerInit(void);
void sf_EGSDisplaySetFlashlightParameters(sint32 intensity, sint32 shift, sint32 base);
sint32 sf_EGSDisplayTextOverMovies(sint8 a1);
sint32 sf_PrepareXA(void);
sint32 sf_UnprepareXA(void);
void sf_PauseXA(void);
sint32 sf_StopXA(void);
void sf_checkEndOfStreamCallback(void);
sint32 sf_checkStreamReadyCallback(void);
sint32 sf_EGSFileStreamPlay(sint32 file_, sint8 soundOnly, sint32 endCallback);
sint32 sf_iXAPlayAt(uint8 mode, sint32 pos);
void sf_ContinueXA(void);
void sf_SoundRegisterVABCompleteCallback(uint32 callback, uint32 data_1, uint32 data_2);
void sf_SetXACallbackFunction(uint32 callback, uint32 frame, uint32 data);
uint32 sf_EGSDisplayDeleteAllSprites(void);
void sf_EGSDisplaySetFlashlightFrame(uint32 frame);
void sf_EGSMemDumpHeap(void);
uint32 sf_EGSFileSetErrorCallback(uint32 callback);
sint32 sf_GetSoundNote(uint32 resource, sint16 index, sint32 selector);
sint32 sf_StopSound(sint32 a1, sint16 a2);
sint32 sf_SoundIsLooping(sint32 a1, sint32 a2);
void sf_StopSoundByID(sint32 id, sint32 sound);
void sf_StopSoundByNum(uint32 num, sint32 sound);
sint32 sf_GetSoundNoteByID(sint32 id, sint32 a, sint32 b);
sint32 sf_GetSoundNoteByNum(uint32 num, sint32 a, sint32 b);
void sf_StopAllSoundsInBlockByID(sint32 id);
void sf_StopAllSoundsInBlockByNum(uint32 num);
uint32 sf_EGSFileAccess(uint32 file, uint32 offset);
sint32 sf_fileSetCdLocation(sint32 a1);
uint32 sf_EGSMath_VectorApplyMatrix(uint32 input, uint32 matrix, uint32 output);
uint32 sf_EGSDeviceCdIsStreaming(uint32 streaming);
uint32 sf_EGSDevicePlatformInit(void);
sint32 sf_FriendlyPreparePlayerAndCameraFaceListsBeforeUse(uint32 a1);
sint32 sf_FriendlyRevertPlayerAndCameraFaceListsAfterUse(void);
void sf_SetSoundNoteByID(sint32 id, sint32 a, sint32 b, sint32 c, sint32 d);
sint32 sf_EGSMathFIX_VectorModulus(uint32 a1, uint32 a2);
sint32 sf_EGSGeometry_VectorProjectOnUnitVector(uint32 vector, uint32 unit, uint32 output);
sint32 sf_EGSGeometryINT_VectorGetAngleFromYZPlane(uint32 vector, uint32 angle);
sint32 sf_InitGabeDamage(void);
sint32 sf_EGSDisplayMovieMalloc(sint32 a1, sint32 a2);
sint32 sf_EGSDisplayRegisterHMD(uint32 a1);
sint32 sf_egsDisplaySetupDamage(sint32 a1, sint32 a2);
uint32 sf_EGSDisplayInfraredOn(uint32 packet, sint32 mode);
uint32 sf_EGSDisplayInfraredOff(uint32 packet);
void sf_EGSDisplayPacketAreaFree(void);
uint32 sf_EGSDisplayMalloc(sint32 a1);
sint32 sf_EGSDisplayHMDCache(uint32 a1, sint32 a2);
sint32 sf_EGSDisplayPacketAreaMalloc(sint32 a1);
uint32 sf_EGSDeviceControllerRead(uint32 *output, uint32 port);
uint32 sf_EGSDeviceControllerGetStatus(uint32 port, uint32 status);
sint32 sf_EGSDisplayQueueInterrupt(sint32 a1, sint32 a2, sint32 a3);
void sf_EGSDisplayCheckInterruptQueue(uint8 force);
uint32 sf_EGSDisplayFlashlightOn(uint32 light);
uint32 sf_EGSDisplayIsFlashlightOn(uint32 light);
sint32 sf_EGSDeviceCounterUnsetPeriodicCallback(sint32 a1);
uint32 sf_EGSDeviceFrameRateLastNFrames(sint16 n);
sint32 sf_EGSFrameAddNode(sint32 a1, sint32 a2);
sint32 sf_EGSAnimHMDLinkModel(uint32 a1, uint32 a2);
sint32 sf_EGSFrameRemoveNode(sint32 a1);
sint32 sf_EGSFrameRotateYXZ(uint32 frame, uint32 reference, uint32 angles);
sint32 sf_EGSFrameRevolveYXZ(uint32 frame, uint32 reference, uint32 angles);
sint32 sf_EGSFrameSetOrientation(sint32 a1, uint32 a2, uint32 a3, sint32 a4);
sint32 sf_EGSFrameSetOrientation_WithReferenceUpDirection(uint32 frame, uint32 relative, uint32 direction, uint32 reference, sint32 roll);
sint32 sf_EGSGeometry_UnitVectorToRotationMatrix(uint32 a1, sint32 a2, uint32 a3);
sint32 sf_EGSDisplayGetSectorRotBoxList(uint32 a1, uint32 a2, uint32 a3);
uint32 sf_EGSDisplayGetMovieHeap(void);
void sf_EGSDisplayForceUpdate(uint32 anim);
uint32 sf_EGSDisplayInitTextureAnimation(uint32 first_field, uint32 second_field, uint8 mode, uint8 kind, sint32 priority);
sint32 sf_EGSGeometry_VectorRotateYXZ(uint32 vector, sint32 angles, uint32 output);
sint32 sf_EGSGeometry_VectorReverseRotateYXZ(uint32 vector, sint32 angles, uint32 output);
sint32 sf_EGSGeometry_AngleToVectorYX(sint32 a1, uint32 a2);
uint32 sf_SaveGetHighestLevel(void);
sint32 sf_collideTransformBox(uint32 bounds, uint32 matrix, uint32 output);
void sf_EGSDisplayRunTextureAnimations(void);
uint32 sf_EGSFaceListHead(uint32 list);
sint32 sf_PlayingXA(void);
sint32 sf_GetXAStatus(void);
sint32 sf_GetXAPos(void);
uint32 sf_FindFreeFile(void);
sint32 sf_EGSDisplayGetFuzzyFoggedOutDistance(void);
sint32 sf_EGSDisplayClear(void);
sint32 sf_EGSDisplayFlushClearRegions(void);
sint32 sf_EGSDisplayClearRegion(void);
sint32 sf_EGSFileSearchCD(sint32 a1, sint32 a2);
sint32 sf_EGSAnimSimpleCreate(uint32 a1, sint32 a2, sint32 a3, sint32 a4);
void sf_DoSortHMD(uint32 a1, sint32 a2, sint32 a3, sint32 a4);
uint32 sf_EGSDisplayHAStart3(sint32 a1, sint32 a2, sint32 a3, sint32 a4, sint16 a9);
sint32 sf_EGSTextureCreateSprite(sint32 a1, sint32 a2, sint16 a3, sint16 a4, sint32 a9, sint16 a10);
sint32 sf_EGSMathFIX_VectorScaleToLength(uint32 vec, uint32 length, uint32 out);
sint32 sf_EGSMathFIX_VectorClipToLength(uint32 v, sint32 max, uint32 out);
sint32 sf_EGSMathINT_VectorClipToLength(uint32 v, sint32 max, uint32 out);
sint32 sf_EGSCameraSetProjectionAngle(sint32 a1, sint32 a2);
sint32 sf_EGSCameraView(void);
sint32 sf_SaveCreateContinue(void);
sint32 sf_EGSHogGetIdByName(uint32 hog, uint32 name);
sint32 sf_EGSHogGetBlockName(uint32 a1, sint32 a2, uint32 a3);
sint32 sf_EGSHogGetBlockInfoFromHeader(uint32 header, uint32 name, uint32 offset, uint32 size);
sint32 sf_EGSGeometryINT_VectorGetAngleFromXZPlane(uint32 a1, uint32 a2);
void sf_EGSDisplaySetCollideXZ(sint32 first, sint32 second);
void sf_EGSDisplaySetCollideY(sint16 value);
uint32 sf_EGSDisplayRegisterFogScrim(uint32 callback);
void sf_EGSDisplaySetFrameRate(uint32 rate);
void sf_EGSDisplaySetTerrainFog(uint32 first, uint32 second);
sint32 sf_EGSDisplaySetFogDepth(uint32 display, uint32 start, uint32 depth);
sint32 sf_EGSDisplaySetAmbient(uint32 display, uint32 red, uint32 green, uint32 blue);
uint32 sf_EGSDebugInit(uint32 value);
void sf_EGSDisplaySetFlashTime(uint32 time);
void sf_EGSDisplayFlashEffect(uint32 time, uint32 intensity);
void sf_EGSDisplayRedFlashEffect(void);
uint32 sf_FindFreeCallback(void);
void sf_EGSMemSetHeap(sint32 a1);
sint32 sf_EGSMemGetHeap(void);
void sf_EGSDisplayRegisterSectorFaceCollisionArray(sint32 a1);
sint32 sf_EGSDeviceGraphicsSetColorMode(uint32 a1);
sint32 sf_EGSDeviceGraphicsGetColorMode(uint32 result);
sint32 sf_CDPosToLong(uint32 a1);
uint32 sf_CDLongToPos(sint32 a1, uint32 a2);
sint32 sf_EGSGeometry_VectorProjectOnPlane(uint32 vector, uint32 normal, uint32 output);
sint32 sf_EGSGeometry_VectorReflectAboutUnitNormal(uint32 vector, uint32 normal, uint32 output);
uint32 sf_IsWideDoor(uint32 entity);
uint32 sf_a_prim(uint32 a1, uint32 a2);
sint32 sf_EGSDisplayRegisterFootprint(sint32 footprint, uint32 texture, sint32 sector);
sint32 sf_EGSDisplayProjectionAngleToDistance(sint32 a1, uint32 a2);
sint32 sf_EGSFrameLookAtPoint_WithReferenceUpDirection(uint32 frame, uint32 relative, uint32 point, uint32 a3, uint32 a4);
sint32 sf_EGSMath_VectorApplyRotationMatrix(uint32 vector, uint32 matrix, uint32 output);
uint32 sf_EGSDeviceGraphicsClearScreen(uint32 color);
sint32 sf_EGSMathINT_VectorScaleToLength(uint32 a1, sint32 a2, uint32 a3);
sint32 sf_EGSFrameCreate(sint32 a1);
sint32 sf_EGSFrameCreateNode(sint32 a1, sint32 a2);
sint32 sf_EGSFrameSetLocalAxes(sint32 a1, uint32 a2, uint32 a3, uint32 a4, uint32 a9);
sint32 sf_EGSTextureLoad(sint32 a1);
uint32 sf_EGSGeometry_GetFuzzyXZDistancePoint2Point(uint32 first, uint32 second, uint32 output);
sint32 sf_EGSGeometry_RotationMatrixToAngleYXZ(uint32 a1, uint32 a2);
uint32 sf_BillboardAnimate(uint32 billboard);
#endif
