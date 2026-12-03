#ifndef SF_PATH_POINT_GUEST_H
#define SF_PATH_POINT_GUEST_H

#include "sf/recovered.h"

#ifdef SF_PS1_MATCHING
#define r_u32(address) SF_UPSTREAM_R32(address)
#define sf_draft_guest_address(pointer) SF_UPSTREAM_GUEST_ADDRESS(pointer)
sint32 sub_800229F0(sint32 actor, sint32 point, uint32 output);
sint32 sf_EGSFrameSetPosition(sint32 frame, sint32 relative, sint32 position);
#endif

#endif
