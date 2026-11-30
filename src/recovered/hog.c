#include "sf/recovered.h"

uint32_t EGSHogGetBlock(SfHogHandleView4 *handle,int32_t index,uint32_t *output)
{
    uint32_t image;
    if (handle==NULL || (image=SF_HOG_HANDLE(handle)->image)==0 || output==NULL)
        return 1;
    if (index<0 || index>=SF_HOG_HEADER(image)->count)
        return 14;
    *SF_HOG_OUTPUT(output)=image+SF_HOG_HEADER(image)->payload+SF_HOG_WORD(image+SF_HOG_HEADER(image)->entries)[index];
    return 0;
}

uint32_t EGSHogGetBlockByName(SfHogHandleView4 *handle,const char *name,uint32_t *output)
{
#ifdef SF_PS1_MATCHING
    /* Observed target-frame area only; original purpose/declaration unknown. */
    uint8_t observed_frame_area_10[8];
#endif
    uint32_t offset,names;
    int32_t index;
    uint8_t byte;
    if (handle==NULL || SF_HOG_HANDLE(handle)->image==0 || name==NULL)
        return 1;
    offset=0;
    if (output==NULL)
        return 1;
    index=0;
    if (SF_HOG_HEADER(SF_HOG_HANDLE(handle)->image)->count<=0)
        return 5;
    do {
        if (sf_hog_compare(name,(const char *)(uintptr_t)(SF_HOG_HANDLE(handle)->image+SF_HOG_HEADER(SF_HOG_HANDLE(handle)->image)->names+offset))==0)
            break;
        names=SF_HOG_HANDLE(handle)->image+SF_HOG_HEADER(SF_HOG_HANDLE(handle)->image)->names;
        if (SF_HOG_BYTE(names+offset++)[0]!=0) {
            uint32_t cursor=offset+names;
            do {
                byte=SF_HOG_BYTE(cursor++)[0];
                ++offset;
            } while (byte!=0);
        }
        ++index;
    } while (index<SF_HOG_HEADER(SF_HOG_HANDLE(handle)->image)->count);
    if (index>=SF_HOG_HEADER(SF_HOG_HANDLE(handle)->image)->count)
        return 5;
    *SF_HOG_OUTPUT(output)=SF_HOG_HANDLE(handle)->image+SF_HOG_HEADER(SF_HOG_HANDLE(handle)->image)->payload+SF_HOG_WORD(SF_HOG_HANDLE(handle)->image+SF_HOG_HEADER(SF_HOG_HANDLE(handle)->image)->entries)[index];
    return 0;
}
