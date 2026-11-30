#include "sf/recovered.h"

void SetMIDIVolPan(uint32_t volume_word,uint32_t pan_word)
{
    sf_midi_volume_pan_view.volume_word=(uint16_t)volume_word;
    sf_midi_volume_pan_view.pan_word=(uint16_t)pan_word;
}

uint32_t GetVideoMode(void)
{
    return sf_video_mode_word[0];
}
