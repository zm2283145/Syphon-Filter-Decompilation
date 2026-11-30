#include "sf/recovered.h"
#ifndef SF_HOST_TEST
#error This authored sparse particle backing belongs only to the host proof build
#endif
/* Sole authored native backing. This is a sparse PS1 address map, not a claim
 * that the original particle globals occupied one object or source file. */
uint32_t sf_particle_host_words[0x8000];
SF_API uintptr_t sf_test_particle_globals_address(void){return(uintptr_t)sf_particle_host_words;}
SF_API uint32_t sf_test_particle_globals_size(void){return(uint32_t)sizeof(sf_particle_host_words);}
