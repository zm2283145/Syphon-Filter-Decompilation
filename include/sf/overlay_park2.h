#ifndef SF_OVERLAY_PARK2_H
#define SF_OVERLAY_PARK2_H
#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"

/* Authored names: PARK2-written main RAM words without a confirmed prototype MAP symbol. */
#ifdef SF_PS1_MATCHING
extern uint8 sf_park2_byte_8012ADB0;
extern sint32 sf_park2_word_8012ADBC;
extern sint32 sf_park2_word_8012ADC0;
#else
#define sf_park2_byte_8012ADB0 (*(volatile uint8 *)sf_draft_guest_ptr(0x8012ADB0u))
#define sf_park2_word_8012ADBC (*(volatile sint32 *)sf_draft_guest_ptr(0x8012ADBCu))
#define sf_park2_word_8012ADC0 (*(volatile sint32 *)sf_draft_guest_ptr(0x8012ADC0u))
#endif

/* Authored name: PARK2-read MAIN word. */
#ifdef SF_PS1_MATCHING
extern sint32 sf_park2_word_80116AB0;
#else
#define sf_park2_word_80116AB0 (*(volatile sint32 *)sf_draft_guest_ptr(0x80116AB0u))
#endif

/* Call boundary: prototype SIPHON.MAP name. */
#ifdef SF_PS1_MATCHING
extern sint32 ObjectBombDamagedCallback(sint16 entity);
#else
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
static __inline uint32 sf_park2_call4(uint32 target, uint32 argc, uint32 a, uint32 b, uint32 c, uint32 d)
{
    uint32 words[4];
    words[0] = a;
    words[1] = b;
    words[2] = c;
    words[3] = d;
    return sf_draft_call(target, argc, words);
}
#define ObjectBombDamagedCallback(entity) ((sint32)sf_park2_call4(0x80091AECu, 1u, (uint32)(entity), 0u, 0u, 0u))
#endif

#ifndef SF_PROTOTYPE_19981111
SF_API void Park2InitState(void);
SF_API void sf_Park2InitState(void);
SF_API void Park2BombDamaged(sint16 entity, sint16 id);
SF_API void sf_Park2BombDamaged(sint16 entity, sint16 id);
#endif
#endif
