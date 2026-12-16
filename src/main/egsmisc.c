/* SF1 unit: counterpart_matches part 6 of 127 */
/* 0x800DE504: links the 850-node pool into the free list. */
void EGSListInit(void)
{
    extern SfListAddNode32 SfData_80122A88[];
    int32_t i;

    sf_list_state.count = 0;
    for (i = 0; i < 850; i++) {
        if (i < 849) {
            SfData_80122A88[i].next = (uint32_t)(uintptr_t)&SfData_80122A88[i + 1];
        } else {
            SfData_80122A88[i].next = 0;
        }
        if (i != 0) {
            SfData_80122A88[i].previous = (uint32_t)(uintptr_t)&SfData_80122A88[i - 1];
        } else {
            SfData_80122A88[i].previous = 0;
        }
        SfData_80122A88[i].value = 0;
    }
    sf_list_state.free_head = (uint32_t)(uintptr_t)SfData_80122A88;
}


/* SF1 unit: list */
#include "sf/recovered.h"

uint32_t EGSListCount(const SfListNode *node)
{
    uint32_t count = 0;
    while (node != NULL) {
        node = (const SfListNode *)(uintptr_t)node->next;
        ++count;
    }
    return count;
}

int32_t EGSListFind(const SfAddress *head, const SfListNode *wanted_node, uint32_t value)
{
    const SfListNode *node = (const SfListNode *)(uintptr_t)*head;
    while (node != NULL) {
        if (node == wanted_node || node->value == value)
            return 1;
        node = (const SfListNode *)(uintptr_t)node->next;
    }
    return 0;
}



uint32_t EGSListAdd(uint32_t *head,uint32_t data)
{
#ifdef SF_PROTOTYPE_19981111
    static const char filename[12]="s/egsmisc.c";
#endif
    uint32_t node=sf_list_state.free_head;
#ifdef SF_PROTOTYPE_19981111
    if (node==0)
        sf_list_add_assert(1,NULL,filename,71);
#else
    if (node==0)
        return 0;
#endif
    sf_list_state.free_head=SF_LIST_NODE(node)->next;
    SF_LIST_NODE(sf_list_state.free_head)->previous=0;
    SF_LIST_NODE(node)->value=data;
    SF_LIST_NODE(node)->next=*SF_LIST_HEAD(head);
    SF_LIST_NODE(node)->previous=0;
#ifndef SF_PROTOTYPE_19981111
    if (*SF_LIST_HEAD(head)!=0)
#endif
        SF_LIST_NODE(*SF_LIST_HEAD(head))->previous=node;
    *SF_LIST_HEAD(head)=node;
    ++sf_list_state.count;
    return *SF_LIST_HEAD(head);
}

uint32_t EGSListAddToEnd(uint32_t *head,uint32_t after,uint32_t data)
{
#ifdef SF_PROTOTYPE_19981111
    static const char filename[12]="s/egsmisc.c";
#endif
    uint32_t node=sf_list_state.free_head;
#ifdef SF_PROTOTYPE_19981111
    if (node==0)
        sf_list_add_assert(1,NULL,filename,91);
#else
    if (node==0)
        return 0;
#endif
    sf_list_state.free_head=SF_LIST_NODE(node)->next;
    SF_LIST_NODE(sf_list_state.free_head)->previous=0;
    SF_LIST_NODE(node)->value=data;
    SF_LIST_NODE(node)->next=0;
    SF_LIST_NODE(node)->previous=0;
    if (*SF_LIST_HEAD(head)==0) {
        *SF_LIST_HEAD(head)=node;
    } else {
        if (after==0) {
            after=*SF_LIST_HEAD(head);
            while (SF_LIST_NODE(after)->next!=0)
                after=SF_LIST_NODE(after)->next;
        }
        SF_LIST_NODE(after)->next=node;
        SF_LIST_NODE(node)->previous=after;
    }
    ++sf_list_state.count;
    return *SF_LIST_HEAD(head);
}

void EGSListFlush(uint32_t *head)
{
    uint32_t node=*SF_LIST_HEAD(head);
    while (node!=0) {
        uint32_t next=SF_LIST_NODE(node)->next;
        sf_list_remove(head,node);
        node=next;
    }
    *SF_LIST_HEAD(head)=0;
}



void EGSListRemove(uint32_t *head,uint32_t node)
{
    uint32_t previous,next,free_head,count;
    if (node==0)
        return;
    if (*SF_LIST_HEAD(head)==0)
        return;
#ifndef SF_PROTOTYPE_19981111
    if ((node>>24)!=0x80u)
        return;
    if (((node&0x00ffffffu)-0x10000u)>0x1f0000u)
        return;
    if ((node&3u)!=0)
        return;
#endif
    previous=SF_LIST_NODE(node)->previous;
    next=SF_LIST_NODE(node)->next;
    if (previous!=0)
        SF_LIST_NODE(previous)->next=next;
    else
        *SF_LIST_HEAD(head)=next;
    if (next!=0)
        SF_LIST_NODE(next)->previous=SF_LIST_NODE(node)->previous;
    free_head=SF_REMOVE_FREE;
    count=SF_REMOVE_COUNT-1u;
    SF_REMOVE_FREE=node;
    SF_LIST_NODE(free_head)->previous=node;
    SF_LIST_NODE(node)->previous=0;
    SF_LIST_NODE(node)->next=free_head;
    SF_REMOVE_COUNT=(uint16_t)count;
}

/* SF1 unit: misc */
#include "sf/recovered.h"

void EGSMiscMemset(uint32_t *destination, uint32_t reserved, uint32_t byte_count)
{
    uint32_t fill = 0xffffffffu;
    /* The observed routine ignores a1 and leaves trailing 1-3 bytes intact. */
    (void)reserved;
    while (byte_count >= 4u) {
        *destination = fill;
        byte_count -= 4u;
        ++destination;
    }
}

/* SF1 unit: egs_misc_b part 6 of 28 */
int32_t EGSCollideGetUntransformedBox(const SfAnim *anim, SfBounds *box)
{
    int32_t result;
    uint32_t y;

    result = EGSAnimGetBox(anim, 0, box);
    if (result != 0)
        return result;
    y = box->word[1];
    box->word[1] = 0u - box->word[5];
    box->word[5] = 0u - y;
    return 0;
}


/* SF1 unit: demo_map_matches part 87 of 270 */
/* 0x800DE878: EGSCollideGetTransformedCenterBottom (prototype SIPHON.MAP name; it follows EGSCollideGetUntransformedBox directly in both the prototype and retail). Takes the untransformed collision box, builds the bottom-centre point (x and z midpoints, minimum y) and transforms it by the object's frame matrix into the output vector. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
int32_t EGSCollideGetTransformedCenterBottom(uint8_t *gobj, uint32_t unused, void *out)
{
    int32_t box[8];
    int32_t half[4];
    int32_t center[4];
    uint32_t matrix[8];

    (void)unused;
    EGSCollideGetUntransformedBox((const SfAnim *)gobj, (SfBounds *)box);
    half[0] = (box[4] - box[0] >= 0) ? (box[4] - box[0]) >> 1 : -((box[0] - box[4]) >> 1);
    half[1] = 0;
    half[2] = (box[6] - box[2] >= 0) ? (box[6] - box[2]) >> 1 : -((box[2] - box[6]) >> 1);
    center[0] = box[0] + half[0];
    center[1] = box[1] + half[1];
    center[2] = box[2] + half[2];
    EGSFrameGetMatrix(*(SfAddress *)(gobj + 12), 0, matrix);
    EGSGeometry_TransformPoint((const SfVector3 *)center, (SfMatrix32 *)matrix, (SfVector3 *)out);
    return 0;
}
#endif


/* SF1 unit: egs_ports_b2 part 6 of 10 */
/* collideTransformBox (SF2/SF3 SYPHON.MAP name; prototype static, no SIPHON.MAP entry): SF2 collide_transform_box.c. */
int32_t collideTransformBox(uint8_t *box_, uint8_t *matrix_, uint8_t *out_)
{
    typedef struct SfCollideBox {
        SfGteVector min;
        SfGteVector max;
    } SfCollideBox;
    typedef struct SfCollideMatrix16 {
        int16_t m[3][3];
    } SfCollideMatrix16;
    typedef struct SfCollideBoxAxes {
        SfGteVector origin;
        int32_t axis[3][4];
    } SfCollideBoxAxes;
#define box ((SfCollideBox *)box_)
#define matrix ((SfCollideMatrix16 *)matrix_)
#define out ((SfCollideBoxAxes *)out_)
    int32_t axis[3][4];

    axis[0][0] = matrix->m[0][0];
    axis[0][1] = matrix->m[1][0];
    axis[0][2] = matrix->m[2][0];
    axis[1][0] = matrix->m[0][1];
    axis[1][1] = matrix->m[1][1];
    axis[1][2] = matrix->m[2][1];
    axis[2][0] = matrix->m[0][2];
    axis[2][1] = matrix->m[1][2];
    axis[2][2] = matrix->m[2][2];
    out->axis[0][0] = EGSMathFIXMul(axis[0][0], box->max.vx - box->min.vx);
    out->axis[0][1] = EGSMathFIXMul(axis[0][1], box->max.vx - box->min.vx);
    out->axis[0][2] = EGSMathFIXMul(axis[0][2], box->max.vx - box->min.vx);
    out->axis[1][0] = EGSMathFIXMul(axis[1][0], box->max.vy - box->min.vy);
    out->axis[1][1] = EGSMathFIXMul(axis[1][1], box->max.vy - box->min.vy);
    out->axis[1][2] = EGSMathFIXMul(axis[1][2], box->max.vy - box->min.vy);
    out->axis[2][0] = EGSMathFIXMul(axis[2][0], box->max.vz - box->min.vz);
    out->axis[2][1] = EGSMathFIXMul(axis[2][1], box->max.vz - box->min.vz);
    out->axis[2][2] = EGSMathFIXMul(axis[2][2], box->max.vz - box->min.vz);
    EGSGeometry_TransformPoint((const SfVector3 *)box_, (SfMatrix32 *)matrix_, (SfVector3 *)out_);
    return 0;
#undef box
#undef matrix
#undef out
}


/* SF1 unit: egs_frame_b part 17 of 24 */
int32_t EGSCollideGetTransformedBox(uint8_t *gobj, uint32_t unused, void *box)
{
    extern void sub_800DE958(int32_t *box, uint32_t *matrix, void *out);
    int32_t local[8];
    uint32_t matrix[8];
    SfAddress frame = *(SfAddress *)(gobj + 12);

    (void)unused;
    EGSCollideGetUntransformedBox((const SfAnim *)gobj, (SfBounds *)local);
    EGSFrameGetMatrix(frame, 0, matrix);
    sub_800DE958(local, matrix, box);
    return 0;
}


