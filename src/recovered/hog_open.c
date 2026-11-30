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
