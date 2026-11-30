#include "sf/recovered.h"
uint32_t EGSHogClose(uint32_t *output)
{
    uint32_t image,result;
    if (output==0)
        goto invalid;
    result=1;
    if (*SF_HOG_OUTPUT(output)==0)
        return result;
    image=*SF_HOG_WORD(*SF_HOG_OUTPUT(output));
    if (image==0) {
invalid:
        return 1;
    }
    sf_hog_close_free(image);
    sf_hog_close_free(*SF_HOG_OUTPUT(output));
    result=0;
    *SF_HOG_OUTPUT(output)=0;
    return result;
}
