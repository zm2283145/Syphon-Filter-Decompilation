#include "game_draft.h"
void sf_EGSAnimSetReferenceAnim(uint32 reference_animation)
{
    FUNCTION_MARKER(0x800CB554u,"SCUS_942.40");
#ifdef SF_PROTOTYPE_19981111
    const uint32 field=0x8012D8DCu;
#else
    const uint32 field=0x8012D734u;
#endif
    *SF_DRAFT_PTR(uint32,field)=reference_animation;
}
uint32 sf_EGSDisplayGetDefaultCamera(void)
{
    FUNCTION_MARKER(0x800CB544u,"SCUS_942.40");
#ifdef SF_PROTOTYPE_19981111
    return 0x8012D840u;
#else
    return 0x8012D698u;
#endif
}
void sf_EGSDisplayRegisterScrimModel(uint32 model)
{
    FUNCTION_MARKER(0x800CB564u,"SCUS_942.40");
#ifdef SF_PROTOTYPE_19981111
    const uint32 field=0x8010FE30u;
#else
    const uint32 field=0x801164DCu;
#endif
    *SF_DRAFT_PTR(uint32,field)=model;
}
