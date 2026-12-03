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
#ifndef LevelObjectiveComplete
#define LevelObjectiveComplete(objective) ((void)sf_subway2_call4(0x80017C24u, 1u, (uint32)(objective), 0u, 0u, 0u))
#endif
#endif

/* Authored name: SUBWAY2-read MAIN word. */
#ifdef SF_PS1_MATCHING
extern sint32 sf_subway2_word_80116AB0;
extern sint32 sf_subway2_word_8010DE88;
extern sint32 sf_subway2_word_8014787C;
extern sint32 sf_subway2_word_80147880;
#else
#ifndef sf_subway2_word_80116AB0
#define sf_subway2_word_80116AB0 (*(volatile sint32 *)sf_draft_guest_ptr(0x80116AB0u))
#endif
#ifndef sf_subway2_word_8010DE88
#define sf_subway2_word_8010DE88 (*(volatile sint32 *)sf_draft_guest_ptr(0x8010DE88u))
#endif
#ifndef sf_subway2_word_8014787C
#define sf_subway2_word_8014787C (*(volatile sint32 *)sf_draft_guest_ptr(0x8014787Cu))
#endif
#ifndef sf_subway2_word_80147880
#define sf_subway2_word_80147880 (*(volatile sint32 *)sf_draft_guest_ptr(0x80147880u))
#endif
#endif

/* Call boundaries: MAIN inventory names; sf_subway2_ObjectBombDamagedCallback binds MAP ObjectBombDamagedCallback with this caller two-word ABI. */
#ifdef SF_PS1_MATCHING
extern sint32 sub_8006BC98(sint32 a1, uint32 a2, sint32 a3, uint32 a4);
extern sint32 sub_8006BE10(sint32 a1, sint32 a2);
extern void sub_80066A74(sint16 entity, sint16 id);
extern void sf_subway2_ObjectBombDamagedCallback(sint16 entity, sint16 id);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_subway2_b2_call8(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d, uint32 e, uint32 f, uint32 g, uint32 h)
{
    uint32 words[8];
    words[0] = a;
    words[1] = b;
    words[2] = c;
    words[3] = d;
    words[4] = e;
    words[5] = f;
    words[6] = g;
    words[7] = h;
    return sf_draft_call(target, argc, words);
}
#ifndef sub_8006BC98
#define sub_8006BC98(a1, a2, a3, a4) ((sint32)sf_subway2_b2_call8(0x8006BC98u, 4u, (uint32)(a1), (uint32)(a2), (uint32)(a3), (uint32)(a4), 0u, 0u, 0u, 0u))
#endif
#ifndef sub_8006BE10
#define sub_8006BE10(a1, a2) ((sint32)sf_subway2_b2_call8(0x8006BE10u, 2u, (uint32)(a1), (uint32)(a2), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sub_80066A74
#define sub_80066A74(entity, id) ((void)sf_subway2_b2_call8(0x80066A74u, 2u, (uint32)(entity), (uint32)(id), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#ifndef sf_subway2_ObjectBombDamagedCallback
#define sf_subway2_ObjectBombDamagedCallback(entity, id) ((void)sf_subway2_b2_call8(0x80091AECu, 2u, (uint32)(entity), (uint32)(id), 0u, 0u, 0u, 0u, 0u, 0u))
#endif
#endif

#ifndef SF_PROTOTYPE_19981111
SF_API sint32 Subway2GetWord(void);
SF_API sint32 sf_Subway2GetWord(void);
SF_API void Subway2CompleteObjective(void);
SF_API void sf_Subway2CompleteObjective(void);
SF_API void Subway2StopChannels(void);
SF_API void sf_Subway2StopChannels(void);
SF_API void Subway2StartGenerators(void);
SF_API void sf_Subway2StartGenerators(void);
SF_API void Subway2BombDamaged(sint16 entity, sint16 id);
SF_API void sf_Subway2BombDamaged(sint16 entity, sint16 id);
SF_API sint32 Subway2SelectMessage(sint16 id, sint16 code);
SF_API sint32 sf_Subway2SelectMessage(sint16 id, sint16 code);
#endif
#endif
