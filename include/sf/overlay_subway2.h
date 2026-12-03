#ifndef SF_OVERLAY_SUBWAY2_H
#define SF_OVERLAY_SUBWAY2_H
#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"

/* Authored name: SUBWAY2 static data word without a prototype MAP symbol. */
#ifdef SF_PS1_MATCHING
extern sint32 sf_subway2_word_80147878;
#else
#define sf_subway2_word_80147878 (*(volatile sint32 *)sf_draft_guest_ptr(0x80147878u))
#endif

#ifndef SF_PROTOTYPE_19981111
SF_API sint32 Subway2GetWord(void);
SF_API sint32 sf_Subway2GetWord(void);
#endif
#endif
