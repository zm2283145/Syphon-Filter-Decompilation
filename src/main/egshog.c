/* SF1 unit: hog_open */
#include "sf/recovered.h"

uint32_t EGSHogOpen_Common(uint32_t file,uint32_t unused_word,uint32_t *output,uint32_t buffer_word,uint32_t capacity)
{
    static const char filename[]="s/egshog.c";
    uint32_t size,read_count,status,handle;
    (void)unused_word;
    handle=sf_hog_open_malloc(8);
    *SF_HOG_OUTPUT(output)=handle;
    if (handle==0)
        return 3;
    status=sf_hog_open_file_size(file,&size);
    if (status!=0) {
        sf_hog_open_file_close(&file);
        goto free_handle;
    }
    if (buffer_word!=0) {
        if (capacity<size)
            sf_hog_open_assert(1,0,filename,216);
        *SF_HOG_WORD(*SF_HOG_OUTPUT(output))=buffer_word;
    } else {
        uint32_t image_word=sf_hog_open_malloc(size);
        *SF_HOG_WORD(*SF_HOG_OUTPUT(output))=image_word;
        if (*SF_HOG_WORD(*SF_HOG_OUTPUT(output))==0)
            return 3;
    }
    status=sf_hog_open_file_read(file,*SF_HOG_WORD(*SF_HOG_OUTPUT(output)),size,&read_count);
    if (status!=0) {
        sf_hog_open_file_close(&file);
        sf_hog_open_free(*SF_HOG_WORD(*SF_HOG_OUTPUT(output)));
        sf_hog_open_free(*SF_HOG_OUTPUT(output));
        return status;
    }
    status=sf_hog_open_file_close(&file);
    if (status==0)
        return 0;
    sf_hog_open_free(*SF_HOG_WORD(*SF_HOG_OUTPUT(output)));
free_handle:
    sf_hog_open_free(*SF_HOG_OUTPUT(output));
    return status;
}

uint32_t EGSHogOpenWithBuffer(const char *name,uint32_t passthrough_word,uint32_t *output,uint32_t buffer_word,uint32_t capacity)
{
    uint32_t file,status;
    if (name==NULL || name==sf_hog_open_invalid_name || output==NULL)
        return 1;
    status=sf_hog_open_file_open(name,&file);
    if (status!=0)
        return status;
    return EGSHogOpen_Common(file,passthrough_word,output,buffer_word,capacity);
}

uint32_t EGSHogOpen(const char *name,uint32_t passthrough_word,uint32_t *output)
{
    uint32_t file,status;
    if (name==NULL || name==sf_hog_open_invalid_name || output==NULL)
        return 1;
    status=sf_hog_open_file_open(name,&file);
    if (status!=0)
        return status;
    return EGSHogOpen_Common(file,passthrough_word,output,0,0);
}

int32_t EGSFileRewind(SfFileR *file);

uint32_t EGSHogOpenDirectoryOnly(const char *name, uint32_t unused_word, uint32_t *output)
{
    extern const char SfEgsHogSourceName[];
    uint8_t *buffer;
    int32_t size;
    uint32_t file;
    uint32_t read_count;
    (void)unused_word;
    buffer = EGSMemMalloc(2048);
    if (buffer == 0)
        EGSDebugAssert(1, 0, SfEgsHogSourceName, 254);
    if (name == 0)
        return 1;
    if (EGSFileOpen(name, &file) != 0)
        return 4;
    if (EGSFileRead((SfFileR *)(uintptr_t)file, buffer, 2048, &read_count) != 0)
        goto fail;
    size = *(int32_t *)(buffer + 16);
    if ((uint32_t)size < 2048)
        size = 2048;
    if (size > 2048) {
        EGSMemFree((uint32_t)(uintptr_t)buffer);
        buffer = EGSMemMalloc(size);
        if (buffer == 0)
            EGSDebugAssert(1, 0, SfEgsHogSourceName, 280);
        if (EGSFileRewind((SfFileR *)(uintptr_t)file) != 0
            || EGSFileRead((SfFileR *)(uintptr_t)file, buffer, (uint32_t)size, &read_count) != 0) {
fail:
            EGSFileClose(&file);
            return 4;
        }
    }
    *output = (uint32_t)(uintptr_t)buffer;
    EGSFileClose(&file);
    return 0;
}
/* SF1 unit: counterpart_matches part 8 of 128 */
/* 0x800DFBEC */
int32_t EGSHogOpenPC(int32_t a0, const char *name, uint32_t unused_word, uint32_t *output)
{
    extern int32_t EGSFileOpenPC(int32_t a0, const char *name, uint32_t *file);
    uint32_t file;
    int32_t result;

    if (name == 0 || name == sf_hog_open_invalid_name || output == 0) {
        return 1;
    }
    result = EGSFileOpenPC(a0, name, &file);
    if (result == 0) {
        result = EGSHogOpen_Common(file, unused_word, output, 0, 0);
    }
    return result;
}

/* 0x800E01A0 */
int32_t EGSFileReadHogDirectory(SfFileR *file, uint8_t *directory)
{
    extern const char SfEgsHogSourceName[];
    uint32_t read;

    if (EGSFileRead(file, directory, 0x800, &read) != 0) {
        return 0;
    }
    if (*(int32_t *)(directory + 0x10) != 0x800) {
        EGSDebugAssert(1, 0, SfEgsHogSourceName, 597);
    }
    *(int32_t *)(directory + 0x7F8) = CdPosToInt(file);
    *(int32_t *)(directory + 0x7FC) = *(int32_t *)((uint8_t *)file + 4);
    return 1;
}


/* SF1 unit: hog_close */
#include "sf/recovered.h"
uint32_t EGSHogClose(uint32_t *output)
{
    uint32_t image,result;
    if (output==0)
        goto invalid;
    result=1;
    if (*SF_HOG_OUTPUT(output)==0)
        return result;
    image=*SF_HOG_WORD(*SF_HOG_OUTPUT(output));
    if (image==0) {
invalid:
        return 1;
    }
    sf_hog_close_free(image);
    sf_hog_close_free(*SF_HOG_OUTPUT(output));
    result=0;
    *SF_HOG_OUTPUT(output)=0;
    return result;
}

/* SF1 unit: file part 2 of 2 */
uint32_t EGSHogGetBlockCount(const SfHog *hog)
{
    const SfHogHeader *header;
    if (hog == NULL)
        return 1;
    header = (const SfHogHeader *)(uintptr_t)hog->header;
    if (header == NULL)
        return 1;
    return header->block_count;
}

/* SF1 unit: hog */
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

/* SF1 unit: egs_hog_b */
#include "sf/recovered.h"
#ifdef _MSC_VER
#pragma warning(disable: 4018 4389) /* the SF1 header view keeps a signed count; comparisons are unsigned as compiled */
#endif

/* EGSHog name lookups (SIPHON.MAP), ported from the byte-exact SF2 reconstructions and
 * re-verified against SF1 retail. SfHogHeaderView20 is SF1's authored view of the HOG
 * header (count / entries / names / payload offsets). EGSHogGetIdByName keeps the SF2
 * empty register barrier for its v0 result (SF_REG/SF_ASM, PS1 only). */

int32_t EGSHogGetIdByName(SfHog *hog, const char *name)
{
    SfHogHeaderView20 *header;
    const uint8_t *names;
    uint32_t offset;
    int32_t index;
    register int32_t result SF_REG("$2");
    for (index = 0, offset = 0;
         index < (int32_t)((SfHogHeaderView20 *)(uintptr_t)hog->header)->count;
         ++index) {
        if (!strcmp(name, (const char *)(uintptr_t)(
                hog->header +
                ((SfHogHeaderView20 *)(uintptr_t)hog->header)->names) + offset))
            break;
        names = (const uint8_t *)(uintptr_t)(
            hog->header + ((SfHogHeaderView20 *)(uintptr_t)hog->header)->names);
        while (names[offset++]) {
        }
    }
    header = (SfHogHeaderView20 *)(uintptr_t)hog->header;
    result = index < (int32_t)header->count ? index : -1;
    SF_ASM("" : "=r"(result) : "0"(result));
    return result;
}

int32_t EGSHogGetBlockName(SfHog *hog, int32_t index, SfAddress *name)
{
    uint32_t offset;
    int32_t current;
    if (hog == 0 || hog->header == 0 || name == 0)
        return 1;
    if (index < 0 || index >= (int32_t)(
            (SfHogHeaderView20 *)(uintptr_t)hog->header)->count)
        return 14;
    for (current = 0, offset = 0; current < index; ++current) {
        while (((const uint8_t *)(uintptr_t)(
                hog->header +
                ((SfHogHeaderView20 *)(uintptr_t)hog->header)->names))[offset++]) {
        }
    }
    *name = hog->header +
        ((SfHogHeaderView20 *)(uintptr_t)hog->header)->names + offset;
    return 0;
}

int32_t EGSHogGetBlockInfoFromHeader(SfHogSectorHeaderView *header,
                                    const char *name, uint32_t *offset,
                                    uint32_t *size)
{
    const uint8_t *current = (const uint8_t *)header + header->prefix.names;
    uint32_t *offsets = (uint32_t *)(
        (const uint8_t *)header + header->prefix.entries);
    uint32_t index;
    for (index = 0; index < (uint32_t)header->prefix.count; ++index) {
        if (!strcmp(name, (const char *)current))
            break;
        while (*current++) {
        }
    }
    if (index >= (uint32_t)header->prefix.count)
        return 0;
    /* Outputs can alias the header or offset table. */
    *offset = header->prefix.payload + offsets[index];
    if (index == (uint32_t)header->prefix.count - 1)
        *size = header->tail_size_word - offsets[index] - 2048;
    else
        *size = offsets[index + 1] - offsets[index];
    return 1;
}

