#ifndef SF_OVERLAY_BASEEXT_H
#define SF_OVERLAY_BASEEXT_H
#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"

/* BASEEXT.OVL (US retail, load 0x80146630). Names come from the prototype
 * SIPHON.MAP where a counterpart exists (BaseextAlert, SysPlayXA,
 * SaveInternalTimer, LevelObjectiveComplete, EGSDisplayFlashlightInit/Params,
 * ParticleGroupFree, SysStopSong, SysPlaySong, gObjectivesIncompleteMsg, gMissionFailed, gSystemTick,
 * gameObjectsInfo, gameObjectsModelInfo). Other names are authored; sub_
 * names follow config/retail_function_inventory.json. Parameter types are
 * observed native views, not original declarations. */
#define SF_BASEEXT_OBJECTIVES_INCOMPLETE_MSG_ADDRESS 0x80116304u
#define SF_BASEEXT_MISSION_FAILED_ADDRESS 0x80116B24u
#define SF_BASEEXT_SYSTEM_TICK_ADDRESS 0x801169A4u
#define SF_BASEEXT_OBJECTS_INFO_ADDRESS 0x80115CCCu
#define SF_BASEEXT_MODEL_INFO_ADDRESS 0x80116B98u
#define SF_BASEEXT_PARTICLE_GROUP_ADDRESS 0x80116B80u     /* authored view */
#define SF_BASEEXT_CLASS88_TEXT_ADDRESS 0x8014AEBCu       /* authored view */
#define SF_BASEEXT_CLASS29_124_TEXT_ADDRESS 0x8014AEC4u   /* authored view */
#define SF_BASEEXT_ALERT_TICK_ADDRESS 0x8014BAACu         /* authored view */

/* Authored minimum view of the 76-byte gameObjectsInfo record: link index at
 * +0x30 (-1 = none) and its object pointer at +0x34; mode word at +0x28. */
typedef struct SfOverlayObject76 { uint8 opaque00[40]; sint32 mode_28; uint8 opaque2c[4]; sint32 link_30; uint32 gobj_34; uint8 opaque38[20]; } SfOverlayObject76;

#ifdef SF_PS1_MATCHING
/* PS1-matching bindings only; host/port adapters for these callees are pending. */
extern const uint8 *gObjectivesIncompleteMsg;
extern uint8 gMissionFailed;
extern uint32 gSystemTick;
extern void *BaseextParticleGroup;           /* authored */
extern const uint8 *BaseextClass88Text;      /* authored */
extern const uint8 *BaseextClass29Or124Text; /* authored */
extern uint32 BaseextAlertTick;              /* authored */
void SysPlayXA(sint16 track, const void *entity, sint32 force);
void SaveInternalTimer(uint32 value);
void LevelObjectiveComplete(sint16 objective);
void BaseextProcessObjects(sint32 mode);     /* authored; BASEEXT 0x801477E4 */
void BaseextObjectAction(sint16 object, sint16 action, sint32 mode); /* authored; BASEEXT 0x8014731C */
void sub_8005653C(sint32 value, sint32 byte);
void SysStopSong(sint32 kind, sint32 channel);
void ParticleGroupFree(void *group);
void SysPlaySong(sint32 song, sint32 channel, sint32 first, sint32 second);
SF_API int32_t EGSDisplayFlashlightInit(uint32_t a1);
SF_API void EGSDisplayFlashlightParams(uint32_t a1, int32_t a2, int32_t a3, int32_t a4);
void sf_SysPlayXA(sint16 track, uint32 entity, sint32 force);
void sf_SaveInternalTimer(uint32 value);
void sf_LevelObjectiveComplete(sint16 objective);
void sf_BaseextProcessObjects(sint32 mode);
void sf_BaseextObjectAction(sint16 object, sint16 action, sint32 mode);
void sf_sub_8005653C(sint32 value, sint32 byte);
void sf_SysStopSong(sint32 kind, sint32 channel);
void sf_ParticleGroupFree(uint32 group);
void sf_SysPlaySong(sint32 song, sint32 channel, sint32 first, sint32 second);
sint32 sf_EGSDisplayFlashlightInit(uint32 light);
void sf_EGSDisplayFlashlightParams(uint32 light, sint32 first, sint32 second, sint32 third);
#endif

#ifndef SF_PROTOTYPE_19981111
SF_API const uint8 *BaseextObjectivesIncomplete(sint16 entity, sint16 action);
SF_API const uint8 *BaseextGetObjectText(sint16 index, sint16 ignored);
SF_API void BaseextCompleteObjective1(sint16 entity);
SF_API void BaseextAlert(void);
SF_API void BaseextConfigureFlashlight(sint32 ignored, uint32 *light);
SF_API sint32 BaseextGetValue28(void);
SF_API void BaseextForwardByteArg(sint32 value, uint8 byte);
SF_API void BaseextStopSong15(void);
SF_API void BaseextForwardObjectAction(sint16 object, sint16 action);
SF_API void BaseextPlaySong15(void);
SF_API sint32 BaseextLinkedObjectFlag5(sint16 index);
SF_API uint32 sf_BaseextObjectivesIncomplete(sint16 entity, sint16 action);
SF_API uint32 sf_BaseextGetObjectText(sint16 index, sint16 ignored);
SF_API void sf_BaseextCompleteObjective1(sint16 entity);
SF_API void sf_BaseextAlert(void);
SF_API void sf_BaseextConfigureFlashlight(sint32 ignored, uint32 light);
SF_API sint32 sf_BaseextGetValue28(void);
SF_API void sf_BaseextForwardByteArg(sint32 value, uint8 byte);
SF_API void sf_BaseextStopSong15(void);
SF_API void sf_BaseextForwardObjectAction(sint16 object, sint16 action);
SF_API void sf_BaseextPlaySong15(void);
SF_API sint32 sf_BaseextLinkedObjectFlag5(sint16 index);
#endif
#endif
