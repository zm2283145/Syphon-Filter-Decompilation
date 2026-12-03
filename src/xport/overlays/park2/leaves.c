/* Authored PARK2 overlay grouping; original translation units/types unknown. */
#include "sf/overlay_park2.h"

/* Authored name; no prototype MAP counterpart. */
void sf_Park2InitState(void)
{
    sf_park2_byte_8012ADB0 = 1;
    sf_park2_word_8012ADBC = 2;
    sf_park2_word_8012ADC0 = 2;
}

/* Authored name; no prototype MAP counterpart. */
void sf_Park2BombDamaged(sint16 entity, sint16 id)
{
    if (id == sf_park2_word_80116AB0)
        ObjectBombDamagedCallback(entity);
}
