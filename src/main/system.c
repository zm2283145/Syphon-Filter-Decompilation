/* SF1 unit: demo_map_matches part 227 of 270 */
/* Retail 0x80015364, 888 bytes. SysPostMessage (prototype SIPHON.MAP
 * 0x80015048; counterpart system.c). The PS1 definition uses its address alias
 * because the legacy native SysPostMessage interface widens id and priority
 * to 32 bits; native forwarding and declarations remain unchanged. Retail
 * masks both inputs to bytes, stores each into a halfword message field,
 * invokes optional sender hooks, then dispatches immediate messages or queues
 * nonduplicates. Global and level descriptors have distinct handler offsets.
 * The 65533 immediate path initializes only the local message header, leaving
 * its payload unwritten; regular object dispatch initializes all four words.
 * Retail also stores d0 into a queued message, unlike the prototype-oriented
 * counterpart. The immediate global/level handlers have no null check; only
 * sender hooks and object handlers are checked. The 100-entry capacity guard
 * precedes sender hooks and queue count is reread after callbacks. Type/member
 * and non-MAP global names are authored access views, with no Data credit or
 * full dispatch-table allocation claim (including the special index 666).
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream
 * 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_80015364(uint8_t id,uint8_t priority,int32_t from,int32_t to,int32_t d0,int32_t d1,int32_t d2,int32_t d3)
{
    typedef struct SfPostMsg { uint16_t id,priority; int32_t from,to,data[4]; } SfPostMsg;
    typedef void (*SfPostHandler)(SfPostMsg *);
    typedef void (*SfPostInit)(SfPostMsg *,int32_t,int32_t,int32_t,int32_t);
    typedef struct SfPostGlobalEntry { SfPostHandler handle; SfPostInit onPost; uint32_t word08; } SfPostGlobalEntry;
    typedef struct SfPostLevelEntry { uint32_t word00; SfPostHandler handle; SfPostInit onPost; } SfPostLevelEntry;
    typedef struct SfPostQueue { int32_t count; SfPostMsg messages[100]; } SfPostQueue;
    extern SfPostQueue SfSysMessageQueue;
    extern SfPostHandler gDispatchFunctions[];
    extern SfPostGlobalEntry SfSysGlobalMessageHandlers[];
    extern SfPostLevelEntry *SfSysLevelMessageTable;
    SfPostMsg *msg,local;
    SfPostHandler fn,*dispatch,*table;
    int32_t i;
    if(id==0 || SfSysMessageQueue.count>=100) return;
    msg=&SfSysMessageQueue.messages[SfSysMessageQueue.count];
    if(from==65535) {
        if(SfSysGlobalMessageHandlers[id].onPost!=0)
            SfSysGlobalMessageHandlers[id].onPost(msg,d0,d1,d2,d3);
    } else if(from==65534) {
        if(SfSysLevelMessageTable[id].onPost!=0)
            SfSysLevelMessageTable[id].onPost(msg,d0,d1,d2,d3);
    }
    if(priority==5) {
        if(to==65535) {
            msg->data[0]=d0;
            SfSysGlobalMessageHandlers[id].handle(msg);
        } else if(to==65534) SfSysLevelMessageTable[id].handle(msg);
        else if(to==65533) {
            local.id=id; local.priority=priority;
            local.from=from; local.to=to;
            SfSysLevelMessageTable[id].handle(&local);
        } else {
            table=gDispatchFunctions;
            if(to!=666) dispatch=&table[gameObjectsModelInfo[gameObjectsInfo[to].definition_00].class_00];
            else dispatch=&table[666];
            fn=*dispatch;
            local.id=id; local.priority=priority;
            local.from=from; local.to=to;
            local.data[0]=d0; local.data[1]=d1; local.data[2]=d2; local.data[3]=d3;
            if(fn!=0) fn(&local);
        }
        return;
    }
    for(i=0;i<SfSysMessageQueue.count;i++) {
        if(SfSysMessageQueue.messages[i].id==id &&
           SfSysMessageQueue.messages[i].from==from &&
           SfSysMessageQueue.messages[i].to==to && to!=65534) return;
    }
    msg->id=id; msg->priority=priority;
    msg->from=from; msg->to=to; msg->data[0]=d0;
    SfSysMessageQueue.count++;
}
#endif


/* SF1 unit: demo_map_matches part 38 of 270 */
/* 0x800156DC: SysCopyMessageQueue (authored name; counterpart unnamed in both MAPs). Copies queued system messages from one queue to another in priority order, skipping messages already copied; split from the inventory span by its own return (prototype counterpart unnamed in both MAPs). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SysCopyMessageQueue(void *src, void *dst)
{
    typedef struct SfSmqMsg { uint16_t id; uint16_t priority; uint32_t data[6]; } SfSmqMsg;
    typedef struct SfSmqQueue { int32_t count; SfSmqMsg msgs[100]; } SfSmqQueue;
    extern uint8_t gInEOLState __asm__("SfByte_801168D8");
    extern void EGSMiscMemcpy(void *dst, void *src, int32_t words);
    int32_t count;
    int32_t priority;
    int32_t n;
    int32_t i;
    uint16_t id;

    count = 0;
    n = ((SfSmqQueue *)src)->count;
    for (priority = 0; priority < 5; priority++) {
        if (n == 0) {
            break;
        }
        for (i = 0; i < n; i++) {
            if (((SfSmqQueue *)src)->msgs[i].priority == priority) {
                id = ((SfSmqQueue *)src)->msgs[i].id;
                if (id != 0 && (gInEOLState == 0 || (id != 10 && id != 17))) {
                    EGSMiscMemcpy(&((SfSmqQueue *)dst)->msgs[count++], &((SfSmqQueue *)src)->msgs[i], sizeof(SfSmqMsg) / 4);
                    ((SfSmqQueue *)src)->msgs[i].id = 0;
                }
            }
        }
    }
    ((SfSmqQueue *)src)->count = 0;
    ((SfSmqQueue *)dst)->count = count;
}
#endif

/* 0x80015808: SysFlushMsgQueue (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Empties both system message queues by zeroing their counts. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SysFlushMsgQueue(void)
{
    typedef struct SfSfqMsg {
        uint16_t id;
        uint16_t priority;
        uint32_t data[6];
    } SfSfqMsg;
    typedef struct SfSfqQueue {
        int32_t count;
        SfSfqMsg msgs[100];
    } SfSfqQueue;
    extern SfSfqQueue sfSfqQueue __asm__("SfSysMessageQueue");
    extern SfSfqQueue SfSysMessageQueueNext;
    int32_t i;

    for (i = 0; i < 100; i++) {
        sfSfqQueue.msgs[i].id = 0;
        SfSysMessageQueueNext.msgs[i].id = 0;
    }
    sfSfqQueue.count = 0;
    SfSysMessageQueueNext.count = 0;
}
#endif


/* SF1 unit: counterpart_matches part 82 of 128 */
/* 0x80015850: SysLoadData (prototype and demo MAP name). Up to six tries: copies the name, opens it from \COMMON\ (or the current level directory while the game is playing, falling back to \COMMON\), allocates a buffer of the file size when none is supplied, reads the file and closes it. Returns the size read, or 0 after six failures. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t SysLoadData(const char *name, void **buf, int32_t size)
{
    extern const char SfCommonPathFormat[16];
    extern const char SfLevelPathFormat[12];
    extern char *gLevelNames[];
    extern uint16_t gSysInfo[];
    extern char *strcpy(char *dest, const char *source);
    extern int32_t SfSysStateIsPlaying_80016160(void);
#ifdef SF_PS1_MATCHING
    extern int sprintf(char *buffer, const char *format, ...);
#define SF_SLD_SPRINTF1(out, format, a) sprintf(out, format, a)
#define SF_SLD_SPRINTF2(out, format, a, b) sprintf(out, format, a, b)
#else
    extern int sf_host_sprintf6(char *out, const char *format, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
#define SF_SLD_SPRINTF1(out, format, a) sf_host_sprintf6(out, format, (uint32_t)(uintptr_t)(a), 0, 0, 0)
#define SF_SLD_SPRINTF2(out, format, a, b) sf_host_sprintf6(out, format, (uint32_t)(uintptr_t)(a), (uint32_t)(uintptr_t)(b), 0, 0)
#endif
    extern int32_t EGSFileRead(SfFileR *file, void *buffer, uint32_t size, uint32_t *read);
    extern int32_t EGSFileClose(uint32_t *file);
    char path[56];
    uint32_t file;
    uint32_t len;
    uint32_t nread;
    int32_t err;
    int32_t tries;

    tries = 0;
retry:
    if (tries++ >= 6) {
        return 0;
    }
    strcpy(path, name);
    if (sf_hog_open_file_open(path, &file) != 0) {
        SF_SLD_SPRINTF1(path, SfCommonPathFormat, name);
        if (sf_hog_open_file_open(path, &file) != 0) {
            SF_SLD_SPRINTF2(path, SfLevelPathFormat, gLevelNames[(int16_t)gSysInfo[0]], name);
            if (sf_hog_open_file_open(path, &file) != 0) {
                SfSysStateIsPlaying_80016160();
                goto retry;
            }
        }
    }
    if (size < 0) {
        EGSFileGetBufferSize((const SfFile *)(uintptr_t)file, &len);
        if (len < (uint32_t)(size < 0 ? -size : size)) {
            len = size < 0 ? -size : size;
        }
        *buf = EGSMemMalloc(len);
    } else if (size != 0) {
        len = size;
    } else {
        EGSFileGetBufferSize((const SfFile *)(uintptr_t)file, &len);
        *buf = EGSMemMalloc(len);
    }
    if (*buf == 0) {
        EGSFileClose(&file);
        goto retry;
    }
    err = EGSFileRead((SfFileR *)(uintptr_t)file, *buf, len, &nread);
    EGSFileClose(&file);
    if (err != 0) {
        *buf = 0;
        goto retry;
    }
    return len;
#undef SF_SLD_SPRINTF1
#undef SF_SLD_SPRINTF2
}


/* SF1 unit: counterpart_matches part 78 of 128 */
#ifndef SF_PS1_MATCHING
#undef gInEOLState
#endif

/* 0x80015A00: SysLoadOverlay (prototype and demo MAP name). Waits for DrawSync, then up to six times builds the \BIN\name;1 path, opens it through the HOG layer and reads it either straight to its destination or, for a buffered load, into the overlay load base; a buffered load is rounded to words, capped to the overlay region, copied to the destination, registered as the variable overlay end and clears tcOverlay. Returns the loaded size, or 0 after six failed tries. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t SysLoadOverlay(const char *name, void *base, uint8_t flags)
{
    extern const char SfOverlayPathFormat[12];
    extern uint8_t SfOverlayLoadBase[];
    extern uint8_t sf_upstream_heap_boundary[];
    extern char tcOverlay[];
    extern int32_t DrawSync(int32_t mode);
#ifdef SF_PS1_MATCHING
    extern int sprintf(char *buffer, const char *format, ...);
#define SF_OVL_SPRINTF(out, format, a) sprintf(out, format, a)
#define SF_OVL_COPY_END (SfOverlayLoadBase + 0x9000)
#else
    extern int sf_host_sprintf6(char *out, const char *format, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
#define SF_OVL_SPRINTF(out, format, a) sf_host_sprintf6(out, format, (uint32_t)(uintptr_t)(a), 0, 0, 0)
#define SF_OVL_COPY_END ((uint8_t *)sf_draft_guest_ptr(0x80146630u))
#endif
    extern int32_t EGSFileRead(SfFileR *file, void *buffer, uint32_t size, uint32_t *read);
    extern int32_t EGSFileClose(uint32_t *file);
    extern void EGSMiscMemcpy(void *destination, void *source, int32_t words);
    extern void EGSMemRegisterVariableOverlayEnd(uint32_t address);
    char path[56];
    uint32_t file;
    uint32_t size;
    uint32_t read;
    uint32_t limit;
    void *dst;
    int32_t tries;

    tries = 0;
    DrawSync(0);
retry:
    if (tries++ >= 6) {
        return 0;
    }
    {
        SF_OVL_SPRINTF(path, SfOverlayPathFormat, name);
        if (sf_hog_open_file_open(path, &file) != 0) {
            goto retry;
        }
        EGSFileGetBufferSize((const SfFile *)(uintptr_t)file, &size);
        dst = SfOverlayLoadBase;
        if (!flags) {
            dst = base;
        }
        if (EGSFileRead((SfFileR *)(uintptr_t)file, dst, size, &read) != 0) {
            EGSFileClose(&file);
            goto retry;
        }
        if (flags) {
            size = (size + 3) & ~3;
            limit = size < (uint32_t)(sf_upstream_heap_boundary - SF_OVL_COPY_END) ? size : (uint32_t)(sf_upstream_heap_boundary - SF_OVL_COPY_END);
            size = limit;
            EGSMiscMemcpy(base, SfOverlayLoadBase, limit >> 2);
            EGSMemRegisterVariableOverlayEnd(size + (uint32_t)(uintptr_t)SF_OVL_COPY_END);
            tcOverlay[0] = 0;
        }
        EGSFileClose(&file);
        return size;
    }
#undef SF_OVL_SPRINTF
#undef SF_OVL_COPY_END
}


/* SF1 unit: main_a_retail part 115 of 278 */
/* SysLoadTextureCacheOverlay: retail 0x80015B68, 132 bytes; prototype 0x80015808 (SIPHON.MAP). */
void SysLoadTextureCacheOverlay(const char * name, uint32_t flags)
{
    extern char tcOverlay[];
    extern uint8_t SfOverlayLoadBase[];
    extern void SysLoadOverlay(const char *name, void *base, int32_t flags);
#ifdef SF_PS1_MATCHING
    extern int strcmp(const char *a, const char *b);
    extern char *strcpy(char *dest, const char *source);
#else
#undef strcmp
#define strcmp sf_main_a_host_strcmp
#define strcpy sf_main_a_host_strcpy
#endif
    if (name == 0) {
        tcOverlay[0] = 0;
    } else if (strcmp(name, tcOverlay)) {
        SysLoadOverlay(name, SfOverlayLoadBase, (uint8_t)flags);
        strcpy(tcOverlay, name);
    }
#ifndef SF_PS1_MATCHING
#undef strcmp
#undef strcpy
#endif
}


/* SF1 unit: demo_map_matches part 16 of 270 */
/* 0x80015CA0: SysFinishStallCallback (authored name). Forces the interface off, calls EGSDisplayFadeClear and pops the system state. Unnamed in both MAPs (static in the prototype at 0x8001593C). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SysFinishStallCallback(void)
{
    extern void InterfaceForceOff(void);
    extern void EGSDisplayFadeClear(void);
    extern void SysStatePop(void);

    InterfaceForceOff();
    EGSDisplayFadeClear();
    SysStatePop();
}
#endif

/* 0x80015BEC. SysStreamTextureCacheOverlay in the prototype SIPHON.MAP
 * (0x8001588C). See MrSapps/UnfilteredSyphon 8950f27, src/main/system.c.
 * DataStreamCallback restores the first byte of the cache key on completion.
 * The linker supplies the span between the cache and level overlay bases. */
#ifdef SF_PS1_MATCHING
void SysStreamTextureCacheOverlay(char *name, void (*callback)(uint32_t))
{
    extern int32_t DrawSync(int32_t mode);
    extern int sprintf(char *buffer, const char *format, ...);
    extern int strcmp(const char *left, const char *right);
    extern char *strcpy(char *destination, const char *source);
    extern int32_t StreamOverlay(const char *name, uint32_t destination, uint32_t capacity,
                                 uint32_t context, uint32_t completion);
    extern const char SfOverlayPathFormat[12];
    extern uint8_t SfOverlayLoadBase[];
    extern char tcOverlay[];
    extern char _tcache_size[];
    char path[56];

    DrawSync(0);
    sprintf(path, SfOverlayPathFormat, name);
    if (strcmp(name, tcOverlay) == 0) {
        callback(0);
        return;
    }

    StreamOverlay(path, (uint32_t)(uintptr_t)SfOverlayLoadBase, (uint32_t)(uintptr_t)_tcache_size,
                  (uint8_t)name[0] | 0xff000000u, (uint32_t)(uintptr_t)callback);
    strcpy(tcOverlay + 1, name + 1);
    tcOverlay[0] = 0;
}
#endif

/* 0x80015CD0: StallOverlayCallback (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Stall overlay-load completion callback: sets the loaded flag (SfByte_801169F0). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void StallOverlayCallback(uint32_t context)
{
    extern uint8_t gStallLoaded __asm__("SfByte_801169F0");

    (void)context;
    gStallLoaded = 1;
}
#endif

/* 0x80015CE0: StallFadeCallback (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Stall fade completion callback: sets the faded flag (SfByte_80116940). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void StallFadeCallback(void)
{
    extern uint8_t gStallFaded __asm__("SfByte_80116940");

    gStallFaded = 1;
}
#endif


/* SF1 unit: demo_map_matches part 82 of 270 */
/* 0x80015CF0: SysStall (demo SIPHON.MAP name; not in the prototype MAP, so the name rests on demo address-order alignment only). Pushes system state 9, clears the stall flags, records the callback, sets letterbox mode 3, starts a fade into StallFadeCallback, stops XA and streaming, then formats '<overlay>.OVL' and streams it through SysStreamTextureCacheOverlay with StallOverlayCallback, or marks the stall done when no overlay is given. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void SysStall(char *overlay, int32_t mode, void (*callback)(void))
{
    extern int16_t SfHalf_80116978;
    extern uint8_t SfByte_80116940;
    extern uint8_t SfByte_801169F0;
    extern void (*SfWord_80116B04)(void);
    extern char SfData_8013C720[];
    extern char SfData_80115CA0[];
    extern uint16_t SfStreamFlags;
    extern void SysStopXA(void);
    extern void EGSDisplayFadeStart(int32_t a, int32_t b, void (*callback)(void));
    extern int sprintf(char *buf, const char *fmt, ...);
    extern char *strcpy(char *dst, const char *src);
    extern void SysStreamTextureCacheOverlay(char *name, void (*callback)(uint32_t));
    extern void StallOverlayCallback(uint32_t context);
    extern void StallFadeCallback(void);
    char buf[24];

    SysStatePush(9);
    SfByte_801169F0 = 0;
    SfByte_80116940 = 0;
    SfWord_80116B04 = callback;
    SfHalf_80116978 = 0;
    GameSysSetLetterBoxMode(3);
    EGSDisplayFadeStart(1, mode, StallFadeCallback);
    SysStopXA();
    SfStreamFlags &= ~1;
    if (overlay) {
        sprintf(buf, SfData_80115CA0, overlay);
        strcpy(SfData_8013C720, buf);
        SysStreamTextureCacheOverlay(buf, StallOverlayCallback);
    } else {
        SfByte_801169F0 = 1;
    }
}
#endif


/* SF1 unit: claude_main_r3 part 29 of 35 */
/* 0x80015DC8: SysMovieTransitionTick (retail inventory name). Movie-transition tick: counts frames, fades the display after 30, loads the overlay named in SfData_8013C720 after 75, and calls the pending callback once both stages are done. Match-main round 3, reconstructed from the US retail executable. */
void SysMovieTransitionTick(void)
{
    extern int16_t SfHalf_80116978;
    extern uint8_t SfByte_80116940;
    extern uint8_t SfByte_801169F0;
    extern void (*SfWord_80116B04)(void);
    extern char SfData_8013C720[];
    extern uint8_t SfOverlayLoadBase[];
    extern void EGSDisplayFadeFull(void);
    extern int32_t SysLoadOverlay(char *name, uint8_t *base, int32_t flag);

    SfHalf_80116978++;
    if (SfByte_80116940 == 0 && SfHalf_80116978 >= 31) {
        SfByte_80116940 = 1;
        EGSDisplayFadeFull();
    } else if (SfHalf_80116978 >= 76) {
        SysLoadOverlay(SfData_8013C720, SfOverlayLoadBase, 0);
        SfByte_801169F0 = 1;
    }
    if (SfByte_801169F0 != 0 && SfByte_80116940 != 0)
        SfWord_80116B04();
}


/* SF1 unit: demo_map_matches part 241 of 270 */
#ifdef SF_PS1_MATCHING
/* Retail 0x80015E80: applies a system state and its transition-side effects. */
void SfSysStateApply(int32_t state, int32_t push)
{
    extern int32_t gSystemState;
    extern int32_t SfWord_80115C80;
    extern uint32_t SfWord_80115CD4;
    extern uint8_t *gObjPlayer;
    extern uint16_t SfStreamFlags;
    extern char SfStateStallOverlay_80115CA8[];
    extern const char SfStateOverlayName_80010090[];
    extern const char SfData_80010050[];
    extern const char SfSystemSourceFile[];
    extern uint8_t SfStateOverlayBase_80146630[];
    extern void sub_8006C12C(int32_t channel);
    extern void UnpauseTerrainStream(void);
    extern void PauseTerrainStream(void);
    extern void SysStopXA(void);
    extern void StreamSynchronous(void);
    extern void EGSDisplayStopLevel(void);
    extern void EGSDisplayResetBuffers(void);
    extern int32_t DrawSync(int32_t mode);
    extern int32_t SysLoadOverlay(const char *name, void *base, uint8_t flags);
    extern void SysLoadTextureCacheOverlay(const char *name, uint32_t flags);
    extern void EGSMemSetHeap(uint32_t address);
    extern void EGSDisplayResetOTs(void);
    extern uint32_t EGSMemAvail(void);
    extern int32_t EGSDisplayMalloc(int32_t size);
    extern void SysStall(char *overlay, int32_t mode, void (*callback)(void));
    extern void SysFinishStallCallback(void);
    extern void EGSDebugAssert(uint8_t halt, const char *message, const char *file, int32_t line);

    gSystemState = state;
    switch (state) {
    case 0:
        sub_8006C12C(0);
        UnpauseTerrainStream();
        break;
    case 1:
    case 2:
        break;
    case 3:
        PauseTerrainStream();
        break;
    case 4:
        if (push) {
            SysStopXA();
            StreamSynchronous();
            SfWord_80115C80 = 0;
            if (SfWord_80115CD4) {
                gObjPlayer = 0;
                EGSDisplayStopLevel();
                EGSDisplayResetBuffers();
                DrawSync(0);
            }
            SysLoadOverlay(SfStateOverlayName_80010090, SfStateOverlayBase_80146630, 1);
            SysLoadTextureCacheOverlay(SfData_80010050, 0);
            if (SfWord_80115CD4) {
                EGSDisplayResetBuffers();
                EGSMemSetHeap(SfWord_80115CD4);
                EGSDisplayResetOTs();
                EGSDisplayMalloc(EGSMemAvail());
            }
        }
        break;
    case 5:
    case 6:
        break;
    case 7:
        if (push) {
            SfStreamFlags &= ~1;
            SysStall(SfStateStallOverlay_80115CA8, 14, SysFinishStallCallback);
        }
        break;
    case 8:
    case 9:
        break;
    case 10:
        if ((uint32_t)state >= 10)
            EGSDebugAssert(1, 0, SfSystemSourceFile, SF_STATE_APPLY_LINE);
        break;
    default:
        EGSDebugAssert(1, 0, SfSystemSourceFile, SF_STATE_APPLY_DEFAULT_LINE);
        break;
    }
}
#endif


/* SF1 unit: main_a_retail part 185 of 278 */
/* SysStatePush: retail 0x80016020, 116 bytes; prototype 0x80015BC8 (SIPHON.MAP). */
void SysStatePush(int32_t state)
{
    extern int32_t mSystemStateDepth;
    extern int32_t mSystemStateStack[10];
    extern const char SfSystemSourceFile[];
    extern void EGSDebugAssert(uint8_t halt, const char *message, const char *file, int32_t line);
    extern void SfSysStateApply(int32_t state, int32_t push);
    if (mSystemStateDepth >= 10)
        EGSDebugAssert(1, 0, SfSystemSourceFile, SF_SYSTEM_STATE_PUSH_LINE);
    mSystemStateStack[++mSystemStateDepth] = state;
    SfSysStateApply(state, 1);
}

/* SysStatePop: retail 0x80016094, 96 bytes; prototype 0x80015C3C (SIPHON.MAP). */
void SysStatePop(void)
{
    extern int32_t mSystemStateDepth;
    extern int32_t mSystemStateStack[10];
    extern const char SfSystemSourceFile[];
    extern void EGSDebugAssert(uint8_t halt, const char *message, const char *file, int32_t line);
    extern void SfSysStateApply(int32_t state, int32_t push);
    if (mSystemStateDepth <= 0)
        EGSDebugAssert(1, 0, SfSystemSourceFile, SF_SYSTEM_STATE_POP_LINE);
    mSystemStateDepth--;
    SfSysStateApply(mSystemStateStack[mSystemStateDepth], 0);
}

/* SysSetState: retail 0x800160F4, 52 bytes; prototype 0x80015C9C (SIPHON.MAP). */
void SysSetState(int32_t state)
{
    extern int32_t mSystemStateDepth;
    extern int32_t mSystemStateStack[10];
    extern void SfSysStateApply(int32_t state, int32_t push);
    mSystemStateStack[mSystemStateDepth] = state;
    SfSysStateApply(state, 1);
}


/* SF1 unit: main_a_retail part 108 of 278 */
/* SysSaveScreen: retail 0x80016128, 56 bytes; prototype 0x80015CD0 (SIPHON.MAP). */
void SysSaveScreen(void)
{
    extern void GameSysSetLetterBoxMode(int32_t mode);
    extern void PauseTerrainStream(void);
    extern void SysStatePush(int32_t state);
    extern void TitleSaveScreen(void);
    GameSysSetLetterBoxMode(3);
    PauseTerrainStream();
    SysStatePush(4);
    TitleSaveScreen();
}


/* SF1 unit: main_a_retail part 70 of 278 */
/* SfSysStateIsPlaying_80016160: retail 0x80016160, 36 bytes; no prototype map counterpart (authored name). */
int32_t SfSysStateIsPlaying_80016160(void)
{
    extern int32_t gSystemState;
    int32_t state = gSystemState;
    int32_t result = 0;
    if (state != 0)
        result = !((uint32_t)(state - 5) < 2);
    return result;
}


/* SF1 unit: main_a_retail part 270 of 278 */
/* SysHalt: retail 0x80016184, 156 bytes; prototype 0x80015D38 (SIPHON.MAP). */
int32_t SysHalt(uint8_t mode)
{
    extern void EGSDeviceControllerVibrate(int32_t port, int32_t small, int32_t large);
    extern void SysStopAllSongs(void);
    extern void SysStopSound(void);
    extern uint16_t SfStreamFlags;
    extern void iSysCloseWindows(void);
    extern int32_t TextInitialize(int32_t mode);
    extern uint8_t gSysHaltState;
    int32_t result;
    EGSDeviceControllerVibrate(2, 0, 0);
    SfStreamFlags &= 0xfffeu;
    if (mode == 3) {
        SysStopAllSongs();
    } else {
        SysStopSound();
    }
    if (mode == 5) {
        iSysCloseWindows();
    }
    SysStatePush(2);
    result = TextInitialize(0);
    gSysHaltState = mode;
    return result;
}


/* SF1 unit: main_a_retail part 98 of 278 */
/* SysUnhalt: retail 0x80016220, 44 bytes; prototype 0x80015DA0 (SIPHON.MAP). */
void SysUnhalt(void)
{
    extern uint8_t gSysHaltState;
    extern void UnpauseTerrainStream(void);
    extern void SysStatePop(void);
    UnpauseTerrainStream();
    SysStatePop();
    gSysHaltState = 0;
}

/* SysGetMovieStatus: retail 0x8001624C, 16 bytes; prototype 0x80015DCC (SIPHON.MAP). */
uint8_t SysGetMovieStatus(void)
{
    extern uint8_t SfMovieStatus;
    return SfMovieStatus;
}


/* SF1 unit: claude_main_r1 part 2 of 29 */
/* 0x8001625C: SysResetLetterBox (retail inventory name; no MAP name applied). Letterbox reset: unless the radio flag is set or the game camera is in mode 11, switches the letterbox mode off (GameSysSetLetterBoxMode(0)). Reconstructed from the US retail executable. */
void SysResetLetterBox(void)
{
    extern uint8_t gPlayerRadioFlag;
    extern int32_t GameCameraGetMode(void);
    extern void GameSysSetLetterBoxMode(int32_t mode);

    if (gPlayerRadioFlag == 0 && GameCameraGetMode() != 11) {
        GameSysSetLetterBoxMode(0);
    }
}


/* SF1 unit: demo_map_matches part 201 of 270 */
/* 0x8001629C: SysStopMovie (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Shuts down movie playback: closes the movie through the MOVIE overlay entry, restores the saved volume and video mode, streams the VRAM pages back, fades, dispatches the done message and runs the cleared done callback. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SysStopMovie(void)
{
    typedef struct SfSmInfo { uint8_t pad00[9]; uint8_t doneMsg; uint8_t pad0A[2]; int32_t doneFrom; int32_t doneTo; } SfSmInfo;
    extern int32_t *sfSmCamera __asm__("gCamera");
    extern uint8_t gLevelReady;
    extern int32_t gSystemState;
    extern uint8_t SfMovieStatus;
#if defined(SF_VERSION_NTSC_J)
    extern uint8_t gSysHaltState;
#endif
    extern SfSmInfo sfSmInfo __asm__("gMovieInfo");
    extern uint8_t sfSmPages[] __asm__("SfData_80102AE8");
    extern uint8_t sfSmPageMap[] __asm__("gTexturePageMap");
    extern void (*sfSmDoneCallback)(void) __asm__("SfWord_80115C80");
    extern void SfOvlEntry_8013E8F4(void);
    extern int32_t SysSoundGetMasterVolume(int32_t channel);
    extern void SysSoundSetMasterVolume(int32_t channel, int32_t volume);
    extern void SysStatePop(void);
    extern void EGSDisplayResetBuffers(void);
    extern void StreamVramPage(int32_t page, int32_t mode);
    extern void StreamSynchronous(void);
    extern void GameSysSetLetterBoxMode(int32_t mode);
    extern void EGSDisplayFadeFull(void);
    extern void EGSDisplayFadeStart(int32_t a, int32_t b, void (*cb)(void));
    extern void SysResetLetterBox(void);
    extern void GameSysEOL(void);
    int32_t volume;
    int32_t i;
    int32_t camera;

    volume = SysSoundGetMasterVolume(2);
    SysSoundSetMasterVolume(2, 0);
#if defined(SF_VERSION_NTSC_J)
    gSysHaltState = 0; /* Japan also clears the halt state */
#endif
    camera = *sfSmCamera;
    gLevelReady = 1;
    EGSDisplayDeleteMovie(camera);
    EGSDeviceGraphicsSetResolution(384, SF_VIEW_HEIGHT);
    EGSDeviceGraphicsSetColorMode(0);
    EGSDisplayMovieMalloc(0, 0);
    SfOvlEntry_8013E8F4();
    UnpauseTerrainStream();
    UnpauseTerrainStream();
    if (gSystemState == 3) {
        SysStatePop();
    }
    if (SfMovieStatus) {
        EGSDisplayResetBuffers();
        if (gSystemState != 4 && sfSmInfo.doneMsg != 33) {
            for (i = 0; i < 12; i++) {
                if (sfSmPageMap[sfSmPages[i]]) {
                    StreamVramPage(sfSmPages[i], 0);
                }
            }
            StreamSynchronous();
        }
    }
    if (gSystemState != 4) {
        GameSysSetLetterBoxMode(2);
        DrawSync(0);
        EGSDisplayFadeFull();
        DrawSync(0);
        EGSDisplayFadeStart(-1, 7, SysResetLetterBox);
    }
    SfMovieStatus = 0;
    if (sfSmInfo.doneMsg != 0) {
        if (sfSmInfo.doneMsg == 33) {
            EGSDisplayQueueInterrupt((uint32_t)GameSysEOL, 2, 0);
        } else {
            SysPostMessage(sfSmInfo.doneMsg, 3, sfSmInfo.doneFrom, sfSmInfo.doneTo, 0, 0, 0, 0);
        }
    }
    SysSoundSetMasterVolume(2, volume);
    EGSDisplayResetBuffers();
    if (sfSmDoneCallback != 0) {
        void (*cb)(void) = sfSmDoneCallback;

        sfSmDoneCallback = 0;
        cb();
    }
}
#endif


/* SF1 unit: counterpart_matches part 68 of 128 */
/* 0x800164AC: SysPlayMovieCB (prototype and demo MAP name). Movie start callback: stops pad vibration, reserves the movie heap from gMovieInfo, pushes the movie system state when not already streaming, switches to the movie resolution and adds the movie display. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void SysPlayMovieCB(void)
{
    extern int16_t gMovieInfo[];
    extern uint8_t sf_upstream_heap_boundary[];
    extern void EGSDeviceControllerVibrate(int32_t port, int32_t small, int32_t large);
    extern void SysStatePush(int32_t state);
    extern void EGSDisplayResetBuffers(void);
#ifdef SF_PS1_MATCHING
    extern int32_t sfMovieState __asm__("sf_stream_system_state");
    extern uint32_t *sfMovieCamera[] __asm__("gCamera");
    extern uint8_t sfMovieStatus[] __asm__("SfMovieStatus");
    extern uint32_t sfAddMovie(uint32_t display, int32_t mode) __asm__("EGSDisplayAddMovie");
#define SF_MOVIE_HEAP_SIZE (*(int32_t *)&gMovieInfo[10])
#define SF_MOVIE_DISPLAY (*sfMovieCamera[0])
#else
    extern uint8_t SfMovieStatus;
    extern uint32_t EGSDisplayAddMovie(uint32_t display);
#define sfMovieState ((int32_t)sf_stream_system_state[0])
#define SF_MOVIE_HEAP_SIZE ((int32_t)((uint32_t)(uint16_t)gMovieInfo[10] | ((uint32_t)(uint16_t)gMovieInfo[11] << 16)))
#define SF_MOVIE_DISPLAY (*(uint32_t *)(void *)gCamera)
#define sfMovieStatus (&SfMovieStatus)
#define sfAddMovie(display, mode) EGSDisplayAddMovie(display)
#endif

    EGSDeviceControllerVibrate(2, 0, 0);
    EGSDisplayMovieMalloc(sf_upstream_heap_boundary, SF_MOVIE_HEAP_SIZE + 0x11000);
    if (sfMovieState != 4) {
        SysStatePush(3);
        SysSetMusicExciteLevel(1);
    }
    sfMovieStatus[0] = 1;
    EGSDisplayResetBuffers();
    EGSDeviceGraphicsSetResolution(gMovieInfo[0], gMovieInfo[1]);
    EGSDisplayFadeClear();
    sfAddMovie(SF_MOVIE_DISPLAY, 1);
    PrepareMovieSound();
}


/* SF1 unit: counterpart_matches part 95 of 128 */
/* 0x80016568: SysPlayMovie (prototype and demo MAP name). Starts an FMV: hides movie text, releases the stream lock (stopping XA or cycling the terrain stream), loads MOVIE.OVL, sets the stream sector count, stops a movie already playing, builds the CD path (adding the MOVIES directory to bare names), copies the request into the movie state, sizes the decode heap for half or full size and opens the movie from the CD. On success it fades and starts playback through SysPlayMovieCB; on failure it clears the playing flag, fades, pops the movie system state and runs the stop routine. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void SysPlayMovie(uint8_t *info)
{
    typedef struct SfMovieRequest { char name[128]; int16_t width; int16_t height; int16_t channel; int16_t halfSize; uint8_t trueColor; uint8_t pad_89[11]; int32_t bufferSize; uint8_t playing; uint8_t pad_99[3]; } SfMovieRequest;
    extern SfMovieRequest SfData_8013D4C0;
    extern uint8_t sf_upstream_heap_boundary[];
    extern uint8_t gUsePCFiles;
    extern char SfData_80010050[];
    extern char SfData_800100A8[];
    extern char SfData_800100B4[];
    extern char SfData_80115C70[];
#ifdef SF_PS1_MATCHING
    extern int sprintf(char *buffer, const char *format, ...);
#define SF_MOVIE_SPRINTF(out, format, a, b) sprintf(out, format, a, b)
#else
    extern int sf_host_sprintf6(char *out, const char *format, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
#define SF_MOVIE_SPRINTF(out, format, a, b) sf_host_sprintf6(out, format, (uint32_t)(uintptr_t)(a), (uint32_t)(uintptr_t)(b), 0, 0)
#endif
    extern void EGSDisplayTextOverMovies(uint8_t on);
    extern void InterfaceWeaponSelect(uint8_t held, int32_t dir);
    extern int32_t StreamLock(void);
    extern int32_t SysSoundIsXAPlaying(void);
    extern void SysStopXA(void);
    extern void PauseTerrainStream(void);
    extern void UnpauseTerrainStream(void);
    extern void SysLoadTextureCacheOverlay(const char *name, uint32_t flags);
    extern int32_t EGSDeviceGraphicsSetColorMode(int32_t mode);
    extern void SysStatePop(void);
    extern int32_t MovieSetStreamBufferNumSectors(int32_t sectors);
    extern void SysStopMovie(void);
    extern int32_t EGSFileSearchCD(int32_t *pos, char *path);
    extern uint32_t MovieSetDoubleDecodeBuffers(uint8_t enable);
    extern int32_t MovieOpen(char *path, int32_t channel, int32_t halfSize, int32_t a3, void (*done)(void), uint8_t *buf, int32_t size);
    extern void EGSDisplayFadeFull(void);
    extern void SysPlayMovieCB(void);
#ifdef SF_PS1_MATCHING
    extern int32_t sfPlayState __asm__("sf_stream_system_state");
#else
#define sfPlayState ((int32_t)sf_stream_system_state[0])
#endif
    SfMovieRequest *req = (SfMovieRequest *)info;
    int32_t pos[6];
    char path[56];
    uint8_t *buf;
    int32_t err;

    err = 5;
    EGSDisplayTextOverMovies(0);
    InterfaceWeaponSelect(0, 0);
    buf = sf_upstream_heap_boundary;
    if (!(uint8_t)StreamLock()) {
        if ((uint8_t)SysSoundIsXAPlaying()) {
            SysStopXA();
        } else {
            PauseTerrainStream();
            UnpauseTerrainStream();
            StreamLock();
        }
    }
    SysLoadTextureCacheOverlay(SfData_80010050, 0);
    MovieSetStreamBufferNumSectors(25);
    if (SfData_8013D4C0.playing) {
        SysStopMovie();
        SfData_8013D4C0.playing = 0;
    }
    SF_MOVIE_SPRINTF(path, SfData_800100A8, (req->name[0] != '\\' && req->name[0] != '/') ? SfData_800100B4 : SfData_80115C70, req);
    SfData_8013D4C0 = *req;
    if (gUsePCFiles) {
        err = 5;
    } else if (EGSFileSearchCD(pos, path) != 0) {
        MovieSetDoubleDecodeBuffers(0);
        if (req->trueColor) {
            EGSDeviceGraphicsSetColorMode(1);
        }
        if (req->halfSize) {
            SfData_8013D4C0.bufferSize = 0x20F58;
        } else {
            SfData_8013D4C0.bufferSize = 0x25D78;
        }
        err = MovieOpen(path, req->channel, req->halfSize, -1, SysStopMovie, buf, SfData_8013D4C0.bufferSize);
    }
    if (err == 0) {
        if (sfPlayState != 4) {
            EGSDisplayFadeFull();
        }
        SysPlayMovieCB();
        return;
    }
    SfData_8013D4C0.playing = 0;
    if (sfPlayState != 4) {
        EGSDisplayFadeFull();
    }
    if (sfPlayState == 3) {
        SysStatePop();
    }
    SysStopMovie();
}

/* 0x800167EC: SysExeTickQueueInit (prototype and demo MAP name). Clears the exe-tick timer list and all 16 timer slots (callback, ticks and argument). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void SysExeTickQueueInit(void)
{
    typedef struct SfExeTickTimer { void *callback; int32_t ticks; int32_t arg; } SfExeTickTimer;
    extern void *exeTickTimerList;
    extern SfExeTickTimer SfSysExeTickQueue[];
    int32_t i;

    exeTickTimerList = NULL;
    for (i = 0; i < 16; i++) {
        SfSysExeTickQueue[i].callback = NULL;
        SfSysExeTickQueue[i].ticks = 0;
        SfSysExeTickQueue[i].arg = 0;
    }
}


/* SF1 unit: main_a_retail part 235 of 278 */
/* SysExeTickQueueTimer: retail 0x80016834, 284 bytes; prototype 0x80016370 (SIPHON.MAP). */
void SysExeTickQueueTimer(void * callback, int32_t ticks, int32_t data)
{
    typedef struct { uint32_t callback; int32_t ticks; int32_t data; } SfExeTick;
    extern uint32_t exeTickTimerList;
    extern int32_t SfSysExeTickQueue[];
    extern const char SfSystemSourceFile[];
    extern void EGSDebugAssert(uint8_t halt, const char *message, const char *file, int32_t line);
    /* retail takes the list address with lui/addiu while the head load is gp-relative */
#ifdef SF_PS1_MATCHING
    extern uint32_t sfExeTickListHead[] __asm__("SfExeTickTimerListAddr");
#else
    uint32_t *const sfExeTickListHead = &exeTickTimerList;
#endif
    uint32_t *node;
    SfExeTick *tick;
    int32_t i;
    for (node = (uint32_t *)(uintptr_t)exeTickTimerList; node != 0; node = (uint32_t *)(uintptr_t)node[2]) {
        tick = (SfExeTick *)(uintptr_t)node[0];
        if (tick->callback == (uint32_t)(uintptr_t)callback && tick->data == data) {
            if (ticks == 0) {
                EGSListRemove(sfExeTickListHead, (uint32_t)(uintptr_t)node);
                tick->callback = 0;
            } else {
                tick->ticks = ticks;
            }
            return;
        }
    }
    if (ticks == 0)
        return;
    {
        SfExeTick *next = (SfExeTick *)SfSysExeTickQueue;
        for (i = 0; i < 16; i++) {
            tick = next;
            if (tick->callback == 0)
                break;
            next = tick + 1;
        }
    }
    if (i >= 16)
        EGSDebugAssert(1, 0, SfSystemSourceFile, SF_SYSTEM_TICK_QUEUE_TIMER_LINE);
    tick->callback = (uint32_t)(uintptr_t)callback;
    tick->ticks = ticks;
    tick->data = data;
    EGSListAdd(sfExeTickListHead, (uint32_t)(uintptr_t)tick);
}


/* SF1 unit: main_a_retail part 193 of 278 */
/* SysExeTickGetTimerTicks: retail 0x80016950, 68 bytes; prototype 0x8001648C (SIPHON.MAP). */
int32_t SysExeTickGetTimerTicks(int32_t id)
{
    typedef struct { int32_t id; int32_t ticks; int32_t pad; } SfExeTick;
    extern int32_t SfSysExeTickQueue[];
    int32_t i;
    SfExeTick *tick;
    for (i = 0, tick = (SfExeTick *)SfSysExeTickQueue; i < 16; i++, tick++) {
        if (tick->id == id)
            return tick->ticks;
    }
    return 0;
}


/* SF1 unit: claude_main_r3 part 9 of 35 */
/* 0x80016994: SysExeTickUpdateTimers (retail inventory name). Ticks the exeTickTimerList timers: decrements each timer and, when it expires, clears its callback, unlinks the node and calls the callback with its argument. The list head is read gp-relative but its address is passed absolute (--absolute-la). Match-main round 3, reconstructed from the US retail executable. */
void SysExeTickUpdateTimers(void)
{
    typedef struct SfTkTimer {
        void (*callback)(int32_t arg);
        int32_t ticks;
        int32_t arg;
    } SfTkTimer;
    typedef struct SfTkNode {
        SfTkTimer *timer;
        int32_t pad04;
        struct SfTkNode *next;
    } SfTkNode;
    extern uint32_t exeTickTimerList;
    SfTkNode *node;
    SfTkNode *next;
    SfTkTimer *timer;
    void (*callback)(int32_t arg);

    for (node = (SfTkNode *)(uintptr_t)exeTickTimerList; node != 0; node = next) {
        timer = node->timer;
        next = node->next;
        if (--timer->ticks == 0) {
            callback = timer->callback;
            timer->callback = 0;
            EGSListRemove(&exeTickTimerList, (uint32_t)(uintptr_t)node);
            callback(timer->arg);
        }
    }
}


/* SF1 unit: claude_main_r1 part 7 of 29 */
/* 0x80016A14: ValidateHMD (SF2/SF3 SYPHON.MAP name ValidateHMD, already bound at this address). Nonzero when the level object has a runtime whose word 12 (HMD) is set. Reconstructed from the US retail executable. */
uint8_t ValidateHMD(int32_t id)
{
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    uint8_t *runtime;

    runtime = *(uint8_t **)((uint8_t *)&gameObjectsInfo[id] + 52);
    return runtime != 0 && *(int32_t *)(runtime + 12) != 0;
}


/* SF1 unit: main_a_retail part 1 of 278 */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#include "sf/psx_inline.h"
#if defined(_MSC_VER)
#pragma warning(disable: 4210) /* block-scope callee declarations mirror the original units */
#endif

/* SYSGameInit: retail 0x80016A58, 12 bytes; prototype 0x80016550 (SIPHON.MAP). */
void SYSGameInit(void)
{
    extern int16_t gMoveRequestCount;
    gMoveRequestCount = 0;
}


/* SF1 unit: main_a_retail part 152 of 278 */
/* GameSysInitMoveInfo: retail 0x80016A64, 124 bytes; prototype 0x8001655C (SIPHON.MAP). */
int32_t GameSysInitMoveInfo(uint8_t **info)
{
    extern void *EGSMemMalloc(int32_t size);
    *info = (uint8_t *)EGSMemMalloc(424);
    if (*info == 0)
        return 0;
    *(int32_t *)(*info + 356) = 0;
    *(int32_t *)(*info + 364) = 0;
    *(int32_t *)(*info + 384) = 0;
    *(int32_t *)(*info + 388) = 0;
    *(int32_t *)(*info + 392) = 0;
    *(int32_t *)(*info + 396) = 0;
    return 1;
}


