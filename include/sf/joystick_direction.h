#ifndef SF_JOYSTICK_DIRECTION_H
#define SF_JOYSTICK_DIRECTION_H

#include <stdint.h>

#ifndef SF_PROTOTYPE_19981111
#ifdef SF_PS1_MATCHING
extern uint32_t sf_lower_joy_direction_base;
#define SF_JOY_DIRECTION_BASE sf_lower_joy_direction_base
#define SF_JOY_DIRECTION_WORD(address) (*(uint32_t *)(uintptr_t)(uint32_t)(address))
#else
#define SF_JOY_DIRECTION_WORD(address) (*(volatile uint32_t *)sf_draft_guest_ptr((uint32_t)(address)))
#define SF_JOY_DIRECTION_BASE SF_JOY_DIRECTION_WORD(0x8010bb9cu)
#endif
#endif

#endif
