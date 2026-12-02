#include "game_draft.h"

sint32 sf_EGSCameraGetFrame(uint32 frame)
{
    FUNCTION_MARKER(0x800CACC8u, "SCUS_942.40");
#ifdef SF_PROTOTYPE_19981111
    uint32 camera = 0x8012d840u;
#else
    uint32 camera = 0x8012d698u;
#endif
    *SF_DRAFT_PTR(uint32, frame) = *SF_DRAFT_PTR(uint32, camera);
    return 0;
}

void sf_EGSDisplaySetAmbientLight(uint32 red, uint32 green, uint32 blue)
{
    FUNCTION_MARKER(0x800CD7E8u, "SCUS_942.40");
#ifdef SF_PROTOTYPE_19981111
    uint32 ambient = 0x800cdaf8u;
#else
    uint32 ambient = 0x800d37f4u;
#endif
    *SF_DRAFT_PTR(uint32, ambient) = (blue << 16) + (green << 8) + red;
}
