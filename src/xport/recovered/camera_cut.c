#include "game_draft.h"

void sf_GameCameraRequestCut(void)
{
    FUNCTION_MARKER(0x800201DCu, "SCUS_942.40");
    *SF_DRAFT_PTR(uint8,SF_RECOVERED_CAMERA_CONTROL_ADDR+0x86u)=1;
}

void sf_GameCameraRequestCutToBehind(void)
{
    FUNCTION_MARKER(0x800201F0u, "SCUS_942.40");
    *SF_DRAFT_PTR(uint8,SF_RECOVERED_CAMERA_CONTROL_ADDR+0x86u)=1;
    *SF_DRAFT_PTR(sint32,SF_RECOVERED_CAMERA_CONTROL_ADDR+0x60u)=5;
}

void sf_GameCameraRequestGetBehind(void)
{
    FUNCTION_MARKER(0x80020210u, "SCUS_942.40");
    *SF_DRAFT_PTR(sint32,SF_RECOVERED_CAMERA_CONTROL_ADDR+0x60u)=5;
}
