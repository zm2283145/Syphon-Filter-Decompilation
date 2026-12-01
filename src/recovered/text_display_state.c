#include "sf/recovered.h"

uint32_t SetNextTickAllowMsgLongText(uint32_t tick_word)
{
    uint32_t old=gNextTickAllowMsgLongText;
    if(old<tick_word)gNextTickAllowMsgLongText=tick_word;
    return old<tick_word;
}

uint32_t EGSDisplayRegisterFaceCollisionAnim(uint32_t animation_word)
{
    gPointSourceCount=1;
    sf_face_collision_animation_a[0]=animation_word;
    sf_face_collision_animation_b[0]=animation_word;
    return 1;
}

void EGSDisplayRegisterSnifferAnim(uint32_t animation_word)
{
    gSnifferAnim=animation_word;
}
