/* Typed production boundary; SquareRoot0 remains explicitly unverified.
 * Keep the existing raw sub_800EAC44 definition/callers unchanged: it retains
 * the port's GTE state effects, outside the canonical scalar-only recovery. */
#include "game_draft.h"
#ifndef SF_TEST_EXPORT
#define SF_TEST_EXPORT
#endif
uint32 sub_800EA904(sint32 value);
SF_TEST_EXPORT sint32 sf_SquareRoot0(sint32 value)
{return (sint32)sub_800EA904(value);}
