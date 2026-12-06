/* BASEEXT.OVL routines reconstructed from the US retail overlay (load 0x80146630), paired by opcode
 * shape with their Nov 11 1998 prototype counterparts in MrSapps/UnfilteredSyphon (upstream 8950f27;
 * used with the author's permission via Discord, per the user; see docs/UPSTREAM.md) as orientation.
 * Retail decides: bodies follow the retail disassembly where it differs from the prototype.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. Original translation
 * unit, types and most names are unknown: prototype MAP names are used where the prototype has one,
 * other names are authored. */
#include "sf/overlay_baseext.h"

#ifdef SF_PS1_MATCHING
/* BASEEXT 0x8014731C; authored name (header BaseextObjectAction); prototype func_80141C0C (charge / fuel tank damage link). */
uint8 BaseextObjectAction(sint16 id, sint16 by, sint16 reason)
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

#else
typedef int sf_overlay_baseext_counterparts_ps1_only;
#endif
