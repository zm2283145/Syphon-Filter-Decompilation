#include "sf/recovered.h"

/* Retail MAIN display/animation/file helpers (main-b). Names from prototype SIPHON.MAP. */

void FileCloseFog(void)
{
    if (gFogHeader != 0) {
        EGSFileClose(gFogFilePtr);
        gFogHeader = 0;
    }
}

int32_t EGSAnimHideDetailDef(SfAnimDetail *detail)
{
    detail->flags &= ~4;
    return EGSAnimInitBox(detail->owner, detail->owner->box);
}

void EGSDisplayGetLoad(uint16_t *c, uint16_t *g, uint16_t *p, char **error)
{
    *c = gLoadC;
    *g = gLoadG;
    *p = gLoadP;
    *error = gErrorString;
}

int32_t EGSDisplayAddGLine(SfDisplayView *view, SfGLine *line)
{
    line->node = EGSListAdd(&view->glines_94, (uint32_t)(uintptr_t)line);
    return 0;
}

int32_t EGSDisplayDeleteGLine(SfDisplayView *view, SfGLine *line)
{
    if (line != 0 && line->node != 0) {
        EGSListRemove(&view->glines_94, line->node);
        line->node = 0;
    }
    return 0;
}

int32_t EGSDisplayAddSprite(SfDisplayView *view, SfDisplaySprite *sprite)
{
    if (view->sort_mode_14 <= 0)
        sprite->node_28 = EGSListAdd(&view->sprites_90, (uint32_t)(uintptr_t)sprite);
    else
        sprite->node_28 = 0;
    return 0;
}

int32_t EGSDisplayDeleteSprite(SfDisplayView *view, SfDisplaySprite *sprite)
{
    if (sprite != 0 && sprite->node_28 != 0) {
        EGSListRemove(&view->sprites_90, sprite->node_28);
        sprite->node_28 = 0;
    }
    return 0;
}

int32_t EGSDisplayAddPoly(SfDisplayView *view, uint32_t *poly)
{
    if (view->sort_mode_14 <= 0)
        *poly = EGSListAdd(&view->polys_98, (uint32_t)(uintptr_t)poly);
    else
        *poly = 0;
    return 0;
}

int32_t EGSDisplayDeletePoly(SfDisplayView *view, uint32_t *poly)
{
    if (poly != 0 && *poly != 0) {
        EGSListRemove(&view->polys_98, *poly);
        *poly = 0;
    }
    return 0;
}

int32_t EGSDisplayStopTextureAnimation(SfTextureAnimation *animation)
{
    if (animation == 0)
        return 0;
    if (animation->node == 0)
        return 0;
    EGSListRemove(gTextureAnimationList, animation->node);
    return 1;
}

void EGSDisplayFlushCamera(SfDisplayView *view)
{
    EGSListFlush(&view->list_8c);
    EGSListFlush(&view->sprites_90);
    EGSListFlush(&view->glines_94);
    EGSListFlush(&view->polys_98);
}

int32_t EGSAnimGetTransformedZ(SfAnimTransform *anim)
{
    if (anim == 0)
        return -1;
    EGSDisplaySetupGTE(anim->frame_0c);
    return EGSFastCalculateZ(0, 0, 0);
}

void EGSAnimGunFlash2(SfGunFlashOwner *owner, int32_t a1, uint32_t color)
{
    EGSAnimGunFlash(owner, a1, color);
    owner->flash_10[7] = color & 0xFFFFFF;
}

int32_t EGSAnimOnScreen(SfAnim *anim)
{
    GsSetProjection(*(uint16_t *)gCameraArray.opaque_04);
    EGSDisplaySetupGTE((void *)(uintptr_t)anim->frame);
    return EGSDisplayOnScreen(8192, 240);
}

int32_t EGSDisplayGetAnimSector(uint32_t anim)
{
    SfHMDSector *sector = (SfHMDSector *)(uintptr_t)EGSDisplayGetHMDSector(anim);

    if (sector == 0)
        return -1;
    if (sector->active_00 == 0)
        return -1;
    return sector->model_10->sector_20[1];
}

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

int32_t EGSDisplayStartTextureAnimation(SfTextureAnimation *animation)
{
    if (animation != 0) {
        animation->node = EGSListAdd(gTextureAnimationList, (uint32_t)(uintptr_t)animation);
        return 1;
    }
    return 0;
}

void iSwitchReactivate(SfSwitch *sw)
{
    if (sw != 0 && (sw->flags & 0x40)) {
        sw->flags &= ~0x20;
        PickupAddUseMsg(sw->id, 4);
        SysPostMessage(20, 3, sw->id, gPlayerOffset, 0, 0, 0, 0);
    }
}

SfMasterAnim *EGSAnimCreateMasterAnim(void *source, uint32_t flags)
{
    SfMasterAnim *master;

    if (source == 0)
        return 0;
    master = FindMasterAnim(source, 0, flags);
    if ((flags & 0x1000000) == 0)
        EGSAnimInitBox((SfAnimDetailOwner *)master, source);
    master->source_20 = source;
    return master;
}

int32_t EGSFileRewind(SfFileR *file)
{
    if (file == 0)
        return 1;
    if (file->size_08 < 0)
        return 4;
    if (gIsStreamingFlag == 1)
        EGSFileStreamPause(0);
    file->current = file->start;
    file->remain_10 = file->length_04;
    return sub_800DEDB4(file);
}

int32_t EGSDeviceCounterSetPeriodicCallback(void *callback, int32_t period, SfCounterCallback **handle)
{
    uint8_t lock = sf_counter_lock;
    SfCounterCallback *entry;

    if (callback == 0 || period == 0)
        return 1;
    sf_counter_lock = 1;
    entry = FindFreeCallback();
    if (entry == 0 || entry == (SfCounterCallback *)-1) {
        sf_counter_lock = lock;
        return 3;
    }
    entry->callback = callback;
    entry->period = period;
    entry->remain = period;
    entry->next = sf_counter_list;
    sf_counter_list = entry;
    *handle = entry;
    sf_counter_lock = lock;
    return 0;
}

void nullsub_9(void)
{
}

void nullsub_10(void)
{
}

int32_t sub_8008A3BC(int32_t a0, int32_t a1)
{
    return sub_80089684(a0, a1, a1 + 216);
}

int32_t sub_8008A3DC(int32_t a0, int32_t a1)
{
    return sub_80089684(a0, a1, a1 + 324);
}

int32_t sub_8008A3FC(int32_t a0, int32_t a1)
{
    return sub_80089684(a0, a1, a1 + 432);
}

void sub_8008B3F0(void)
{
    sub_80088244();
}

void FriendlyGobjNegateFaceListYs(void *object)
{
    SF_SPAD_STACK_ENTER();
    sub_80087FE4((int32_t)(uintptr_t)object, 0);
    SF_SPAD_STACK_LEAVE_WAIT();
}

void FriendlyGobjUnNegateFaceListYs(void *object)
{
    SF_SPAD_STACK_ENTER();
    sub_80087FE4((int32_t)(uintptr_t)object, 1);
    SF_SPAD_STACK_LEAVE_WAIT();
}

void sub_8008B410(void)
{
    SF_SPAD_STACK_ENTER();
    sub_8008A41C();
    SF_SPAD_STACK_LEAVE_WAIT();
}

SfMainBCallback SetLockedStringCallback(SfMainBCallback callback)
{
    SfMainBCallback old = SfLockedStringCallback;
    SfLockedStringCallback = callback;
    return old;
}

SfMainBCallback SetUseStringCallback(SfMainBCallback callback)
{
    SfMainBCallback old = SfUseStringCallback;
    SfUseStringCallback = callback;
    return old;
}

SfMainBCallback PickupSetKeyCallback(SfMainBCallback callback)
{
    SfMainBCallback old = SfKeyCallback;
    SfKeyCallback = callback;
    return old;
}

SfMainBCallback UseSetBombCallback(SfMainBCallback callback)
{
    SfMainBCallback old = SfBombCallback;
    SfBombCallback = callback;
    return old;
}

SfMainBCallback UseSetLevSpecObjCallback(SfMainBCallback callback)
{
    SfMainBCallback old = gObjectInteractionCallback;
    gObjectInteractionCallback = callback;
    return old;
}

SfMainBCallback UseSetComputerCallback(SfMainBCallback callback)
{
    SfMainBCallback old = SfComputerCallback;
    SfComputerCallback = callback;
    return old;
}

SfMainBCallback UseSetSwitchCallback(SfMainBCallback callback)
{
    SfMainBCallback old = SfSwitchCallback;
    SfSwitchCallback = callback;
    return old;
}

int32_t SaveIsPlayerVirginal(void)
{
    return SfSaveGameState == 0;
}

uint32_t ShadowRequestDraw(uint32_t shadow)
{
    return EGSListAdd(&mShadowRequestList, shadow);
}

int32_t sub_800BED04(int32_t a0, int32_t a1)
{
    return sub_800BED9C(a0, a1, 0);
}

void sub_800CA6EC(void)
{
    SfMainBCallback callback = SfPendingDisplayCallback;
    if (callback != 0) {
        SfPendingDisplayCallback = 0;
        callback();
    }
}

int32_t EGSDeviceGraphicsSetResolution(int32_t width, int32_t height)
{
    return EGSDeviceGraphicsReInit(width, height, SfGraphicsColorMode);
}

void sub_800D85A8(int32_t index)
{
    SfByteFlags[index] = 0;
}

int32_t EGSFrameUpdateNode(void)
{
    return iEGSFrameUpdateHierarchyAbove();
}

void sub_800DF43C(int32_t error)
{
    if (SfFileCallback != 0)
        SfFileCallback(error);
}

int32_t sub_80088244(void *gobj)
{
    SF_SPAD_CALL1(sub_80079AFC, gobj);
    return 0;
}

void sub_8008B44C(void *gobj)
{
    sub_80088154(gobj);
    SF_SPAD_CALL1(sub_80088770, gobj);
    SF_SPAD_CALL1(nullsub_10, gobj);
    SF_SPAD_CALL0_WAIT(sub_80087E64);
}

void sub_800CA750(void)
{
    SfHalf_801164D8 = 0;
    SfHalf_801164DA = gAmbientLightBytes[0];
    sub_800CA6EC();
}

int32_t sub_800D0028(uint8_t *object)
{
    int32_t value = *(int16_t *)(object + 22);
    if ((SfFlags_8012D69E[0] & 0x40) == 0)
        return value;
    return (int16_t)(value - 20);
}

void sub_800C6264(void)
{
    int32_t offset;

    for (offset = 7 * 12; offset >= 0; offset -= 12)
        *(int32_t *)((uint8_t *)SfRecords_80122328 + offset) = 0;
    SfWord_80116870 = SfRecords_80122328;
    SfWord_80116874 = SfRecords_80122328;
}
