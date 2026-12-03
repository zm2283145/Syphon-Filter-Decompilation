#ifndef SF_GAME_CONTROL_CALLERS_H
#define SF_GAME_CONTROL_CALLERS_H

#include <stdint.h>

#ifdef SF_PROTOTYPE_19981111
#define SF_GS_ADD_CAMERA 0x8010f710u
#define SF_GS_ADD_SNIPER_CAMERA 0x801368e0u
#define SF_GS_ADD_SNIPER_MODE 0x8010f7f8u
#define SF_RADAR_ENABLED_ADDRESS 0x8010f887u
#define SF_CAS_OBJECT_WORD_ADDRESS 0x8010f660u
#else
#define SF_GS_ADD_CAMERA 0x80115d84u
#define SF_GS_ADD_SNIPER_CAMERA 0x8013c730u
#define SF_GS_ADD_SNIPER_MODE 0x80115e80u
#define SF_RADAR_ENABLED_ADDRESS 0x80115f17u
#define SF_CAS_OBJECT_WORD_ADDRESS 0x80115cccu
#endif

#ifdef SF_PS1_MATCHING
#include "sf/recovered.h"
extern uint32_t gSniperMode;
extern uint8_t sf_lower_radar_enabled_byte;
#define SF_CONTROL_MODE gSniperMode
#define SF_RADAR_ENABLED sf_lower_radar_enabled_byte
#define SF_CAS_WORD(address) (*(uint32_t *)(uint32_t)(address))
#define SF_CAS_HALF(address) (*(int16_t *)(uint32_t)(address))
#define SF_CAS_GUEST_OBJECT_BASE ((uint32_t)gameObjectsInfo)
#define SF_CAS_GUEST_GET_HA EGSDisplayGetHAWithType
#else
#define SF_CONTROL_MODE (*(uint32_t *)sf_draft_guest_ptr(SF_GS_ADD_SNIPER_MODE))
#define SF_RADAR_ENABLED (*(uint8_t *)sf_draft_guest_ptr(SF_RADAR_ENABLED_ADDRESS))
#define SF_CAS_WORD(address) (*(uint32_t *)sf_draft_guest_ptr((uint32_t)(address)))
#define SF_CAS_HALF(address) (*(int16_t *)sf_draft_guest_ptr((uint32_t)(address)))
#define SF_CAS_GUEST_OBJECT_BASE SF_CAS_WORD(SF_CAS_OBJECT_WORD_ADDRESS)
#define SF_CAS_GUEST_GET_HA sf_EGSDisplayGetHAWithType
#endif

#define SF_CAS_GUEST_OBJECT_STATE(index) SF_CAS_WORD(SF_CAS_GUEST_OBJECT_BASE + 76u * (uint32_t)(index) + 0x34u)

int32_t sf_EGSDisplayAddAnim(int32_t display, int32_t animation);

/* Observed caller boundaries, not implementations of the original providers. */
uint32_t sf_lower_player_foot_request(int32_t first, uint32_t second,
                                    uint32_t third, uint32_t foot);
uint32_t sf_lower_stop_song_request(uint32_t kind, uint32_t channel);
uint32_t sf_lower_sniper_mode_request(uint32_t enabled);
uint32_t sf_lower_radar_remove_request(void);
uint32_t sf_lower_radar_add_request(void);

#ifdef SF_PS1_MATCHING
uint32_t sf_lower_player_jump_request(uint32_t state, uint32_t first,
                                      uint32_t second, uint32_t third);
#else
uint32_t sf_draft_call(uint32_t target, uint32_t argc, const uint32_t *args);
static __inline uint32_t sf_lower_player_jump_request(uint32_t state, uint32_t first,
                                                      uint32_t second, uint32_t third)
{
    uint32_t words[4];
    words[0] = state;
    words[1] = first;
    words[2] = second;
    words[3] = third;
#ifdef SF_PROTOTYPE_19981111
    return sf_draft_call(0x800265fcu, 4u, words);
#else
    return sf_draft_call(0x800246c0u, 4u, words);
#endif
}
#endif

#endif
