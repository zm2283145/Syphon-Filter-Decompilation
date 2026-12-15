/* SF1 unit: sdk_scalar_getters part 1 of 2 */
#include "sf/recovered.h"
uint32_t CheckCallback(void){return SF_SDK_CALLBACK_HALF;}


/* SF1 unit: audio_video_scalars part 2 of 2 */
uint32_t GetVideoMode(void)
{
    return sf_video_mode_word[0];
}

/* SF1 unit: video_mode part 1 of 2 */
#include "sf/recovered.h"

uint32_t SetVideoMode(uint32_t value)
{
    uint32_t previous=sf_video_mode_word[0];
    sf_video_mode_word[0]=value;
    return previous;
}


