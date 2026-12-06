/* Guest twins of the BASEEXT.OVL counterpart routines in src/recovered/overlay_baseext_counterparts.c. */
#include "sf/overlay_baseext.h"

/* BASEEXT 0x8014731C; authored name (header BaseextObjectAction); prototype func_80141C0C (charge / fuel tank damage link). */
uint8 sf_BaseextObjectAction(sint16 id, sint16 by, sint16 reason)
{
    typedef struct SfBxHealth { uint8 opaque00[8]; sint16 health_08; } SfBxHealth;
    typedef struct SfBxRuntime { uint8 flags_00; uint8 opaque01[23]; SfBxHealth *health_18; } SfBxRuntime;
    typedef struct SfBxRef { uint8 opaque00[2]; sint16 id_02; } SfBxRef;
    extern SfBxRef *ObjectMatchToRefID(sint16 id, sint32 type);
    extern void BaseextDetonateLinked(sint16 id, sint16 reason);
    extern void DamageGOBJ(sint32 a, sint16 by, sint16 id, sint32 health, sint32 kind);
    uint8 ret;
    sint16 type;
    sint16 ref;

    ret = 1;
    type = id != 666 ? gameObjectsModelInfo[gameObjectsInfo[id].definition_00].class_00 : 666;
    if (type == 88) {
        if (((SfBxRuntime *)((SfOverlayObject76 *)gameObjectsInfo)[id].gobj_34)->flags_00 & 0x20) {
            ref = ObjectMatchToRefID(id, 103)->id_02;
            if (id != ref) {
                BaseextDetonateLinked(ref, reason);
            }
        }
    } else if (type == 103 && (ref = ((SfOverlayObject76 *)gameObjectsInfo)[id].link_30) != -1) {
        if ((ref != 666 ? gameObjectsModelInfo[gameObjectsInfo[ref].definition_00].class_00 : 666) == 88) {
            BaseextDetonateLinked(id, reason);
            DamageGOBJ(-1, by, ref, ((SfBxRuntime *)((SfOverlayObject76 *)gameObjectsInfo)[ref].gobj_34)->health_18->health_08, 0x11);
        }
    } else {
        ret = 0;
    }
    return ret;
}
