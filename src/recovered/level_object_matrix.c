#include "sf/recovered.h"
int32_t LevelGetGameObjectMatrix(int32_t index,SfMatrix32 *output)
{
    int32_t result;
    if(index>=SF_LEVEL_MATRIX_COUNT || index<0)return 0;
    else{
        result=1;
#ifdef SF_PS1_MATCHING
        *output=SF_LEVEL_MATRIX_RECORD(index)->matrix_04;
#else
        sf_get_matrix_copy(output,&SF_LEVEL_MATRIX_RECORD(index)->matrix_04,4);
#endif
    }
    return result;
}
