/* SF1 unit: egs_display_b2 part 2 of 5 */
SfCdFileInfo *EGSFileSearchCD(SfCdFileInfo *entry, const char *name)
{
    char buffer[16];
    char *separator;
    const uint8_t *item;
    int32_t index;
    uint32_t offset;
    uint32_t sectors;
    if (gFogHeader) {
        separator = strrchr(name, '\\');
        /* The original leaves the buffer unchanged without a separator. */
        if (separator)
            strcpy(buffer, separator + 1);
        separator = strchr(buffer, ';');
        if (separator)
            *separator = 0;
        for (index = 0, offset = 16; index < 16; ++index, offset += 24) {
            item = (const uint8_t *)(uintptr_t)gFogHeader + offset;
            if (!strcmp((const char *)item, buffer)) {
                CdIntToPos((int32_t)(
                    ((const uint32_t *)(uintptr_t)gFogHeader)[2] +
                    *(const uint32_t *)(item + 16)), entry->location.byte);
                sectors = *(const uint32_t *)(item + 20);
                if (!sectors)
                    return 0;
                entry->size = sectors << 11;
                return entry;
            }
        }
    }
    return CdSearchFile(entry, name);
}

/* main-b round 5: FindFreeFile (SF2 core_round46 source adapted to SF1 SfFileR). */
uint32_t FindFreeFile(void)
{
    int32_t i;
    int32_t offset;
    uint32_t marker;
    if (!gFilesInitialized) {
        gFilesInitialized = 1;
        marker = 0xcacacacau;
        for (offset = 80; offset >= 0; offset -= 20)
            *(uint32_t *)((uint8_t *)gFileArray + offset + 4) = marker;
    }
    for (i = 0; i < 5; ++i) {
        if (gFileArray[i].length_04 == (int32_t)0xcacacacau) {
            gFileArray[i].length_04 = 0;
            return (uint32_t)(uintptr_t)&gFileArray[i];
        }
    }
    return 0;
}


/* SF1 unit: egs_misc_b part 1 of 28 */
#include "sf/recovered.h"

/* Retail MAIN display/animation/file helpers (main-b). Names from prototype SIPHON.MAP. */

void FileCloseFog(void)
{
    if (gFogHeader != 0) {
        EGSFileClose(gFogFilePtr);
        gFogHeader = 0;
    }
}


/* SF1 unit: claude_main_r5 part 15 of 17 */
/* 0x800DEC7C: EGSFileOpenFog (prototype MAP name EGSFileOpenFog; UnfilteredSyphon egsfile.c). Closes the old fog file, opens the named one into gFogFilePtr, reads its first 2048-byte sector into a stack buffer (asserting egsfile.c line 132 on a short read), copies the 100-word header to fogHeader and records its CD sector. gFogFilePtr is used through a scalar alias (the header declares an array); --absolute-la as retail takes its address with lui/addiu. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t EGSFileOpenFog(char *name)
{
    typedef struct SfFogHeader {
        uint8_t pad00[8];
        int32_t sector;
        uint8_t pad0C[388];
    } SfFogHeader;
    extern SfFogHeader fogHeader;
    extern uint32_t sfFogFile __asm__("gFogFilePtr");
    extern void EGSMiscMemcpy(void *dst, void *src, int32_t words);
    uint8_t buf[0x800];
    uint32_t nread;

    FileCloseFog();
    if (EGSFileOpen(name, &sfFogFile) == 0) {
        EGSFileRead((SfFileR *)sfFogFile, buf, 0x800, &nread);
        if (nread != 0x800)
            sf_ui_assert(1, 0, SfEgsfileSourceFile, 132);
        EGSMiscMemcpy(&fogHeader, buf, sizeof(SfFogHeader) / 4);
        gFogHeader = &fogHeader;
        ((SfFogHeader *)gFogHeader)->sector = CdPosToInt((void *)sfFogFile);
        return 1;
    }
    return 0;
}
#endif


/* SF1 unit: egs_misc_b part 28 of 28 */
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
/* SF1 unit: egs_misc_b part 10 of 28 */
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


/* SF1 unit: claude_main_r4 part 1 of 19 */
/* Claude match-main round 4 (2026-12-06): MAIN routines reconstructed from US retail SCUS_942.40.
   Kept in its own translation unit so block-scope views do not collide with the earlier rounds. */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x800DF084: EGSFileOpenPC (prototype MAP name; UnfilteredSyphon egsfile.c). Joins directory and name into an 80-byte path, cuts it at the ';' version mark (asserting egsfile.c line 298 when there is none) and opens it through EGSFileOpen with the CD flag byte SfByte_80116606 cleared around the call. The directory keeps the int32_t parameter type of the existing EGSHogOpenPC caller. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail object layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t EGSFileOpenPC(int32_t dir, const char *name, uint32_t *file)
{
    extern char *strcat(char *dest, const char *src);
    extern uint8_t SfByte_80116606;
    char path[80];
    char *end;
    int32_t result;

    strcpy(path, (const char *)(uintptr_t)dir);
    strcat(path, name);
    end = strchr(path, ';');
    if (end == 0)
        sf_ui_assert(1, 0, SfEgsfileSourceFile, 298);
    *end = '\0';
    SfByte_80116606 = 0;
    result = EGSFileOpen(path, file);
    SfByte_80116606 = 1;
    return result;
}
#endif


/* SF1 unit: file part 1 of 2 */
#include "sf/recovered.h"

int32_t EGSFileGetFileSize(const SfFile *file, uint32_t *size)
{
    if (file == NULL || size == NULL)
        return 1;
    *size = file->size;
    return 0;
}

int32_t EGSFileGetBufferSize(const SfFile *file, uint32_t *size)
{
    if (file == NULL || size == NULL)
        return 1;
    if (file->storage_08 < 0)
        *size = file->size;
    else
        *size = ((file->size + 0x7ffu) >> 11) << 11;
    return 0;
}


/* SF1 unit: egs_setters_b part 11 of 12 */
/* EGSFileSetErrorCallback (SIPHON.MAP): install the file error callback that fileCallErrorCallback invokes. */
int32_t EGSFileSetErrorCallback(void (*callback)(int32_t error))
{
    SfFileCallback = callback;
    return 0;
}


/* SF1 unit: egs_misc_b part 21 of 28 */
void sub_800DF43C(int32_t error)
{
    if (SfFileCallback != 0)
        SfFileCallback(error);
}


/* SF1 unit: claude_publisher part 6 of 6 */
/* 0x800DF6EC: EGSFileStreamPause (prototype MAP name). Stops the periodic stream-ready and end-of-stream counter
 * callbacks, clears the streaming flag, runs and clears the end-of-stream callback, then issues CdlPause (1) or
 * CdlSetloc-style command 14 with param[0] = 0x80 up to ten times; on failure reports stream error 37 through
 * sub_800DF43C and returns 37, else stores three bytes of its never-written local `loc` into the stream file's
 * position bytes 12..14 (retail reads uninitialised stack here), clears the stream file and returns 0.
 * PS1-only: the host keeps the counting stub in tools/host_compat/main_b_calls.c (host contract: returns 0), so no
 * host compiler ever sees the uninitialised read. Exact body first found by main-b (resume 2026-12-03). */
#ifdef SF_PS1_MATCHING
int32_t EGSFileStreamPause(int32_t pause)
{
    uint8_t loc[8];
    uint8_t param[8];
    int ok = 0;
    int i;
    uint8_t cmd;
    uint8_t *arg;

    param[0] = 0x80;
    if (!gIsStreamingFlag)
        return 0;
    if (gCheckStreamReadyCallbackID)
        EGSDeviceCounterUnsetPeriodicCallback((int32_t *)gCheckStreamReadyCallbackID);
    gCheckStreamReadyCallbackID = 0;
    if (gCheckEndOfStreamCallbackID)
        EGSDeviceCounterUnsetPeriodicCallback((int32_t *)gCheckEndOfStreamCallbackID);
    gCheckEndOfStreamCallbackID = 0;
    if (!gIsStreamingFlag)
        return 0;
    gIsStreamingFlag = 0;
    if (gEndOfStreamCallback)
        ((void (*)(void))gEndOfStreamCallback)();
    gEndOfStreamCallback = 0;
    i = 0;
    while (ok == 0) {
        if (++i > 10)
            break;
        if ((uint8_t)pause == 1u) {
            cmd = 9;
            arg = 0;
        } else {
            cmd = 14;
            arg = param;
        }
        ok = CdControl(cmd, arg, 0);
    }
    if (!ok) {
        sub_800DF43C(37);
        return 37;
    }
    ((uint8_t *)gStreamFilePointer)[12] = loc[0];
    ((uint8_t *)gStreamFilePointer)[13] = loc[1];
    ((uint8_t *)gStreamFilePointer)[14] = loc[2];
    gStreamFilePointer = 0;
    return 0;
}
#endif

