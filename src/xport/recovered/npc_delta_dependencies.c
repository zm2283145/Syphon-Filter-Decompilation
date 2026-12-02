/* Reuse the existing production GTE boundary, preserving both address words.
 * Neither this forwarding adapter nor the GTE algorithm earns matching credit. */
#include "game_draft.h"
#include "sf/recovered.h"

sint32 GTEMath_VectorNormal(uint32 vector, uint32 output)
{
    return (sint32)sf_transform_normalize_guest(vector, output);
}
