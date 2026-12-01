#ifndef SF_UPSTREAM_NAMED_REUSE_RAM_H
#define SF_UPSTREAM_NAMED_REUSE_RAM_H
/* Scoped ordinary-RAM and call bindings through existing owners.
 * Not generic bus/MMIO helpers. No storage, algorithm, or runtime owner. */
#define SF_UPSTREAM_R32(address) (*SF_DRAFT_PTR(uint32,(address)))
#define SF_UPSTREAM_RS16(address) (*SF_DRAFT_PTR(sint16,(address)))
#define SF_UPSTREAM_RS32(address) (*SF_DRAFT_PTR(sint32,(address)))
#define SF_UPSTREAM_W8(address,value) (*SF_DRAFT_PTR(uint8,(address))=(uint8)(value))
#define SF_UPSTREAM_W32(address,value) (*SF_DRAFT_PTR(uint32,(address))=(uint32)(value))
#ifdef SF_PS1_MATCHING
#define SF_UPSTREAM_GUEST_ADDRESS(pointer) ((uint32)(pointer))
signed int EGSDisplayGetHA(signed int root, signed int selector);
void EGSListRemove(unsigned int *head, unsigned int node);
#define SF_UPSTREAM_HA_LOOKUP EGSDisplayGetHA
#define SF_UPSTREAM_LIST_DETACH(head,node) EGSListRemove((uint32 *)(uint32)(head),(node))
#define SF_UPSTREAM_CALLBACK3(target,a,b,c) ((void (*)(uint32,uint32,uint32))(target))((a),(b),(c))
#else
#define SF_UPSTREAM_GUEST_ADDRESS(pointer) sf_draft_guest_address(pointer)
signed int sf_EGSDisplayGetHA(signed int root, signed int selector);
void sf_EGSListRemove(unsigned int head, unsigned int node);
unsigned int sf_draft_call(unsigned int target, unsigned int argc, const unsigned int *args);
#define SF_UPSTREAM_HA_LOOKUP sf_EGSDisplayGetHA
#define SF_UPSTREAM_LIST_DETACH sf_EGSListRemove
#define SF_UPSTREAM_CALLBACK3(target,a,b,c) ((void)sf_draft_call((target),3u,(const uint32[]){(a),(b),(c)}))
#endif
#endif
