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



uint32_t EGSListAdd(uint32_t *head,uint32_t data)
{
#ifdef SF_PROTOTYPE_19981111
    static const char filename[12]="s/egsmisc.c";
#endif
    uint32_t node=sf_list_state.free_head;
#ifdef SF_PROTOTYPE_19981111
    if (node==0)
        sf_list_add_assert(1,NULL,filename,71);
#else
    if (node==0)
        return 0;
#endif
    sf_list_state.free_head=SF_LIST_NODE(node)->next;
    SF_LIST_NODE(sf_list_state.free_head)->previous=0;
    SF_LIST_NODE(node)->value=data;
    SF_LIST_NODE(node)->next=*SF_LIST_HEAD(head);
    SF_LIST_NODE(node)->previous=0;
#ifndef SF_PROTOTYPE_19981111
    if (*SF_LIST_HEAD(head)!=0)
#endif
        SF_LIST_NODE(*SF_LIST_HEAD(head))->previous=node;
    *SF_LIST_HEAD(head)=node;
    ++sf_list_state.count;
    return *SF_LIST_HEAD(head);
}

uint32_t EGSListAddToEnd(uint32_t *head,uint32_t after,uint32_t data)
{
#ifdef SF_PROTOTYPE_19981111
    static const char filename[12]="s/egsmisc.c";
#endif
    uint32_t node=sf_list_state.free_head;
#ifdef SF_PROTOTYPE_19981111
    if (node==0)
        sf_list_add_assert(1,NULL,filename,91);
#else
    if (node==0)
        return 0;
#endif
    sf_list_state.free_head=SF_LIST_NODE(node)->next;
    SF_LIST_NODE(sf_list_state.free_head)->previous=0;
    SF_LIST_NODE(node)->value=data;
    SF_LIST_NODE(node)->next=0;
    SF_LIST_NODE(node)->previous=0;
    if (*SF_LIST_HEAD(head)==0) {
        *SF_LIST_HEAD(head)=node;
    } else {
        if (after==0) {
            after=*SF_LIST_HEAD(head);
            while (SF_LIST_NODE(after)->next!=0)
                after=SF_LIST_NODE(after)->next;
        }
        SF_LIST_NODE(after)->next=node;
        SF_LIST_NODE(node)->previous=after;
    }
    ++sf_list_state.count;
    return *SF_LIST_HEAD(head);
}

void EGSListFlush(uint32_t *head)
{
    uint32_t node=*SF_LIST_HEAD(head);
    while (node!=0) {
        uint32_t next=SF_LIST_NODE(node)->next;
        sf_list_remove(head,node);
        node=next;
    }
    *SF_LIST_HEAD(head)=0;
}



void EGSListRemove(uint32_t *head,uint32_t node)
{
    uint32_t previous,next,free_head,count;
    if (node==0)
        return;
    if (*SF_LIST_HEAD(head)==0)
        return;
#ifndef SF_PROTOTYPE_19981111
    if ((node>>24)!=0x80u)
        return;
    if (((node&0x00ffffffu)-0x10000u)>0x1f0000u)
        return;
    if ((node&3u)!=0)
        return;
#endif
    previous=SF_LIST_NODE(node)->previous;
    next=SF_LIST_NODE(node)->next;
    if (previous!=0)
        SF_LIST_NODE(previous)->next=next;
    else
        *SF_LIST_HEAD(head)=next;
    if (next!=0)
        SF_LIST_NODE(next)->previous=SF_LIST_NODE(node)->previous;
    free_head=SF_REMOVE_FREE;
    count=SF_REMOVE_COUNT-1u;
    SF_REMOVE_FREE=node;
    SF_LIST_NODE(free_head)->previous=node;
    SF_LIST_NODE(node)->previous=0;
    SF_LIST_NODE(node)->next=free_head;
    SF_REMOVE_COUNT=(uint16_t)count;
}
