#include "sf/recovered.h"

int32_t EGSFrameSetPositionLocal(SfFrame *frame,const SfVector3 *position)
{
    return EGSFrameSetPosition(frame,(SfAddress)(uintptr_t)frame,position);
}

int32_t EGSFrameMove(SfFrame *frame,SfAddress relative,const SfVector3 *delta)
{
    SfVector3 position;
    int32_t result=EGSFrameGetPosition(frame,(const SfFrame *)(uintptr_t)relative,&position);
    SF_MOVE_ACCESS(SfVector3,&position)->word[0]+=SF_MOVE_ACCESS(const SfVector3,delta)->word[0];
    SF_MOVE_ACCESS(SfVector3,&position)->word[1]+=SF_MOVE_ACCESS(const SfVector3,delta)->word[1];
    SF_MOVE_ACCESS(SfVector3,&position)->word[2]+=SF_MOVE_ACCESS(const SfVector3,delta)->word[2];
    if(!result)result=EGSFrameSetPosition(frame,relative,&position);
    return result;
}

int32_t EGSFrameMoveLocal(SfFrame *frame,const SfVector3 *delta)
{
    return EGSFrameMove(frame,(SfAddress)(uintptr_t)frame,delta);
}
