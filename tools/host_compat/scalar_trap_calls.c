/* Test-only non-returning abort interception. Production uses its real abort.
 * Catches only an explicitly armed abort; unrelated faults are never hidden. */
#include "sf/recovered.h"
#include "sf/upstream_named_native_api.h"
#include "game_draft.h"
#include <stdlib.h>
static volatile uint32 active,trap_pending;
#ifdef _MSC_VER
__declspec(dllimport) void __stdcall RaiseException(uint32 code,uint32 flags,uint32 count,const uintptr_t *arguments);
unsigned long _exception_code(void);
#pragma intrinsic(_exception_code)
#define SF_TEST_BREAK_EXCEPTION 0x05300006u
void sf_scalar_test_abort(void)
{
    trap_pending=active?6u:0u;
    /* A private noncontinuable software exception avoids using a CPU illegal
     * instruction, and is caught only by the explicitly armed test boundary. */
    for(;;)RaiseException(SF_TEST_BREAK_EXCEPTION,1u,0u,NULL);
}
#else
#include <setjmp.h>
static jmp_buf trap_context;
void sf_scalar_test_abort(void)
{
    if(!active)__builtin_trap();
    trap_pending=6u;
    longjmp(trap_context,1);
}
#endif

static void invoke(uint32 which,uint32 implementation,sint32 first,sint32 second,uint32 output,uint32 *result)
{
    uint32 args[3],target;
    if(which==3u){
        if(implementation==0u)*result=(uint32)InterfaceSetRadarWorldRadius(first);
        else if(implementation==1u)*result=(uint32)sf_InterfaceSetRadarWorldRadius(first);
        else{
            args[0]=(uint32)first;
            sf_recovered_callbacks(0x8003b2a4u,1u,args,result);
        }
        return;
    }
    if(implementation==0u){
        if(which==0u)*result=(uint32)EGSMath_ValueModulus(first,second,SF_DRAFT_PTR(sint32,output));
        else if(which==1u)CameraWrapAngle(first,SF_DRAFT_PTR(uint32,output));
        else CameraUnwrapAngleNear(first,second,SF_DRAFT_PTR(uint32,output));
    }else if(implementation==1u){
        if(which==0u)*result=(uint32)sf_EGSMath_ValueModulus(first,second,output);
        else if(which==1u)sf_CameraWrapAngle(first,output);
        else sf_CameraUnwrapAngleNear(first,second,output);
    }else{
        args[0]=(uint32)first;
        if(which==1u){args[1]=output;target=0x80019630u;}
        else{args[1]=(uint32)second;args[2]=output;target=which==0u?0x800D92F0u:0x800196ACu;}
        sf_recovered_callbacks(target,which==1u?2u:3u,args,result);
    }
}
SF_TEST_EXPORT uint32 sf_test_scalar_invoke(uint32 which,uint32 implementation,sint32 first,sint32 second,uint32 output,uint32 *result)
{
    active=1u;trap_pending=0u;
#ifdef _MSC_VER
    __try{invoke(which,implementation,first,second,output,result);}
    __except(trap_pending==6u && _exception_code()==SF_TEST_BREAK_EXCEPTION?1:0){active=0u;return 6u;}
#else
    if(setjmp(trap_context)){active=0u;return trap_pending;}
    invoke(which,implementation,first,second,output,result);
#endif
    active=0u;return 0u;
}
