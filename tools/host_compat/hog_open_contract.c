/* Private scoped contract provider; never replaces canonical SDK services. */
#include "game_draft.h"
#include "sf/recovered.h"
static SfHogOpenHook active_hook;
static uint32 errors;
void sf_test_hog_open_hook(SfHogOpenHook hook){active_hook=hook;errors=0;}
uint32 sf_test_hog_open_errors(void){return errors;}
static uint32 invoke(uint32 kind,uint32 a,uint32 b,uint32 c,uint32 d)
{
    if (active_hook==NULL){++errors;return 0;}
    return active_hook(kind,a,b,c,d);
}
uint32 sf_hog_open_malloc_guest(uint32 bytes){return invoke(1,bytes,0,0,0);}
void sf_hog_open_free_guest(uint32 address_word){(void)invoke(2,address_word,0,0,0);}
uint32 sf_hog_open_file_size_guest(uint32 file,uint32 output)
{
#ifdef SF_HOG_OPEN_REAL_SIZE
    return (uint32)sf_EGSFileGetBufferSize((sint32)file,output);
#else
    return invoke(3,file,output,0,0);
#endif
}
uint32 sf_hog_open_file_read_guest(uint32 file,uint32 buffer_word,uint32 bytes,uint32 output){return invoke(4,file,buffer_word,bytes,output);}
uint32 sf_hog_open_file_close_guest(uint32 file_pointer){return invoke(5,file_pointer,0,0,0);}
uint32 sf_hog_open_file_open_guest(uint32 name,uint32 output){return invoke(6,name,output,0,0);}
void sf_hog_open_assert_guest(uint32 first,uint32 zero,uint32 filename,uint32 line){(void)invoke(7,first,zero,filename,line);}
