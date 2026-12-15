/* SF1 unit: egs_ports_b part 7 of 10 */
int32_t EGSFrameCreate(void **frame, void *unused)
{
    int32_t *created = (int32_t *)EGSMemMalloc(36);

    (void)unused;
    *frame = created;
    if (created == 0)
        return 3;
#ifdef SF_PS1_MATCHING
    *(SfMatrix32Words *)created = *(SfMatrix32Words *)&gEGSIdentityMatrix;
#else
    { const void *ident = &gEGSIdentityMatrix; *(SfMatrix32Words *)created = *(const SfMatrix32Words *)ident; }
#endif
    ((int32_t *)*frame)[8] = 0;
    return 0;
}

int32_t EGSFrameCreateNode(void *frame_arg, void *parent)
{
    uint8_t *frame = (uint8_t *)frame_arg;
    SfHierNode *n;

    if (!frame)
        return 24;
    if (*(SfHierNode **)(frame + 32))
        return 1;
    n = (SfHierNode *)EGSMemMalloc(48);
    *(SfHierNode **)(frame + 32) = n;
    if (!n)
        return 3;
#ifdef SF_PS1_MATCHING
    n->matrix = *(SfMatrix32Words *)&gEGSIdentityMatrix;
#else
    { const void *ident = &gEGSIdentityMatrix; n->matrix = *(const SfMatrix32Words *)ident; }
#endif
    (*(SfHierNode **)(frame + 32))->parent = 0;
    (*(SfHierNode **)(frame + 32))->next_sibling = 0;
    (*(SfHierNode **)(frame + 32))->first_child = 0;
    (*(SfHierNode **)(frame + 32))->dirty = 0;
    EGSFrameAddNode(frame, parent);
    return 0;
}

void EGSFrameSetLocalAxes(void *frame, void *relative, int32_t *x, int32_t *y, int32_t *z)
{
    int16_t m[16];

    m[0] = x[0];
    m[3] = x[1];
    m[6] = x[2];
    m[1] = y[0];
    m[4] = y[1];
    m[7] = y[2];
    m[2] = z[0];
    m[5] = z[1];
    m[8] = z[2];
    EGSFrameSetRotationMatrix(frame, relative, (SfMatrix32 *)m);
}


/* SF1 unit: egs_frame_b part 8 of 24 */
int32_t EGSFrameCreateWithNode(void **frame, void *a1)
{
    int32_t result = EGSFrameCreate(frame, a1);

    if (result != 0)
        return result;
    result = EGSFrameCreateNode(*frame, a1);
    if (result != 0)
        return result;
    return 0;
}


/* SF1 unit: egs_frame_b part 22 of 24 */
/* EGSFrameAddNode (SIPHON.MAP; SF2 EGSFrameAddNode without the UpdateNode call): link a frame under a new parent
 * (creating nodes on demand); unless the node is dirty, re-set its matrix from the frame's own copy with the
 * Y-axis terms negated. */
int32_t EGSFrameAddNode(void *frame, void *parent)
{
    SfGteMatrix mat;
    int32_t err;

    if (frame == 0 && parent == 0)
        return 24;
    if (parent != 0 && *(uint8_t **)((uint8_t *)parent + 32) == 0
        && (err = EGSFrameCreateNode(parent, 0)) != 0)
        return err;
    if (frame == 0)
        return 0;
    if (*(uint8_t **)((uint8_t *)frame + 32) == 0) {
        if ((err = EGSFrameCreateNode(frame, parent)) != 0)
            return err;
    } else {
        if (*(uint8_t **)(*(uint8_t **)((uint8_t *)frame + 32) + 32) != 0)
            EGSFrameRemoveNode(frame);
        *(uint8_t **)(*(uint8_t **)((uint8_t *)frame + 32) + 32) = (uint8_t *)parent;
        if (parent != 0) {
            *(uint8_t **)(*(uint8_t **)((uint8_t *)frame + 32) + 36) = *(uint8_t **)(*(uint8_t **)((uint8_t *)parent + 32) + 40);
            *(uint8_t **)(*(uint8_t **)((uint8_t *)parent + 32) + 40) = (uint8_t *)frame;
        }
        if (*(*(uint8_t **)((uint8_t *)frame + 32) + 44) != 0)
            return 0;
        mat.m[0][0] = ((SfGteMatrix *)frame)->m[0][0];
        mat.m[0][1] = -((SfGteMatrix *)frame)->m[0][1];
        mat.m[0][2] = ((SfGteMatrix *)frame)->m[0][2];
        mat.m[1][0] = -((SfGteMatrix *)frame)->m[1][0];
        mat.m[1][1] = ((SfGteMatrix *)frame)->m[1][1];
        mat.m[1][2] = -((SfGteMatrix *)frame)->m[1][2];
        mat.m[2][0] = ((SfGteMatrix *)frame)->m[2][0];
        mat.m[2][1] = -((SfGteMatrix *)frame)->m[2][1];
        mat.m[2][2] = ((SfGteMatrix *)frame)->m[2][2];
        mat.t[0] = ((SfGteMatrix *)frame)->t[0];
        mat.t[1] = -((SfGteMatrix *)frame)->t[1];
        mat.t[2] = ((SfGteMatrix *)frame)->t[2];
        EGSFrameSetMatrix(frame, 0, (SfMatrix32 *)&mat);
    }
    return 0;
}


/* SF1 unit: egs_ports_b2 part 10 of 10 */
/* EGSFrameRemoveNode (SIPHON.MAP; SF2 match): unlink a frame from its parent's child list (frame node at +32:
 * parent +32, next sibling +36, first child +40, dirty flag +44). 0 on success or when there is nothing to
 * unlink, 43 on a broken link. */
int32_t EGSFrameRemoveNode(uint8_t *frame)
{
    struct node { int32_t m[8]; uint8_t *parent; uint8_t *next; uint8_t *child; unsigned char dirty; };
#define NODE(f) (*(struct node **)((uint8_t *)(f) + 32))
    struct node *pnode;
    struct node *n;
    uint8_t *parent;
    uint8_t *child;
    uint8_t *prev;

    if (!frame)
        return 0;
    if (!NODE(frame))
        return 43;
    parent = NODE(frame)->parent;
    if (!parent)
        return 0;
    pnode = NODE(parent);
    if (!pnode)
        return 43;
    child = pnode->child;
    if (!child)
        return 43;
    if (frame == child) {
        pnode->child = NODE(frame)->next;
    } else {
        goto body;
    test:
        if (child == frame)
            goto done;
    body:
        prev = child;
        n = NODE(prev);
        if (!n)
            return 43;
        child = n->next;
        if (child)
            goto test;
    done:
        n = NODE(prev);
        if (!n)
            return 43;
        if (!n->next)
            return 43;
        n->next = NODE(frame)->next;
    }
    NODE(frame)->parent = 0;
    NODE(frame)->dirty = 1;
    return 0;
#undef NODE
}

/* SF1 unit: egs_misc_b part 20 of 28 */
int32_t EGSFrameUpdateNode(void)
{
    return iEGSFrameUpdateHierarchyAbove();
}


/* SF1 unit: sdk_frame part 2 of 2 */
int32_t EGSFrameGetPosition(const SfFrame *frame,const SfFrame *relative,SfVector3 *position)
{
    if (relative == frame) {
        SF_GET_POSITION_ACCESS(SfVector3,position)->word[0] = 0;
        SF_GET_POSITION_ACCESS(SfVector3,position)->word[1] = 0;
        SF_GET_POSITION_ACCESS(SfVector3,position)->word[2] = 0;
    } else if (relative == NULL) {
        SF_GET_POSITION_ACCESS(SfVector3,position)->word[0] = SF_GET_POSITION_ACCESS(const SfFrame,frame)->x_14;
        SF_GET_POSITION_ACCESS(SfVector3,position)->word[1] = SF_GET_POSITION_ACCESS(const SfFrame,frame)->y_18;
        SF_GET_POSITION_ACCESS(SfVector3,position)->word[2] = SF_GET_POSITION_ACCESS(const SfFrame,frame)->z_1c;
    } else if (frame == NULL) {
        SfMatrix32 inverse;
        EGSMath_MatrixInvert(relative,&inverse);
        SF_GET_POSITION_ACCESS(SfVector3,position)->word[0] = inverse.translation[0];
        SF_GET_POSITION_ACCESS(SfVector3,position)->word[1] = inverse.translation[1];
        SF_GET_POSITION_ACCESS(SfVector3,position)->word[2] = inverse.translation[2];
    } else {
        SfMatrix32 inverse;
        SF_GET_POSITION_ACCESS(SfVector3,position)->word[0] = SF_GET_POSITION_ACCESS(const SfFrame,frame)->x_14;
        SF_GET_POSITION_ACCESS(SfVector3,position)->word[1] = SF_GET_POSITION_ACCESS(const SfFrame,frame)->y_18;
        SF_GET_POSITION_ACCESS(SfVector3,position)->word[2] = SF_GET_POSITION_ACCESS(const SfFrame,frame)->z_1c;
        EGSMath_MatrixInvert(relative,&inverse);
        ApplyMatrixLV(&inverse,position,position);
        SF_GET_POSITION_ACCESS(SfVector3,position)->word[0] += inverse.translation[0];
        SF_GET_POSITION_ACCESS(SfVector3,position)->word[1] += inverse.translation[1];
        SF_GET_POSITION_ACCESS(SfVector3,position)->word[2] += inverse.translation[2];
    }
    SF_GET_POSITION_ACCESS(SfVector3,position)->word[1] = 0u - SF_GET_POSITION_ACCESS(SfVector3,position)->word[1];
    return 0;
}

int32_t EGSFrameSetPosition(SfFrame *frame, SfAddress relative, const SfVector3 *position)
{
    int32_t result;
    if (SF_POSITION_NODE(frame) != 0) {
        SfVector3 transformed;
        result = EGSFrameTransformPoint(position, relative, SF_POSITION_PTR(SF_POSITION_NODE(frame))->parent, &transformed);
        transformed.word[1] = 0u - transformed.word[1];
        SF_POSITION_PTR(SF_POSITION_NODE(frame))->x_14 = transformed.word[0];
        SF_POSITION_PTR(SF_POSITION_NODE(frame))->y_18 = transformed.word[1];
        SF_POSITION_PTR(SF_POSITION_NODE(frame))->z_1c = transformed.word[2];
        SF_POSITION_PTR(SF_POSITION_NODE(frame))->dirty_2c = 1;
    } else {
        SfVector3 transformed;
        result = EGSFrameTransformPoint(position, relative, 0, &transformed);
        transformed.word[1] = 0u - transformed.word[1];
        frame->x_14 = transformed.word[0];
        frame->y_18 = transformed.word[1];
        frame->z_1c = transformed.word[2];
    }
    return result;
}

int32_t EGSFrameGetOrientation(SfAddress frame,SfAddress relative,SfVector3 *orientation)
{
    SfMatrix32 matrix;
    int32_t result=EGSFrameGetRotationMatrix((SfMatrix32 *)(uintptr_t)frame,(SfMatrix32 *)(uintptr_t)relative,&matrix);
    orientation->word[0]=(uint32_t)(int32_t)(int16_t)matrix.rotation[2];
    orientation->word[1]=(uint32_t)(int32_t)(int16_t)matrix.rotation[5];
    orientation->word[2]=(uint32_t)(int32_t)(int16_t)matrix.rotation[8];
    return result;
}

int32_t EGSFrameGetRotationMatrix(SfMatrix32 *frame,SfMatrix32 *relative,SfMatrix32 *output)
{
    if (relative == frame) {
        SF_ROTATION_ACCESS(output)->rotation[0] = SF_ROTATION_ACCESS(&gEGSIdentityMatrix)->rotation[0];
        SF_ROTATION_ACCESS(output)->rotation[1] = SF_ROTATION_ACCESS(&gEGSIdentityMatrix)->rotation[1];
        SF_ROTATION_ACCESS(output)->rotation[2] = SF_ROTATION_ACCESS(&gEGSIdentityMatrix)->rotation[2];
        SF_ROTATION_ACCESS(output)->rotation[3] = SF_ROTATION_ACCESS(&gEGSIdentityMatrix)->rotation[3];
        SF_ROTATION_ACCESS(output)->rotation[4] = SF_ROTATION_ACCESS(&gEGSIdentityMatrix)->rotation[4];
        SF_ROTATION_ACCESS(output)->rotation[5] = SF_ROTATION_ACCESS(&gEGSIdentityMatrix)->rotation[5];
        SF_ROTATION_ACCESS(output)->rotation[6] = SF_ROTATION_ACCESS(&gEGSIdentityMatrix)->rotation[6];
        SF_ROTATION_ACCESS(output)->rotation[7] = SF_ROTATION_ACCESS(&gEGSIdentityMatrix)->rotation[7];
        SF_ROTATION_ACCESS(output)->rotation[8] = SF_ROTATION_ACCESS(&gEGSIdentityMatrix)->rotation[8];
    } else if (relative == NULL) {
        SF_ROTATION_ACCESS(output)->rotation[0] = SF_ROTATION_ACCESS(frame)->rotation[0];
        SF_ROTATION_ACCESS(output)->rotation[1] = SF_ROTATION_ACCESS(frame)->rotation[1];
        SF_ROTATION_ACCESS(output)->rotation[2] = SF_ROTATION_ACCESS(frame)->rotation[2];
        SF_ROTATION_ACCESS(output)->rotation[3] = SF_ROTATION_ACCESS(frame)->rotation[3];
        SF_ROTATION_ACCESS(output)->rotation[4] = SF_ROTATION_ACCESS(frame)->rotation[4];
        SF_ROTATION_ACCESS(output)->rotation[5] = SF_ROTATION_ACCESS(frame)->rotation[5];
        SF_ROTATION_ACCESS(output)->rotation[6] = SF_ROTATION_ACCESS(frame)->rotation[6];
        SF_ROTATION_ACCESS(output)->rotation[7] = SF_ROTATION_ACCESS(frame)->rotation[7];
        SF_ROTATION_ACCESS(output)->rotation[8] = SF_ROTATION_ACCESS(frame)->rotation[8];
    } else if (frame == NULL) {
        TransposeMatrix(relative,output);
        SF_ROTATION_ACCESS(output)->translation[0] = SF_ROTATION_ACCESS(relative)->translation[0];
        SF_ROTATION_ACCESS(output)->translation[1] = SF_ROTATION_ACCESS(relative)->translation[1];
        SF_ROTATION_ACCESS(output)->translation[2] = SF_ROTATION_ACCESS(relative)->translation[2];
    } else {
        SfMatrix32 inverse;
        TransposeMatrix(relative,&inverse);
        inverse.translation[0] = SF_ROTATION_ACCESS(relative)->translation[0];
        inverse.translation[1] = SF_ROTATION_ACCESS(relative)->translation[1];
        inverse.translation[2] = SF_ROTATION_ACCESS(relative)->translation[2];
        MulMatrix0(&inverse,frame,output);
    }
    SF_ROTATION_FINAL_ACCESS(output)->translation[0] = 0;
    SF_ROTATION_FINAL_ACCESS(output)->translation[1] = 0;
    SF_ROTATION_FINAL_ACCESS(output)->translation[2] = 0;
    SF_ROTATION_FINAL_ACCESS(output)->rotation[1] = (uint16_t)(0u - SF_ROTATION_FINAL_ACCESS(output)->rotation[1]);
    SF_ROTATION_FINAL_ACCESS(output)->rotation[3] = (uint16_t)(0u - SF_ROTATION_FINAL_ACCESS(output)->rotation[3]);
    SF_ROTATION_FINAL_ACCESS(output)->rotation[5] = (uint16_t)(0u - SF_ROTATION_FINAL_ACCESS(output)->rotation[5]);
    SF_ROTATION_FINAL_ACCESS(output)->rotation[7] = (uint16_t)(0u - SF_ROTATION_FINAL_ACCESS(output)->rotation[7]);
    SF_ROTATION_FINAL_ACCESS(output)->translation[1] = 0u - SF_ROTATION_FINAL_ACCESS(output)->translation[1];
    return 0;
}

/* SF1 unit: frame_get_matrix */
#include "sf/recovered.h"
int32_t EGSFrameGetMatrix(SfAddress frame,SfAddress relative,uint32_t *matrix)
{
    SfMatrix32 *output=(SfMatrix32 *)matrix;
    if(relative==frame){
#ifdef SF_PS1_MATCHING
        *output=gEGSIdentityMatrix;
#else
        sf_get_matrix_copy(output,&gEGSIdentityMatrix,3);
#endif
    }else if(relative==0){
#ifdef SF_PS1_MATCHING
        *output=*(const SfMatrix32 *)SF_MATRIX_FRAME(frame);
#else
        sf_get_matrix_copy(output,SF_MATRIX_FRAME(frame),4);
#endif
    }else if(frame==0){
        EGSMath_MatrixInvert(SF_MATRIX_FRAME(relative),output);
    }else{
        SfMatrix32 inverse;
        EGSMath_MatrixInvert(SF_MATRIX_FRAME(relative),&inverse);
        CompMatrixLV(&inverse,SF_MATRIX_FRAME(frame),output);
    }
#ifdef SF_PS1_MATCHING
    SF_MATRIX_ACCESS(output)->rotation[1]=(uint16_t)(0u-SF_MATRIX_ACCESS(output)->rotation[1]);
    SF_MATRIX_ACCESS(output)->rotation[3]=(uint16_t)(0u-SF_MATRIX_ACCESS(output)->rotation[3]);
    SF_MATRIX_ACCESS(output)->rotation[5]=(uint16_t)(0u-SF_MATRIX_ACCESS(output)->rotation[5]);
    SF_MATRIX_ACCESS(output)->rotation[7]=(uint16_t)(0u-SF_MATRIX_ACCESS(output)->rotation[7]);
    SF_MATRIX_ACCESS(output)->translation[1]=0u-SF_MATRIX_ACCESS(output)->translation[1];
#else
    sf_get_matrix_adjust(output);
#endif
    return 0;
}

/* SF1 unit: egs_frame_b part 20 of 24 */
/* EGSFrameSetRotationYXZ (SIPHON.MAP): same YXZ angle-to-matrix step as EGSGeometry_VectorRotateYXZ. */
int32_t EGSFrameSetRotationYXZ(void *frame, void *reference, void *angles)
{
    SfMatrix32 m;
    SfRotAngles rot;
    SfMatrix32 *mp;

    rot.vx = -((int32_t *)angles)[0];
    rot.vy = ((int32_t *)angles)[1];
    rot.vz = -((int32_t *)angles)[2];
    mp = &m;
    RotMatrixYXZ(&rot, mp);
    mp->rotation[1] = -mp->rotation[1];
    mp->rotation[3] = -mp->rotation[3];
    mp->rotation[5] = -mp->rotation[5];
    mp->rotation[7] = -mp->rotation[7];
    return EGSFrameSetRotationMatrix(frame, reference, mp);
}

/* EGSFrameRotateYXZ / EGSFrameRevolveYXZ (SIPHON.MAP): apply a YXZ angle rotation to a frame's
 * rotation matrix (MulMatrix0) or full matrix (CompMatrixLV), then re-orthonormalize. */
int32_t EGSFrameRotateYXZ(void *frame, void *reference, void *angles)
{
    SfMatrix32 current;
    SfMatrix32 rotation;
    int32_t result;

    result = EGSFrameGetRotationMatrix((SfMatrix32 *)frame, (SfMatrix32 *)reference, &current);
    sfAngleToMatrixYXZ((int32_t *)angles, &rotation);
    MulMatrix0(&rotation, &current, &current);
    if (result == 0)
        result = EGSFrameSetRotationMatrix(frame, reference, &current);
    EGSFrameRotationMatrixOrthonormalize((SfOrthoFrame *)frame);
    return result;
}

int32_t EGSFrameRevolveYXZ(void *frame, void *reference, void *angles)
{
    SfMatrix32 current;
    SfMatrix32 rotation;
    int32_t result;

    result = EGSFrameGetMatrix((SfAddress)(uintptr_t)frame, (SfAddress)(uintptr_t)reference, (uint32_t *)&current);
    sfAngleToMatrixYXZ((int32_t *)angles, &rotation);
    CompMatrixLV(&rotation, (const SfFrame *)&current, &current);
    if (result == 0)
        result = EGSFrameSetMatrix(frame, reference, &current);
    EGSFrameRotationMatrixOrthonormalize((SfOrthoFrame *)frame);
    return result;
}

/* EGSFrameSetOrientation (SIPHON.MAP): build a rotation matrix whose third column is the unit
 * direction, first column the horizontal perpendicular (z, 0, -x) (or +Z when vertical), second their
 * cross product; apply an optional roll about Z and set it as the frame's rotation. */
int32_t EGSFrameSetOrientation(void *frame, void *relative, SfRotVec *direction, int32_t roll)
{
    SfRotVec up;
    SfRotVec side;
    SfRotVec dir;
    SfMatrix32 m;
    SfMatrix32 rotation;
    SfRotVec angles;

    if (frame == 0 || direction == 0
        || (direction->vx == 0 && direction->vy == 0 && direction->vz == 0) == 1)
        return 1;
    GTEMath_VectorNormal((uint32_t)(uintptr_t)direction, (uint32_t)(uintptr_t)&dir);
    up.vx = dir.vz;
    up.vy = 0;
    up.vz = -dir.vx;
    if ((up.vx == 0 && up.vy == 0 && up.vz == 0) == 1)
        up.vz = 4096;
    GTEMath_VectorNormal((uint32_t)(uintptr_t)&up, (uint32_t)(uintptr_t)&up);
    OuterProduct12(&dir, &up, &side);
    m.rotation[0] = up.vx;
    m.rotation[3] = up.vy;
    m.rotation[6] = up.vz;
    m.rotation[1] = side.vx;
    m.rotation[4] = side.vy;
    m.rotation[7] = side.vz;
    m.rotation[2] = dir.vx;
    m.rotation[5] = dir.vy;
    m.rotation[8] = dir.vz;
    if (roll != 0) {
        angles.vx = 0;
        angles.vy = 0;
        angles.vz = roll;
        sfAngleToMatrixYXZ(&angles.vx, &rotation);
        MulMatrix0(&m, &rotation, &m);
    }
    return EGSFrameSetRotationMatrix(frame, relative, &m);
}

/* EGSFrameSetOrientation_WithReferenceUpDirection (SIPHON.MAP): as EGSFrameSetOrientation, but the
 * first column is reference x direction. */
int32_t EGSFrameSetOrientation_WithReferenceUpDirection(void *frame, void *relative, SfRotVec *direction, SfRotVec *up_reference, int32_t roll)
{
    SfRotVec up;
    SfRotVec side;
    SfRotVec dir;
    SfMatrix32 m;
    SfMatrix32 rotation;
    SfRotVec angles;

    if (frame == 0 || direction == 0
        || (direction->vx == 0 && direction->vy == 0 && direction->vz == 0) == 1)
        return 1;
    GTEMath_VectorNormal((uint32_t)(uintptr_t)direction, (uint32_t)(uintptr_t)&dir);
    OuterProduct12(up_reference, &dir, &up);
    if ((up.vx == 0 && up.vy == 0 && up.vz == 0) == 1)
        up.vz = 4096;
    GTEMath_VectorNormal((uint32_t)(uintptr_t)&up, (uint32_t)(uintptr_t)&up);
    OuterProduct12(&dir, &up, &side);
    m.rotation[0] = up.vx;
    m.rotation[3] = up.vy;
    m.rotation[6] = up.vz;
    m.rotation[1] = side.vx;
    m.rotation[4] = side.vy;
    m.rotation[7] = side.vz;
    m.rotation[2] = dir.vx;
    m.rotation[5] = dir.vy;
    m.rotation[8] = dir.vz;
    if (roll != 0) {
        angles.vx = 0;
        angles.vy = 0;
        angles.vz = roll;
        sfAngleToMatrixYXZ(&angles.vx, &rotation);
        MulMatrix0(&m, &rotation, &m);
    }
    return EGSFrameSetRotationMatrix(frame, relative, &m);
}


/* SF1 unit: egs_frame_b part 1 of 24 */
#include "sf/recovered.h"
#ifdef _MSC_VER
#pragma warning(disable: 4244) /* angle words narrowed to SVECTOR halfwords as compiled */
#endif
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope callee declarations mirror the original units */
#endif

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


/* SF1 unit: egs_frame_b part 4 of 24 */
int32_t EGSFrameRotateParentYXZ(SfFrame *frame, void * value)
{
    if (frame->node != 0)
        return EGSFrameRotateYXZ(frame, (void *)(uintptr_t)(((SfFrameNode *)(uintptr_t)frame->node)->parent), value);
    else
        return EGSFrameRotateYXZ(frame, 0, value);
}

int32_t EGSFrameRevolveParentYXZ(SfFrame *frame, void * value)
{
    if (frame->node != 0)
        return EGSFrameRevolveYXZ(frame, (void *)(uintptr_t)(((SfFrameNode *)(uintptr_t)frame->node)->parent), value);
    else
        return EGSFrameRevolveYXZ(frame, 0, value);
}

int32_t EGSFrameSetRotationParentYXZ(SfFrame *frame, void * value)
{
    if (frame->node != 0)
        return EGSFrameSetRotationYXZ(frame, (void *)(uintptr_t)(((SfFrameNode *)(uintptr_t)frame->node)->parent), value);
    else
        return EGSFrameSetRotationYXZ(frame, 0, value);
}

int32_t EGSFrameSetRotationMatrixParent(SfFrame *frame, void * value)
{
    if (frame->node != 0)
        return EGSFrameSetRotationMatrix(frame, (void *)(uintptr_t)(((SfFrameNode *)(uintptr_t)frame->node)->parent), value);
    else
        return EGSFrameSetRotationMatrix(frame, 0, value);
}

int32_t EGSFrameSetMatrixParent(SfFrame *frame, void * value)
{
    if (frame->node != 0)
        return EGSFrameSetMatrix(frame, (void *)(uintptr_t)(((SfFrameNode *)(uintptr_t)frame->node)->parent), value);
    else
        return EGSFrameSetMatrix(frame, 0, value);
}

int32_t EGSFrameSetPositionParent(SfFrame *frame, const SfVector3 * value)
{
    if (frame->node != 0)
        return EGSFrameSetPosition(frame, (((SfFrameNode *)(uintptr_t)frame->node)->parent), value);
    else
        return EGSFrameSetPosition(frame, 0, value);
}

int32_t EGSFrameMoveParent(SfFrame *frame, const SfVector3 * value)
{
    if (frame->node != 0)
        return EGSFrameMove(frame, (((SfFrameNode *)(uintptr_t)frame->node)->parent), value);
    else
        return EGSFrameMove(frame, 0, value);
}


/* SF1 unit: egs_frame_b part 24 of 24 */
int32_t EGSFrameSetMatrix(SfFrame *frame, SfMatrix32 *parent_matrix, SfMatrix32 *m)
{
    SfMatrix32 inv;
    SfMatrix32 tmp;
    SfFrameMatrixNode *node;
    int32_t ret;

    if (frame == 0)
        return 24;
    m->rotation[1] = -m->rotation[1];
    m->rotation[3] = -m->rotation[3];
    m->rotation[5] = -m->rotation[5];
    m->rotation[7] = -m->rotation[7];
    m->translation[1] = 0u - m->translation[1];
    node = (SfFrameMatrixNode *)(uintptr_t)frame->node;
    if (node != 0) {
        if ((uintptr_t)parent_matrix == node->parent) {
            node->matrix = *m;
        } else if (parent_matrix == 0 && node->parent != 0) {
            EGSMath_MatrixInvert((const SfFrame *)(uintptr_t)node->parent, &inv);
            CompMatrixLV(&inv, (const SfFrame *)m, (SfMatrix32 *)(uintptr_t)frame->node);
        } else if (parent_matrix != 0 && node->parent == 0) {
            CompMatrixLV(parent_matrix, (const SfFrame *)m, (SfMatrix32 *)node);
        } else {
            CompMatrixLV(parent_matrix, (const SfFrame *)m, &tmp);
            EGSMath_MatrixInvert((const SfFrame *)(uintptr_t)((SfFrameMatrixNode *)(uintptr_t)frame->node)->parent, &inv);
            CompMatrixLV(&inv, (const SfFrame *)&tmp, (SfMatrix32 *)(uintptr_t)frame->node);
        }
        ((SfFrameMatrixNode *)(uintptr_t)frame->node)->dirty_2c = 1;
    } else if (parent_matrix != 0) {
        CompMatrixLV(parent_matrix, (const SfFrame *)m, (SfMatrix32 *)frame);
    } else {
        *(SfMatrix32 *)frame = *m;
    }
    ret = 0;
    m->rotation[1] = -m->rotation[1];
    m->rotation[3] = -m->rotation[3];
    m->rotation[5] = -m->rotation[5];
    m->rotation[7] = -m->rotation[7];
    m->translation[1] = 0u - m->translation[1];
    return ret;
}

#ifdef SF_PS1_MATCHING
/* The three independent US entries have identical bodies; their original names are unverified. */
int32_t sub_800DD9A8(const uint8_t *input, SfAddress frame, SfAddress relative, uint8_t *output)
{
#include "sf/frame_pair_match.h"
}
#endif

#ifdef SF_PS1_MATCHING
int32_t sub_800DDA48(const uint8_t *input, SfAddress frame, SfAddress relative, uint8_t *output)
{
#include "sf/frame_pair_match.h"
}
#endif

#ifdef SF_PS1_MATCHING
int32_t sub_800DDAE8(const uint8_t *input, SfAddress frame, SfAddress relative, uint8_t *output)
{
#include "sf/frame_pair_match.h"
}
#endif
int32_t EGSFrameSetRotationMatrix(SfFrame *frame, SfMatrix32 *parent, SfMatrix32 *m)
{
    SfMatrix32 inv;
    SfMatrix32 tmp;
    SfFrameMatrixNode *node;
    int32_t ret;

    if (frame == 0)
        return 24;
    m->rotation[1] = -m->rotation[1];
    m->rotation[3] = -m->rotation[3];
    m->rotation[5] = -m->rotation[5];
    m->rotation[7] = -m->rotation[7];
    m->translation[1] = 0u - m->translation[1];
    node = (SfFrameMatrixNode *)(uintptr_t)frame->node;
    if (node != 0) {
        if ((uintptr_t)parent == node->parent) {
            node->matrix.rotation[0] = m->rotation[0];
            ((SfFrameMatrixNode *)(uintptr_t)frame->node)->matrix.rotation[1] = m->rotation[1];
            ((SfFrameMatrixNode *)(uintptr_t)frame->node)->matrix.rotation[2] = m->rotation[2];
            ((SfFrameMatrixNode *)(uintptr_t)frame->node)->matrix.rotation[3] = m->rotation[3];
            ((SfFrameMatrixNode *)(uintptr_t)frame->node)->matrix.rotation[4] = m->rotation[4];
            ((SfFrameMatrixNode *)(uintptr_t)frame->node)->matrix.rotation[5] = m->rotation[5];
            ((SfFrameMatrixNode *)(uintptr_t)frame->node)->matrix.rotation[6] = m->rotation[6];
            ((SfFrameMatrixNode *)(uintptr_t)frame->node)->matrix.rotation[7] = m->rotation[7];
            ((SfFrameMatrixNode *)(uintptr_t)frame->node)->matrix.rotation[8] = m->rotation[8];
        } else if (parent == 0 && node->parent != 0) {
            TransposeMatrix((SfMatrix32 *)(uintptr_t)node->parent, &inv);
            inv.translation[0] = ((SfMatrix32 *)(uintptr_t)((SfFrameMatrixNode *)(uintptr_t)frame->node)->parent)->translation[0];
            inv.translation[1] = ((SfMatrix32 *)(uintptr_t)((SfFrameMatrixNode *)(uintptr_t)frame->node)->parent)->translation[1];
            inv.translation[2] = ((SfMatrix32 *)(uintptr_t)((SfFrameMatrixNode *)(uintptr_t)frame->node)->parent)->translation[2];
            MulMatrix0(&inv, m, (SfMatrix32 *)(uintptr_t)frame->node);
        } else if (parent != 0 && node->parent == 0) {
            MulMatrix0(parent, m, (SfMatrix32 *)node);
        } else {
            MulMatrix0(parent, m, &tmp);
            TransposeMatrix((SfMatrix32 *)(uintptr_t)((SfFrameMatrixNode *)(uintptr_t)frame->node)->parent, &inv);
            inv.translation[0] = ((SfMatrix32 *)(uintptr_t)((SfFrameMatrixNode *)(uintptr_t)frame->node)->parent)->translation[0];
            inv.translation[1] = ((SfMatrix32 *)(uintptr_t)((SfFrameMatrixNode *)(uintptr_t)frame->node)->parent)->translation[1];
            inv.translation[2] = ((SfMatrix32 *)(uintptr_t)((SfFrameMatrixNode *)(uintptr_t)frame->node)->parent)->translation[2];
            MulMatrix0(&inv, &tmp, (SfMatrix32 *)(uintptr_t)frame->node);
        }
        ((SfFrameMatrixNode *)(uintptr_t)frame->node)->dirty_2c = 1;
    } else if (parent != 0) {
        MulMatrix0(parent, m, (SfMatrix32 *)frame);
    } else {
        ((SfMatrix32 *)frame)->rotation[0] = m->rotation[0];
        ((SfMatrix32 *)frame)->rotation[1] = m->rotation[1];
        ((SfMatrix32 *)frame)->rotation[2] = m->rotation[2];
        ((SfMatrix32 *)frame)->rotation[3] = m->rotation[3];
        ((SfMatrix32 *)frame)->rotation[4] = m->rotation[4];
        ((SfMatrix32 *)frame)->rotation[5] = m->rotation[5];
        ((SfMatrix32 *)frame)->rotation[6] = m->rotation[6];
        ((SfMatrix32 *)frame)->rotation[7] = m->rotation[7];
        ((SfMatrix32 *)frame)->rotation[8] = m->rotation[8];
    }
    ret = 0;
    m->rotation[1] = -m->rotation[1];
    m->rotation[3] = -m->rotation[3];
    m->rotation[5] = -m->rotation[5];
    m->rotation[7] = -m->rotation[7];
    m->translation[1] = 0u - m->translation[1];
    return ret;
}
/* SF1 unit: egs_frame_b part 10 of 24 */
int32_t EGSFrameRotationMatrixOrthonormalizeYXZ(SfOrthoFrame *frame)
{
    if (frame == 0)
        return 24;
    if (frame->node != 0) {
        EGSMath_RotationMatrixOrthonormalizeYXZ(frame->node, frame->node);
        frame->node->dirty = 1;
    } else {
        EGSMath_RotationMatrixOrthonormalizeYXZ(frame, frame);
    }
    return 0;
}

int32_t EGSFrameRotationMatrixOrthonormalize(SfOrthoFrame *frame)
{
    if (frame == 0)
        return 24;
    if (frame->node != 0) {
        MatrixNormal_0(frame->node, frame->node);
        frame->node->dirty = 1;
    } else {
        MatrixNormal_0(frame, frame);
    }
    return 0;
}


/* SF1 unit: frame_move */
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

/* SF1 unit: frame_axes */
#include "sf/recovered.h"

/* MAP names confirmed; all C/type/local source ownership remains authored. */
int32_t EGSFrameGetLocalX(SfMatrix32 *frame,SfMatrix32 *relative,SfVector3 *output)
{
    SfMatrix32 matrix;
    EGSFrameGetRotationMatrix(frame,relative,&matrix);
    SF_AXIS_VECTOR(output)->word[0]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[0];
    SF_AXIS_VECTOR(output)->word[1]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[3];
    SF_AXIS_VECTOR(output)->word[2]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[6];
    return 0;
}

int32_t EGSFrameGetLocalY(SfMatrix32 *frame,SfMatrix32 *relative,SfVector3 *output)
{
    SfMatrix32 matrix;
    EGSFrameGetRotationMatrix(frame,relative,&matrix);
    SF_AXIS_VECTOR(output)->word[0]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[1];
    SF_AXIS_VECTOR(output)->word[1]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[4];
    SF_AXIS_VECTOR(output)->word[2]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[7];
    return 0;
}

int32_t EGSFrameGetLocalZ(SfMatrix32 *frame,SfMatrix32 *relative,SfVector3 *output)
{
    SfMatrix32 matrix;
    EGSFrameGetRotationMatrix(frame,relative,&matrix);
    SF_AXIS_VECTOR(output)->word[0]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[2];
    SF_AXIS_VECTOR(output)->word[1]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[5];
    SF_AXIS_VECTOR(output)->word[2]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[8];
    return 0;
}

/* SF1 unit: frame_local_axes */
#include "sf/frame_transform.h"
int32_t EGSFrameGetLocalAxes(SfAddress frame,SfAddress relative,SfVector3 *x_axis,SfVector3 *y_axis,SfVector3 *z_axis)
{
    SfMatrix32 matrix;
    SF_FRAME_ROTATION(frame,relative,&matrix);
    SF_AXIS_VECTOR(x_axis)->word[0]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[0];
    SF_AXIS_VECTOR(x_axis)->word[1]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[3];
    SF_AXIS_VECTOR(x_axis)->word[2]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[6];
    SF_AXIS_VECTOR(y_axis)->word[0]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[1];
    SF_AXIS_VECTOR(y_axis)->word[1]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[4];
    SF_AXIS_VECTOR(y_axis)->word[2]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[7];
    SF_AXIS_VECTOR(z_axis)->word[0]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[2];
    SF_AXIS_VECTOR(z_axis)->word[1]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[5];
    SF_AXIS_VECTOR(z_axis)->word[2]=(int16_t)SF_AXIS_MATRIX(&matrix)->rotation[8];
    return 0;
}

/* SF1 unit: counterpart_matches part 5 of 127 */
/* 0x800DCC6C: transforms an axis into the frame's space and writes matrix column 0. */
int32_t EGSFrameSetLocalX(uint8_t *frame, SfAddress reference, const SfVector3 *axis)
{
    int32_t result;

    if (*(uint8_t **)(frame + 0x20) != 0) {
        SfVector3 v;

        result = EGSFrameTransformVector(axis, reference, *(SfAddress *)(*(uint8_t **)(frame + 0x20) + 0x20), &v);
        v.word[1] = -v.word[1];
        *(int16_t *)(*(uint8_t **)(frame + 0x20) + 0x0) = v.word[0];
        *(int16_t *)(*(uint8_t **)(frame + 0x20) + 0x6) = v.word[1];
        *(int16_t *)(*(uint8_t **)(frame + 0x20) + 0xC) = v.word[2];
        *(*(uint8_t **)(frame + 0x20) + 0x2C) = 1;
    } else {
        SfVector3 w;

        result = EGSFrameTransformVector(axis, reference, 0, &w);
        w.word[1] = -w.word[1];
        *(int16_t *)(frame + 0x0) = w.word[0];
        *(int16_t *)(frame + 0x6) = w.word[1];
        *(int16_t *)(frame + 0xC) = w.word[2];
    }
    return result;
}

/* 0x800DCD38: as EGSFrameSetLocalX for matrix column 1. */
int32_t EGSFrameSetLocalY(uint8_t *frame, SfAddress reference, const SfVector3 *axis)
{
    int32_t result;

    if (*(uint8_t **)(frame + 0x20) != 0) {
        SfVector3 v;

        result = EGSFrameTransformVector(axis, reference, *(SfAddress *)(*(uint8_t **)(frame + 0x20) + 0x20), &v);
        v.word[0] = -v.word[0];
        v.word[2] = -v.word[2];
        *(int16_t *)(*(uint8_t **)(frame + 0x20) + 0x2) = v.word[0];
        *(int16_t *)(*(uint8_t **)(frame + 0x20) + 0x8) = v.word[1];
        *(int16_t *)(*(uint8_t **)(frame + 0x20) + 0xE) = v.word[2];
        *(*(uint8_t **)(frame + 0x20) + 0x2C) = 1;
    } else {
        SfVector3 w;

        result = EGSFrameTransformVector(axis, reference, 0, &w);
        w.word[0] = -w.word[0];
        w.word[2] = -w.word[2];
        *(int16_t *)(frame + 0x2) = w.word[0];
        *(int16_t *)(frame + 0x8) = w.word[1];
        *(int16_t *)(frame + 0xE) = w.word[2];
    }
    return result;
}

/* 0x800DCE10: as EGSFrameSetLocalX for matrix column 2. */
int32_t EGSFrameSetLocalZ(uint8_t *frame, SfAddress reference, const SfVector3 *axis)
{
    int32_t result;

    if (*(uint8_t **)(frame + 0x20) != 0) {
        SfVector3 v;

        result = EGSFrameTransformVector(axis, reference, *(SfAddress *)(*(uint8_t **)(frame + 0x20) + 0x20), &v);
        v.word[1] = -v.word[1];
        *(int16_t *)(*(uint8_t **)(frame + 0x20) + 0x4) = v.word[0];
        *(int16_t *)(*(uint8_t **)(frame + 0x20) + 0xA) = v.word[1];
        *(int16_t *)(*(uint8_t **)(frame + 0x20) + 0x10) = v.word[2];
        *(*(uint8_t **)(frame + 0x20) + 0x2C) = 1;
    } else {
        SfVector3 w;

        result = EGSFrameTransformVector(axis, reference, 0, &w);
        w.word[1] = -w.word[1];
        *(int16_t *)(frame + 0x4) = w.word[0];
        *(int16_t *)(frame + 0xA) = w.word[1];
        *(int16_t *)(frame + 0x10) = w.word[2];
    }
    return result;
}

/* 0x800DDBE8 */
void DoAssertPrint(const char *message, const char *file, int32_t line)
{
    extern const char SfText_8001397C[];
    extern const char SfText_801165D8[];
#ifdef SF_PS1_MATCHING
    extern int printf(const char *format, ...);
#define SF_ASSERT_PRINT2(format, a) printf(format, a)
#define SF_ASSERT_PRINT3(format, a, b) printf(format, a, b)
#else
#define SF_ASSERT_PRINT2(format, a) ((void)(format), (void)(a))
#define SF_ASSERT_PRINT3(format, a, b) ((void)(format), (void)(a), (void)(b))
#endif

    SF_ASSERT_PRINT3(SfText_8001397C, file, line);
    if (message != 0) {
        SF_ASSERT_PRINT2(SfText_801165D8, message);
    }
#undef SF_ASSERT_PRINT2
#undef SF_ASSERT_PRINT3
}


/* SF1 unit: egs_frame_b part 16 of 24 */
int32_t EGSFrameLookAt(void *frame, void *target, void *a2)
{
    extern int32_t EGSFrameSetOrientation(void *frame, void *relative, SfRotVec *direction, int32_t roll);
    int32_t from[4], to[4], direction[4];
    int32_t result;

    result = EGSFrameGetPosition(frame, 0, (SfVector3 *)from);
    if (result == 0)
        result = EGSFrameGetPosition(target, 0, (SfVector3 *)to);
    direction[0] = to[0] - from[0];
    direction[1] = to[1] - from[1];
    direction[2] = to[2] - from[2];
    if (result == 0)
        result = EGSFrameSetOrientation(frame, 0, (SfRotVec *)direction, (int32_t)(uintptr_t)a2);
    return result;
}


/* SF1 unit: counterpart_matches part 10 of 127 */
/* 0x800DD018 */
int32_t EGSFrameLookAt_WithReferenceUpDirection(void *frame, void *target, SfRotVec *up, int32_t roll)
{
    SfVector3 from;
    SfVector3 to;
    SfRotVec direction;
    int32_t result;

    result = EGSFrameGetPosition(frame, NULL, &from);
    if (result == 0) {
        result = EGSFrameGetPosition(target, NULL, &to);
    }
    direction.vx = to.word[0] - from.word[0];
    direction.vy = to.word[1] - from.word[1];
    direction.vz = to.word[2] - from.word[2];
    if (result == 0) {
        result = EGSFrameSetOrientation_WithReferenceUpDirection(frame, NULL, &direction, up, roll);
    }
    return result;
}


/* SF1 unit: egs_frame_b part 14 of 24 */
int32_t EGSFrameLookAtPoint(void *frame, void *relative, const int32_t *point, void *a3)
{
    extern int32_t EGSFrameSetOrientation(void *frame, void *relative, SfRotVec *direction, int32_t roll);
    int32_t position[4];
    int32_t direction[4];
    int32_t result;

    result = EGSFrameGetPosition(frame, relative, (SfVector3 *)position);
    direction[0] = point[0] - position[0];
    direction[1] = point[1] - position[1];
    direction[2] = point[2] - position[2];
    if (result == 0)
        result = EGSFrameSetOrientation(frame, relative, (SfRotVec *)direction, (int32_t)(uintptr_t)a3);
    return result;
}


/* SF1 unit: egs_frame_b part 18 of 24 */
/* Point and reference-up variant of EGSFrameLookAtPoint (SIPHON.MAP). The
 * point parameter is a plain pointer: const changes gcc 2.7.2's scheduling. */
int32_t EGSFrameLookAtPoint_WithReferenceUpDirection(void *frame, void *relative, int32_t *point, void *a3, void *a4)
{
    int32_t position[4];
    int32_t direction[4];
    int32_t result;

    result = EGSFrameGetPosition(frame, relative, (SfVector3 *)position);
    direction[0] = point[0] - position[0];
    direction[1] = point[1] - position[1];
    direction[2] = point[2] - position[2];
    if (result == 0)
        result = EGSFrameSetOrientation_WithReferenceUpDirection(frame, relative, (SfRotVec *)direction, (SfRotVec *)a3, (int32_t)(uintptr_t)a4);
    return result;
}


/* SF1 unit: counterpart_matches part 19 of 127 */
/* 0x800DD5BC: EGSFrameScale (prototype MAP name). Scales each matrix column
   by the matching vector component, clamping to +/-32767. */
int32_t EGSFrameScale(int16_t *matrix, int32_t *scale)
{
#define SF_FRAME_FIXMUL(a, b, out) (*(out) = EGSMathFIXMul((a), (b)))
#define SF_FRAME_MIN(a, b) ((a) < (b) ? (a) : (b))
#define SF_FRAME_MAX(a, b) ((a) < (b) ? (b) : (a))
#define SF_FRAME_CLAMP(v) SF_FRAME_MAX(SF_FRAME_MIN((v), 32767), -32767)
    int32_t product;
    int16_t *elements;

    elements = matrix;

    SF_FRAME_FIXMUL(elements[0], scale[0], &product);
    elements[0] = SF_FRAME_CLAMP(product);
    SF_FRAME_FIXMUL(elements[3], scale[0], &product);
    elements[3] = SF_FRAME_CLAMP(product);
    SF_FRAME_FIXMUL(elements[6], scale[0], &product);
    elements[6] = SF_FRAME_CLAMP(product);
    SF_FRAME_FIXMUL(elements[1], scale[1], &product);
    elements[1] = SF_FRAME_CLAMP(product);
    SF_FRAME_FIXMUL(elements[4], scale[1], &product);
    elements[4] = SF_FRAME_CLAMP(product);
    SF_FRAME_FIXMUL(elements[7], scale[1], &product);
    elements[7] = SF_FRAME_CLAMP(product);
    SF_FRAME_FIXMUL(elements[2], scale[2], &product);
    elements[2] = SF_FRAME_CLAMP(product);
    SF_FRAME_FIXMUL(elements[5], scale[2], &product);
    elements[5] = SF_FRAME_CLAMP(product);
    SF_FRAME_FIXMUL(elements[8], scale[2], &product);
    elements[8] = SF_FRAME_CLAMP(product);
    return 0;
}


/* SF1 unit: frame_transform_point */
#include "sf/frame_transform.h"
int32_t EGSFrameTransformPoint(const SfVector3 *point,SfAddress frame,SfAddress relative,SfVector3 *output)
{
    uint32_t matrix[8];
    int32_t status;
    uint32_t z;
    status=EGSFrameGetMatrix(frame,relative,matrix);
    (void)ApplyMatrixLV((SfMatrix32 *)matrix,point,output);
    SF_FRAME_W32(output,0,SF_FRAME_R32(output,0)+SF_FRAME_R32(matrix,5));
    z=SF_FRAME_R32(output,2);
    SF_FRAME_W32(output,1,SF_FRAME_R32(output,1)+SF_FRAME_R32(matrix,6));
    SF_FRAME_W32(output,2,z+SF_FRAME_R32(matrix,7));
    return status;
}

/* SF1 unit: frame_transform_vector */
#include "sf/frame_transform.h"
int32_t EGSFrameTransformVector(const SfVector3 *point,SfAddress frame,SfAddress relative,SfVector3 *output)
{
    SfMatrix32 matrix;
    int32_t status;
    status=SF_FRAME_ROTATION(frame,relative,&matrix);
    (void)ApplyMatrixLV(&matrix,point,output);
    return status;
}

/* SF1 unit: egs_setters_b part 2 of 12 */
int32_t EGSDebugInit(int32_t flag)
{
    gEGSDebugFlag = (uint8_t)flag;
    return 0;
}


/* SF1 unit: claude_main_r6_forced part 2 of 4 */
/* 0x800DDB94: EGSDebugPrinter (prototype MAP name; UnfilteredSyphon egsdebug.c). printf's its format only on a dev kit (stack pointer in the high half, tested with bgez $29) when gEGSDebugFlag is 1; returns 0. FORCED (register_hint, asm_barrier): see the comment in the body. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t EGSDebugPrinter(char *fmt, ...)
{
    extern int printf(const char *fmt, ...);
    /* FORCED: sp is read through a $29 register variable (the dev-kit test: retail branches on bgez $29) and an
       empty asm statement before the test keeps the bgez after the ra save with a nop delay slot as in retail.
       Without the barrier gcc hoists the branch above the save (68 bytes, 5/18 words). */
    register int32_t sp __asm__("$29");

    __asm__("");
    if (sp < 0 && gEGSDebugFlag == 1) {
        printf(fmt);
    }
    return 0;
}
#endif


/* SF1 unit: demo_map_matches part 232 of 270 */
#ifdef SF_PS1_MATCHING
/* Retail 0x800DDBDC: install the callback used by EGSDebugAssert. */
void EGSDebugSetAssertCallback(void (*callback)(void))
{
    extern void (*sfAssertCallback)(void) __asm__("D_801165D4");

    sfAssertCallback = callback;
}
#endif


