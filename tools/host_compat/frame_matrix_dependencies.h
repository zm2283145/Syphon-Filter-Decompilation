#ifndef SF_HOST_FRAME_MATRIX_DEPENDENCIES_H
#define SF_HOST_FRAME_MATRIX_DEPENDENCIES_H
#include <stdint.h>
#include <stddef.h>
#if defined(_WIN32)
#define SF_MATRIX_HOST_API __declspec(dllexport)
#else
#define SF_MATRIX_HOST_API
#endif
/* Kind1: input/output native pointers. Kind2: left/right/output pointers.
 * The provider supplies all mathematics and writes; no default result exists.
 * An indeterminate local matrix pad is outside portable provider observation. */
typedef uint32_t (*SfFrameMatrixDependencyHook)(uint32_t,uintptr_t,uintptr_t,uintptr_t);
SF_MATRIX_HOST_API void sf_test_frame_matrix_set_hook(SfFrameMatrixDependencyHook hook);
SF_MATRIX_HOST_API uint32_t sf_test_frame_matrix_calls(void);
SF_MATRIX_HOST_API uint32_t sf_test_frame_matrix_errors(void);
SF_MATRIX_HOST_API int32_t sf_CompMatrixLV(uint32_t left,uint32_t right,uint32_t output);
#endif
