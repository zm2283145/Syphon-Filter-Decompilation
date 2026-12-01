#ifndef SF_UPSTREAM_NAMED_REUSE_RAM_H
#define SF_UPSTREAM_NAMED_REUSE_RAM_H
/* Scoped ordinary-RAM views through the existing pointer owner.
 * Not generic bus/MMIO helpers. No storage, algorithm, or runtime owner. */
#define SF_UPSTREAM_R32(address) (*SF_DRAFT_PTR(uint32,(address)))
#define SF_UPSTREAM_RS16(address) (*SF_DRAFT_PTR(sint16,(address)))
#define SF_UPSTREAM_RS32(address) (*SF_DRAFT_PTR(sint32,(address)))
#define SF_UPSTREAM_W8(address,value) (*SF_DRAFT_PTR(uint8,(address))=(uint8)(value))
#define SF_UPSTREAM_W32(address,value) (*SF_DRAFT_PTR(uint32,(address))=(uint32)(value))
#ifdef SF_PS1_MATCHING
#define SF_UPSTREAM_GUEST_ADDRESS(pointer) ((uint32)(pointer))
#else
#define SF_UPSTREAM_GUEST_ADDRESS(pointer) sf_draft_guest_address(pointer)
#endif
#endif
