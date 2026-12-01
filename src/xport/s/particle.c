/* Recovered source layout; see config/source_migration.json for evidence. */
#include "symbol_addresses.h"
#include "game_draft.h"

#include "game_draft.h"
#include "psx_stream.h"
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);

#include "game_draft.h"
/* TODO Resolve exact missing SDK declarations and adapters */

extern uint32 sf_CdControlF();
extern uint32 sub_800FDB74();

/* TODO Integrate guest pointer and missing SDK adapters before use */

// FUNCTION_MARKER 0x8006C12Cu 0x8006c12c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */

#include "game_draft.h"
/* TODO Resolve exact missing SDK declarations and adapters */
extern uint32 sub_80024190();

extern uint32 sf_KeyDroppedByNPC();

/* TODO Integrate guest pointer and missing SDK adapters before use */

// FUNCTION_MARKER 0x800258B4u 0x800258b4
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */

#include "game_draft.h"
__declspec(noreturn) void sf_draft_unbound_stack_field(uint32 function, uint32 offset);
#include "game_draft.h"
/* TODO Resolve exact missing SDK declarations and adapters */

extern uint32 sf_EGSGeometry_GetBoxPoints();
extern uint32 sf_VSyncCallback();

extern uint32 sf_GsInitCoordinate2(uint32 parent, uint32 output);

extern uint32 sf_CdControlF();
extern uint32 sub_800F2C24();
extern uint32 sf_SsSepPause();
extern uint32 sf_SsSepReplay();

/* TODO Integrate guest pointer and missing SDK adapters before use */

// FUNCTION_MARKER 0x8008B164u 0x8008b164
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */

#include "game_draft.h"
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);

void sf_draft_missing_gte_800D1910_1(sint32 input1, sint32 input2, sint32 input3);
/* TODO Resolve external dependency signatures */
uint32 sf_ResetCallback(void);
uint32 sf_CdControlF();
sint32 sf_SpuClearReverbWorkArea(sint32 mode);
uint32 sf__SsInit();
uint32 sub_800F6AC4(sint16 sequence, sint16 separation);
sint32 sf_SsUtSetReverbDepth(sint16 left, sint16 right);
sint32 sf_SpuSetReverb(sint32 enabled);
uint32 sf__padSioRW();

#include "game_draft.h"
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
/* TODO Resolve exact missing SDK declarations and adapters */
extern uint32 sub_800329A4();

#include "game_draft.h"
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
/* TODO Resolve exact missing SDK declarations and adapters */
extern uint32 sub_80086540(uint16 item, uint32 delay);

extern uint32 sf_memcpy();
extern uint32 sf_CdControlF();
extern sint32 sf_SpuClearReverbWorkArea(sint32 mode);
extern sint32 sf_SsUtSetReverbDepth(sint16 left, sint16 right);
extern sint32 sf_SsUtSetReverbType(sint16 mode);

/* TODO Integrate guest pointer and missing SDK adapters before use */

// FUNCTION_MARKER 0x800C5F18u 0x800c5f18
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */

#include "game_draft.h"
void sf_gte_write_data(uint32 index, uint32 value);
uint32 sf_gte_read_data(uint32 index);
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);

void sf_draft_missing_gte_800D1898_1(sint32 *output1);
void sf_draft_missing_gte_800D1898_2(sint32 *output1);
void sf_draft_missing_gte_800D3CB4_1(sint32 input1, sint32 *output2);
/* TODO Resolve external dependency signatures */
void sub_80016DA0(uint32 entity);

uint32 sf_InterfaceCountdownAbort();
uint32 sub_8004027C();
uint32 sf_ChangeClearRCnt();
sint32 sf_rsin(sint32 angle);
uint32 sub_800EA904(sint32 value);
uint32 sub_800EAC44();
uint32 sf_SysEnqIntRP();
uint32 sf_SysDeqIntRP();

/* ParticleNPCFireFade: relocation_edge_corroborated_candidate; file: name_prefix_inference.
 * Moved from game_batch148.c; upstream implementation remains unverified. */
uint32 sf_ParticleNPCFireFade(sint16 identity)
{
    uint32 object, flags, result, player, first_random, second_random, value;
    sint32 lookup;
    FUNCTION_MARKER(0x800504CCu, "SCUS_942.40");
    lookup = (sint16)((uint16)identity | 0x4000u);
    object = sf_ParticleFindGroup(lookup);
    if (!object)
        return 0u;
    flags = r_u32(object);
    if ((sint32)flags < 0)
    {
        result = 0xFF00u;
        if ((flags & 0xFF00u) != result)
            return result;
    }
    player = r_u32(SF_ADDR_gPlayerOffset);
    result = 0x80000000u;
    if (((uint32)(sint32)identity & 0xFFFu) == player)
    {
        result |= 31u;
        w_u32(object, result);
        return result;
    }
    first_random = (uint32)sf_rand();
    second_random = (uint32)sf_rand();
    value = (((first_random & 31u) + 10u) << 8) | ((second_random & 31u) + 10u);
    w_u32(object, value | 0x80000000u);
    return result;
}

/* ParticleFireHide: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch148.c; upstream implementation remains unverified. */
sint32 sf_ParticleFireHide(sint16 identity)
{
    uint32 record, node;
    sint32 index, next;
    FUNCTION_MARKER(0x80050078u, "SCUS_942.40");
    record = sf_ParticleFindGroup(identity);
    if (!record)
        return 0;
    index = r_s16(record + 30u);
    while (index >= 0)
    {
        node = 0x80137740u + 104u * (uint32)index;
        next = r_s16(node + 38u);
        sub_8004BEDC((sint32)record, (sint32)node, 0, index);
        index = next;
    }
    w_u16(record + 32u, 0xFFFFu);
    return -1;
}

/* ParticleFindGroup: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch148.c; upstream implementation remains unverified. */
uint32 sf_ParticleFindGroup(sint32 identity)
{
    sint32 count, index = 0;
    uint32 record;
    FUNCTION_MARKER(0x8004FCB4u, "SCUS_942.40");
    count = r_s32(SF_DRAFT_GP + 2676u);
    if (count <= 0)
        return 0u;
    record = r_u32(SF_DRAFT_GP + 3256u);
    do
    {
        if (r_s16(record + 30u) >= 0 && r_s16(record + 32u) == identity)
            return record;
        ++index;
        record += 52u;
    } while (index < count);
    return 0u;
}

/* ParticleBuildGlass: relocation_edge_corroborated_candidate; file: name_prefix_inference.
 * Moved from game_batch149.c; upstream implementation remains unverified. */
uint32 sf_ParticleBuildGlass(uint32 packet, uint32 start, uint32 delta, uint32 end, sint32 kind, uint32 textured)
{
    uint32 d0, s0, e0, s1, e1, d2, s2, e2, d1, value, random, index, horizontal;
    uint32 middle[3], centre[3], first[3], second[3], third[3], x, y, z, result = 6u;
    FUNCTION_MARKER(0x800520B0u, "SCUS_942.40");
    d0 = sf_character_event_read(delta, 4);
    s0 = sf_character_event_read(start, 4);
    e0 = sf_character_event_read(end, 4);
    s1 = sf_character_event_read(start + 4u, 4);
    e1 = sf_character_event_read(end + 4u, 4);
    d2 = sf_character_event_read(delta + 8u, 4);
    s2 = sf_character_event_read(start + 8u, 4);
    e2 = sf_character_event_read(end + 8u, 4);
    value = s0 + (uint32)((sint32)d0 >> 1);
    middle[0] = (uint32)((sint32)(value + e0) >> 1);
    centre[0] = (uint32)((sint32)(value + middle[0]) >> 1);
    middle[2] = (uint32)((sint32)(s2 + (uint32)((sint32)d2 >> 1) + e2) >> 1);
    d1 = sf_character_event_read(delta + 4u, 4);
    sf_character_event_write(packet, centre[0], 4);
    value = sf_character_event_read(delta + 4u, 4);
    middle[1] = (uint32)((sint32)(s1 + (uint32)((sint32)d1 >> 1) + e1) >> 1);
    s1 = sf_character_event_read(start + 4u, 4);
    centre[1] = (uint32)((sint32)(s1 + (uint32)((sint32)value >> 1) + middle[1]) >> 1);
    sf_character_event_write(packet + 4u, centre[1], 4);
    d2 = sf_character_event_read(delta + 8u, 4);
    s2 = sf_character_event_read(start + 8u, 4);
    centre[2] = (uint32)((sint32)(s2 + (uint32)((sint32)d2 >> 1) + middle[2]) >> 1);
    sf_character_event_write(packet + 8u, centre[2], 4);
    s0 = sf_character_event_read(start, 4);
    s1 = sf_character_event_read(start + 4u, 4);
    first[0] = s0 - centre[0];
    first[1] = s1 - centre[1];
    s2 = sf_character_event_read(start + 8u, 4);
    d0 = sf_character_event_read(delta, 4);
    first[2] = s2 - centre[2];
    second[0] = first[0] + d0;
    d1 = sf_character_event_read(delta + 4u, 4);
    d2 = sf_character_event_read(delta + 8u, 4);
    second[1] = first[1] + d1;
    second[2] = first[2] + d2;
    random = (sf_rand() & 15u) + 8u;
    for (index = 0u; index < 3u; ++index)
    {
        value = (middle[index] - centre[index]) * random;
        third[index] = (uint32)((sint32)value >> 3);
    }
    if (kind == 3 || kind == 6)
    {
        horizontal = kind == 3 ? 0u : 2u;
        if (textured)
            sf_particleGlassTexture(packet + 40u,
                (sint32)(centre[horizontal] + first[horizontal]), (sint32)(centre[1] + first[1]),
                (sint32)(centre[horizontal] + second[horizontal]), (sint32)(centre[1] + second[1]),
                (sint32)(centre[horizontal] + third[horizontal]), (sint32)(centre[1] + third[1]));
        for (index = 0u; index < 3u; ++index)
        {
            x = index == 0u ? first[horizontal] : index == 1u ? second[horizontal] : third[horizontal];
            y = index == 0u ? first[1] : index == 1u ? second[1] : third[1];
            z = index == 0u ? first[2u - horizontal] : index == 1u ? second[2u - horizontal] : third[2u - horizontal];
            result = (uint32)sub_800EC124((sint32)y, (sint32)x);
            sf_character_event_write(packet + 80u + 6u * index, result, 2);
            result = sub_800EA904((sint32)(y * y + x * x));
            sf_character_event_write(packet + 82u + 6u * index, result, 2);
            sf_character_event_write(packet + 84u + 6u * index, z, 2);
        }
    }
    sf_character_event_write(packet + 98u, 0u, 2);
    return result;
}

/* ParticleInitEmitterXZPlane: relocation_edge_corroborated_candidate; file: name_prefix_inference.
 * Moved from game_batch149.c; upstream implementation remains unverified. */
sint32 sf_ParticleInitEmitterXZPlane(uint32 first, uint32 second, uint32 extent)
{
    uint32 first_x, second_x, first_z, second_z, dx, dz, a, b, c, d, quotient;
    uint32 midpoint[3], size[4];
    FUNCTION_MARKER(0x8004C414u, "SCUS_942.40");
    second_x = sf_character_event_read(second, 4u);
    first_x = sf_character_event_read(first, 4u);
    second_z = sf_character_event_read(second + 8u, 4u);
    first_z = sf_character_event_read(first + 8u, 4u);
    dx = second_x - first_x;
    dz = second_z - first_z;
    if (!dx)
    {
        size[0] = 0u;
        size[1] = sf_character_event_read(extent + 4u, 4u);
        size[2] = sf_character_event_read(extent + 8u, 4u);
        midpoint[0] = sf_character_event_read(first, 4u);
        a = sf_character_event_read(first + 4u, 4u);
        b = sf_character_event_read(second + 4u, 4u);
        midpoint[1] = (uint32)((sint32)(a + b) >> 1);
        a = sf_character_event_read(first + 8u, 4u);
        b = sf_character_event_read(second + 8u, 4u);
        midpoint[2] = (uint32)((sint32)(a + b) >> 1);
        size[3] = sf_native_segment_extent_padding(first, second, extent);
        return sf_ParticleInitEmitterMask(sf_draft_guest_address(midpoint), sf_draft_guest_address(size));
    }
    if (!dz)
    {
        size[0] = sf_character_event_read(extent, 4u);
        size[1] = sf_character_event_read(extent + 4u, 4u);
        size[2] = 0u;
        a = sf_character_event_read(first, 4u);
        b = sf_character_event_read(second, 4u);
        midpoint[0] = (uint32)((sint32)(a + b) >> 1);
        a = sf_character_event_read(first + 4u, 4u);
        b = sf_character_event_read(second + 4u, 4u);
        midpoint[1] = (uint32)((sint32)(a + b) >> 1);
        midpoint[2] = sf_character_event_read(first + 8u, 4u);
        size[3] = sf_native_segment_extent_padding(first, second, extent);
        return sf_ParticleInitEmitterMask(sf_draft_guest_address(midpoint), sf_draft_guest_address(size));
    }
    quotient = sf_native_clip_quotient(dz << 8, dx);
    w_u32(SF_DRAFT_GP + 2732u, 3u);
    a = sf_character_event_read(first, 4u);
    b = sf_character_event_read(first + 4u, 4u);
    c = sf_character_event_read(first + 8u, 4u);
    w_u32(0x8011CE48u, a);
    w_u32(0x8011CE4Cu, b);
    w_u32(0x8011CE50u, c);
    d = sf_character_event_read(first + 12u, 4u);
    w_u32(0x8011CE54u, d);
    a = sf_character_event_read(second, 4u);
    b = sf_character_event_read(second + 4u, 4u);
    c = sf_character_event_read(second + 8u, 4u);
    w_u32(0x8011CE58u, a);
    w_u32(0x8011CE5Cu, b);
    w_u32(0x8011CE60u, c);
    d = sf_character_event_read(second + 12u, 4u);
    w_u32(0x8011CE64u, d);
    w_u32(0x8011CE68u, 127u);
    a = sf_character_event_read(extent + 4u, 4u);
    w_u32(0x8011CE6Cu, a);
    w_u32(SF_DRAFT_GP + 2728u, quotient);
    return (sint32)a;
}

/* ParticleUpdateMovement: relocation_edge_corroborated_candidate; file: name_prefix_inference.
 * Moved from game_batch30.c; upstream implementation remains unverified. */
sint32 sf_ParticleUpdateMovement(sint32 a1, sint32 a2)
{
    FUNCTION_MARKER(0x80054FBCu, "SCUS_942.40");
    int v4;
    int v5;
    int *v6;
    int v7;
    int v8;
    int v9;
    int v10;
    int v11;
    int result;
    int v13;
    int v14;
    char v15;
    int v16;
    int v17;
    int v18;

    v4 = *SF_DRAFT_PTR(_DWORD, (a1 + 4));
    v5 = 1;
    if ((v4 & 0x80) == 0)
        --*SF_DRAFT_PTR(_WORD, (a2 + 36));
    if (!*SF_DRAFT_PTR(_WORD, (a2 + 36)))
        return 0;
    if (*SF_DRAFT_PTR(__int16, (a2 + 36)) < (int)*SF_DRAFT_PTR(uint8, (a1 + 34)))
        *SF_DRAFT_PTR(_DWORD, (a2 + 32)) -= *SF_DRAFT_PTR(_DWORD, a1);
    if ((*SF_DRAFT_PTR(_DWORD, (a1 + 4)) & 0x20000) != 0)
    {
        v6 = SF_DRAFT_PTR(int, r_u32((*SF_DRAFT_PTR(_DWORD, (76 * *SF_DRAFT_PTR(__int16, (a1 + 20)) + (*SF_DRAFT_PTR(uint32, SF_ADDR_gameObjectsInfo)) + 52)) + 12)));
        *SF_DRAFT_PTR(_DWORD, a2) += v6[4] >> 12;
        *SF_DRAFT_PTR(_DWORD, (a2 + 4)) += v6[5] >> 12;
        *SF_DRAFT_PTR(_DWORD, (a2 + 8)) += v6[6] >> 12;
    }
    v7 = *SF_DRAFT_PTR(_DWORD, (a2 + 20));
    v8 = *SF_DRAFT_PTR(_DWORD, (a2 + 4));
    if (v7 < 0)
        v9 = v8 - (-v7 >> 12);
    else
        v9 = v8 + (v7 >> 12);
    *SF_DRAFT_PTR(_DWORD, (a2 + 4)) = v9;
    v10 = *SF_DRAFT_PTR(_DWORD, (a2 + 8)) + *SF_DRAFT_PTR(_DWORD, (a2 + 24));
    *SF_DRAFT_PTR(_DWORD, a2) += *SF_DRAFT_PTR(_DWORD, (a2 + 16));
    *SF_DRAFT_PTR(_DWORD, (a2 + 8)) = v10;
    if ((v4 & 0x4000) != 0)
    {
        *SF_DRAFT_PTR(_DWORD, a2) += (*SF_DRAFT_PTR(uint32, 0x8012FA20u)) >> 5;
        *SF_DRAFT_PTR(_DWORD, (a2 + 8)) += (*SF_DRAFT_PTR(uint32, 0x8012FA28u)) >> 5;
    }
    *SF_DRAFT_PTR(_DWORD, (a2 + 20)) += *SF_DRAFT_PTR(__int16, (a1 + 26));
    if ((v4 & 0x10) != 0)
    {
        v11 = *SF_DRAFT_PTR(_DWORD, (a2 + 24)) - ((*SF_DRAFT_PTR(_DWORD, (a2 + 24)) + 1) >> 4);
        *SF_DRAFT_PTR(_DWORD, (a2 + 16)) -= (*SF_DRAFT_PTR(_DWORD, (a2 + 16)) + 1) >> 4;
        *SF_DRAFT_PTR(_DWORD, (a2 + 24)) = v11;
    }
    result = 1;
    if ((v4 & 0x20) == 0)
    {
        v13 = *SF_DRAFT_PTR(__int16, (a1 + 28));
        if (*SF_DRAFT_PTR(sint32, (a2 + 4)) >= v13)
            return v5;
        if ((v4 & 0x80) == 0)
        {
            if ((v4 & 0x40) != 0)
            {
                v14 = *SF_DRAFT_PTR(uint16, (a2 + 36)) << 16;
                *SF_DRAFT_PTR(_DWORD, (a2 + 16)) = (*SF_DRAFT_PTR(int, (a2 + 16)) >> 1) + (sf_rand() & (v14 >> 16)) - (v14 >> 17);
                *SF_DRAFT_PTR(_DWORD, (a2 + 24)) = (*SF_DRAFT_PTR(int, (a2 + 24)) >> 1) + (sf_rand() & (v14 >> 16)) - (v14 >> 17);
                v15 = sf_rand();
                v16 = sf_rand() & (v14 >> 17);
                v17 = v14 >> 18;
                v18 = *SF_DRAFT_PTR(int, (a2 + 20)) >> ((v15 & 1) + 1);
                if (v18 < 0)
                    v18 = -v18;
                *SF_DRAFT_PTR(_DWORD, (a2 + 20)) = v18 + v16 - v17;
                *SF_DRAFT_PTR(_DWORD, (a2 + 4)) = *SF_DRAFT_PTR(__int16, (a1 + 28));
            }
            else
            {
                *SF_DRAFT_PTR(_DWORD, (a2 + 4)) = v13;
                *SF_DRAFT_PTR(_DWORD, (a2 + 16)) = 0;
                *SF_DRAFT_PTR(_DWORD, (a2 + 20)) = 0;
                *SF_DRAFT_PTR(_DWORD, (a2 + 24)) = 0;
            }
            return v5;
        }
        return 0;
    }
    return result;
}

/* ParticleInitEmitterMask: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch31.c; upstream implementation remains unverified. */
sint32 sf_ParticleInitEmitterMask(uint32 a1, uint32 a2)
{
    FUNCTION_MARKER(0x8004C38Cu, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    _DWORD *a1_view = SF_DRAFT_PTR(_DWORD, a1);
    int *a2_view = SF_DRAFT_PTR(int, a2);

    int v3;
    int v4;
    int v5;
    int result;

    *SF_DRAFT_PTR(_DWORD, (SF_DRAFT_GP + 2732)) = 1;
    v3 = a2_view[1];
    v4 = a2_view[2];
    v5 = a2_view[3];
    (*SF_DRAFT_PTR(uint32, 0x8011CE68u)) = *a2_view;
    (*SF_DRAFT_PTR(uint32, 0x8011CE6Cu)) = v3;
    (*SF_DRAFT_PTR(uint32, 0x8011CE70u)) = v4;
    (*SF_DRAFT_PTR(uint32, 0x8011CE74u)) = v5;
    (*SF_DRAFT_PTR(uint32, 0x8011CE48u)) = *a1_view - ((*SF_DRAFT_PTR(uint32, 0x8011CE68u)) >> 1);
    (*SF_DRAFT_PTR(uint32, 0x8011CE4Cu)) = a1_view[1] - (v3 >> 1);
    result = v4 >> 1;
    (*SF_DRAFT_PTR(uint32, 0x8011CE50u)) = a1_view[2] - (v4 >> 1);
    return result;
}

/* ParticleUpdateLineMeter: relocation_edge_corroborated_candidate; file: name_prefix_inference.
 * Moved from game_batch33.c; upstream implementation remains unverified. */
void sf_ParticleUpdateLineMeter(sint32 a1)
{
    FUNCTION_MARKER(0x80055298u, "SCUS_942.40");
    int v2;
    int v3;
    int v4;
    int *v5;
    int v6;
    int *v7;
    int *v8;
    int v9;
    int v10;
    int v11;
    int v12;
    unsigned int v13;
    sint32 screen_point[3];

    v2 = *SF_DRAFT_PTR(__int16, (a1 + 30));
    v3 = 0;
    if (v2 >= 0)
    {
        v4 = 2 * v2;
        while (1)
        {
            v5 = SF_DRAFT_PTR(int, 0x80137740u + 104u * (uint32)v2);
            v6 = *((__int16 *)v5 + 19);
            v7 = v5;
            if ((*SF_DRAFT_PTR(_DWORD, (a1 + 4)) & 0x10000) != 0)
            {
                v8 = SF_DRAFT_PTR(int, r_u32((*SF_DRAFT_PTR(_DWORD, (76 * *SF_DRAFT_PTR(__int16, (a1 + 20)) + (*SF_DRAFT_PTR(uint32, SF_ADDR_gameObjectsInfo)) + 52)) + 12)));
                *v5 += v8[4] >> 13;
                v5[1] += v8[5] >> 13;
                v5[2] += v8[6] >> 13;
                v7 = SF_DRAFT_PTR(int, 0x80137740u + 104u * (uint32)v2);
            }
            sf_EGSDisplayTransformWorldToScreen(sf_draft_guest_address(v7), sf_draft_guest_address(&screen_point[0]));
            if (screen_point[2] <= 0)
                goto LABEL_11;
            v9 = sf_ParticleUpdateMovement(a1, sf_draft_guest_address(v5));
            v10 = a1;
            if (v9)
                break;
        LABEL_12:
            sub_8004BEDC(v10, sf_draft_guest_address(v5), v3, v2);
            v2 = v6;
        LABEL_25:
            v4 = 2 * v2;
            if (v2 < 0)
                return;
        }
        v5[16] = (sint32)((uint32)(uint16)screen_point[0] - ((uint32)screen_point[1] << 16));
        v11 = (screen_point[2] >> 2) - (screen_point[2] >> 4) + *SF_DRAFT_PTR(char, (a1 + 38)) - 16;
        if (v11 < 0)
            v5[11] = 0;
        else
            v5[11] = v11;
        sf_EGSDisplayTransformWorldToScreen(sf_draft_guest_address(v5), sf_draft_guest_address(&screen_point[0]));
        if (screen_point[2] > 0)
        {
            v12 = v5[8];
            if ((*SF_DRAFT_PTR(_DWORD, (a1 + 4)) & 2) != 0 && (((_BYTE)(*SF_DRAFT_PTR(uint32, SF_ADDR_gSystemTick)) + (_BYTE)v2) & 0xF) == 0)
                v12 = 0xFFFFFF;
            v5[14] = (sint32)((uint32)(uint16)screen_point[0] - ((uint32)screen_point[1] << 16));
            if ((v12 & 0xFF000000) != 0)
                v5[13] = v12 & 0xFFFFFF | 0x50000000;
            else
                v5[13] = v12 | 0x50000000;
            if ((*SF_DRAFT_PTR(_DWORD, (a1 + 4)) & 0x400) != 0)
                v13 = (v5[8] & 0xFEFEFEu) >> 1;
            else
                v13 = v5[8];
            v5[15] = v13;
            v3 = v2;
            if ((*SF_DRAFT_PTR(_DWORD, (a1 + 4)) & 0x200) != 0)
                *((_BYTE *)v5 + 55) |= 2u;
            v2 = v6;
            goto LABEL_25;
        }
    LABEL_11:
        v10 = a1;
        goto LABEL_12;
    }
}

/* ParticleInitLifeColor: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch34.c; upstream implementation remains unverified. */
sint32 sf_ParticleInitLifeColor(sint32 a1, uint32 a2)
{
    FUNCTION_MARKER(0x8004C5F0u, "SCUS_942.40");
    uint32 active = r_u32(SF_ADDR_gSniperMode);
    sint32 result = 12;
    w_u32(SF_DRAFT_GP + 0xA68u, (uint32)a1);
    if (active)
    {
        result = (sint32)(a2 >> 16);
        if (r_u32(SF_ADDR_gCurrentWeapon) == 12u)
        {
            result = (sint32)(((a2 >> 16) & 255u) + ((a2 >> 8) & 255u) + (a2 & 255u));
            result = (result >> 2) << 8;
            w_u32(SF_DRAFT_GP + 0xA6Cu, (uint32)result);
        }
        else
        {
            w_u32(SF_DRAFT_GP + 0xA6Cu, a2);
        }
    }
    else
    {
        w_u32(SF_DRAFT_GP + 0xA6Cu, a2);
    }
    w_u32(SF_DRAFT_GP + 0xA70u, 0);
    return result;
}

/* ParticleInitNegativeDirection: verified reconstruction below; existing particle.c
 * placement remains prefix inference, not direct filename ownership. */


/* ParticleUpdateTracer: relocation_edge_corroborated_candidate; file: name_prefix_inference.
 * Moved from game_batch36.c; upstream implementation remains unverified. */
sint32 sf_ParticleUpdateTracer(sint32 a1)
{
    sint32 screen_point[3];
    FUNCTION_MARKER(0x800558C0u, "SCUS_942.40");
    int v1 = SF_DRAFT_GP;
    int v3;
    int v4;
    int v5;
    int *v6;
    int v7;
    int v8;
    int v9;
    int v10;
    int v11;
    int v12;
    int v13;
    int v14;
    int v15;
    int v16;
    int result;
    int v21[4];

    v3 = *SF_DRAFT_PTR(__int16, (a1 + 30));
    v4 = 0;
    if (v3 >= 0)
    {
        v5 = 2 * v3;
        do
        {
            v6 = SF_DRAFT_PTR(int, SF_DRAFT_PTR(uint32, 0x80137740u)[8 * v5 + 8 * v3 + 2 * v3]);
            v7 = *((__int16 *)v6 + 19);
            v8 = *((uint16 *)v6 + 18) - 1;
            *((_WORD *)v6 + 18) = v8;
            if (v8 << 16)
            {
                v21[0] = *((__int16 *)v6 + 40);
                v21[1] = *((__int16 *)v6 + 41);
                v21[2] = *((__int16 *)v6 + 42);
                sf_EGSDisplayTransformWorldToScreen(sf_draft_guest_address(v6), sf_draft_guest_address(&screen_point[0]));
                if (screen_point[2] <= 0 || (v6[16] = screen_point[0] - (screen_point[1] << 16), sf_EGSDisplayTransformWorldToScreen(sf_draft_guest_address(v21), sf_draft_guest_address(&screen_point[0])), screen_point[2] <= 0))
                {
                    v6[16] = 67109888;
                    v6[14] = 67109888;
                }
                else
                {
                    v6[14] = screen_point[0] - (screen_point[1] << 16);
                    v9 = (screen_point[2] >> 2) - (screen_point[2] >> 4) + *SF_DRAFT_PTR(char, (a1 + 38)) - 16;
                    if (v9 < 0)
                        v6[11] = 0;
                    else
                        v6[11] = v9;
                }
                v10 = v6[4];
                *v6 += v10;
                v11 = v6[5];
                *((_WORD *)v6 + 40) += v10;
                if (v11 < 0)
                    v12 = -(-v11 >> 12);
                else
                    v12 = v11 >> 12;
                v13 = v6[6];
                v14 = v6[1] + v12;
                *((_WORD *)v6 + 41) += v12;
                v15 = v6[2];
                v16 = v6[6];
                v4 = v3;
                v6[1] = v14;
                LOWORD(v14) = *((_WORD *)v6 + 42) + v13;
                v6[2] = v15 + v16;
                *((_WORD *)v6 + 42) = v14;
                v3 = v7;
            }
            else
            {
                sub_8004BEDC(a1, sf_draft_guest_address(v6), v4, v3);
                v3 = v7;
            }
            v5 = 2 * v3;
        } while (v3 >= 0);
    }
    result = *SF_DRAFT_PTR(__int16, (a1 + 30));
    if (result < 0)
        *SF_DRAFT_PTR(_DWORD, (v1 + 2684)) = 0;
    return result;
}

/* ParticleInitNegativeDirection: verified reconstruction below; existing particle.c
 * placement remains prefix inference, not direct filename ownership. */


/* ParticleInitLifeColorFade: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch48.c; upstream implementation remains unverified. */
sint32 sf_ParticleInitLifeColorFade(sint32 A0, sint32 a2)
{
    FUNCTION_MARKER(0x8004C654u, "SCUS_942.40");
    sint32 temporary_a2; /* TODO Geometry value type */
    _DWORD *v2 = SF_DRAFT_PTR(_DWORD, SF_DRAFT_GP);
    int v3;
    int result;

    v3 = (*SF_DRAFT_PTR(uint32, SF_ADDR_gSniperMode));
    v2[666] = A0;
    if (v3 && (*SF_DRAFT_PTR(uint32, SF_ADDR_gCurrentWeapon)) == 12)
        a2 = (BYTE2(a2) + ((a2 & 0xFF00) >> 8) + (uint8)a2) >> 2 << 8;
    v2[667] = a2;
    /* Geometry operation uses the project SDK bridge */
    sf_draft_geometry_8004C654_stage1(A0, &temporary_a2);
    LOBYTE(temporary_a2) = 31 - temporary_a2;
    result = (uint8)(((uint8)a2 - ((int)(uint8)a2 >> 2)) >> temporary_a2);
    v2[668] = (((a2 & 0xFF0000) - ((a2 & 0xFF0000) >> 2)) >> temporary_a2) & 0xFF0000 | (((a2 & 0xFF00) - ((a2 & 0xFF00) >> 2)) >> temporary_a2) & 0xFF00 | result;
    return result;
}

/* ParticleInitDirection: verified reconstruction below; existing particle.c
 * placement remains prefix inference, not direct filename ownership. */


/* ParticleInitEmitterPoint: verified reconstruction below; existing particle.c
 * placement remains prefix inference, not direct filename ownership. */


/* MAP identities verified; no new direct source-file ownership claim. */
sint32 sf_ParticleInitEmitterPoint(uint32 point)
{
#define PG_WORD(address) (*SF_DRAFT_PTR(volatile uint32,(address)))
#define PG_SRA(word,bits) (((uint32)(word)>>(bits))|((0u-((uint32)(word)>>31))<<(32u-(bits))))
#ifdef SF_PROTOTYPE_19981111
    const uint32 sf_particle_point_addr=0x8011d150u;
    const uint32 sf_particle_kind_addr=0x801100a4u;
#else
    const uint32 sf_particle_point_addr=0x8011ce48u;
    const uint32 sf_particle_kind_addr=0x80116714u;
#endif

    uint32 x,y,z,fourth;
    FUNCTION_MARKER(0x8004C354u,"SCUS_942.40");
    PG_WORD(sf_particle_kind_addr)=0;
    x=PG_WORD(point);y=PG_WORD(point+4u);z=PG_WORD(point+8u);
    PG_WORD(sf_particle_point_addr)=x;PG_WORD(sf_particle_point_addr+4u)=y;PG_WORD(sf_particle_point_addr+8u)=z;
    fourth=PG_WORD(point+12u);PG_WORD(sf_particle_point_addr+12u)=fourth;
    return(sint32)fourth;
#undef PG_WORD
#undef PG_SRA
}

void sf_ParticleInitLifeColorNoInfrared(uint32 life,uint32 color)
{
#define PG_WORD(address) (*SF_DRAFT_PTR(volatile uint32,(address)))
#define PG_SRA(word,bits) (((uint32)(word)>>(bits))|((0u-((uint32)(word)>>31))<<(32u-(bits))))
#ifdef SF_PROTOTYPE_19981111
    const uint32 sf_particle_life_addr=0x801100b8u;
    const uint32 sf_particle_color_addr=0x801100bcu;
    const uint32 sf_particle_fade_addr=0x801100c0u;
#else
    const uint32 sf_particle_life_addr=0x801166d0u;
    const uint32 sf_particle_color_addr=0x801166d4u;
    const uint32 sf_particle_fade_addr=0x801166d8u;
#endif

    FUNCTION_MARKER(0x8004C5DCu,"SCUS_942.40");
    PG_WORD(sf_particle_life_addr)=life;PG_WORD(sf_particle_color_addr)=color;PG_WORD(sf_particle_fade_addr)=0;
#undef PG_WORD
#undef PG_SRA
}

sint32 sf_ParticleInitDirection(uint32 direction,sint32 spread,sint32 mode)
{
#define PG_WORD(address) (*SF_DRAFT_PTR(volatile uint32,(address)))
#define PG_SRA(word,bits) (((uint32)(word)>>(bits))|((0u-((uint32)(word)>>31))<<(32u-(bits))))
#ifdef SF_PROTOTYPE_19981111
    const uint32 sf_particle_direction_addr=0x8011d180u;
    const uint32 sf_particle_spread_addr=0x801100c4u;
    const uint32 sf_particle_mode_addr=0x801100c8u;
#else
    const uint32 sf_particle_direction_addr=0x8011ce78u;
    const uint32 sf_particle_spread_addr=0x80116724u;
    const uint32 sf_particle_mode_addr=0x80116728u;
#endif

    uint32 z,result;
    FUNCTION_MARKER(0x8004C70Cu,"SCUS_942.40");
    PG_WORD(sf_particle_direction_addr)=PG_WORD(direction)-PG_SRA(spread,1);
    PG_WORD(sf_particle_direction_addr+4u)=PG_WORD(direction+4u)-PG_SRA(spread,1);
    z=PG_WORD(direction+8u);PG_WORD(sf_particle_spread_addr)=PG_SRA(spread,8);PG_WORD(sf_particle_mode_addr)=(uint32)mode;
    result=z-PG_SRA(spread,1);PG_WORD(sf_particle_direction_addr+8u)=result;return(sint32)result;
#undef PG_WORD
#undef PG_SRA
}

sint32 sf_ParticleInitNegativeDirection(uint32 direction,sint32 spread,sint32 mode)
{
#define PG_WORD(address) (*SF_DRAFT_PTR(volatile uint32,(address)))
#define PG_SRA(word,bits) (((uint32)(word)>>(bits))|((0u-((uint32)(word)>>31))<<(32u-(bits))))
#ifdef SF_PROTOTYPE_19981111
    const uint32 sf_particle_direction_addr=0x8011d180u;
    const uint32 sf_particle_spread_addr=0x801100c4u;
    const uint32 sf_particle_mode_addr=0x801100c8u;
#else
    const uint32 sf_particle_direction_addr=0x8011ce78u;
    const uint32 sf_particle_spread_addr=0x80116724u;
    const uint32 sf_particle_mode_addr=0x80116728u;
#endif

    uint32 z,result;
    FUNCTION_MARKER(0x8004C758u,"SCUS_942.40");
    PG_WORD(sf_particle_direction_addr)=(0u-PG_WORD(direction))-PG_SRA(spread,1);
    PG_WORD(sf_particle_direction_addr+4u)=(0u-PG_WORD(direction+4u))-PG_SRA(spread,1);
    z=PG_WORD(direction+8u);PG_WORD(sf_particle_spread_addr)=PG_SRA(spread,8);PG_WORD(sf_particle_mode_addr)=(uint32)mode;
    result=(0u-z)-PG_SRA(spread,1);PG_WORD(sf_particle_direction_addr+8u)=result;return(sint32)result;
#undef PG_WORD
#undef PG_SRA
}

/* sub_8004BBB0: direct original assertion filename/line ownership of
 * s/particle.c; moved unchanged from game_batch33.c.
 * Original function/local/type names remain unknown; C behavior is unverified. */
void sub_8004BBB0(void)
{
    FUNCTION_MARKER(0x8004BBB0u, "SCUS_942.40");
    int v0 = SF_DRAFT_GP;
    int v1;
    int v2;
    int v3;
    int v4 = SF_DRAFT_GP;
    int v5;
    int v6 = SF_DRAFT_GP;
    int v7;
    int v8;
    int v9;
    int v10;
    int v11;
    int v12;
    int v13;
    int v14;
    int v15;
    int v16;
    int *v17;
    int *v18;
    int v19;

    v1 = (*SF_DRAFT_PTR(uint16, SF_ADDR_gSysInfo));
    *SF_DRAFT_PTR(_DWORD, (v0 + 2676)) = 40;
    if (v1 == 16)
    {
        v2 = 80;
    }
    else
    {
        v2 = 88;
        if (v1 != 1)
            goto LABEL_5;
    }
    *SF_DRAFT_PTR(_DWORD, (v0 + 2676)) = v2;
LABEL_5:
    v3 = sf_EGSMemMalloc(52 * *SF_DRAFT_PTR(_DWORD, (v0 + 2676)));
    *SF_DRAFT_PTR(_DWORD, (v4 + 3256)) = v3;
    if (!v3)
        sf_EGSDebugAssert(1, 0, 0x80011F50u, 242);
    v5 = sf_EGSMemMalloc(*SF_DRAFT_PTR(_DWORD, (v4 + 2676)) + 1);
    *SF_DRAFT_PTR(_DWORD, (v6 + 3272)) = v5;
    if (!v5)
        sf_EGSDebugAssert(1, 0, 0x80011F50u, 244);
    v7 = 0;
    if (*SF_DRAFT_PTR(int, (v6 + 2676)) > 0)
    {
        v8 = 0;
        do
        {
            v9 = v8 + *SF_DRAFT_PTR(_DWORD, (v6 + 3256));
            *SF_DRAFT_PTR(_BYTE, (v9 + 36)) = -1;
            v10 = *SF_DRAFT_PTR(_DWORD, (v6 + 3256));
            *SF_DRAFT_PTR(_WORD, (v9 + 30)) = -1;
            *SF_DRAFT_PTR(_BYTE, (v8 + v10 + 39)) = 0;
            *SF_DRAFT_PTR(_BYTE, (v8 + *SF_DRAFT_PTR(_DWORD, (v6 + 3256)) + 37)) = 0;
            *SF_DRAFT_PTR(_BYTE, (v8 + *SF_DRAFT_PTR(_DWORD, (v6 + 3256)) + 38)) = 0;
            v11 = v8 + *SF_DRAFT_PTR(_DWORD, (v6 + 3256));
            *SF_DRAFT_PTR(_BYTE, (v11 + 40)) = v7;
            v12 = *SF_DRAFT_PTR(_DWORD, (v6 + 3272));
            *SF_DRAFT_PTR(_WORD, (v11 + 32)) = -1;
            *SF_DRAFT_PTR(_WORD, (v11 + 22)) = 0;
            *SF_DRAFT_PTR(_BYTE, (v12 + v7++)) = -1;
            v8 += 52;
        } while (v7 < *SF_DRAFT_PTR(sint32, (v6 + 2676)));
    }
    v13 = -32768;
    v14 = 8268;
    *SF_DRAFT_PTR(_BYTE, (*SF_DRAFT_PTR(_DWORD, (v6 + 3272)) + *SF_DRAFT_PTR(_DWORD, (v6 + 2676)))) = -1;
    *SF_DRAFT_PTR(_WORD, (v6 + 2688)) = 0;
    *SF_DRAFT_PTR(_WORD, (v6 + 2692)) = 0;
    do
    {
        SF_DRAFT_PTR(uint16, 0x80137764u)[v14] = 0x8000;
        v14 -= 52;
        v15 = 0;
    } while (v14 >= 0);
    v16 = 0;
    v17 = SF_DRAFT_PTR(int, 0x8011CE04u);
    v18 = SF_DRAFT_PTR(uint32, 0x8011CDD8u);
    *SF_DRAFT_PTR(_WORD, (v6 + 2708)) = 0;
    *SF_DRAFT_PTR(_WORD, (v6 + 2696)) = 0;
    *SF_DRAFT_PTR(_WORD, (v6 + 3708)) = 0;
    *SF_DRAFT_PTR(_WORD, (v6 + 3824)) = 0;
    *SF_DRAFT_PTR(_WORD, (v6 + 3636)) = 0;
    *SF_DRAFT_PTR(_BYTE, (v6 + 3896)) = 0;
    *SF_DRAFT_PTR(_DWORD, (v6 + 2712)) = 0;
    *SF_DRAFT_PTR(_DWORD, (v6 + 2716)) = 0;
    *SF_DRAFT_PTR(_WORD, (v6 + 3710)) = 0;
    *SF_DRAFT_PTR(_DWORD, (v6 + 2684)) = 0;
    *SF_DRAFT_PTR(_DWORD, (v6 + 2680)) = 0;
    *SF_DRAFT_PTR(_DWORD, (v6 + 3864)) = 0;
    *SF_DRAFT_PTR(_BYTE, (v6 + 3686)) = 0;
    do
    {
        sf_EGSDisplayPointSourceInit(sf_draft_guest_address(v18));
        sf_EGSFrameCreate(sf_draft_guest_address(v17));
        v19 = SF_DRAFT_PTR(uint32, 0x8011CE04u)[v15];
        v17 += 12;
        v15 += 12;
        ++v16;
        sf_EGSDisplayPointSourceFrame(sf_draft_guest_address(v18), v19);
        sf_EGSDisplayPointSourceParams(sf_draft_guest_address(v18), 100, 553648127);
        v18 += 12;
    } while (v16 < 2);
    sub_80015364(0x10u, 4u, 65534, 65534, 0, 0, 0, 0);
}
