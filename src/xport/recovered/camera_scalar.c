#include "game_draft.h"
#include <stdlib.h>
void sf_CameraWrapAngle(sint32 value,uint32 output)
{
    uint32 magnitude=value<0?0u-(uint32)value:(uint32)value;
    FUNCTION_MARKER(0x80019630u,"SCUS_942.40");
    if((sint32)magnitude>4096)
        sf_EGSMath_ValueModulus(value,4096,sf_draft_guest_address(&value));
    if(value>2048)value=(sint32)((uint32)value-4096u);
    else if(value<-2048)value=(sint32)((uint32)value+4096u);
    *SF_DRAFT_PTR(volatile uint32,output)=(uint32)value;
}
void sf_CameraUnwrapAngleNear(sint32 position,sint32 orientation,uint32 output)
{
    sint32 difference=(sint32)((uint32)position-(uint32)orientation);
    uint32 value;
    FUNCTION_MARKER(0x800196ACu,"SCUS_942.40");
    if(difference>2048)value=(uint32)position-4096u;
    else if(difference<-2048)value=(uint32)position+4096u;
    else value=(uint32)position;
    *SF_DRAFT_PTR(volatile uint32,output)=value;
}
sint32 sf_EGSMath_ValueModulus(sint32 value,sint32 period,uint32 output)
{
    sint32 current;
    FUNCTION_MARKER(0x800D92F0u,"SCUS_942.40");
    *SF_DRAFT_PTR(volatile sint32,output)=value;
    if(period==0)return 1;
    if(value<0)*SF_DRAFT_PTR(volatile sint32,output)=(sint32)((uint32)value+(uint32)period);
    else if(value>=period)*SF_DRAFT_PTR(volatile sint32,output)=(sint32)((uint32)value-(uint32)period);
    current=*SF_DRAFT_PTR(volatile sint32,output);
    if(current<0 || current>=period){
        if(current==(sint32)0x80000000u && period==-1)abort();
        *SF_DRAFT_PTR(volatile sint32,output)=current%period;
    }
    return 0;
}
