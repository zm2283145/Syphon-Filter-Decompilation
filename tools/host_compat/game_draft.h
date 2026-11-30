#ifndef SF_TEST_GAME_DRAFT_H
#define SF_TEST_GAME_DRAFT_H
#include <stdint.h>
#include <stddef.h>
#include "../../src/xport/symbol_addresses.h"
#include "../../src/xport/recovered_addresses.h"
typedef uint8_t uint8;
typedef uint16_t uint16;
typedef uint32_t uint32;
typedef int32_t sint32;
typedef int8_t sint8;
#define SF_DRAFT_PTR(type, address) ((type *)sf_draft_guest_ptr((uint32)(address)))
#define FUNCTION_MARKER(address, binary) ((void)0)
#if defined(_WIN32)
#define SF_TEST_EXPORT __declspec(dllexport)
#else
#define SF_TEST_EXPORT
#endif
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
SF_TEST_EXPORT uint32 sf_draft_guest_address(const void *pointer);
sint32 sf_sub_8001B584(sint32 context, sint32 enabled, sint8 option);
SF_TEST_EXPORT sint32 sf_sub_8001C838(sint32 mode, sint8 enabled);
SF_TEST_EXPORT sint32 sf_GameSysJoystickSetMode(sint32 mode);
SF_TEST_EXPORT sint32 sf_GameSysJoystickGetMode(void);
SF_TEST_EXPORT sint32 sf_GameCameraGetMode(void);
SF_TEST_EXPORT sint32 sf_GameCameraGetAction(void);
SF_TEST_EXPORT uintptr_t sf_test_joystick_control_address(void);
SF_TEST_EXPORT void sf_test_set_joystick_table(uint32 address);
SF_TEST_EXPORT uint32 sf_test_joystick_record_stride(void);
SF_TEST_EXPORT uint32 sf_test_joystick_state_offset(void);
SF_TEST_EXPORT void sf_test_configure_mode_dependencies(uint32 mutation_flags, uint32 camera, sint32 mode, uint32 apply_result, uint32 finish_result);
SF_TEST_EXPORT uint32 sf_test_mode_event_count(void);
SF_TEST_EXPORT uint32 sf_test_mode_event_field(uint32 index, uint32 field);
#endif
