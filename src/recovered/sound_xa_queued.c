#include "sf/recovered.h"

uint32_t SysSoundIsXAQueued(void)
{
    return SF_ENGINE_XA_QUEUE_WORD == 0xFFFFFFFDu;
}
