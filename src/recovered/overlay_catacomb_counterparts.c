/* CATACOMB.OVL routines reconstructed from the US retail overlay (load 0x80146630) by matching the retail
 * disassembly; MrSapps/UnfilteredSyphon (upstream 8950f27; used with the author's permission via Discord,
 * per the user; see docs/UPSTREAM.md) prototype counterparts were used as orientation where they exist.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. Original translation
 * unit, types and most names are unknown: prototype MAP names are used where the prototype has one,
 * other names are authored. */
#include "sf/overlay_catacomb.h"

#ifdef SF_PS1_MATCHING
/* CATACOMB 0x80146978; authored name; posts the door/guard messages for mode 0 or completes objective 0 and posts the second door messages. */
void CatacombPostDoorMessages(sint32 mode)
{
    struct SfCcObjectives { uint8 pad[16]; sint32 completed_10, unk_14, flags_18, flags_1C; };
    extern struct SfCcObjectives *sf_catacomb_objectives_8011699C;
    extern void sf_catacomb_SysPostMessage(sint32 msg, sint32 mode, sint32 from, sint32 to, sint32 a, sint32 b, sint32 c, sint32 d);

    if (mode == 0) {
        if (sf_catacomb_ids_80147CB8 && sf_catacomb_ids_80147CBC) {
            sf_catacomb_SysPostMessage(20, 4, sf_catacomb_ids_80147CB8[1], sf_catacomb_ids_80147CBC[1], 0, 0, 0, 0);
            sf_catacomb_SysPostMessage(18, 3, sf_catacomb_word_80116AB0, sf_catacomb_word_80147CC4, 0, 0, 0, 0);
        }
    } else {
        if (sf_catacomb_objectives_8011699C) {
            if (!(sf_catacomb_objectives_8011699C->flags_18 & 1))
                sub_80017ED8(0, -1);
            sf_catacomb_objectives_8011699C->completed_10 |= 1;
            if (sf_catacomb_objectives_8011699C) {
                sf_catacomb_objectives_8011699C->flags_18 |= 2;
                sf_catacomb_objectives_8011699C->flags_1C |= 2;
            }
        }
        if (sf_catacomb_half_80116AAE != -1 && sf_catacomb_ids_80147CC0) {
            sf_catacomb_SysPostMessage(20, 4, sf_catacomb_half_80116AAE, sf_catacomb_ids_80147CC0[1], 0, 0, 0, 0);
            sf_catacomb_SysPostMessage(18, 3, sf_catacomb_word_80116AB0, sf_catacomb_word_80147CC8, 0, 0, 0, 0);
        }
    }
}

#else
typedef int sf_overlay_catacomb_counterparts_ps1_only;
#endif
