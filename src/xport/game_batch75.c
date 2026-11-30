#include "symbol_addresses.h"
#include "game_draft.h"
#include "psx_stream.h"
#include "psx_press.h"

void sub_800C7940(sint32 value)
{
    FUNCTION_MARKER(0x800C7940u, "SCUS_942.40.DEP");
    w_u32(SF_DRAFT_GP + 0x80Cu, (uint32)value);
}

sint32 sf_PadInfoMode(sint32 port, sint32 term, sint32 offset)
{
    FUNCTION_MARKER(0x800FF5A0u, "SCUS_942.40");
    return PadInfoMode(port, term, offset);
}

sint32 sf_ClearImage(uint32 rectangle, uint8 red, uint8 green, uint8 blue)
{
    FUNCTION_MARKER(0x800E5184u, "SCUS_942.40");
    return ClearImage(SF_DRAFT_PTR(PSX_RECT, rectangle), red, green, blue);
}

sint32 sub_800F2474(uint32 event_class, uint32 specification, uint32 mode, uint32 guest_callback)
{
    FUNCTION_MARKER(0x800F2474u, "SCUS_942.40");
    return OpenEventPSX(event_class, specification, mode, guest_callback);
}

sint32 sub_800F2484(uint32 handle)
{
    FUNCTION_MARKER(0x800F2484u, "SCUS_942.40");
    return EnableEventPSX(handle);
}

sint32 sub_800FE894(uint32 handle)
{
    FUNCTION_MARKER(0x800FE894u, "SCUS_942.40");
    return TestEvent(handle);
}

uint32 sub_800E4958(uint32 slot, uint32 callback)
{
    uint32 address = 0x8010F358u + 4u * slot;
    uint32 previous;
    FUNCTION_MARKER(0x800E4958u, "SCUS_942.40");
    previous = r_u32(address);
    if (callback != previous)
        w_u32(address, callback);
    return previous;
}

uint32 sf_VSyncCallbacks(uint32 slot, uint32 callback)
{
    FUNCTION_MARKER(0x800E4248u, "SCUS_942.40");
    return sub_800E4250(r_u32(0x8010F338u), slot, callback);
}

void sf_StClearRing(void)
{
    uint32 sectors, source, i;
    FUNCTION_MARKER(0x800F0704u, "SCUS_942.40");
    sectors = r_u32(SF_ADDR_StRingSize);
    w_u32(0x8013773Cu, 0);
    w_u32(SF_ADDR_StRingIdx2, 0);
    w_u32(SF_ADDR_StRingIdx1, 0);
    w_u32(SF_ADDR_StFinalSector, 0);
    source = r_u32(SF_ADDR_StRingAddr);
    for (i = 0; i < sectors; ++i)
        w_u32(source + 32u * i, 0);
    w_u32(SF_ADDR_StCdIntrFlag, 0);
    w_u16(SF_ADDR_Stsector_offset, 0);
    w_u32(SF_ADDR_Stframe_no, 0);
    StClearRing();
}

void sf_StSetRing(uint32 source, uint32 sectors)
{
    FUNCTION_MARKER(0x800ED284u, "SCUS_942.40");
    w_u32(SF_ADDR_StRingAddr, source);
    w_u32(SF_ADDR_StRingSize, sectors);
    StSetRing(SF_DRAFT_PTR(uint32, source), sectors);
    sf_StClearRing();
}

static void sf_stream_complete_callback(void)
{
    uint32 callback = r_u32(SF_ADDR_StFunc1);
    if (callback)
        sf_draft_call(callback, 0u, NULL);
}

static void sf_stream_limit_callback(void)
{
    uint32 callback = r_u32(SF_ADDR_StFunc2);
    if (callback)
        sf_draft_call(callback, 0u, NULL);
}

void sf_StSetStream(uint32 mode, uint32 start_frame, uint32 end_frame, uint32 complete_callback, uint32 limit_callback)
{
    FUNCTION_MARKER(0x800F08D4u, "SCUS_942.40");
    w_u32(SF_ADDR_StSTART_FLAG, 1);
    w_u32(SF_ADDR_StStartFrame, start_frame);
    w_u32(SF_ADDR_StEndFrame, end_frame);
    w_u32(SF_ADDR_StEmu_Addr, 0);
    w_u32(SF_ADDR_StFunc1, complete_callback);
    w_u32(SF_ADDR_StRgb24, mode & 1u);
    w_u32(SF_ADDR_CChannel, 0);
    w_u32(SF_ADDR_StCHANNEL, 0);
    w_u16(SF_ADDR_Stsector_offset, 0);
    w_u32(SF_ADDR_Stframe_no, 0);
    w_u32(SF_ADDR_StFunc2, limit_callback);
    sf_native_cd_set_stream_owner(1u);
    StSetStream(mode, start_frame, end_frame, complete_callback ? sf_stream_complete_callback : NULL, limit_callback ? sf_stream_limit_callback : NULL);
}

void sf_native_continuation_enter(void);
void sf_native_continuation_leave(void);

static uint32 sf_mdec_callbacks[64];
static uint32 sf_mdec_callback_head;
static uint32 sf_mdec_callback_count;
static uint32 sf_mdec_dispatching;

static void sf_mdec_clear_completions(void)
{
    sf_mdec_callback_head = 0u;
    sf_mdec_callback_count = 0u;
}

void sf_native_mdec_poll(void)
{
    if (sf_mdec_dispatching)
        return;
    sf_native_continuation_enter();
    sf_mdec_dispatching = 1u;
    mdec_psyq_pump(0u);
    while (sf_mdec_callback_count)
    {
        uint32 callback = sf_mdec_callbacks[sf_mdec_callback_head];
        sf_mdec_callback_head = (sf_mdec_callback_head + 1u) % 64u;
        --sf_mdec_callback_count;
        sf_draft_call(callback, 0u, NULL);
        mdec_psyq_pump(0u);
    }
    sf_mdec_dispatching = 0u;
    sf_native_continuation_leave();
}

void sub_8013EC90(uint32 mode)
{
    FUNCTION_MARKER(0x8013EC90u, "MOVIE.OVL");
    if (mode <= 1u)
    {
        sf_mdec_clear_completions();
        DecDCTReset((sint32)mode);
    }
    else
        sf_printf(SF_DRAFT_PTR(char, 0x8013D640u), (sint32)mode);
}

static void sf_mdec_output_callback(void)
{
    uint32 callback = r_u32(0x8010F390u);
    if (callback)
    {
        uint32 tail;
        if (sf_mdec_callback_count == 64u)
        {
            fprintf(stderr, "MDEC completion queue overflow\n");
            abort();
        }
        tail = (sf_mdec_callback_head + sf_mdec_callback_count) % 64u;
        sf_mdec_callbacks[tail] = callback;
        ++sf_mdec_callback_count;
    }
}

uint32 sf_DMACallback(uint32 channel, uint32 callback)
{
    uint32 address, previous;
    FUNCTION_MARKER(0x800E41E4u, "SCUS_942.40");
    if (channel != 1u)
    {
        fprintf(stderr, "TODO DMACallback: Unbound native channel %u adapter\n", channel);
        abort();
    }
    address = 0x8010F38Cu + 4u * channel;
    previous = r_u32(address);
    if (callback == previous)
        return previous;
    w_u32(address, callback);
    /* Native MDEC callback ownership replaces hardware DICR enable bookkeeping */
    DecDCToutCallback(callback ? sf_mdec_output_callback : NULL);
    return previous;
}

sint32 sub_800E8B2C(uint16 width, uint16 height)
{
    sint32 ratio;
    uint32 i;
    FUNCTION_MARKER(0x800E8B2Cu, "SCUS_942.40");
    w_u32(SF_ADDR_HWD0, width);
    w_u32(SF_ADDR_VWD0, height);
    if (!width)
        _break(7u, 0);
    ratio = (sint32)((uint32)height << 14u) / (sint32)width;
    w_u16(0x80130114u, 0);
    w_u16(0x80130112u, 0);
    w_u16(0x8013011Au, 0);
    w_u16(0x80130116u, 0);
    w_u16(0x8013011Eu, 0);
    w_u16(0x8013011Cu, 0);
    w_u32(0x8013012Cu, 0);
    w_u32(0x80130128u, 0);
    w_u32(0x80130124u, 0);
    w_u16(SF_ADDR_GsIDMATRIX, 4096);
    w_u16(0x80130118u, 4096);
    w_u16(0x80130120u, 4096);
    for (i = 0; i < 32u; i += 4u)
        w_u32(SF_ADDR_GsIDMATRIX2 + i, r_u32(SF_ADDR_GsIDMATRIX + i));
    for (i = 0; i < 32u; i += 4u)
        w_u32(SF_ADDR_GsLIGHTWSMATRIX + i, r_u32(SF_ADDR_GsIDMATRIX + i));
    w_u16(0x8012DBA8u, 0);
    w_u16(0x8012DBA0u, 0);
    w_u16(SF_ADDR_GsLIGHTWSMATRIX, 0);
    for (i = 0; i < 32u; i += 4u)
        w_u32(SF_ADDR__LC + i, r_u32(SF_ADDR_GsLIGHTWSMATRIX + i));
    w_u16(SF_ADDR_PSDBASEX, 0);
    w_u16(0x8012B7D2u, 0);
    w_u16(SF_ADDR_PSDBASEY, 0);
    w_u16(0x8012B7D6u, 0);
    w_u16(0x8012C7B2u, 0);
    w_u16(SF_ADDR_POSITION, 0);
    w_u16(0x80130F0Au, 0);
    w_u16(0x80130EE8u, (uint16)(ratio / 3));
    w_u16(0x80130F08u, 0);
    w_u8(0x8012541Bu, 3);
    w_u8(0x8012541Fu, 2);
    w_u8(0x8012542Bu, 3);
    w_u8(0x8012542Fu, 2);
    w_u32(SF_ADDR_PSDCNT, 1);
    w_u16(0x80130F0Cu, r_u16(SF_ADDR_HWD0));
    w_u16(0x80130F0Eu, r_u16(SF_ADDR_VWD0));
    return 1;
}

sint32 sf_GsInitGraph2(uint16 width, uint16 height, uint32 flags, uint8 dither, uint16 rgb24)
{
    FUNCTION_MARKER(0x800E8AC4u, "SCUS_942.40");
    w_u16(0x8012F04Cu, 0);
    w_u8(0x8012F04Eu, dither);
    w_u8(0x8012F04Fu, 0);
    w_u8(0x8012F050u, 0);
    w_u16(0x8012F09Cu, width);
    w_u16(0x8012F09Eu, height);
    w_u8(0x8012F0A8u, (uint8)(flags & 1u));
    w_u16(SF_ADDR_PSDGPU, (uint16)(flags & 4u));
    w_u8(0x8012F0A9u, (uint8)rgb24);
    return sub_800E8B2C(width, height);
}

uint32 sf_StGetNext(uint32 *payload, uint32 *header)
{
    uint32 *native_payload, *native_header;
    uint32 status;
    FUNCTION_MARKER(0x800F0A54u, "SCUS_942.40");
    /* TODO Original end-zero rewind clearing differs from the canonical owner */
    /* Guest polling leaves interrupts live while native C owns the CPU */
    {
        extern void sf_native_video_poll(void);
        sf_native_video_poll();
    }
    status = StGetNext(&native_payload, &native_header);
    if (!status)
    {
        *payload = sf_draft_guest_address(native_payload);
        *header = sf_draft_guest_address(native_header);
    }
    return status;
}

sint32 sub_800ED558(sint32 mode, uint32 result)
{
    FUNCTION_MARKER(0x800ED558u, "SCUS_942.40");
    /* TODO Canonical CdSync supplies byte zero; original copies eight response bytes */
    return CdSync(mode, result ? SF_DRAFT_PTR(uint8, result) : NULL);
}

void sf_native_cd_set_stream_owner(uint32 enabled);

sint32 sf_CdRead2(uint32 mode)
{
    uint8 parameter = (uint8)mode;
    FUNCTION_MARKER(0x800F0654u, "SCUS_942.40");
    sf_CdControl(14u, (sint32)sf_draft_guest_address(&parameter), 0);
    if (mode & 0x100u)
    {
        w_u32(SF_ADDR_StMode, (mode & 0x20u) == 0u);
        sf_native_cd_set_stream_owner(1u);
        sf_CdDataCallback(0x800F07E4u);
        sf_CdReadyCallback(0x800F06D8u);
    }
    return sf_CdControl(27u, 0, 0);
}

uint32 sub_8013EB28(uint32 payload)
{
    uint32 *native_payload = SF_DRAFT_PTR(uint32, payload);
    FUNCTION_MARKER(0x8013EB28u, "MOVIE.OVL");
    return (uint32)DecDCTBufSize(native_payload);
}

sint32 sub_8013F180(uint32 payload, uint32 output, uint32 table)
{
    uint32 *native_payload = payload ? SF_DRAFT_PTR(uint32, payload) : NULL;
    uint32 *native_output = SF_DRAFT_PTR(uint32, output);
    uint16 *native_table = SF_DRAFT_PTR(uint16, table);
    FUNCTION_MARKER(0x8013F180u, "MOVIE.OVL");
    /* TODO Native decoder owns continuation state and chunk limit instead of guest mirrors */
    return DecDCTvlc2(native_payload, native_output, native_table);
}

uint32 sf_StFreeRing(uint32 payload)
{
    uint32 *native_payload = SF_DRAFT_PTR(uint32, payload);
    FUNCTION_MARKER(0x800F0964u, "SCUS_942.40");
    /* TODO Native ring owns header statuses and read index instead of guest mirrors */
    return StFreeRing(native_payload);
}

void sub_8013EB34(uint32 payload, sint32 mode)
{
    uint32 *native_payload = SF_DRAFT_PTR(uint32, payload);
    FUNCTION_MARKER(0x8013EB34u, "MOVIE.OVL");
    DecDCTin(native_payload, mode);
}

void sub_8013EBB0(uint32 output, sint32 words)
{
    uint32 *native_output = SF_DRAFT_PTR(uint32, output);
    FUNCTION_MARKER(0x8013EBB0u, "MOVIE.OVL");
    DecDCTout(native_output, words);
}
