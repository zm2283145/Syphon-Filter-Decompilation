#ifndef SF_DAMAGE_CONTROLS_H
#define SF_DAMAGE_CONTROLS_H

#include <stdint.h>

#ifdef SF_PROTOTYPE_19981111
#define SF_DAMAGE_HOOK_ADDRESS 0x8010f984u
#define SF_DAMAGE_TABLE_ADDRESS 0x8010f660u
#elif defined(SF_VERSION_NTSC_J)
#define SF_DAMAGE_HOOK_ADDRESS 0x801167d4u
#define SF_DAMAGE_TABLE_ADDRESS 0x801164ccu
#elif defined(SF_VERSION_PAL_E)
#define SF_DAMAGE_HOOK_ADDRESS 0x80116c64u
#define SF_DAMAGE_TABLE_ADDRESS 0x8011695cu
#elif defined(SF_VERSION_PAL_F)
#define SF_DAMAGE_HOOK_ADDRESS 0x80116848u
#define SF_DAMAGE_TABLE_ADDRESS 0x80116540u
#elif defined(SF_VERSION_PAL_G)
#define SF_DAMAGE_HOOK_ADDRESS 0x801168b8u
#define SF_DAMAGE_TABLE_ADDRESS 0x801165b0u
#elif defined(SF_VERSION_PAL_I)
#define SF_DAMAGE_HOOK_ADDRESS 0x80116cacu
#define SF_DAMAGE_TABLE_ADDRESS 0x801169a4u
#elif defined(SF_VERSION_PAL_S)
#define SF_DAMAGE_HOOK_ADDRESS 0x80116da4u
#define SF_DAMAGE_TABLE_ADDRESS 0x80116a9cu
#else
#define SF_DAMAGE_HOOK_ADDRESS 0x80116010u
#define SF_DAMAGE_TABLE_ADDRESS 0x80115cccu
#endif

#ifdef SF_PS1_MATCHING
extern uint32_t sf_lower_damage_destroy_hook_word;
#define SF_DAMAGE_HOOK sf_lower_damage_destroy_hook_word
#define SF_DAMAGE_WORD(a) (*(uint32_t *)(uintptr_t)(uint32_t)(a))
#define SF_DAMAGE_BYTE(a) (*(uint8_t *)(uintptr_t)(uint32_t)(a))
#define SF_DAMAGE_HALF(a) (*(int16_t *)(uintptr_t)(uint32_t)(a))
/* This caller loads the canonical table word absolutely, not GP-relative. */
#define SF_DAMAGE_GUEST_BASE SF_DAMAGE_WORD(SF_DAMAGE_TABLE_ADDRESS)
#define SF_DAMAGE_OBJECT_STATE(index) SF_DAMAGE_GUEST_OBJECT_STATE(index)
#define SF_DAMAGE_CALL(target,index,reason) (((uint32_t (*)(int16_t,int16_t))(uintptr_t)(target))((index),(reason)))
#else
uint32_t sf_draft_call(uint32_t target, uint32_t argc, const uint32_t *args);
#define SF_DAMAGE_WORD(a) (*(volatile uint32_t *)sf_draft_guest_ptr((uint32_t)(a)))
#define SF_DAMAGE_BYTE(a) (*(volatile uint8_t *)sf_draft_guest_ptr((uint32_t)(a)))
#define SF_DAMAGE_HALF(a) (*(volatile int16_t *)sf_draft_guest_ptr((uint32_t)(a)))
#define SF_DAMAGE_HOOK SF_DAMAGE_WORD(SF_DAMAGE_HOOK_ADDRESS)
#define SF_DAMAGE_OBJECT_STATE(index) (*(volatile uint32_t *)((volatile uint8_t *)SF_LEVEL_MATRIX_RECORD(index) + 0x34u))
#define SF_DAMAGE_GUEST_BASE SF_DAMAGE_WORD(SF_DAMAGE_TABLE_ADDRESS)
static __inline uint32_t sf_damage_destroy_request(uint32_t target, int16_t index, int16_t reason)
{
    uint32_t words[2];
    words[0] = (uint32_t)(int32_t)index;
    words[1] = (uint32_t)(int32_t)reason;
    return sf_draft_call(target, 2u, words);
}
#define SF_DAMAGE_CALL sf_damage_destroy_request
#endif

#define SF_DAMAGE_GUEST_OBJECT_STATE(index) SF_DAMAGE_WORD(SF_DAMAGE_GUEST_BASE + 76u * (uint32_t)(index) + 0x34u)

#endif
