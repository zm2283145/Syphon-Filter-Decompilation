/* Test-only view binding and non-returning exception boundary. No table data. */
#include "sf/recovered.h"
#include "game_draft.h"
static volatile uint32 active,trap_pending;
#ifdef _MSC_VER
__declspec(dllimport) void __stdcall RaiseException(uint32 code,uint32 flags,uint32 count,const uintptr_t *arguments);
unsigned long _exception_code(void);
#pragma intrinsic(_exception_code)
#define SF_NUMERIC_EXCEPTION 0x0530000Cu
static __declspec(noreturn) void fail(uint32 code)
{
    trap_pending=active?code:0u;
    for(;;)RaiseException(SF_NUMERIC_EXCEPTION,1u,0u,NULL);
}
#else
#include <setjmp.h>
static jmp_buf trap_context;
static __attribute__((noreturn)) void fail(uint32 code)
{
    if(!active)__builtin_trap();
    trap_pending=code;longjmp(trap_context,1);
}
#endif
void sf_numeric_arithmetic_overflow(void){fail(12u);}
void sf_numeric_view_unavailable(void){fail(0x100u);}
static void invoke(uint32 which,uint32 implementation,sint32 first,sint32 second,uint32 *result)
{
    uint32 args[2];
    if(implementation==0u)*result=(uint32)(which==0u?EGSMathFIXMul(first,second):SquareRoot12(first));
    else if(implementation==1u)*result=(uint32)(which==0u?sf_EGSMathFIXMul(first,second):sf_SquareRoot12(first));
    else{
        args[0]=(uint32)first;args[1]=(uint32)second;
        sf_recovered_callbacks(which==0u?0x800C6D4Cu:0x800EAC44u,which==0u?2u:1u,args,result);
    }
}
SF_TEST_EXPORT uint32 sf_test_numeric_invoke(uint32 which,uint32 implementation,sint32 first,sint32 second,uint32 *result)
{
    active=1u;trap_pending=0u;
#ifdef _MSC_VER
    __try{invoke(which,implementation,first,second,result);}
    __except(trap_pending!=0u && _exception_code()==SF_NUMERIC_EXCEPTION?1:0){active=0u;return trap_pending;}
#else
    if(setjmp(trap_context)){active=0u;return trap_pending;}
    invoke(which,implementation,first,second,result);
#endif
    active=0u;return 0u;
}
static void invoke_vector(uint32 which,uint32 implementation,uint32 input,uint32 output,uint32 *result)
{
    uint32 args[2],target;
    if(implementation==0u){
        SfOffset4 *v=SF_DRAFT_PTR(SfOffset4,input);sint32 *o=SF_DRAFT_PTR(sint32,output);
        if(which==0u)*result=(uint32)EGSMathFIX_VectorGetXZComponent(v,o);
        else if(which==1u)*result=(uint32)EGSMathINT_VectorGetXZComponent(v,o);
        else if(which==2u)*result=(uint32)EGSMathFIX_VectorGetXYComponent(v,o);
        else *result=(uint32)EGSMathFIX_VectorGetYZComponent(v,o);
    }else if(implementation==1u){
        if(which==0u)*result=(uint32)sf_EGSMathFIX_VectorGetXZComponent(input,output);
        else if(which==1u)*result=(uint32)sf_EGSMathINT_VectorGetXZComponent(input,output);
        else if(which==2u)*result=(uint32)sf_EGSMathFIX_VectorGetXYComponent(input,output);
        else *result=(uint32)sf_EGSMathFIX_VectorGetYZComponent(input,output);
    }else{
        target=which==0u?0x800DA15Cu:which==1u?0x800DA108u:which==2u?0x800DA214u:0x800DA2CCu;
        args[0]=input;args[1]=output;sf_recovered_callbacks(target,2u,args,result);
    }
}
SF_TEST_EXPORT uint32 sf_test_combined_vector_invoke(uint32 which,uint32 implementation,uint32 input,uint32 output,uint32 *result)
{
    active=1u;trap_pending=0u;
#ifdef _MSC_VER
    __try{invoke_vector(which,implementation,input,output,result);}
    __except(trap_pending!=0u && _exception_code()==SF_NUMERIC_EXCEPTION?1:0){active=0u;return trap_pending;}
#else
    if(setjmp(trap_context)){active=0u;return trap_pending;}
    invoke_vector(which,implementation,input,output,result);
#endif
    active=0u;return 0u;
}

#ifdef SF_ROOT0_CONTRACT_TEST
static void invoke_root0(uint32 kind,uint32 implementation,uint32 input,uint32 output,uint32 *result)
{
    uint32 args[2],target;
    if(implementation==0u){
        if(kind==0u)*result=(uint32)SquareRoot0((sint32)input);
        else if(kind==1u)*result=(uint32)EGSMathINT_VectorGetXZComponent(SF_DRAFT_PTR(SfOffset4,input),SF_DRAFT_PTR(sint32,output));
        else if(kind==2u)*result=(uint32)EGSMathINT_VectorGetXYComponent(SF_DRAFT_PTR(SfOffset4,input),SF_DRAFT_PTR(sint32,output));
        else if(kind==3u)*result=(uint32)EGSMathINT_VectorGetYZComponent(SF_DRAFT_PTR(SfOffset4,input),SF_DRAFT_PTR(sint32,output));
        else fail(0x200u);
    }else if(implementation==1u){
        if(kind==0u)*result=(uint32)sf_SquareRoot0((sint32)input);
        else if(kind==1u)*result=(uint32)sf_EGSMathINT_VectorGetXZComponent(input,output);
        else if(kind==2u)*result=(uint32)sf_EGSMathINT_VectorGetXYComponent(input,output);
        else if(kind==3u)*result=(uint32)sf_EGSMathINT_VectorGetYZComponent(input,output);
        else fail(0x200u);
    }else if(implementation==2u){
        target=kind==0u?0x800EA904u:kind==1u?0x800DA108u:kind==2u?0x800DA1C0u:0x800DA278u;
        args[0]=input;args[1]=output;sf_recovered_callbacks(target,kind==0u?1u:2u,args,result);
    }else fail(0x200u);
}
SF_TEST_EXPORT uint32 sf_test_root0_invoke(uint32 kind,uint32 implementation,uint32 input,uint32 output,uint32 *result)
{
    active=1u;trap_pending=0u;
#ifdef _MSC_VER
    __try{invoke_root0(kind,implementation,input,output,result);}
    __except(trap_pending && _exception_code()==SF_NUMERIC_EXCEPTION?1:0){active=0u;return trap_pending;}
#else
    if(setjmp(trap_context)){active=0u;return trap_pending;}
    invoke_root0(kind,implementation,input,output,result);
#endif
    active=0u;return 0u;
}

void sf_numeric_gte_contract_failure(void){fail(0x200u);}

#endif
