#include "game_draft.h"

sint32 sf_SYSGameInit(void)
{
    (*SF_DRAFT_PTR(int16_t, 0x80115CB2u)) = 0;
    return 0;
}

sint32 sf_SYSCameraInit(void)
{
    (*SF_DRAFT_PTR(int16_t, 0x80115D7Eu)) = 0;
    return 0;
}

sint32 sf_LevelSetEOLCallback(uint32 callback_)
{
    uint32 previous = *SF_DRAFT_PTR(uint32, 0x80115CBCu);
    *SF_DRAFT_PTR(uint32, 0x80115CBCu) = callback_;
    return (sint32)previous;
}

sint32 sf_LevelSetObjectiveInstructionsCallback(uint32 callback_)
{
    uint32 previous = *SF_DRAFT_PTR(uint32, 0x80115CC0u);
    *SF_DRAFT_PTR(uint32, 0x80115CC0u) = callback_;
    return (sint32)previous;
}

sint32 sf_ObjectSetMovieDoneCallback(uint32 callback_)
{
    uint32 previous = *SF_DRAFT_PTR(uint32, 0x80115E68u);
    *SF_DRAFT_PTR(uint32, 0x80115E68u) = callback_;
    return (sint32)previous;
}

sint32 sf_ObjectSetQuipObjectCallback(uint32 callback_)
{
    uint32 previous = *SF_DRAFT_PTR(uint32, 0x80115E54u);
    *SF_DRAFT_PTR(uint32, 0x80115E54u) = callback_;
    return (sint32)previous;
}

sint32 sf_ObjectSetSpecialObjectCallback(uint32 callback_)
{
    uint32 previous = *SF_DRAFT_PTR(uint32, 0x80115E58u);
    *SF_DRAFT_PTR(uint32, 0x80115E58u) = callback_;
    return (sint32)previous;
}

sint32 sf_ObjectSetSpecialAmbientCallback(uint32 callback_)
{
    uint32 previous = *SF_DRAFT_PTR(uint32, 0x80115E5Cu);
    *SF_DRAFT_PTR(uint32, 0x80115E5Cu) = callback_;
    return (sint32)previous;
}

sint32 sf_SYSMovementInit(void)
{
    (*SF_DRAFT_PTR(int32_t, 0x80115FD4u)) = 0;
    return 0;
}

sint32 sf_NPCDebugGetNoDamageFlag(void)
{
    return (sint32)((*SF_DRAFT_PTR(int32_t, 0x80115FECu)) == 0);
}

sint32 sf_iSndExciteShootCB(void)
{
    (*SF_DRAFT_PTR(uint8_t, 0x801167FCu)) = 0;
    return 0;
}

sint32 sf_SfListPrependUnique(uint32 node_view_, uint32 head_view_)
{
    uint32 cursor = *SF_DRAFT_PTR(uint32, head_view_);
    while (cursor != 0u) {
        if (cursor == node_view_)
            break;
        cursor = *SF_DRAFT_PTR(uint32, cursor + 16u);
    }
    if (cursor == node_view_)
        return 0;
    *SF_DRAFT_PTR(uint32, node_view_ + 16u) = *SF_DRAFT_PTR(uint32, head_view_);
    *SF_DRAFT_PTR(uint32, head_view_) = node_view_;
    return 1;
}

sint32 sf_SfSelectLinkedEntry(uint32 actor_view_, uint32 mode_)
{
    uint32 state, cursor;
    sint32 mode = (sint32)mode_;
    if (actor_view_ == 0u)
        return 0;
    state = *SF_DRAFT_PTR(uint32, actor_view_ + 12u);
    if (state == 0u)
        return 0;
    state = *SF_DRAFT_PTR(uint32, state + 416u);
    if (state == 0u)
        return 0;
    if (mode < 0) {
        sint32 best = 0x7fffffff;
        cursor = *SF_DRAFT_PTR(uint32, state + 56u);
        while (cursor != 0u) {
            sint32 score = (sint32)(*SF_DRAFT_PTR(uint32, cursor + 64u) - *SF_DRAFT_PTR(uint32, cursor + 20u));
            if (score < best) {
                best = score;
                *SF_DRAFT_PTR(uint32, state + 40u) = cursor;
            }
            cursor = *SF_DRAFT_PTR(uint32, cursor + 372u);
        }
    } else if (mode == 0) {
        *SF_DRAFT_PTR(uint32, state + 40u) = 0u;
    } else {
        sint32 ordinal = 1;
        cursor = *SF_DRAFT_PTR(uint32, state + 56u);
        while (ordinal != mode && cursor != 0u) {
            ++ordinal;
            cursor = *SF_DRAFT_PTR(uint32, cursor + 372u);
        }
        *SF_DRAFT_PTR(uint32, state + 40u) = cursor;
    }
    return 0;
}

sint32 sf_MovementGobjUpdateVelocity(sint32 a1, sint8 a2, uint8 a3)
{
    uint32 state = *SF_DRAFT_PTR(uint32, (uint32)a1 + 12u);
    uint32 reset[4], value[4], delta[4];
    uint32 i, k, flags[2];
    flags[0] = (uint8)a2; flags[1] = a3;
    if ((flags[0] | flags[1]) == 0u)
        return 1;
    for (k = 0; k < 4u; ++k) reset[k] = *SF_DRAFT_PTR(uint32, 0x80011F30u + 4u * k);
    for (i = 0; i < 2u; ++i) {
        uint32 channel = state + 128u * i;
        if (flags[i] == 0u)
            continue;
        for (k = 0; k < 4u; ++k) {
            value[k] = *SF_DRAFT_PTR(uint32, channel + 0x60u + 4u * k);
            delta[k] = *SF_DRAFT_PTR(uint32, channel + 0x70u + 4u * k);
        }
        if (delta[0] != 0u || delta[1] != 0u || delta[2] != 0u) {
            for (k = 0; k < 3u; ++k) value[k] += delta[k];
            for (k = 0; k < 4u; ++k) *SF_DRAFT_PTR(uint32, channel + 0x60u + 4u * k) = value[k];
        }
        for (k = 0; k < 4u; ++k) {
            *SF_DRAFT_PTR(uint32, channel + 0x20u + 4u * k) = value[k];
            *SF_DRAFT_PTR(uint32, channel + 0x30u + 4u * k) = delta[k];
            *SF_DRAFT_PTR(uint32, channel + 0x70u + 4u * k) = reset[k];
        }
    }
    return 1;
}

sint32 sf_GameCameraSetAction(uint32 action_)
{
    int32_t action = (int32_t)action_;
    (*SF_DRAFT_PTR(int32_t, 0x801191F4u)) = action;
    return 0;
}

sint32 sf_InterfaceSetAddLevelSpecificNPCCallback(uint32 callback_)
{
    uint32 previous = *SF_DRAFT_PTR(uint32, 0x80115F54u);
    *SF_DRAFT_PTR(uint32, 0x80115F54u) = callback_;
    return (sint32)previous;
}

sint32 sf_WeaponSetWeaponFiredCallback(uint32 callback_)
{
    uint32 previous = *SF_DRAFT_PTR(uint32, 0x80115F90u);
    *SF_DRAFT_PTR(uint32, 0x80115F90u) = callback_;
    return (sint32)previous;
}

sint32 sf_WeaponSetTaserHitNpcCallback(uint32 callback_)
{
    uint32 previous = *SF_DRAFT_PTR(uint32, 0x80115F94u);
    *SF_DRAFT_PTR(uint32, 0x80115F94u) = callback_;
    return (sint32)previous;
}

sint32 sf_DamageSetDamagedCallback(uint32 callback_)
{
    uint32 previous = *SF_DRAFT_PTR(uint32, 0x8011600Cu);
    *SF_DRAFT_PTR(uint32, 0x8011600Cu) = callback_;
    return (sint32)previous;
}

sint32 sf_SfObjectSetCallback8002D56C(uint32 callback_)
{
    uint32 previous = *SF_DRAFT_PTR(uint32, 0x80115E60u);
    *SF_DRAFT_PTR(uint32, 0x80115E60u) = callback_;
    return (sint32)previous;
}

sint32 sf_SfObjectSetCallback8002D57C(uint32 callback_)
{
    uint32 previous = *SF_DRAFT_PTR(uint32, 0x80115E64u);
    *SF_DRAFT_PTR(uint32, 0x80115E64u) = callback_;
    return (sint32)previous;
}

sint32 sf_JoystickSetFlightControls(uint32 value_)
{
    int32_t value = (int32_t)value_;
    (*SF_DRAFT_PTR(uint8_t, 0x8010BCBCu)) = (uint8_t)value;
    return 0;
}

sint32 sf_CollisionClearFakeFaces(void)
{
    (*SF_DRAFT_PTR(int32_t, 0x8012CD38u)) = 0;
    return 0;
}

sint32 sf_JoystickDeactivate(void)
{
    (*SF_DRAFT_PTR(uint8_t, 0x8010BB4Cu)) = 1;
    return 0;
}

sint32 sf_ParticleInitAngle(uint32 x_, uint32 y_, uint32 z_)
{
    int32_t x = (int32_t)x_;
    int32_t y = (int32_t)y_;
    int32_t z = (int32_t)z_;
    (*SF_DRAFT_PTR(int32_t, 0x80116718u)) = x;
    (*SF_DRAFT_PTR(int32_t, 0x8011671Cu)) = y;
    (*SF_DRAFT_PTR(int32_t, 0x80116720u)) = z;
    return 0;
}

sint32 sf_SysSoundGetMasterVolume(uint32 index_)
{
    return (sint32)*SF_DRAFT_PTR(int8_t, 0x80116020u + index_);
}

sint32 sf_WeaponGetDeathAction(uint32 weapon_)
{
    return (sint32)*SF_DRAFT_PTR(int16_t, 0x8010C384u + 32u * weapon_ + 18u);
}

sint32 sf_CollisionDetectorRemoveFromList(uint32 node_view_, uint32 head_view_)
{
    uint32 current = *SF_DRAFT_PTR(uint32, head_view_);
    if (current == node_view_) {
        *SF_DRAFT_PTR(uint32, head_view_) = *SF_DRAFT_PTR(uint32, node_view_ + 0x174u);
    } else {
        while (current != 0u) {
            if (*SF_DRAFT_PTR(uint32, current + 0x174u) == node_view_)
                break;
            current = *SF_DRAFT_PTR(uint32, current + 0x174u);
        }
        if (current == 0u)
            return 0;
        *SF_DRAFT_PTR(uint32, current + 0x174u) = *SF_DRAFT_PTR(uint32, node_view_ + 0x174u);
    }
    *SF_DRAFT_PTR(uint32, node_view_ + 0x174u) = 0u;
    return 1;
}

sint32 sf_LevelRemoveContactMeiXingMsgForRadio(void)
{
    uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
    uint32 args[3];
    args[0] = 0u;
    (void)sf_draft_call(0x8008BCACu, 1u, args);
    if (*SF_DRAFT_PTR(uint8, 0x80116A91u)) {
        *SF_DRAFT_PTR(uint8, 0x80116A91u) = 0u;
        args[0] = 0x80017E18u;
        args[1] = 40u;
        args[2] = 0u;
        (void)sf_draft_call(0x80016834u, 3u, args);
    }
    return 0;
}

sint32 sf_TextRemoveWindow(uint32 index_)
{
    uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
    uint32 slot = index_ & 255u, args[1];
    if (slot >= 7u)
        return 0;
    args[0] = 0x80120EF8u + 20u * slot;
    return (sint32)(sf_draft_call(0x80084B58u, 1u, args) & 255u);
}

sint32 sf_MovementGobjTranslationInfoReset(uint32 gobj_view_, uint32 passthrough_)
{
    uint32 movement;
    if (gobj_view_ == 0u || (movement = *SF_DRAFT_PTR(uint32, gobj_view_ + 12u)) == 0u)
        return 0;
    (void)sf_MovementBasicInfoReset(movement, passthrough_);
    return 1;
}

sint32 sf_MovementGobjRotationInfoReset(uint32 gobj_view_, uint32 passthrough_)
{
    uint32 movement;
    if (gobj_view_ == 0u || (movement = *SF_DRAFT_PTR(uint32, gobj_view_ + 12u)) == 0u)
        return 0;
    (void)sf_MovementBasicInfoReset(movement + 128u, passthrough_);
    return 1;
}

sint32 sf_MovementGobjTranslationInfoUpdateCurrent(uint32 gobj_view_)
{
    uint32 movement;
    if (gobj_view_ == 0u || (movement = *SF_DRAFT_PTR(uint32, gobj_view_ + 12u)) == 0u)
        return 0;
    (void)sf_MovementBasicInfoUpdateCurrent(movement);
    return 1;
}

sint32 sf_MovementGobjRotationInfoUpdateCurrent(uint32 gobj_view_)
{
    uint32 movement;
    if (gobj_view_ == 0u || (movement = *SF_DRAFT_PTR(uint32, gobj_view_ + 12u)) == 0u)
        return 0;
    (void)sf_MovementBasicInfoUpdateCurrent(movement + 128u);
    return 1;
}

sint32 sf_MovementGobjTranslationInfoUpdate(uint32 gobj_view_, uint32 position_)
{
    uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
    uint32 movement, args[2];
    if (gobj_view_ == 0u || (movement = *SF_DRAFT_PTR(uint32, gobj_view_ + 12u)) == 0u)
        return 0;
    args[0] = movement + 0u;
    args[1] = position_;
    (void)sf_draft_call(0x80048354u, 2u, args);
    return 1;
}

sint32 sf_MovementGobjRotationInfoUpdate(uint32 gobj_view_, uint32 position_)
{
    uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
    uint32 movement, args[2];
    if (gobj_view_ == 0u || (movement = *SF_DRAFT_PTR(uint32, gobj_view_ + 12u)) == 0u)
        return 0;
    args[0] = movement + 128u;
    args[1] = position_;
    (void)sf_draft_call(0x80048354u, 2u, args);
    return 1;
}

sint32 sf_SysSoundSetMasterVolume(uint32 index_, uint32 volume_)
{
    *SF_DRAFT_PTR(int8_t, 0x80116020u + index_) = (int8_t)volume_;
    uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
    uint32 args[2];
    args[0] = index_;
    args[1] = (uint32)(sint32)(int16_t)volume_;
    (void)sf_draft_call(0x800C3814u, 2u, args);
    return 0;
}

sint32 sf_CollisionInit(void)
{
    uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
    (void)sf_draft_call(0x80087B10u, 0u, 0);
    return 1;
}

sint32 sf_ParticleHitWallChopper(uint32 first_, uint32 second_)
{
    uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
    uint32 args[3];
    args[0] = first_;
    args[1] = second_;
    args[2] = 0u;
    (void)sf_draft_call(0x80050ED8u, 3u, args);
    return 0;
}

sint32 sf_CobjHandleHotBoxXZ(uint32 cobj_, uint32 unused_, uint32 out_)
{
    uint32 box = *SF_DRAFT_PTR(uint32, *SF_DRAFT_PTR(uint32, *SF_DRAFT_PTR(uint32, cobj_) + 16u) + 32u);
    (void)unused_;
    if (box == 0xffffffffu)
        *SF_DRAFT_PTR(uint8, out_) = 0u;
    else
        *SF_DRAFT_PTR(uint8, out_) = *SF_DRAFT_PTR(uint8, 0x8012C7D8u + (uint32)(sint32)*SF_DRAFT_PTR(int16_t, box + 2u)) != 0u;
    return 1;
}

sint32 sf_NPCGetCamera(uint32 id_)
{
    uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
    uint32 args[2];
    sint32 match;
    args[0] = (uint32)(sint32)(int16_t)id_;
    args[1] = 119u;
    match = (sint32)sf_draft_call(0x8002A528u, 2u, args);
    return (sint32)id_ == match ? -1 : match;
}

sint32 sf_InterfaceCountdownPause(uint32 paused_)
{
    sint32 paused = (sint32)paused_;
    uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
    uint32 args[8] = {15u, 4u, 0xfffeu, 0xfffeu, 0u, 0u, 0u, 0u};
    sint32 flag = paused == 0;
    *SF_DRAFT_PTR(sint32, 0x80115F28u) = flag;
    if (flag && *SF_DRAFT_PTR(uint16, 0x80115F22u) != 0xffffu)
        (void)sf_draft_call(0x80015364u, 8u, args);
    return 0;
}

sint32 sf_iLevelAddingObjectiveMsgDelayed(void)
{
    uint32 args[2];
    uint32 result;
    args[0] = *SF_DRAFT_PTR(uint32, 0x801162E8u);
    args[1] = 0;
    result = (uint16_t)sf_draft_call(0x80085D04u, 2, args);
    if ((uint16_t)result != 0xffffu) {
        args[0] = (uint16_t)result;
        args[1] = 1;
        result = sf_draft_call(0x800861ACu, 2, args);
    }
    *SF_DRAFT_PTR(uint8, 0x80116A91u) = 0;
    return (sint32)result;
}

sint32 sf_SfLevelContactDelayedCallback(void)
{
    if (*SF_DRAFT_PTR(uint8, 0x80116944u)) {
        uint32 args[3] = {0x80017E18u, 1u, 0u};
        return (sint32)sf_draft_call(0x80016834u, 3, args);
    }
    return sf_iLevelAddingObjectiveMsgDelayed();
}

sint32 sf_iJoystickFadeCB(void)
{
    uint32 mode = 5;
    (void)sf_draft_call(0x80016094u, 0, NULL);
    return (sint32)sf_draft_call(0x80016184u, 1, &mode);
}

sint32 sf_SysSoundClearQueuedInterrupt(void)
{
    uint32 args[3] = {0x8006C5F0u, 0u, 0u};
    return (sint32)sf_draft_call(0x800C8A9Cu, 3, args);
}

sint32 sf_iSysCloseWindows(void)
{
    uint8 *window = SF_DRAFT_PTR(uint8, 0x80115C89u);
    if (*window != 255u) {
        (void)sf_TextRemoveWindow(*window);
        *window = 255u;
    }
    return 255;
}

sint32 sf_iSndQueueXACB(void)
{
    *SF_DRAFT_PTR(uint32, 0x80128DACu) = 0xffffffffu;
    *SF_DRAFT_PTR(uint16, 0x80128DB4u) = 0xffffu;
    *SF_DRAFT_PTR(uint16, 0x80128DB0u) = 0xffffu;
    *SF_DRAFT_PTR(uint16, 0x80128DB2u) = 0xffffu;
    return -1;
}
