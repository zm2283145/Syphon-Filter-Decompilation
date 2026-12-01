#include "symbol_addresses.h"
#include "game_draft.h"
#include "sf/upstream_reuse_addresses.h"
#include "sf/upstream_reuse_ram.h"

/* TODO Resolve external dependency signatures */

sint32 sf_EGSDisplayGetPointSector(uint32 a1)
{
    FUNCTION_MARKER(0x800CCCD4u, "SCUS_942.40");
    const sint32 *position = SF_DRAFT_PTR(sint32, a1);
    uint32 node = SF_UPSTREAM_R32(SF_UPSTREAM_SECTOR_LIST_HEAD_ADDR);
    while (node != 0u)
    {
        uint32 object = SF_UPSTREAM_R32(node);
        uint32 region = SF_UPSTREAM_R32(object + 16u);
        if ((SF_UPSTREAM_R32(region + 40u) & 0x1000000u) != 0u)
        {
            sint32 type = SF_UPSTREAM_RS16(SF_UPSTREAM_R32(region + 32u) + 2u);
            if (type != -1 && type != 240)
            {
                sint32 x = position[0];
                if (SF_UPSTREAM_RS32(region) < x && x < SF_UPSTREAM_RS32(region + 16u))
                {
                    sint32 z = position[2];
                    if (SF_UPSTREAM_RS32(region + 8u) < z && z < SF_UPSTREAM_RS32(region + 24u))
                        return (sint32)object;
                }
            }
        }
        node = SF_UPSTREAM_R32(node + 8u);
    }
    return 0;
}
