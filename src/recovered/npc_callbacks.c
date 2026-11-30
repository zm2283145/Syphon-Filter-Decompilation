#include "sf/recovered.h"

uint32_t NPCCombatModeCallback(uint32_t callback_word)
{
    uint32_t previous=sf_npc_combat_callback_word;
    sf_npc_combat_callback_word=callback_word;
    return previous;
}

uint32_t NPCSetCopDeactivateCallback(uint32_t callback_word)
{
    uint32_t previous=sf_npc_cop_deactivate_callback_word;
    sf_npc_cop_deactivate_callback_word=callback_word;
    return previous;
}

uint32_t NPCSetInteractEnteredRangeCallback(uint32_t callback_word)
{
    uint32_t previous=sf_npc_entered_callback_word;
    sf_npc_entered_callback_word=callback_word;
    return previous;
}

uint32_t NPCSetInteractExitedRangeCallback(uint32_t callback_word)
{
    uint32_t previous=sf_npc_exited_callback_word;
    sf_npc_exited_callback_word=callback_word;
    return previous;
}

uint32_t NPCSetInteractOtherCallback(uint32_t callback_word)
{
    uint32_t previous=sf_npc_other_callback_word;
    sf_npc_other_callback_word=callback_word;
    return previous;
}

uint32_t NPCInitData(void)
{
    NPCCombatModeCallback(0);
    NPCSetCopDeactivateCallback(0);
    NPCSetInteractEnteredRangeCallback(0);
    NPCSetInteractExitedRangeCallback(0);
    return NPCSetInteractOtherCallback(0);
}
