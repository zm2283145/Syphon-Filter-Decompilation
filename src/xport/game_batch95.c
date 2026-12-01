#include "symbol_addresses.h"
#include "game_draft.h"
#include "sf/recovered.h"

sint32 sf_EGSDeviceGraphicsGetDrawingEnvironment(uint32 *descriptor_output)
{
    FUNCTION_MARKER(0x800D8B38u, "SCUS_942.40");
    *descriptor_output = SF_DRAWENV_WORD;
    return 0;
}
