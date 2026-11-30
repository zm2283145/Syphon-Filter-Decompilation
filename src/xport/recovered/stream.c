#include "game_draft.h"

void sf_FlushStreamReqList(uint32 head)
{
    FUNCTION_MARKER(0x800828A4u,"SCUS_942.40");
#define SF_SRL_RAM(a) ((uint32)(a)<0x00200000u?((uint32)(a)|0x80000000u):(uint32)(a))
#define SF_SRL_WORD(a) (*SF_DRAFT_PTR(volatile uint32,SF_SRL_RAM(a)))
    uint32 node=SF_SRL_WORD(head);
    while (node!=0) {
        uint32 next=SF_SRL_WORD(node+8u);
        sf_stream_list_remove_guest(head,node);
        node=next;
    }
#undef SF_SRL_WORD
#undef SF_SRL_RAM
}

void sf_FlushAllStreamRequests(void)
{
    FUNCTION_MARKER(0x800828F8u,"SCUS_942.40");
#ifdef SF_PROTOTYPE_19981111
    const uint32 state=0x8010F610u,run=0x80110338u,pause=0x80110448u,active=0x8010FA0Cu;
#else
    const uint32 state=0x80115C78u,run=0x80116A08u,pause=0x80116B3Cu,active=0x8011609Cu;
#endif
    sf_stream_cd_control(9,0);
    sf_FlushStreamReqList(*SF_DRAFT_PTR(volatile uint32,state)==0?run:pause);
    *SF_DRAFT_PTR(volatile uint32,active)=0;
    *SF_DRAFT_PTR(volatile uint8,active+4u)=0;
}

void sf_FlushStreamRequests(uint32 owner)
{
    FUNCTION_MARKER(0x80082ED4u,"SCUS_942.40");
#define SF_SR_RAM(a) ((uint32)(a)<0x00200000u?((uint32)(a)|0x80000000u):(uint32)(a))
#define SF_SR_WORD(a) (*SF_DRAFT_PTR(volatile uint32,SF_SR_RAM(a)))
#ifdef SF_PROTOTYPE_19981111
    const uint32 state=0x8010F610u,run=0x80110338u,pause=0x80110448u,active=0x8010FA0Cu;
    const uint32 protected_callback=0x8007EFC8u,flushed_callback=0x8007FED0u;
#else
    const uint32 state=0x80115C78u,run=0x80116A08u,pause=0x80116B3Cu,active=0x8011609Cu;
    const uint32 protected_callback=0x80152D58u,flushed_callback=0x80080750u;
#endif
    uint32 node=SF_SR_WORD(state)==0?SF_SR_WORD(run):SF_SR_WORD(pause);
    uint32 active_node=SF_SR_WORD(active);
    if (active_node!=0) {
        uint32 request=SF_SR_WORD(active_node);
        if (SF_SR_WORD(request+24u)==owner) {
            if (SF_SR_WORD(request+16u)!=protected_callback) {
                SF_SR_WORD(request+16u)=flushed_callback;
                SF_SR_WORD(request+28u)=0xffffffffu;
                SF_SR_WORD(active)=0;
            }
        }
    }
    while (node!=0) {
        uint32 request=SF_SR_WORD(node);
        uint32 request_owner=SF_SR_WORD(request+24u);
        uint32 next=SF_SR_WORD(node+8u);
        if (request_owner==owner) {
            sf_stream_list_remove_guest(SF_SR_WORD(state)==0?run:pause,node);
            SF_SR_WORD(request+28u)=0xffffffffu;
        }
        node=next;
    }
#undef SF_SR_WORD
#undef SF_SR_RAM
}
