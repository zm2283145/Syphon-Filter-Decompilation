/* Host-only typed native forwarding; no production guest ownership/backing. */
#include "game_draft.h"
#include "sf/recovered.h"
uint32_t sf_hog_open_malloc(uint32_t bytes){return sf_hog_open_malloc_guest(bytes);}
void sf_hog_open_free(uint32_t word){sf_hog_open_free_guest(word);}
uint32_t sf_hog_open_file_size(uint32_t file,uint32_t *output)
{
#ifdef SF_HOG_OPEN_REAL_SIZE
    const SfFile *view=file==0?NULL:(const SfFile *)sf_hog_pointer(file);
    return (uint32_t)EGSFileGetBufferSize(view,output);
#else
    return sf_hog_open_file_size_guest(file,sf_draft_guest_address(output));
#endif
}
uint32_t sf_hog_open_file_read(uint32_t file,uint32_t buffer_word,uint32_t bytes,uint32_t *output){return sf_hog_open_file_read_guest(file,buffer_word,bytes,sf_draft_guest_address(output));}
uint32_t sf_hog_open_file_close(uint32_t *file){return sf_hog_open_file_close_guest(sf_draft_guest_address(file));}
uint32_t sf_hog_open_file_open(const char *name,uint32_t *output){return sf_hog_open_file_open_guest(sf_draft_guest_address(name),sf_draft_guest_address(output));}
void sf_hog_open_assert(uint32_t first,uint32_t zero,const char *filename,uint32_t line){sf_hog_open_assert_guest(first,zero,sf_draft_guest_address(filename),line);}
