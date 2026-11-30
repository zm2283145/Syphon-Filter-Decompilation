#include "sf/recovered.h"
/* Authored host-test state, never original identity bytes/assets. */
static uint8_t sf_sdk_high_window_buffer[0x20020];
SF_API uintptr_t sf_test_sdk_window_buffer_address(void){return (uintptr_t)sf_sdk_high_window_buffer;}
