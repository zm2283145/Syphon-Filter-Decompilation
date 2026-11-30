#include "sf/recovered.h"

uint32_t EGSListCount(const SfListNode *node)
{
    uint32_t count = 0;
    while (node != NULL) {
        node = (const SfListNode *)(uintptr_t)node->next;
        ++count;
    }
    return count;
}

int32_t EGSListFind(const SfAddress *head, const SfListNode *wanted_node, uint32_t value)
{
    const SfListNode *node = (const SfListNode *)(uintptr_t)*head;
    while (node != NULL) {
        if (node == wanted_node || node->value == value)
            return 1;
        node = (const SfListNode *)(uintptr_t)node->next;
    }
    return 0;
}
