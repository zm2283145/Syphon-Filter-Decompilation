/* Caller19630's independent arbitrary-output/ignored-return contract. */
#include "sf/recovered.h"
#include "game_draft.h"
static uint32 substitute,status,count;
static uintptr_t arguments[3];
SF_TEST_EXPORT void sf_test_modulus_contract_configure(uint32 value,uint32 result)
{substitute=value;status=result;count=0u;}
SF_TEST_EXPORT uint32 sf_test_modulus_contract_count(void){return count;}
SF_TEST_EXPORT uintptr_t sf_test_modulus_contract_argument(uint32 index)
{return index<3u?arguments[index]:0u;}
int32_t EGSMath_ValueModulus(int32_t value,int32_t period,int32_t *output)
{
    ++count;arguments[0]=(uint32)value;arguments[1]=(uint32)period;arguments[2]=(uintptr_t)output;
    *(volatile int32_t *)output=(int32_t)substitute;
    return (int32_t)status;
}
sint32 sf_EGSMath_ValueModulus(sint32 value,sint32 period,uint32 output)
{return EGSMath_ValueModulus(value,period,SF_DRAFT_PTR(sint32,output));}
