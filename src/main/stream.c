/* SF1 unit: demo_map_matches part 41 of 270 */
/* 0x80082358: InitStreamRequests (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Resets the texture cache base, clears the current and run/pause stream request lists and marks all 30 stream requests free with their indices. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void InitStreamRequests(void)
{
    typedef struct SfIsrReq { uint8_t pad00[28]; int32_t free; int32_t index; } SfIsrReq;
    extern uint8_t sfIsrTextureBase[] __asm__("SfOverlayLoadBase");
    extern void *sfIsrTextureCache __asm__("gTextureCache");
    extern void *sfIsrCurrent __asm__("gCurrentStreamReq");
    extern void *sfIsrRun __asm__("gStreamReqListRun");
    extern void *sfIsrPause __asm__("gStreamReqListPause");
    extern SfIsrReq SfStreamRequests[30];
    int32_t i;

    sfIsrTextureCache = sfIsrTextureBase;
    sfIsrCurrent = 0;
    sfIsrRun = 0;
    sfIsrPause = 0;
    for (i = 0; i < 30; i++) {
        SfStreamRequests[i].free = -1;
        SfStreamRequests[i].index = i;
    }
}
#endif


/* SF1 unit: claude_publisher part 5 of 6 */
#ifndef SF_PS1_MATCHING
#undef sfTgInfos
#undef sfTgModels
#undef sfTgPlayer
#undef sfTgPlayerObj
#endif

void CheckStreamRequests(int32_t wait);

/* 0x800823B0: StreamRequest (prototype MAP name). Queues a CD stream read: ignores a duplicate (same sector and owner) already on the run or pause list, takes a free slot of the 30-entry request table, fills it and appends it to the active list, asserting (stream.c line 108) when the table is full; immediate requests are serviced at once. Older callers declare a pointer return; they live in other files and are unaffected. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
uint32_t StreamRequest(uint32_t sector, uint32_t length, uint32_t buffer, uint8_t immediate, uint32_t callback, uint32_t owner)
{
#ifdef SF_PS1_MATCHING
#define SF_SR_U(x) (x)
#else
#define SF_SR_U(x) (uintptr_t)(x)
#endif
    typedef struct {
        uint32_t sector;
        uint32_t length;
        uint32_t buffer;
        uint8_t immediate;
        uint32_t callback;
        uint32_t progress;
        uint32_t owner;
        uint32_t free;
        uint32_t extra;
    } SfStreamRequest36;
    typedef struct { uint32_t value; uint32_t prev; uint32_t next; } SfStreamNode;
    extern SfStreamRequest36 SfStreamRequests[30];
    extern const char SfStreamSourceFile[];
    SfStreamNode *node;
    SfStreamNode *last;
    SfStreamRequest36 *request;
    SfStreamRequest36 *entry;
    int32_t i;

    node = (SfStreamNode *)SF_SR_U(sf_stream_system_state[0] != 0 ? sf_stream_pause : sf_stream_run);
    last = 0;
    for (; node != 0; node = (SfStreamNode *)SF_SR_U(last->next)) {
        request = (SfStreamRequest36 *)SF_SR_U(node->value);
        last = node;
        if (request->sector == sector && request->owner == owner)
            return 0;
    }
    entry = 0;
    for (i = 0; i < 30; i++) {
        if (SfStreamRequests[i].free != 0) {
            entry = &SfStreamRequests[i];
            entry->sector = sector;
            entry->length = length;
            entry->buffer = buffer;
            entry->owner = owner;
            entry->callback = callback;
            entry->progress = 0;
            entry->free = 0;
            entry->immediate = immediate;
            break;
        }
    }
    if (entry == 0)
        sf_ui_assert(1, 0, SfStreamSourceFile, 108);
    if (sf_stream_system_state[0] == 0)
        EGSListAddToEnd(sf_stream_run_address, (uint32_t)SF_SR_U(last), (uint32_t)SF_SR_U(entry));
    else
        EGSListAddToEnd(sf_stream_pause_address, (uint32_t)SF_SR_U(last), (uint32_t)SF_SR_U(entry));
    if (entry->immediate)
        CheckStreamRequests(0);
    return (uint32_t)SF_SR_U(entry);
#undef SF_SR_U
}


/* SF1 unit: main_a_retail part 99 of 278 */
/* DataStreamCallback: retail 0x8008250C, 92 bytes; prototype 0x80081D78 (SIPHON.MAP). */
void DataStreamCallback(uint32_t * request)
{
    extern char tcOverlay[];
    void (*callback)(uint32_t) = (void (*)(uint32_t))(uintptr_t)request[5];
    if (callback != 0)
        callback(request[6]);
    if ((request[6] >> 24) == 0xFF)
        tcOverlay[0] = (char)request[6];
}

/* DataStream: retail 0x80082568, 164 bytes; prototype 0x80081DD4 (SIPHON.MAP). */
void DataStream(uint32_t destination, int32_t sector, uint32_t sectors, uint32_t context, uint32_t completion)
{
    extern uint32_t gCurrentStreamReq;
    extern const char SfStreamSourceFile[];
    extern void EGSDebugAssert(uint8_t halt, const char *message, const char *file, int32_t line);
    extern uint32_t *StreamRequest(uint32_t destination, int32_t sector, uint32_t sectors, int32_t flags, void *callback, uint32_t context);
    extern void DataStreamCallback(uint32_t *request);
    if (gCurrentStreamReq == 0xCACACACA)
        EGSDebugAssert(1, 0, SfStreamSourceFile, 138);
    StreamRequest(destination, sector, sectors, 0, (void *)DataStreamCallback, context)[5] = completion;
}


/* SF1 unit: main_a_retail part 58 of 278 */
/* StreamOverlay: retail 0x8008260C, 180 bytes; prototype 0x80081E78 (SIPHON.MAP). */
int32_t StreamOverlay(const char * name, uint32_t destination, uint32_t capacity, uint32_t context, uint32_t completion)
{
    typedef struct CdFile { uint32_t position; uint32_t size; char name[16]; } CdFile;
    extern int32_t EGSFileSearchCD(void *entry, const char *name);
    extern int32_t CdPosToInt(void *position);
    extern void DataStream(uint32_t destination, int32_t sector, uint32_t sectors, uint32_t context, uint32_t completion);
    CdFile entry;
    uint32_t rounded;
    if (EGSFileSearchCD(&entry, name) == 0)
        return 0;
    rounded = entry.size;
    rounded = ((rounded + 2047u) >> 11) << 11;
    if (capacity < rounded)
        return 0;
    DataStream(destination, CdPosToInt(&entry), rounded >> 11, context, completion);
    return 1;
}

/* StreamHogBlock: retail 0x800827FC, 168 bytes; prototype 0x80082050 (SIPHON.MAP). */
int32_t StreamHogBlock(const char * name, uint32_t destination, uint32_t capacity, uint32_t context, uint32_t completion)
{
    extern void * gHogHeader;
    extern int32_t gHogPos;
    extern int32_t EGSHogGetBlockInfoFromHeader(void *header, const char *name, uint32_t *offset, uint32_t *size);
    extern void DataStream(uint32_t destination, int32_t sector, uint32_t sectors, uint32_t context, uint32_t completion);
    uint32_t offset;
    uint32_t size;
    if ((uint8_t)EGSHogGetBlockInfoFromHeader(gHogHeader, name, &offset, &size) == 0)
        return 5;
    if (capacity < size)
        return 31;
    DataStream(destination, gHogPos + (offset >> 11), size >> 11, context, completion);
    return 0;
}

/* OpenHogForStreaming: retail 0x800827A4, 88 bytes; prototype 0x80081FF8 (SIPHON.MAP). */
int32_t OpenHogForStreaming(const char * name, void * header)
{
    extern void * gHogHeader;
    extern int32_t gHogPos;
    typedef struct CdFile { uint32_t position; uint32_t size; char name[16]; } CdFile;
    extern int32_t EGSFileSearchCD(void *entry, const char *name);
    extern int32_t CdPosToInt(void *position);
    CdFile entry;
#ifdef SF_PS1_MATCHING
    /* Empty register barrier (no instructions) reproduces the original v0 result placement. */
    register int32_t status __asm__("$2");
#else
    int32_t status;
#endif
    if (EGSFileSearchCD(&entry, name) != 0) {
        gHogHeader = header;
        gHogPos = CdPosToInt(&entry);
        status = 0;
    } else
        status = 5;
    return status;
}


/* SF1 unit: main_a_retail part 36 of 278 */
/* StreamLock: retail 0x800826C0, 100 bytes; prototype 0x80081F2C (SIPHON.MAP). */
int32_t StreamLock(void)
{
    extern uint8_t gTerrainStreamPause;
    extern int32_t gSystemStateWords[];
    extern void * gStreamReqListRun;
    extern void * gStreamReqListPause;
    extern void PauseTerrainStream(void);
    if (!gTerrainStreamPause) {
        if (!(gSystemStateWords[0] == 0 ? gStreamReqListRun : gStreamReqListPause)) {
            PauseTerrainStream();
            return 1;
        }
    }
    return 0;
}


/* SF1 unit: claude_main_r4 part 15 of 19 */
/* 0x80082724: StreamSynchronous (prototype MAP name StreamSynchronous; UnfilteredSyphon stream.c; kept under its existing binding name). Clears stream flag bit 0, then services stream requests (CheckStreamRequests twice per pass) until the active request list (gStreamReqListPause while the system state word is set, else gStreamReqListRun) is empty. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching; host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void StreamSynchronous(void)
{
    extern uint16_t SfStreamFlags;
    extern int32_t sfSsState[] __asm__("gSystemStateWords");
    extern int32_t sfSrPause __asm__("gStreamReqListPause");
    extern int32_t sfSrRun __asm__("gStreamReqListRun");
    extern void CheckStreamRequests(int32_t wait);

#if defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_S)
    extern const char SfStreamSourceFile[];
    extern void EGSDebugAssert(uint8_t halt, const char *message, const char *file, int32_t line);

    if (SfStreamFlags & 1)
        EGSDebugAssert(1, 0, SfStreamSourceFile, 224);
#else
    SfStreamFlags &= ~1;
#endif
    while ((sfSsState[0] != 0 ? sfSrPause : sfSrRun) != 0) {
        CheckStreamRequests(0);
        CheckStreamRequests(0);
    }
}
#endif


/* SF1 unit: stream */
#include "sf/recovered.h"

void FlushStreamReqList(uint32_t *head)
{
    uint32_t node,next;
    node=*SF_STREAM_HEAD(head);
    while (node!=0) {
        next=SF_STREAM_NODE(node)->next;
        sf_stream_list_remove(head,node);
        node=next;
    }
}

void FlushAllStreamRequests(void)
{
    sf_stream_cd_control(9,0);
    FlushStreamReqList(sf_stream_system_state[0]==0?sf_stream_run_address:sf_stream_pause_address);
    sf_stream_active.node=0;
    sf_stream_active.terrain_pause=0;
}

void FlushStreamRequests(uint32_t owner)
{
    uint32_t node,next;
    SfStreamRequestView32 *request;
    node=sf_stream_system_state[0]==0?sf_stream_run:sf_stream_pause;
    if (sf_stream_active.node!=0) {
        SfStreamRequestView32 *active_request=SF_STREAM_REQ(SF_STREAM_NODE(sf_stream_active.node)->value);
        if (active_request->owner_18==owner) {
            if (active_request->callback_10!=SF_STREAM_PROTECTED_CALLBACK) {
                active_request->callback_10=SF_STREAM_FLUSHED_CALLBACK;
                active_request->status_1c=0xffffffffu;
                sf_stream_active.node=0;
            }
        }
    }
    while (node!=0) {
        request=SF_STREAM_REQ(SF_STREAM_NODE(node)->value);
        next=SF_STREAM_NODE(node)->next;
        if (request->owner_18==owner) {
            sf_stream_list_remove(sf_stream_system_state[0]==0?sf_stream_run_address:sf_stream_pause_address,node);
            request->status_1c=0xffffffffu;
        }
        node=next;
    }
}

/* SF1 unit: claude_main_r9_forced part 3 of 3 */
/* 0x8008294C: CheckStreamRequests (prototype SIPHON.MAP name, stream.c; the existing external binding CheckStreamRequests becomes this definition). Services the CD stream queue: returns while stream flag 1 is set (retail); on a system state change pauses the drive, flushes the pause list for state 0 and resets the current request and the terrain pause; drops a current request whose data is gone (retail); while the terrain pause or sniper mode 2 holds, prints the WAIT counter into the CD message buffer (stopping XA at 61); otherwise loops: finishes the current read (callback or drop on a sector mismatch), then checks CdSync with a retail timeout (VSync + 120 ticks, NOINTR text; a timeout counts as a disk error: CDERR text and a drive pause), and starts the next request (CdIntToPos, CdControl set-location, CdRead). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching; host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void CheckStreamRequests(uint8_t noStart)
{
    typedef struct SfCsReq {
        void *addr;
        int32_t sector;
        int32_t numSectors;
        uint8_t sync;
        uint8_t pad0d[3];
        void (*callback)(struct SfCsReq *req);
        uint8_t pad14[8];
        int32_t free;
    } SfCsReq;
    typedef struct SfCsNode { SfCsReq *data; } SfCsNode;
    extern int32_t SfSysState_ __asm__("sf_stream_system_state");
    extern uint16_t SfStreamFlags_ __asm__("SfStreamFlags");
    extern int32_t gSniperMode_ __asm__("gSniperMode");
    extern uint8_t gPlayerRadioFlag_ __asm__("gPlayerRadioFlag");
    extern SfCsNode *gCurrentStreamReq_ __asm__("gCurrentStreamReq");
    extern uint8_t gTerrainStreamPause_ __asm__("gTerrainStreamPause");
    extern SfCsNode *sf_stream_run_ __asm__("sf_stream_run");
    extern SfCsNode *sf_stream_pause_ __asm__("sf_stream_pause");
    extern uint32_t SfWord_80116098;
    extern int32_t D_801160A4;
    extern int32_t D_801160A8;
    extern int32_t D_801160AC;
    extern char D_801160B0[];
    extern int32_t D_801160B8[2];
    extern int32_t D_801160C0[2];
    extern uint8_t cdResult[8];
    extern int32_t D_8010D024_[7] __asm__("D_8010D024");
    extern char SfStreamSourceFile_[] __asm__("SfStreamSourceFile");
    extern void sf_stream_cd_control_(int32_t com, void *param) __asm__("sf_stream_cd_control");
    extern void FlushStreamReqList_(SfCsNode **list) __asm__("FlushStreamReqList");
    extern int sprintf(char *buf, const char *fmt, ...);
    extern void SysStopXA_(void) __asm__("SysStopXA");
    extern int32_t CdReadSync_(int32_t mode, uint8_t *result) __asm__("CdReadSync");
    extern int32_t CdSync_(int32_t mode, uint8_t *result) __asm__("CdSync");
    extern void EGSListRemove_(SfCsNode **list, SfCsNode *node) __asm__("EGSListRemove");
    extern int32_t VSync_(int32_t mode) __asm__("VSync");
    extern void sf_ui_assert_(int32_t cond, int32_t a, char *file, int32_t line) __asm__("sf_ui_assert");
    extern void CdIntToPos_(int32_t i, void *p) __asm__("CdIntToPos");
    extern int32_t CdControl_(int32_t com, void *param, uint8_t *result) __asm__("CdControl");
    extern int32_t CdRead_(int32_t sectors, void *buf, int32_t mode) __asm__("CdRead");
    int32_t state;
    uint8_t more;
    int32_t readResult;
    int32_t syncResult;
    SfCsReq *req;
    uint8_t loc[4];

    state = SfSysState_;
    more = 1;
    if (SfStreamFlags_ & 1) {
        return;
    }
    if (state != D_801160AC) {
        sf_stream_cd_control_(9, 0);
        if (state == 0) {
            FlushStreamReqList_(&sf_stream_pause_);
        }
        /* FORCED: volatile - the reset of the IRQ-shared stream state stores gCurrentStreamReq and gTerrainStreamPause and then reloads the system state in that order (retail keeps the load-delay nop); written plainly the reload is scheduled above the two stores. Natural attempts: plain accesses 292/293 in size (one word short, positional 24/293), the state copy written before the stores (same), one volatile access only (store or load, 24-25/293). Best natural 292 of 293 words (positional 24/293). */
        *(SfCsNode * volatile *)&gCurrentStreamReq_ = 0;
        *(volatile uint8_t *)&gTerrainStreamPause_ = 0;
        D_801160AC = *(volatile int32_t *)&SfSysState_;
    }
    if (gCurrentStreamReq_ != 0 && gCurrentStreamReq_->data == 0) {
        gCurrentStreamReq_ = 0;
        return;
    }
    if (gTerrainStreamPause_ || gSniperMode_ == 2) {
        if ((SfSysState_ == 0 ? sf_stream_run_ : sf_stream_pause_) == 0) {
            return;
        }
        if (gPlayerRadioFlag_) {
            return;
        }
        sprintf((char *)D_8010D024_, D_801160B0, (D_801160A8 >> 3) + 1);
        if (++D_801160A8 == 61) {
            SysStopXA_();
            D_801160A8 = 0;
        }
        return;
    }
    D_801160A8 = 0;
    while (more) {
        if (gCurrentStreamReq_ != 0) {
            readResult = CdReadSync_(1, cdResult);
            req = gCurrentStreamReq_->data;
            if (req == 0) {
                gCurrentStreamReq_ = 0;
                return;
            }
            if (readResult == 0) {
                *(char *)D_8010D024_ = 0;
                sf_stream_cd_control_(9, 0);
                if (req->sector == D_801160A4) {
                    if (req->callback != 0) {
                        req->callback(req);
                    }
                } else {
                    req->sync = 0;
                    req->free = -1;
                    EGSListRemove_(SfSysState_ == 0 ? &sf_stream_run_ : &sf_stream_pause_, gCurrentStreamReq_);
                    gCurrentStreamReq_ = 0;
                    return;
                }
                EGSListRemove_(SfSysState_ == 0 ? &sf_stream_run_ : &sf_stream_pause_, gCurrentStreamReq_);
                gCurrentStreamReq_ = 0;
                req->free = -1;
                req->sync = 0;
            } else if (readResult < 0) {
                gCurrentStreamReq_ = 0;
                return;
            } else {
                if (req->sync) {
                    continue;
                }
                return;
            }
        }
        if (gCurrentStreamReq_ != 0 && gCurrentStreamReq_->data->sync == 0) {
            return;
        }
        if ((SfSysState_ == 0 ? sf_stream_run_ : sf_stream_pause_) == 0) {
            return;
        }
        if (noStart) {
            return;
        }
        syncResult = CdSync_(1, cdResult);
        *(char *)D_8010D024_ = 0;
        if (syncResult == 0) {
            if (SfWord_80116098 == 0) {
                SfWord_80116098 = VSync_(-1) + 120;
                __builtin_memcpy(D_8010D024_, D_801160B8, 7);
                return;
            }
            if (VSync_(-1) < SfWord_80116098) {
                return;
            }
            syncResult = 5;
        }
        if (syncResult == 5) {
            __builtin_memcpy(D_8010D024_, D_801160C0, 6);
            sf_stream_cd_control_(9, 0);
        }
        SfWord_80116098 = 0;
        if (gCurrentStreamReq_ == 0) {
            gCurrentStreamReq_ = SfSysState_ == 0 ? sf_stream_run_ : sf_stream_pause_;
            if (gCurrentStreamReq_ == 0) {
                sf_ui_assert_(1, 0, SfStreamSourceFile_, 489);
            }
        }
        req = gCurrentStreamReq_->data;
        CdIntToPos_(req->sector, loc);
        CdControl_(2, loc, 0);
        CdRead_(req->numSectors, req->addr, 0x80);
        D_801160A4 = req->sector;
        if (!req->sync) {
            more = 0;
        }
    }
}
#endif

/* SF1 unit: main_a_retail part 230 of 278 */
/* PauseTerrainStream: retail 0x80082DE0, 96 bytes; prototype 0x800825E4 (SIPHON.MAP). */
void PauseTerrainStream(void)
{
    extern uint8_t gTerrainStreamPause;
    extern uint32_t gCurrentStreamReq;
    extern void CheckStreamRequests(int32_t wait);
    uint32_t req = gCurrentStreamReq;
    if (gTerrainStreamPause)
        return;
    if (req == 0xCACACACA)
        return;
    if (req != 0) {
        do {
            CheckStreamRequests(1);
        } while (gCurrentStreamReq == req);
    }
    gTerrainStreamPause = 1;
}


/* SF1 unit: claude_main_r3 part 10 of 35 */
/* 0x80082E40: StreamWaitVramSwap (retail inventory name). Unless terrain streaming is paused, pushes system state 6 and, when the current stream request is a VramSwap request, services stream requests until it completes. Match-main round 3, reconstructed from the US retail executable. */
void StreamWaitVramSwap(void)
{
    typedef struct SfVsTask {
        uint8_t pad00[16];
        void (*fn)(void *request);
    } SfVsTask;
    extern uint8_t gTerrainStreamPause;
    extern uint32_t gCurrentStreamReq;
    extern void SysStatePush(int32_t state);
    extern void VramSwap(void *request);
    extern void CheckStreamRequests(int32_t wait);
    SfVsTask **cur = (SfVsTask **)(uintptr_t)gCurrentStreamReq;

    if (gTerrainStreamPause == 0) {
        SysStatePush(6);
        if (cur != 0 && (*cur)->fn == VramSwap && (SfVsTask **)(uintptr_t)gCurrentStreamReq == cur) {
            while ((SfVsTask **)(uintptr_t)gCurrentStreamReq == cur)
                CheckStreamRequests(1);
        }
    }
}


/* SF1 unit: upstream_named_reuse part 17 of 30 */
void UnpauseTerrainStream(void)
{
    FUNCTION_MARKER(0x80082EC0u, "SCUS_942.40");
    SF_UPSTREAM_W8(SF_UPSTREAM_TERRAIN_PAUSE_ADDR, 0u);
    SF_UPSTREAM_W8(SF_UPSTREAM_CD_ERROR_ADDR, 0u);
}


