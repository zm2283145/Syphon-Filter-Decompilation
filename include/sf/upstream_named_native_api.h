#ifndef SF_UPSTREAM_NAMED_NATIVE_API_H
#define SF_UPSTREAM_NAMED_NATIVE_API_H
#include <stdint.h>
SF_API int32_t SetGlobalExcite(uint8_t a1);
SF_API int32_t GetGlobalExcite(void);
SF_API int32_t SysSetMusicExciteLevel(uint8_t a1);
SF_API int32_t SysUpdateMusicExciteLevel(int32_t a1);
SF_API uint32_t EGSMemAvail(void);
SF_API uint32_t EGSMemInit(uint32_t address);
SF_API uint32_t FindSoundBlockByID(int32_t key);
SF_API int32_t FindSoundBlockByNum(int32_t key);
SF_API int32_t FindMIDIByID(int16_t sequence_id);
SF_API uint32_t FindMIDIDesc(int32_t key);
SF_API int32_t JoystickIsDirInputDeactivated(void);
SF_API void UnpauseTerrainStream(void);
SF_API uint32_t ClearMIDIMuteStatus(void);
SF_API int32_t EGSDisplayGetPointSector(uint32_t a1);
SF_API int32_t GameCameraGetPrimaryGobj(void);
SF_API void JoystickActivate(void);
SF_API void JoystickDeactivateMenu(int8_t value);
SF_API int32_t MovementBasicInfoReset(uint32_t a1, uint32_t a2);
SF_API int32_t GameSysIsTime(int32_t a1, uint32_t a2);
SF_API int32_t getShift(int32_t a1);
SF_API void JoystickDirInputDeactivate(uint32_t value, int8_t flag);
SF_API uint32_t _spu_getInTransfer(void);
SF_API void EGSDisplayPointSourceFrame(int32_t a1, int32_t a2);
SF_API void EGSDisplayFlashlightFrame(int32_t a1, int32_t a2, uint32_t a3);
SF_API int32_t EGSDisplayDeleteMovie(int32_t a1);
SF_API int32_t EGSDisplayFogOn(int32_t a1);
SF_API void EGSDisplayPointSourceInit(int32_t a1);
SF_API void EGSDisplayPointSourceParams(int32_t a1, int16_t a2, int32_t a3);
SF_API void EGSDisplayFlashlightParams(uint32_t a1, int32_t a2, int32_t a3, int32_t a4);
SF_API int32_t EndFlash(int32_t a1);
SF_API int32_t EGSDisplayBuildLineF(uint32_t a1, int32_t a2, int32_t a3, int32_t a4);
SF_API int32_t EGSDisplayBuildPoly3F(uint32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a9);
SF_API int32_t EGSDisplayBuildLineG(uint32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a9);
SF_API int32_t JoystickGobjIsInFullRetreat(int32_t a1);
SF_API int32_t EGSDisplaySetFogColor(uint32_t a1, uint32_t a2);
SF_API int32_t EGSDisplayFlashlightInit(uint32_t a1);
SF_API int32_t EGSDisplayBuildPoly3G(uint32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a9, int32_t a10, int32_t a11);
SF_API int32_t EGSDisplayBuildPoly4F(uint32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a9, int32_t a10);
SF_API int32_t AddFaceToFaceList(uint32_t object, uint32_t node);
SF_API int32_t EGSDisplayGetHAWithType(int32_t a1, int32_t a2);
SF_API void SaveObjectivesNTimersClear(void);
SF_API int32_t EGSDisplayBuildPoly4G(uint32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a9, int32_t a10, int32_t a11, int32_t a12, int32_t a13);
SF_API int32_t EGSGeometry_GetFuzzyDistancePoint2Point(uint32_t a1, uint32_t a2, uint32_t a3);
SF_API int32_t MovementGobjUpdateMovement(int32_t a1, uint32_t a2, uint32_t a3);
SF_API int32_t MovementBasicInfoUpdateCurrent(uint32_t a1);
#endif
