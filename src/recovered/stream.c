#include "sf/recovered.h"

void FlushStreamReqList(uint32_t *head)
{
    uint32_t node,next;
    node=*SF_STREAM_HEAD(head);
    while (node!=0) {
        next=SF_STREAM_NODE(node)->next;
        sf_stream_list_remove(head,node);
        node=next;
    }
}

void FlushAllStreamRequests(void)
{
    sf_stream_cd_control(9,0);
    FlushStreamReqList(sf_stream_system_state[0]==0?sf_stream_run_address:sf_stream_pause_address);
    sf_stream_active.node=0;
    sf_stream_active.terrain_pause=0;
}

void FlushStreamRequests(uint32_t owner)
{
    uint32_t node,next;
    SfStreamRequestView32 *request;
    node=sf_stream_system_state[0]==0?sf_stream_run:sf_stream_pause;
    if (sf_stream_active.node!=0) {
        SfStreamRequestView32 *active_request=SF_STREAM_REQ(SF_STREAM_NODE(sf_stream_active.node)->value);
        if (active_request->owner_18==owner) {
            if (active_request->callback_10!=SF_STREAM_PROTECTED_CALLBACK) {
                active_request->callback_10=SF_STREAM_FLUSHED_CALLBACK;
                active_request->status_1c=0xffffffffu;
                sf_stream_active.node=0;
            }
        }
    }
    while (node!=0) {
        request=SF_STREAM_REQ(SF_STREAM_NODE(node)->value);
        next=SF_STREAM_NODE(node)->next;
        if (request->owner_18==owner) {
            sf_stream_list_remove(sf_stream_system_state[0]==0?sf_stream_run_address:sf_stream_pause_address,node);
            request->status_1c=0xffffffffu;
        }
        node=next;
    }
}
