#include "sf/recovered.h"

void GameCameraRequestCut(void)
{
    sf_game_camera_control.requested_cut_86 = 1;
}

void GameCameraRequestCutToBehind(void)
{
    sf_game_camera_control.requested_cut_86 = 1;
    sf_game_camera_control.action_60 = 5;
}

void GameCameraRequestGetBehind(void)
{
    sf_game_camera_control.action_60 = 5;
}
