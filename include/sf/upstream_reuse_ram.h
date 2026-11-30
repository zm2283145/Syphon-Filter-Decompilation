#ifndef SF_UPSTREAM_NAMED_REUSE_RAM_H
#define SF_UPSTREAM_NAMED_REUSE_RAM_H
/* Scoped ordinary32-bit RAM views through the existing pointer owner.
 * Not generic bus/MMIO helpers. No storage, algorithm, or runtime owner. */
#define SF_UPSTREAM_R32(address) (*SF_DRAFT_PTR(uint32,(address)))
#define SF_UPSTREAM_W32(address,value) (*SF_DRAFT_PTR(uint32,(address))=(uint32)(value))
#endif
