#ifndef SF_MATRIX32_WORD_VIEW_H
#define SF_MATRIX32_WORD_VIEW_H
#include <stdint.h>
/* Authored32-byte prefix view, shared by native and production guest code.
 * Original full declarations and the local inverse padding remain unknown. */
typedef struct SfMatrix32 {
    uint16_t rotation[9];
    uint16_t padding_12;
    uint32_t translation[3];
} SfMatrix32;
#ifdef SF_PROTOTYPE_19981111
#define SF_GET_MATRIX_IDENTITY_ADDR 0x80107b84u
#else
#define SF_GET_MATRIX_IDENTITY_ADDR 0x8010e1ecu
#endif

#ifndef SF_PS1_MATCHING
/* Legal object-representation accesses preserve original load groups for
 * partially overlapping caller buffers. No memcpy/restrict/full snapshot. */
static inline uint32_t sf_get_matrix_read_word(const volatile void *pointer)
{
    const volatile uint8_t *p=(const volatile uint8_t *)pointer;
    uint32_t a=p[0],b=p[1],c=p[2],d=p[3];
    return a|(b<<8)|(c<<16)|(d<<24);
}
static inline void sf_get_matrix_write_word(void *pointer,uint32_t word)
{
    volatile uint8_t *p=(volatile uint8_t *)pointer;
    p[0]=(uint8_t)word;p[1]=(uint8_t)(word>>8);p[2]=(uint8_t)(word>>16);p[3]=(uint8_t)(word>>24);
}
static inline uint16_t sf_get_matrix_read_half(const volatile void *pointer)
{
    const volatile uint8_t *p=(const volatile uint8_t *)pointer;
    uint32_t a=p[0],b=p[1];return(uint16_t)(a|(b<<8));
}
static inline void sf_get_matrix_write_half(void *pointer,uint32_t half)
{
    volatile uint8_t *p=(volatile uint8_t *)pointer;p[0]=(uint8_t)half;p[1]=(uint8_t)(half>>8);
}
static inline void sf_get_matrix_adjust(void *pointer)
{
    uint8_t *p=(uint8_t *)pointer;
    sf_get_matrix_write_half(p+2,0u-sf_get_matrix_read_half(p+2));
    sf_get_matrix_write_half(p+6,0u-sf_get_matrix_read_half(p+6));
    sf_get_matrix_write_half(p+10,0u-sf_get_matrix_read_half(p+10));
    sf_get_matrix_write_half(p+14,0u-sf_get_matrix_read_half(p+14));
    sf_get_matrix_write_word(p+24,0u-sf_get_matrix_read_word(p+24));
}
static inline void sf_get_matrix_copy(void *destination,const volatile void *source,uint32_t group)
{
    uint32_t offset=0;
    while(offset<8){
        uint32_t words[4],i,count=8-offset;
        if(count>group)count=group;
        for(i=0;i<count;++i)words[i]=sf_get_matrix_read_word((const volatile uint8_t *)source+4u*(offset+i));
        for(i=0;i<count;++i)sf_get_matrix_write_word((uint8_t *)destination+4u*(offset+i),words[i]);
        offset+=count;
    }
}
#endif
#endif
