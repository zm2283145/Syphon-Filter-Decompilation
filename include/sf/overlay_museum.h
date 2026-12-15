#ifndef SF_OVERLAY_MUSEUM_H
#define SF_OVERLAY_MUSEUM_H
#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"

/* MUSEUM.OVL (US retail, load 0x80146630). gPlayerOffset, gMissionFailed and
 * gLevelSpecificNpcID, gWeaponInfo, gameObjectsInfo, SysStopSong, SysPlaySong,
 * SysExeTickQueueTimer and ObjectDoMovieEx are SIPHON.MAP names; routine names are authored. */
#define SF_MUSEUM_PLAYER_OFFSET_ADDRESS 0x80116AB0u
#define SF_MUSEUM_MISSION_FAILED_ADDRESS 0x80116B24u
#define SF_MUSEUM_NPC_ID_ADDRESS 0x80116AAEu

/* Authored minimum view of the 76-byte gameObjectsInfo record: link index at
 * +0x30 (-1 = none) and its object pointer at +0x34; mode word at +0x28. */
#ifndef SF_OVERLAY_OBJECT76_DEFINED
#define SF_OVERLAY_OBJECT76_DEFINED
typedef struct SfOverlayObject76 { uint8 opaque00[40]; sint32 mode_28; uint8 opaque2c[4]; sint32 link_30; uint32 gobj_34; uint8 opaque38[20]; } SfOverlayObject76;
#endif
typedef struct SfWeaponInfo32 { uint8 opaque00[12]; uint32 flags_0c; uint8 opaque10[16]; } SfWeaponInfo32;
#define SF_MUSEUM_OBJECTS_INFO_ADDRESS 0x80115CCCu
#define SF_MUSEUM_WEAPON_INFO_ADDRESS 0x8010C384u
#define SF_MUSEUM_MOVIE_DATA_ADDRESS 0x8014693Cu   /* authored view */

#ifdef SF_PS1_MATCHING
/* PS1-matching bindings only; host/port adapters for these callees are pending. */
extern sint32 gPlayerOffset;
extern uint8 gMissionFailed;
extern sint16 gLevelSpecificNpcID;
void MuseumNpcInteraction(sint16 event); /* authored; MUSEUM 0x80146A78 */
void LevelReportMissionFailed(void);
void SysPlaySong(sint32 song, sint32 channel, sint32 first, sint32 second);
void SysStopSong(sint32 kind, sint32 channel);
void sf_MuseumNpcInteraction(sint16 event);
void sf_LevelReportMissionFailed(void);
extern SfWeaponInfo32 gWeaponInfo[];
extern uint8 MuseumMovieData[];   /* authored */
void SysExeTickQueueTimer(void (*callback)(sint16), sint32 ticks, sint32 argument);
void ObjectDoMovieEx(void *movie, sint32 mode, sint32 first, sint32 second);
void sf_SysExeTickQueueTimer(void (*callback)(sint16), sint32 ticks, sint32 argument);
void sf_ObjectDoMovieEx(uint32 movie, sint32 mode, sint32 first, sint32 second);
#define SF_MUSEUM_MOVIE_DATA_GUEST ((uint32)MuseumMovieData)
#define SF_MUSEUM_WEAPON_INFO_VIEW gWeaponInfo
#else
#define SF_MUSEUM_MOVIE_DATA_GUEST SF_MUSEUM_MOVIE_DATA_ADDRESS
#define SF_MUSEUM_WEAPON_INFO_VIEW SF_DRAFT_PTR(SfWeaponInfo32, SF_MUSEUM_WEAPON_INFO_ADDRESS)
void sf_SysPlaySong(sint32 song, sint32 channel, sint32 first, sint32 second);
void sf_SysStopSong(sint32 kind, sint32 channel);
#endif

#ifndef SF_PROTOTYPE_19981111
SF_API void MuseumOnPlayerContact(sint16 entity, sint16 player);
SF_API void MuseumStopSong12(void);
SF_API sint32 MuseumMissionNotFailed(void);
SF_API void MuseumNoOp(void);
SF_API void MuseumPlaySong12(void);
SF_API void MuseumQueueNpcInteraction(sint16 entity);
SF_API sint32 MuseumLinkedObjectReady(sint16 index);
SF_API void MuseumNpcStartMovie(sint16 entity);
SF_API void MuseumWeaponCheck(sint32 unused, sint16 weapon);
SF_API sint32 MuseumObjectMode(sint16 index);
SF_API void sf_MuseumOnPlayerContact(sint16 entity, sint16 player);
SF_API void sf_MuseumStopSong12(void);
SF_API sint32 sf_MuseumMissionNotFailed(void);
SF_API void sf_MuseumNoOp(void);
SF_API void sf_MuseumPlaySong12(void);
SF_API void sf_MuseumQueueNpcInteraction(sint16 entity);
SF_API sint32 sf_MuseumLinkedObjectReady(sint16 index);
SF_API void sf_MuseumNpcStartMovie(sint16 entity);
SF_API void sf_MuseumWeaponCheck(sint32 unused, sint16 weapon);
SF_API sint32 sf_MuseumObjectMode(sint16 index);
#endif
#endif
