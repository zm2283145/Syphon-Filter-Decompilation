#include "sf/recovered.h"
#include "game_draft.h"
#ifdef SF_ROOT0_CONTRACT_TEST
void sf_test_root0_note_lookup(sint32 index);
#endif
static sint32 lookup_index;
static uint32 lookup_count;
SF_TEST_EXPORT void sf_test_numeric_bind_view(const void *data,sint32 first,uint32 count)
{
    sf_numeric_bind_square_root12_view(data,first,count);
    lookup_count=0;lookup_index=0;
}
SF_TEST_EXPORT void sf_test_numeric_reset_trace(void){lookup_count=0;lookup_index=0;}
SF_TEST_EXPORT uint32 sf_test_numeric_lookup_count(void){return lookup_count;}
SF_TEST_EXPORT sint32 sf_test_numeric_lookup_index(void){return lookup_index;}
void sf_test_numeric_note_lookup(sint32 index)
{
    ++lookup_count;lookup_index=index;
#ifdef SF_ROOT0_CONTRACT_TEST
    sf_test_root0_note_lookup(index);
#endif
}
