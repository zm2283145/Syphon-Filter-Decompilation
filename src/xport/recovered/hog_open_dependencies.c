/* Production guest-only ABI aliases; file/heap/debug internals remain unverified. */
#include "game_draft.h"
uint32 sf_EGSMemMalloc(sint32 bytes);
void sf_EGSMemFree(sint32 address_word);
sint32 sf_EGSFileGetBufferSize(sint32 file,uint32 output);
sint32 sf_EGSFileRead(sint32 file,sint32 buffer_word,uint32 bytes,uint32 output);
sint32 sf_EGSFileClose(sint32 file_pointer);
sint32 sf_EGSFileOpen(sint32 name,uint32 output);
void sf_EGSDebugAssert(sint8 first,uint32 zero,uint32 filename,sint32 line);
uint32 sf_hog_open_malloc_guest(uint32 bytes){return sf_EGSMemMalloc((sint32)bytes);}
void sf_hog_open_free_guest(uint32 address_word){sf_EGSMemFree((sint32)address_word);}
uint32 sf_hog_open_file_size_guest(uint32 file,uint32 output){return (uint32)sf_EGSFileGetBufferSize((sint32)file,output);}
uint32 sf_hog_open_file_read_guest(uint32 file,uint32 buffer_word,uint32 bytes,uint32 output){return (uint32)sf_EGSFileRead((sint32)file,(sint32)buffer_word,bytes,output);}
uint32 sf_hog_open_file_close_guest(uint32 file_pointer){return (uint32)sf_EGSFileClose((sint32)file_pointer);}
uint32 sf_hog_open_file_open_guest(uint32 name,uint32 output){return (uint32)sf_EGSFileOpen((sint32)name,output);}
void sf_hog_open_assert_guest(uint32 first,uint32 zero,uint32 filename,uint32 line){sf_EGSDebugAssert((sint8)first,zero,filename,(sint32)line);}
