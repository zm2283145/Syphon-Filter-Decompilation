#ifndef SF_HOST_HOG_SDK_DEPENDENCIES_H
#define SF_HOST_HOG_SDK_DEPENDENCIES_H
#include <stdint.h>
#if defined(_WIN32)
#define SF_HOG_SDK_HOST_API __declspec(dllexport)
#else
#define SF_HOG_SDK_HOST_API
#endif
/* Original SDK semantics are unverified. This host-only callback receives raw
 * guest argument words; pointer words resolve through sf_draft_guest_ptr.
 * Kinds: 1 malloc, 2 free, 4 read, 5 close, 6 open, 7 debug assert.
 * Kind 3 is intentionally absent: EGSFileGetBufferSize has a real owner.
 * The callback owns every result and any explicit pointed-memory mutation. */
typedef uint32_t (*SfHogSdkDependencyHook)(uint32_t,uint32_t,uint32_t,uint32_t,uint32_t);
SF_HOG_SDK_HOST_API void sf_test_hog_sdk_set_hook(SfHogSdkDependencyHook hook);
SF_HOG_SDK_HOST_API uint32_t sf_test_hog_sdk_calls(void);
SF_HOG_SDK_HOST_API uint32_t sf_test_hog_sdk_errors(void);
/* These signatures exactly mirror src/xport/game_draft_signatures.h. */
SF_HOG_SDK_HOST_API uint32_t sf_EGSMemMalloc(int32_t bytes);
SF_HOG_SDK_HOST_API void sf_EGSMemFree(int32_t address_word);
SF_HOG_SDK_HOST_API int32_t sf_EGSFileOpen(int32_t name,uint32_t output);
SF_HOG_SDK_HOST_API int32_t sf_EGSFileRead(int32_t file,int32_t buffer_word,uint32_t bytes,uint32_t output);
SF_HOG_SDK_HOST_API int32_t sf_EGSFileClose(int32_t file_pointer);
SF_HOG_SDK_HOST_API void sf_EGSDebugAssert(int8_t first,uint32_t zero,uint32_t filename,int32_t line);
#endif
