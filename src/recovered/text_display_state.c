#include "sf/recovered.h"

uint32_t SetNextTickAllowMsgLongText(uint32_t tick_word)
{
    uint32_t old=sf_msg_next_tick_word;
    if(old<tick_word)sf_msg_next_tick_word=tick_word;
    return old<tick_word;
}

uint32_t EGSDisplayRegisterFaceCollisionAnim(uint32_t animation_word)
{
    sf_face_collision_enable_word=1;
    sf_face_collision_animation_a[0]=animation_word;
    sf_face_collision_animation_b[0]=animation_word;
    return 1;
}
