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