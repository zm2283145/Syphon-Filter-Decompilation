/* SF1 unit: sdk_frame part 1 of 2 */
#include "sf/recovered.h"

void GsInitCoordinate2(uint32_t parent,uint32_t output_word)
{
#ifdef SF_PS1_MATCHING
    SfGsCoordinate80 *output = SF_GS_COORDINATE(output_word);
    output->matrix04 = GsIDMATRIX;
#else
    volatile SfGsCoordinate80 *output = SF_GS_COORDINATE(output_word);
    uint32_t first = GsIDMATRIX.words[0];
    uint32_t second = GsIDMATRIX.words[1];
    uint32_t third = GsIDMATRIX.words[2];
    /* Preserve the original three/three/two-word copy order for overlapping RAM. */
    output->matrix04.words[0] = first;
    output->matrix04.words[1] = second;
    output->matrix04.words[2] = third;
    first = GsIDMATRIX.words[3];
    second = GsIDMATRIX.words[4];
    third = GsIDMATRIX.words[5];
    output->matrix04.words[3] = first;
    output->matrix04.words[4] = second;
    output->matrix04.words[5] = third;
    first = GsIDMATRIX.words[6];
    second = GsIDMATRIX.words[7];
    output->matrix04.words[6] = first;
    output->matrix04.words[7] = second;
#endif
    output->parent72 = parent;
    output->flags00 = 0;
    if (parent >= 2u)
        SF_GS_COORDINATE(output->parent72)->child76 = output_word;
}


