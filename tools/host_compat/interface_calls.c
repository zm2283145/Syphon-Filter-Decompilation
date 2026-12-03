#include "game_draft.h"
#include "sf/recovered.h"

/* Test-only guest BREAK boundary; production retains game_native_startup.c. */
static uint32_t guest_break_code;
SF_TEST_EXPORT uint32_t sf_test_guest_break_code(void) { return guest_break_code; }
void _break(uint32_t code, uint32_t subcode)
{
    guest_break_code = (code << 16) | subcode;
    abort();
}

_Alignas(4) uint8_t sf_ui_weapon_view[8192];
_Alignas(4) SfUiDescription sf_ui_descriptions[256];
SfUiMulti sf_ui_groups[7];
uint32_t sf_ui_window;
typedef uintptr_t (*SfInterfaceHook)(uint32_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t);
static SfInterfaceHook interface_hook;
static SfActorCallHook actor_hook;
static uint32_t interface_errors;
static uintptr_t invoke(uint32_t kind, uintptr_t a, uintptr_t b, uintptr_t c, uintptr_t d)
{
    if (interface_hook == NULL) { ++interface_errors; return 0; }
    return interface_hook(kind, a, b, c, d);
}
uint32_t sf_test_interface_errors(void) { return interface_errors; }

void sf_test_interface_set_hook(SfInterfaceHook hook) { interface_hook = hook; interface_errors = 0; }
void sf_test_actor_set_hook(SfActorCallHook hook) { actor_hook = hook; }
uintptr_t sf_test_interface_global(uint32_t index)
{
    switch (index) {
    case 0: return (uintptr_t)sf_ui_weapon_view;
    case 1: return (uintptr_t)sf_ui_descriptions;
    case 2: return (uintptr_t)sf_ui_groups;
    default: return (uintptr_t)&sf_ui_window;
    }
}
uint32_t sf_ui_previous_id(uint32_t weapon) { return (uint32_t)invoke(1,weapon,0,0,0); }
uint32_t sf_ui_next_id(uint32_t weapon) { return (uint32_t)invoke(2,weapon,0,0,0); }
uint32_t *sf_ui_allocate(int32_t count) { return (uint32_t *)invoke(3,(uint32_t)count,0,0,0); }
uint32_t *sf_ui_sprite_get(uint32_t sprite) { return (uint32_t *)invoke(4,sprite,0,0,0); }
void sf_ui_assert(uint8_t failed,const char *message,const char *filename,int32_t line)
{
    (void)invoke(5,failed,(uintptr_t)message,(uintptr_t)filename,(uint32_t)line);
}
int32_t sf_ui_multi_create(SfUiMulti *multi,int32_t count,uint32_t *sprites)
{
    return (int32_t)invoke(6,(uintptr_t)multi,(uint32_t)count,(uintptr_t)sprites,0);
}
int32_t sf_ui_multi_show(uint32_t window,SfUiMulti *multi)
{
    return (int32_t)invoke(7,window,(uintptr_t)multi,0,0);
}
int32_t sf_ui_multi_set_xy(SfUiMulti *multi,int32_t x,int32_t y)
{
    return (int32_t)invoke(8,(uintptr_t)multi,(uint32_t)x,(uint32_t)y,0);
}


/* Host-test-only address-call boundary. No dependency algorithm is implemented. */
uint32_t sf_draft_call(uint32_t target, uint32_t argc, const uint32_t *args)
{
    uint32_t kind, required;
    uintptr_t a=0, b=0, c=0, d=0;
    /* Explicit caller contract; inactive leaves the existing fixture unchanged. */
    if (actor_hook != NULL) {
        if (argc != 0u && args == NULL)
            abort();
        return actor_hook(target, argc, args);
    }
    switch (target) {
    /* Authored test-only three-word callback, not an actual executable entry. */
    case 0x7FFE0100u: kind=10; required=3; break;
#ifdef SF_PROTOTYPE_19981111
    case 0x800469F8u: kind=1; required=1; break;
    case 0x80046A84u: kind=2; required=1; break;
    case 0x8003A768u: kind=3; required=1; break;
    case 0x8003A638u: kind=4; required=1; break;
    case 0x800D7854u: kind=5; required=4; break;
    case 0x80039E4Cu: kind=6; required=3; break;
    case 0x8003A060u: kind=7; required=2; break;
    case 0x8003A008u: kind=8; required=3; break;
    case 0x800D8200u: kind=9; required=2; break;
#else
    case 0x800459F8u: kind=1; required=1; break;
    case 0x80045A84u: kind=2; required=1; break;
    case 0x8003A090u: kind=3; required=1; break;
    case 0x80039F60u: kind=4; required=1; break;
    case 0x800DDC34u: kind=5; required=4; break;
    case 0x80039778u: kind=6; required=3; break;
    case 0x80039920u: kind=7; required=2; break;
    case 0x800398A8u: kind=8; required=3; break;
    case 0x800DE5E0u: kind=9; required=2; break;
#endif
    default: ++interface_errors; return 0;
    }
    if (argc != required || args == NULL) { ++interface_errors; return 0; }
    if (argc>0) a=args[0];
    if (argc>1) b=args[1];
    if (argc>2) c=args[2];
    if (argc>3) d=args[3];
    return (uint32_t)invoke(kind|0x100u, a,b,c,d);
}

SfUiDirectionView sf_ui_direction_view;
SfUiDirectionSprite *sf_ui_direction_first;
SfUiDirectionSprite *sf_ui_direction_second;
uint32_t sf_ui_list_add(uint32_t list, SfUiDirectionSprite *sprite)
{
    return (uint32_t)invoke(9,list,(uintptr_t)sprite,0,0);
}
uintptr_t sf_test_direction_global(uint32_t index)
{
    switch(index) {
    case 0: return (uintptr_t)&sf_ui_direction_view;
    case 1: return (uintptr_t)&sf_ui_direction_first;
    case 2: return (uintptr_t)&sf_ui_direction_second;
    default: return (uintptr_t)&sf_ui_window;
    }
}
