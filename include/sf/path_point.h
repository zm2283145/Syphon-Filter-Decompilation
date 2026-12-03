#ifndef SF_PATH_POINT_H
#define SF_PATH_POINT_H

#include "sf/recovered.h"

#ifndef SF_PROTOTYPE_19981111
#ifdef SF_PS1_MATCHING
#define SF_PATH_INPUT_WORD(pointer, offset) (*(uint32_t *)((uint8_t *)(pointer) + (offset)))
#define SF_PATH_WORD(address) (*(uint32_t *)(uintptr_t)(uint32_t)(address))
#define SF_PATH_FRAME(address) ((SfFrame *)(uintptr_t)(uint32_t)(address))
#else
#define SF_PATH_INPUT_WORD(pointer, offset) (*(volatile uint32_t *)((uint8_t *)(pointer) + (offset)))
#define SF_PATH_WORD(address) (*(volatile uint32_t *)sf_draft_guest_ptr((uint32_t)(address)))
#define SF_PATH_FRAME(address) ((SfFrame *)sf_draft_guest_ptr((uint32_t)(address)))
#endif

/* Authored three-slot transport, not the original provider's C declaration. */
SF_API uint32_t sf_lower_path_coordinate(void *actor, uint32_t point, SfVector3 *output);
SF_API int32_t PathSetPositionToPoint(void *actor, uint32_t point);
#endif

#endif
