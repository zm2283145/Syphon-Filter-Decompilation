#include "sf/recovered.h"

/* Retail MAIN frame/geometry/device wrappers (main-b). Names from prototype SIPHON.MAP. */

int32_t EGSFrameRotateLocalYXZ(void *frame, void *angles)
{
    return EGSFrameRotateYXZ(frame, frame, angles);
}

int32_t EGSFrameSetRotationLocalYXZ(void *frame, void *angles)
{
    return EGSFrameSetRotationYXZ(frame, frame, angles);
}

int32_t EGSFrameSetIdentityRotationMatrix(void *frame, void *reference)
{
    return EGSFrameSetRotationMatrix(frame, reference, &gEGSIdentityMatrix);
}

int32_t EGSFrameSetIdentityMatrix(void *frame, void *reference)
{
    return EGSFrameSetMatrix(frame, reference, &gEGSIdentityMatrix);
}

int32_t EGSGeometry_ReverseTransformPoint(void *a, void *b, void *c)
{
    EGSMath_VectorApplyReverseMatrix(a, b, c);
    return 0;
}

int32_t EGSGeometry_TransformVector(const SfVector3 *input, SfMatrix32 *matrix, SfVector3 *output)
{
    ApplyMatrixLV(matrix, input, output);
    return 0;
}

int32_t EGSDeviceControllerStop(void)
{
    PadStopCom();
    return 0;
}
