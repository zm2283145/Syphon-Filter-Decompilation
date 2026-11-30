#include "game_draft.h"

sint32 sf_EGSFrameGetPosition(uint32 frame,uint32 relative,uint32 position)
{
    FUNCTION_MARKER(0x800DC780u,"SCUS_942.40");
    if(relative==frame){
        *SF_DRAFT_PTR(volatile uint32,position)=0;
        *SF_DRAFT_PTR(volatile uint32,position+4u)=0;
        *SF_DRAFT_PTR(volatile uint32,position+8u)=0;
    }else if(relative==0u){
        *SF_DRAFT_PTR(volatile uint32,position)=*SF_DRAFT_PTR(volatile uint32,frame+0x14u);
        *SF_DRAFT_PTR(volatile uint32,position+4u)=*SF_DRAFT_PTR(volatile uint32,frame+0x18u);
        *SF_DRAFT_PTR(volatile uint32,position+8u)=*SF_DRAFT_PTR(volatile uint32,frame+0x1cu);
    }else if(frame==0u){
        uint32 inverse[8];
        sf_EGSMath_MatrixInvert(relative,sf_draft_guest_address(inverse));
        *SF_DRAFT_PTR(volatile uint32,position)=inverse[5];
        *SF_DRAFT_PTR(volatile uint32,position+4u)=inverse[6];
        *SF_DRAFT_PTR(volatile uint32,position+8u)=inverse[7];
    }else{
        uint32 inverse[8];
        uint32 temporary=sf_draft_guest_address(inverse);
        *SF_DRAFT_PTR(volatile uint32,position)=*SF_DRAFT_PTR(volatile uint32,frame+0x14u);
        *SF_DRAFT_PTR(volatile uint32,position+4u)=*SF_DRAFT_PTR(volatile uint32,frame+0x18u);
        *SF_DRAFT_PTR(volatile uint32,position+8u)=*SF_DRAFT_PTR(volatile uint32,frame+0x1cu);
        sf_EGSMath_MatrixInvert(relative,temporary);
        sf_ApplyMatrixLV(temporary,position,position);
        *SF_DRAFT_PTR(volatile uint32,position)+=inverse[5];
        *SF_DRAFT_PTR(volatile uint32,position+4u)+=inverse[6];
        *SF_DRAFT_PTR(volatile uint32,position+8u)+=inverse[7];
    }
    *SF_DRAFT_PTR(volatile uint32,position+4u)=0u-*SF_DRAFT_PTR(volatile uint32,position+4u);
    return 0;
}

sint32 sf_EGSFrameSetPosition(uint32 frame,uint32 relative,uint32 position)
{
    sint32 result;
    uint32 node=*SF_DRAFT_PTR(volatile uint32,frame+0x20u);
    FUNCTION_MARKER(0x800DC8ACu,"SCUS_942.40");
    if(node!=0u){
        uint32 transformed[3];
        result=sf_EGSFrameTransformPoint((sint32)position,relative,*SF_DRAFT_PTR(volatile uint32,node+0x20u),sf_draft_guest_address(transformed));
        transformed[1]=0u-transformed[1];
        *SF_DRAFT_PTR(volatile uint32,*SF_DRAFT_PTR(volatile uint32,frame+0x20u)+0x14u)=transformed[0];
        *SF_DRAFT_PTR(volatile uint32,*SF_DRAFT_PTR(volatile uint32,frame+0x20u)+0x18u)=transformed[1];
        *SF_DRAFT_PTR(volatile uint32,*SF_DRAFT_PTR(volatile uint32,frame+0x20u)+0x1cu)=transformed[2];
        *SF_DRAFT_PTR(volatile uint8,*SF_DRAFT_PTR(volatile uint32,frame+0x20u)+0x2cu)=1;
    }else{
        uint32 transformed[3];
        result=sf_EGSFrameTransformPoint((sint32)position,relative,0u,sf_draft_guest_address(transformed));
        transformed[1]=0u-transformed[1];
        *SF_DRAFT_PTR(volatile uint32,frame+0x14u)=transformed[0];
        *SF_DRAFT_PTR(volatile uint32,frame+0x18u)=transformed[1];
        *SF_DRAFT_PTR(volatile uint32,frame+0x1cu)=transformed[2];
    }
    return result;
}

sint32 sf_EGSFrameGetOrientation(uint32 frame,uint32 relative,uint32 orientation)
{
    uint32 matrix[8];
    sint32 result;
    FUNCTION_MARKER(0x800DC730u,"SCUS_942.40");
    result=sf_EGSFrameGetRotationMatrix(frame,relative,sf_draft_guest_address(matrix));
    *SF_DRAFT_PTR(volatile uint32,orientation)=(uint32)(sint32)(signed short)((uint16 *)matrix)[2];
    *SF_DRAFT_PTR(volatile uint32,orientation+4u)=(uint32)(sint32)(signed short)((uint16 *)matrix)[5];
    *SF_DRAFT_PTR(volatile uint32,orientation+8u)=(uint32)(sint32)(signed short)((uint16 *)matrix)[8];
    return result;
}

sint32 sf_EGSFrameGetRotationMatrix(uint32 frame,uint32 relative,uint32 output)
{
    uint32 i;
    FUNCTION_MARKER(0x800DB9E0u,"SCUS_942.40");
    if(relative==frame){
        for(i=0u;i<9u;++i)*SF_DRAFT_PTR(volatile uint16,output+2u*i)=*SF_DRAFT_PTR(volatile uint16,SF_ADDR_gEGSIdentityMatrix+2u*i);
    }else if(relative==0u){
        for(i=0u;i<9u;++i)*SF_DRAFT_PTR(volatile uint16,output+2u*i)=*SF_DRAFT_PTR(volatile uint16,frame+2u*i);
    }else if(frame==0u){
        sf_TransposeMatrix(relative,(sint32)output);
        *SF_DRAFT_PTR(volatile uint32,output+0x14u)=*SF_DRAFT_PTR(volatile uint32,relative+0x14u);
        *SF_DRAFT_PTR(volatile uint32,output+0x18u)=*SF_DRAFT_PTR(volatile uint32,relative+0x18u);
        *SF_DRAFT_PTR(volatile uint32,output+0x1cu)=*SF_DRAFT_PTR(volatile uint32,relative+0x1cu);
    }else{
        uint32 inverse[8];
        uint32 temporary=sf_draft_guest_address(inverse);
        sf_TransposeMatrix(relative,(sint32)temporary);
        inverse[5]=*SF_DRAFT_PTR(volatile uint32,relative+0x14u);
        inverse[6]=*SF_DRAFT_PTR(volatile uint32,relative+0x18u);
        inverse[7]=*SF_DRAFT_PTR(volatile uint32,relative+0x1cu);
        sf_MulMatrix0(temporary,frame,output);
    }
    *SF_DRAFT_PTR(volatile uint32,output+0x14u)=0;
    *SF_DRAFT_PTR(volatile uint32,output+0x18u)=0;
    *SF_DRAFT_PTR(volatile uint32,output+0x1cu)=0;
    *SF_DRAFT_PTR(volatile uint16,output+2u)=(uint16)(0u-*SF_DRAFT_PTR(volatile uint16,output+2u));
    *SF_DRAFT_PTR(volatile uint16,output+6u)=(uint16)(0u-*SF_DRAFT_PTR(volatile uint16,output+6u));
    *SF_DRAFT_PTR(volatile uint16,output+10u)=(uint16)(0u-*SF_DRAFT_PTR(volatile uint16,output+10u));
    *SF_DRAFT_PTR(volatile uint16,output+14u)=(uint16)(0u-*SF_DRAFT_PTR(volatile uint16,output+14u));
    *SF_DRAFT_PTR(volatile uint32,output+0x18u)=0u-*SF_DRAFT_PTR(volatile uint32,output+0x18u);
    return 0;
}
