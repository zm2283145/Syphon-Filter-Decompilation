#include "game_draft.h"
#include "sf/recovered.h"

uint32 sf_SysSoundIsXAQueued(void)
{
    return SF_ENGINE_XA_QUEUE_WORD == 0xFFFFFFFDu;
}
