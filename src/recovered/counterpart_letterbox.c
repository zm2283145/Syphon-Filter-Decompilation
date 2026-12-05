/* Kept apart from counterpart_matches.c: its block-scope camera-record view
   would conflict with iEGSDisplayFromLetterbox's in one translation unit. */
#include "sf/recovered.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original halfword writes */
#endif

/* 0x800CD90C */
void iEGSDisplayToLetterbox(void (*callback)(void))
{
    typedef struct SfLetterboxCamera {
        uint8_t unknown_00[12];
        int16_t *rect;
        uint8_t unknown_10[228];
    } SfLetterboxCamera;
    extern SfLetterboxCamera SfData_8012D698[];
    uint8_t pending;
    int32_t i;
    int16_t *rect;

    pending = 0;
    for (i = 0; i < 3; i++) {
        rect = SfData_8012D698[i].rect;
        if (callback == 0) {
            while (rect[3] > 160) {
                rect[3] -= 4;
                rect[1] += 2;
            }
        } else if (rect[3] > 160) {
            pending = 1;
            rect[3] -= 4;
            rect[1] += 2;
        }
    }
    if (callback != 0) {
        if (pending) {
            EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)iEGSDisplayToLetterbox, 2, (uint32_t)(uintptr_t)callback);
        } else {
            callback();
        }
    }
}
