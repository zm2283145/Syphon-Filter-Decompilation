#include "game_draft.h"
#include "../../../include/sf/matrix32.h"
sint32 sf_EGSFrameGetMatrix(uint32 frame,uint32 relative,sint32 matrix)
{
    uint32 address=(uint32)matrix;
    SfMatrix32 *output=SF_DRAFT_PTR(SfMatrix32,address);
    FUNCTION_MARKER(0x800DBBD4u,"SCUS_942.40");
    if(relative==frame){
        sf_get_matrix_copy(output,SF_DRAFT_PTR(SfMatrix32,SF_GET_MATRIX_IDENTITY_ADDR),3);
    }else if(relative==0){
        sf_get_matrix_copy(output,SF_DRAFT_PTR(SfMatrix32,frame),4);
    }else if(frame==0){
        sf_EGSMath_MatrixInvert(relative,address);
    }else{
        SfMatrix32 inverse;
        sf_EGSMath_MatrixInvert(relative,sf_draft_guest_address(&inverse));
        sf_CompMatrixLV(sf_draft_guest_address(&inverse),frame,address);
    }
    sf_get_matrix_adjust(output);
    return 0;
}
