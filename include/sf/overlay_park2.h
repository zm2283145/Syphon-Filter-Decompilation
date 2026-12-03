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

#ifndef SF_PROTOTYPE_19981111
SF_API void Park2InitState(void);
SF_API void sf_Park2InitState(void);
#endif
#endif
