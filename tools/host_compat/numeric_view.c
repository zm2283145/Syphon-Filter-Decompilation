/* Read-only external view. The caller must verify supplied original EXE/data
 * hashes before binding and retain storage lifetime. No payload is embedded. */
#include "game_draft.h"
#include <stdint.h>
static const sint16 *view_data;
static sint32 view_first;
static uint32 view_count;
#ifdef SF_HOST_TEST
void sf_test_numeric_note_lookup(sint32 index);
#endif
SF_TEST_EXPORT void sf_numeric_unbind_square_root12_view(void)
{view_data=NULL;view_first=0;view_count=0;}
SF_TEST_EXPORT uint32 sf_numeric_bind_square_root12_view(const void *data,sint32 first,uint32 count)
{
    sf_numeric_unbind_square_root12_view();
    if(!data || ((uintptr_t)data&1u)!=0u || first < -320 || first>191 || count>512u || count==0u || first+(sint32)count>192)return 0;
    view_data=(const sint16 *)data;view_first=first;view_count=count;return 1;
}
sint16 sf_numeric_square_root12_view(sint32 index)
{
    if(!view_data || index<view_first || (uint32)(index-view_first)>=view_count)
        sf_numeric_view_unavailable();
#ifdef SF_HOST_TEST
    sf_test_numeric_note_lookup(index);
#endif
    return ((const volatile sint16 *)view_data)[index-view_first];
}
sint16 sf_numeric_guest_square_root12_view(sint32 index)
{return sf_numeric_square_root12_view(index);}
