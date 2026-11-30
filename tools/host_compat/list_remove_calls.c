/* Authored host list view and explicit legacy-only ambient result contract. */
#include "game_draft.h"
#include "sf/recovered.h"
static SfRemoveAmbientHook ambient_hook;
static uint32_t ambient_calls,ambient_errors;
#ifdef _MSC_VER
void __debugbreak(void);
#pragma intrinsic(__debugbreak)
#endif
void sf_test_remove_set_ambient_hook(SfRemoveAmbientHook hook){ambient_hook=hook;ambient_calls=ambient_errors=0;}
uint32_t sf_test_remove_ambient_calls(void){return ambient_calls;}
uint32_t sf_test_remove_ambient_errors(void){return ambient_errors;}


uint32 sf_native_list_release_noop_result(uint32 head)
{
    ++ambient_calls;
    if (ambient_hook==NULL) {
        ++ambient_errors;
#ifdef _MSC_VER
        __debugbreak();
#else
        __builtin_trap();
#endif
    }
    return ambient_hook(head);
}
