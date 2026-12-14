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

int32_t EGSAnimShowDetailDef(SfAnimDetail *detail)
{
    SfAnimDetailOwner *owner = detail->owner;

    if (owner->detail_box == 0)
        EGSDebugAssert(1, 0, SfEgsanimSourceFile, 419);
    detail->flags |= 4;
    return EGSAnimInitBox(owner, owner->detail_box);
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
    return fileSetCdLocation(file);
}

/* EGSFileOpen (SIPHON.MAP), retail 0x800DEEF4, 400 bytes: pause any stream (returning its status on failure),
 * take a free file slot, look the name up (fog header first, then the CD; up to five tries) and fill the slot
 * with the start position, size, last sector and a working copy of position/size, then seek. A missing file
 * frees the slot and reports error 5; an empty one error 4. The PC open path EGSFileOpenPC follows at 0x800DF084.
 * Host builds keep the hook in tools/host_compat (build_host HOST_TEST_HOOKS). */
int32_t EGSFileOpen(const char *name, uint32_t *file)
{
    extern SfCdFileInfo *EGSFileSearchCD(SfCdFileInfo *entry, const char *name);
    SfCdFileInfo entry;
    SfCdFileInfo *found;
    int32_t attempt;
    int32_t pause_status;
    uint32_t sector;
    int32_t result;

    if (!name || !file)
        return 1;
    if (gIsStreamingFlag == 1) {
        pause_status = sfEGSFileStreamPauseStatus(0);
        if (pause_status)
            return pause_status;
    }
    *file = FindFreeFile();
    if (!*file)
        return 3;
    attempt = 0;
    found = 0;
    while (!found && attempt++ < 5)
        found = EGSFileSearchCD(&entry, name);
    if (!found) {
        ((uint32_t *)(uintptr_t)*file)[1] = 0xcacacacau;
        *file = 0;
        sub_800DF43C(5);
        return 5;
    }
    if (entry.size) {
        sector = (uint32_t)CdPosToInt(entry.location.byte);
        *(SfCdLocation *)(uintptr_t)*file = entry.location;
        ((uint32_t *)(uintptr_t)*file)[1] = entry.size;
        ((uint32_t *)(uintptr_t)*file)[2] =
            sector + ((entry.size + 2047u) >> 11) - 1u;
        *(SfCdLocation *)(uintptr_t)(*file + 12u) = entry.location;
        ((uint32_t *)(uintptr_t)*file)[4] = entry.size;
        result = fileSetCdLocation((SfFileR *)(uintptr_t)*file);
    } else {
        ((uint32_t *)(uintptr_t)*file)[1] = 0xcacacacau;
        *file = 0;
        sub_800DF43C(4);
        result = 4;
    }
    return result;
}

/* EGSFileClose (SIPHON.MAP), retail 0x800DF3B0, 128 bytes: pause the stream if this is the streaming file,
 * mark the slot free (0xCACACACA length) and clear the handle. Host builds keep the hook in tools/host_compat. */
int32_t EGSFileClose(uint32_t *file)
{
    if (file == 0 || *file == 0u)
        return 1;
    if (gIsStreamingFlag == 1 && *file == (uint32_t)(uintptr_t)gStreamFilePointer)
        EGSFileStreamPause(1);
    ((uint32_t *)(uintptr_t)*file)[1] = 0xCACACACAu;
    *file = 0;
    return 0;
}

void sub_800DF43C(int32_t error);

int32_t EGSFileRead(SfFileR *file, void *buffer, uint32_t size, uint32_t *read)
{
    int32_t status;
    int32_t sectors;
    uint32_t count;
    int32_t tries;
    int32_t ok;

    if (file == 0 || buffer == 0 || (file->size_08 >= 0 && size < 2048) || read == 0) {
        *read = 0;
        return 1;
    }
    if (file->remain_10 == 0) {
        *read = 0;
        return 0;
    }
    if (gIsStreamingFlag == 1 && (status = sfEGSFileStreamPauseStatus(0)) != 0) {
        *read = 0;
        return status;
    }
    count = size >> 11;
    if ((uint32_t)file->remain_10 >= count << 11) {
        sectors = count;
        *read = count << 11;
    } else {
        sectors = (uint32_t)(file->remain_10 + 2047) >> 11;
        *read = file->remain_10;
    }
    tries = 0;
    ok = 0;
    while (!ok && tries++ < 10) {
        ok = CdControl(2, (uint8_t *)&file->current, 0);
        if (ok) {
            CdRead(sectors, buffer, 128);
            ok = CdReadSync(0, 0) != -1;
        }
    }
    if (!ok) {
        *read = 0;
        sub_800DF43C(36);
        return 36;
    }
    CdIntToPos(CdPosToInt(&file->current) + sectors, (uint8_t *)&file->current);
    file->remain_10 -= *read;
    return 0;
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

#ifdef SF_PS1_MATCHING
void sub_8008A3BC(void *object, void *scratch)
{
    SfEfCollect *c = scratch;
    sub_80089684(object, c, &c->groups[2]);
}

void sub_8008A3DC(void *object, void *scratch)
{
    SfEfCollect *c = scratch;
    sub_80089684(object, c, &c->groups[3]);
}

void sub_8008A3FC(void *object, void *scratch)
{
    SfEfCollect *c = scratch;
    sub_80089684(object, c, &c->groups[4]);
}
#endif

void FriendlyGobjCollectGameObjectBoxFaces(void *object)
{
    sub_80088244(object);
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

void sub_8008B410(void *object)
{
    SF_SPAD_STACK_ENTER();
    sub_8008A41C(object);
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

/* ShadowProcess: retail 0x80094888, 260 bytes; prototype 0x80092688 (SIPHON.MAP). */
void ShadowProcess(void)
{
    SfClearRect rect;
    int32_t count;
    SfShadowNode *node;
    SfShadowNode *next;
    SfShadowPacket *packet;
    /* retail takes the list address with lui/addiu while the head load is gp-relative */
#ifdef SF_PS1_MATCHING
    extern uint32_t SfShadowRequestListHead[] __asm__("SfShadowRequestListAddr");
#else
    uint32_t *const SfShadowRequestListHead = &mShadowRequestList;
#endif

    rect.x = 768;
    rect.y = 160;
    rect.w = 16;
    rect.h = 32;
    LoadImage(&rect, mShadowTexture);
    node = (SfShadowNode *)(uintptr_t)mShadowRequestList;
    count = 0;
    if (node != 0) {
        packet = mShadowPool;
        do {
            next = node->next;
            if (count < 6 && sub_80094668(node->object, packet, 4)) {
                packet++;
                count++;
            }
            EGSListRemove(SfShadowRequestListHead, (uint32_t)(uintptr_t)node);
            node = next;
        } while (node != 0);
    }
    for (; count < 6; count++)
        sub_80094820(&mShadowPool[count]);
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

/* FriendlyPreparePlayerAndCameraFaceListsBeforeUse / FriendlyRevertPlayerAndCameraFaceListsAfterUse (SIPHON.MAP):
 * negate (prepare) or restore (revert) the Y of the player's face lists and of the camera animation's model
 * (gCameraAnim, when its model word is set) around friendly collision use; prepare optionally also collects the
 * player's box faces (FriendlyGobjCollectGameObjectBoxFaces, SIPHON.MAP name by layout). */
void FriendlyPreparePlayerAndCameraFaceListsBeforeUse(uint8_t collect)
{
    if (gObjPlayer != 0) {
        FriendlyGobjNegateFaceListYs(gObjPlayer);
        if (collect)
            FriendlyGobjCollectGameObjectBoxFaces(gObjPlayer);
    }
    sfFriendlyCameraFaceLists(&gCameraAnim, FriendlyGobjNegateFaceListYs);
}

void FriendlyRevertPlayerAndCameraFaceListsAfterUse(void)
{
    if (gObjPlayer != 0)
        FriendlyGobjUnNegateFaceListYs(gObjPlayer);
    sfFriendlyCameraFaceLists(&gCameraAnim, FriendlyGobjUnNegateFaceListYs);
}

/* fileSetCdLocation (SF2 SYPHON.MAP name; a static without a SIPHON.MAP entry): seek the CD to the file's
 * location (CdlSetloc, then CdlSeekL when it is accepted), up to 10 tries; reports error 37 on failure.
 * PS1-only body: the host keeps its native stub (tools/host_compat/main_b_calls.c). */
#ifdef SF_PS1_MATCHING
int32_t fileSetCdLocation(SfFileR *file)
{
    int32_t attempt = 0;
    int32_t status = 0;

    while (!status && attempt++ < 10) {
        status = CdControl(2, (uint8_t *)file + 12, 0);
        if (status == 1)
            status = CdControl(21, 0, 0);
    }
    if (!status) {
        sub_800DF43C(37);
        return 37;
    }
    return 0;
}
#endif

/* EGSFileAccess (SIPHON.MAP): position the file at byte offset (sector-aligned on CD): PC files (size word <= 0
 * holds the negated PC handle) seek with PClseek; CD files set the current CD location to start + offset / 2048
 * and the remaining length. PS1-only body (CD/PC SDK calls); the host keeps its native stub. */
#ifdef SF_PS1_MATCHING
int32_t EGSFileAccess(SfFileR *file, uint32_t offset)
{
    int32_t sector;

    if (file->size_08 <= 0) {
        PClseek(-file->size_08, offset, 0);
    } else {
        sector = CdPosToInt(&file->start);
        if (offset & 0x7FF)
            EGSDebugAssert(1, 0, SfEgsfileSourceFile, 204);
        CdIntToPos(sector + (offset >> 11), (uint8_t *)&file->current);
        file->remain_10 = file->length_04 - offset;
    }
    return 0;
}
#endif

/* checkEndOfStreamCallback (SF2 SYPHON.MAP name; prototype static): periodic callback for sound-only streams; reads
 * the CD position (CdlGetlocP) and pauses the stream 12 sectors before the stream file's end. */
void checkEndOfStreamCallback(void)
{
    uint8_t result[8];
    uint8_t position[4];

    if (CdControl(16, 0, result) == 1) {
        position[0] = result[0];
        position[1] = result[1];
        position[2] = result[2];
        if (CdPosToInt(position) > *(int32_t *)(gStreamFilePointer + 8) - 12)
            EGSFileStreamPause(1);
    }
}

/* checkStreamReadyCallback (SF2/SF3 SYPHON.MAP name; prototype static): once the CD is ready (CdSync status 2) it
 * unregisters itself, seeks to the stream start (CdlSetloc) and starts CdRead2 (0xC0 sound-only, else 0x1C0), up to 10
 * tries; on failure raises file error 37 and pauses the stream, else sound-only streams get checkEndOfStreamCallback. */
void checkStreamReadyCallback(void)
{
    uint8_t result[8];
    int32_t status = 0;
    int32_t tries = 0;

    CdSync(1, result);
    if (result[0] != 2)
        return;
    if (gCheckStreamReadyCallbackID != 0)
        EGSDeviceCounterUnsetPeriodicCallback((int32_t *)gCheckStreamReadyCallbackID);
    gCheckStreamReadyCallbackID = 0;
    while (status == 0) {
        if (++tries > 10)
            break;
        status = CdControl(2, gStreamFilePointer + 12, 0);
        if (status == 1)
            status = CdRead2(gPlaySoundOnlyFlag == 1 ? 192 : 448);
    }
    if (status == 0) {
        sub_800DF43C(37);
        EGSFileStreamPause(1);
        return;
    }
    if (gPlaySoundOnlyFlag == 1 && gCheckEndOfStreamCallbackID == 0)
        EGSDeviceCounterSetPeriodicCallback((void *)checkEndOfStreamCallback, 3, sfCheckEndOfStreamCallbackIDAddr);
}

/* EGSFileStreamPlay (SIPHON.MAP): start streaming 'file' (pausing a running stream first), record the end callback and
 * sound-only flag and register checkStreamReadyCallback every tick. Returns 1 for no file, else the first non-zero
 * status, else 0. The handle addresses are passed through lui-addressed aliases (the loads stay gp-relative). */
int32_t EGSFileStreamPlay(uint8_t *file, uint8_t soundOnly, void *endCallback)
{
    int32_t status;

    if (file == 0)
        return 1;
    if (*(int32_t *)(file + 8) < 0)
        EGSDebugAssert(1, 0, SfEgsfileSourceFile, 540);
    if (gIsStreamingFlag == 1) {
        status = sfEGSFileStreamPauseStatus(0);
        if (status)
            return status;
    }
    gStreamFilePointer = file;
    gEndOfStreamCallback = endCallback;
    gPlaySoundOnlyFlag = soundOnly;
    gIsStreamingFlag = 1;
    if (gCheckStreamReadyCallbackID != 0)
        EGSDebugAssert(1, 0, SfEgsfileSourceFile, 555);
    status = EGSDeviceCounterSetPeriodicCallback((void *)checkStreamReadyCallback, 1, sfCheckStreamReadyCallbackIDAddr);
    if (status)
        return status;
    return 0;
}