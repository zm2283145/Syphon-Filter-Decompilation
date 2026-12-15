/* Isolated adversarial ABI support, never production game implementation. */
#include "sf/recovered.h"
#include "game_draft.h"
static uint32 owner, packet, replacement_reference, seed, flags, response, count;
static uintptr_t events[32][16];
static uint32 window_probe_owned[0x8000];
#define G32(a) (*SF_DRAFT_PTR(volatile uint32,(a)))
#define G8(a) (*SF_DRAFT_PTR(volatile uint8,(a)))

SF_TEST_EXPORT void sf_test_setters_configure(uint32 channel,uint32 scratch,uint32 reference,uint32 value,uint32 mutations,uint32 result)
{ owner=channel;packet=scratch;replacement_reference=reference;seed=value;flags=mutations;response=result;count=0; }
SF_TEST_EXPORT uint32 sf_test_setters_event_count(void){return count;}
SF_TEST_EXPORT uintptr_t sf_test_setters_event(uint32 index,uint32 field)
{return index<count && index<32u && field<16u?events[index][field]:0u;}
SF_TEST_EXPORT uintptr_t sf_test_setters_high_buffer(void)
{return (uintptr_t)window_probe_owned;}

static uintptr_t *record(uint32 kind,uintptr_t a,uintptr_t b,uintptr_t c)
{
    uint32 i;
    uintptr_t *row=events[count<32u?count:31u];
    for(i=0;i<16u;++i)row[i]=0u;
    row[0]=kind;row[1]=a;row[2]=b;row[3]=c;++count;
    return row;
}
#ifdef SF_GET_MATRIX_CALLER_CONTRACT_TEST
int32_t EGSFrameGetMatrix(SfAddress frame,SfAddress relative,uint32_t *matrix)
{
    uint32 i;
    record(1,frame,relative,(uintptr_t)matrix);
    for(i=0;i<8u;++i)matrix[i]=0x11000000u^frame^seed^(0x01010101u*i);
    if(flags&1u)G32(packet+0x20u)+=1u;
    return (int32_t)response;
}
#endif

SfOffset4 *ApplyTransposeMatrixLV(uint32_t *matrix,SfOffset4 *input,SfOffset4 *output)
{
    uint32 i,x,y,z,m[8],v[3];
    uintptr_t *row=record(2,(uintptr_t)matrix,(uintptr_t)input,(uintptr_t)output);
    const volatile uint32_t *source=input->word;
    volatile uint32_t *destination=output->word;
    x=source[0];y=source[1];z=source[2];
    row[4]=x;row[5]=y;row[6]=z;
    for(i=0;i<8u;++i){m[i]=matrix[i];row[7u+i]=m[i];}
    v[0]=x+2u*y-3u*z+m[0];v[1]=5u*x-y+z+m[1];v[2]=x+7u*y+z+m[2];
    if(flags&32u){v[0]=0;v[2]=0;}
    for(i=0;i<3u;++i)destination[i]=v[i];
    if(flags&2u)G32(packet+0x24u)+=1u;
    return (flags&128u)?output:(SfOffset4 *)(uintptr_t)response;
}
#ifdef SF_SETTER_MATH_CONTRACT_TEST
int32_t EGSGeometryFIX_VectorGetAngleFromXZPlane(SfOffset4 *input,uint32_t *output)
{
    const volatile uint32_t *p=input->word;
    uint32 x=p[0],y=p[1],z=p[2];
    uintptr_t *row=record(3,(uintptr_t)input,(uintptr_t)output,0);
    row[4]=x;row[5]=y;row[6]=z;
    *(volatile uint32_t *)output=x+3u*y+7u*z+seed;
    if(flags&4u)G32(owner+0x13cu)=replacement_reference;
    return (int32_t)response;
}
#endif
#ifdef SF_SETTER_MATH_CONTRACT_TEST
int32_t EGSGeometry_VectorGetXZAngleFromZAxis(SfOffset4 *input,uint32_t *output)
{
    const volatile uint32_t *p=input->word;
    uint32 x=p[0],z=p[2];
    uintptr_t *row=record(4,(uintptr_t)input,(uintptr_t)output,0);
    row[4]=x;row[6]=z;
    *(volatile uint32_t *)output=5u*x-2u*z+seed;
    return (int32_t)response;
}
#endif
#ifdef SF_SETTER_MATH_CONTRACT_TEST
void CameraWrapAngle(int32_t value,uint32_t *output)
{
    uint32 a=(uint32)value;
    record(5,a,(uintptr_t)output,0);
    *(volatile uint32_t *)output=((a<<3)|(a>>29))^0x13243546u^seed;
    if(flags&8u)G32(packet+0x24u)+=1u;
}
void CameraUnwrapAngleNear(int32_t position,int32_t orientation,uint32_t *output)
{
    record(6,(uint32)position,(uint32)orientation,(uintptr_t)output);
    *(volatile uint32_t *)output=(uint32)position-(uint32)orientation+0x12456789u+seed;
    if(flags&16u)G8(packet+0x2cu)=(uint8)(seed&1u);
}
void sf_CameraWrapAngle(sint32 value,uint32 output)
{CameraWrapAngle(value,SF_DRAFT_PTR(uint32,output));}
void sf_CameraUnwrapAngleNear(sint32 position,sint32 orientation,uint32 output)
{CameraUnwrapAngleNear(position,orientation,SF_DRAFT_PTR(uint32,output));}
#endif
