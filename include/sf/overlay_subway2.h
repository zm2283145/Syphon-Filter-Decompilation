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

/* Authored name: SUBWAY2 static byte. */
#ifdef SF_PS1_MATCHING
extern uint8 sf_subway2_byte_801478C4;
#else
#define sf_subway2_byte_801478C4 (*(volatile uint8 *)sf_draft_guest_ptr(0x801478C4u))
#endif

/* Call boundary: prototype SIPHON.MAP name. */
#ifdef SF_PS1_MATCHING
extern void LevelObjectiveComplete(sint32 objective);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_subway2_call4(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d)
{
    uint32 words[4];
    words[0] = a;
    words[1] = b;
    words[2] = c;
    words[3] = d;
    return sf_draft_call(target, argc, words);
}
#define LevelObjectiveComplete(objective) ((void)sf_subway2_call4(0x80017C24u, 1u, (uint32)(objective), 0u, 0u, 0u))
#endif

#ifndef SF_PROTOTYPE_19981111
SF_API sint32 Subway2GetWord(void);
SF_API sint32 sf_Subway2GetWord(void);
SF_API void Subway2CompleteObjective(void);
SF_API void sf_Subway2CompleteObjective(void);
#endif
#endif
