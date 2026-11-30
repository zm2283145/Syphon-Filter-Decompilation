#include "sf/recovered.h"
#include "game_draft.h"
void *sf_collision_box_pointer(uint32_t address){return sf_draft_guest_ptr(address);}
SF_API uint32_t sf_test_collision_call(uint32 kind,uint32 implementation,uintptr_t owner,uint32 unused_1,uint32 unused_2,uint32 flag_1,uint32 flag_2)
{
    uint32 args[5],result;
    if(implementation==0u){
        if(kind==0u)return (uint32)CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)owner,unused_1,unused_2,(uint8_t)flag_1,(uint8_t)flag_2);
        return (uint32)CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)owner);
    }
    if(implementation==1u){
        if(kind==0u)return (uint32)sf_CobjAddCollisionBoxGobj((sint32)owner,(sint32)unused_1,(sint32)unused_2,(sint8)flag_1,(sint8)flag_2);
        return (uint32)sf_CobjRemoveCollisionBoxGobj((sint32)owner);
    }
    args[0]=(uint32)owner;args[1]=unused_1;args[2]=unused_2;args[3]=flag_1;args[4]=flag_2;result=0x12345678u;
    sf_recovered_callbacks(kind==0u?0x80073D88u:0x80073DD8u,kind==0u?5u:1u,args,&result);
    return result;
}
