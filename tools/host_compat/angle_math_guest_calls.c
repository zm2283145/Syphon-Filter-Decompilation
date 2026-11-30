/* Translate only the pointer argument; SDK ratan2 forwards two signed words. */
#include "sf/recovered.h"
#include "game_draft.h"
#ifdef SF_MAGNITUDE_CONTRACT_TEST
sint32 sf_EGSMathFIX_VectorGetXZComponent(uint32 input,uint32 output)
{return EGSMathFIX_VectorGetXZComponent(SF_DRAFT_PTR(SfOffset4,input),SF_DRAFT_PTR(sint32,output));}
#endif
sint32 sf_ratan2(sint32 first,sint32 second)
{return ratan2(first,second);}
