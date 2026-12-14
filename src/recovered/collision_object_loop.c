#include "sf/recovered.h"

#ifdef SF_PS1_MATCHING
/* US 0x80079AFC, GobjCollideLoop. Team game_batch4.c and the permitted
 * MrSapps/UnfilteredSyphon 8950f27 gtegeo.c GobjCollideLoop.
 * FORCED: empty barriers and a volatile origin store preserve ray setup;
 * the bounds alias, hit slots and explicit record offsets preserve US layout. */
void sub_80079AFC(void *gobj)
{
    typedef union { uint32_t v[4]; int32_t xyz[4]; } Vec;
    typedef struct { Vec lo, hi; } Bounds;
    typedef struct { uint32_t words[18]; uint32_t owner, tail; } Hit;
    extern uint32_t SfWord_8012D724;
    extern SfMatrix32 SfData_80130C98, SfData_8012DB60, GsWSMATRIX, SfLosReverseMatrix;
    extern uint32_t SfData_80116A34;
    extern int32_t losAnimFace[8];
    extern uint8_t losRay[32], gWeaponInfo[];
    extern int16_t gSysInfo;
    extern int32_t GetFuzzyDistancePoint2Point(const int32_t *left, const int32_t *right);
    extern const char D_800122E4[];
    extern const Vec D_800122F0, D_80012300;
    extern const Vec D_80012310[2];
    extern void EGSDisplaySetAlternateViewpoint(uint8_t *matrix);
    extern void InitBxv(SfAddress model);
    extern void InitBxv2(void *box, void *model, int32_t pad, uint8_t raise);
    extern int32_t iCobjHandleCollisionBox_RegisterBox(uint8_t *target, uint8_t *owner, int32_t box, uint8_t solid);
    extern void LOSSetupGTEBoth(SfMatrix32 *matrix, SfMatrix32 *out);
    extern void LOSSetupGTE(uint8_t *frame);
    extern int32_t LOSRotBoxV(void *box, int32_t dist, void *hit, void *ray);
    extern int32_t LOSCalculateZ(int32_t x, int32_t y, int32_t z);
    extern void sub_80015364(uint8_t id, uint8_t priority, int32_t from, int32_t to,
                             int32_t d0, int32_t d1, int32_t d2, int32_t d3);
#define CO_WORD(addr) (*(uint32_t *)(uintptr_t)(addr))
#define CO_BYTE(addr) (*(uint8_t *)(uintptr_t)(addr))
#define CO_SHORT(addr) (*(int16_t *)(uintptr_t)(addr))
#define CO_FRAME ((uintptr_t)&SfData_80130C98)
#define CO_RAY ((uintptr_t)losRay)
#define CO_RUNTIME(anim) CO_WORD((uintptr_t)&gameObjectsInfo[(*(uint16_t *)((anim) + 20u)) & 0x3FFu] + 52u)
    uint32_t entity = (uintptr_t)gobj;
    uint32_t reverse;
    uint32_t node = SfWord_8012D724;
    uint32_t self = CO_WORD(entity + 8u);
    Hit front, back;
    Hit *hit;
    Vec pos, otherPos;
    uint32_t geometry[18];
    Bounds backup;
    uint32_t state, transform, anim, bounds, other, count = 0;
    uint32_t npcState;
    int32_t identity, offset, distance;
    uint8_t actor, expanded;
    uint32_t flags;

    GsSetProjection(50);
    pos.v[0] = CO_WORD(CO_WORD(CO_WORD(entity + 8u) + 12u) + 20u);
    pos.v[1] = CO_WORD(CO_WORD(CO_WORD(entity + 8u) + 12u) + 24u);
    pos.v[2] = CO_WORD(CO_WORD(CO_WORD(entity + 8u) + 12u) + 28u);
    pos.v[1] = 0u - pos.v[1];
    pos = *(Vec *)(CO_WORD(entity + 12u) + 268u);
    SfData_80130C98 = *(SfMatrix32 *)CO_WORD(self + 12u);
    CO_WORD(CO_FRAME + 24u) = 0u - 17u - pos.v[1];
    EGSDisplaySetAlternateViewpoint((uint8_t *)CO_FRAME);
    reverse = (uintptr_t)&SfLosReverseMatrix;
    __asm__("");
    losAnimFace[0] = 3;
    losAnimFace[2] = (uintptr_t)&losAnimFace[3];
    {
        uint32_t eyeX, eyeY, eyeZ, dirX, dirY, dirZ;
        eyeX = CO_WORD(CO_FRAME + 20u);
        eyeY = CO_WORD(CO_FRAME + 24u);
        eyeZ = CO_WORD(CO_FRAME + 28u);
        __asm__("");
        CO_WORD(CO_RAY) = eyeX;
        __asm__("");
        CO_WORD(CO_RAY + 8u) = eyeZ;
        dirX = CO_SHORT(CO_FRAME + 4u);
        dirY = CO_SHORT(CO_FRAME + 10u);
        dirZ = CO_SHORT(CO_FRAME + 16u);
        SfData_80116A34 = reverse;
        *(volatile uint32_t *)(CO_RAY + 4u) = eyeY;
        __asm__("");
        CO_WORD(CO_RAY + 4u) = 0u - eyeY;
        CO_WORD(CO_RAY + 16u) = dirX;
        CO_WORD(CO_RAY + 20u) = dirY;
        CO_WORD(CO_RAY + 24u) = dirZ;
        CO_WORD(CO_RAY + 20u) = 0u - CO_WORD(CO_RAY + 20u);
    }
    hit = &front;
    while (node) {
        anim = CO_WORD(node);
        bounds = CO_WORD(anim + 16u);
        flags = CO_BYTE(anim + 11u);
        if (anim == self || !(flags & 6u)) {
            node = CO_WORD(node + 8u);
            continue;
        }
        if (CO_WORD(bounds + 116u) == 0xFFFFFFFFu)
            InitBxv(bounds);
        otherPos.v[0] = CO_WORD(CO_WORD(anim + 12u) + 20u);
        otherPos.v[1] = CO_WORD(CO_WORD(anim + 12u) + 24u);
        otherPos.v[2] = CO_WORD(CO_WORD(anim + 12u) + 28u);
        otherPos.v[1] = 0u - otherPos.v[1];
        distance = GetFuzzyDistancePoint2Point(pos.xyz, otherPos.xyz);
        if (CO_SHORT(bounds + 58u) < distance) {
            node = CO_WORD(node + 8u);
            continue;
        }
        if (flags & 2u) {
            uint32_t boundView = bounds;
            other = CO_RUNTIME(anim);
            npcState = CO_BYTE(other + 34u);
            actor = npcState - 1u < 2u;
            expanded = npcState == 14u;
            if ((int32_t)count >= 10)
                EGSDebugAssert(1, 0, D_800122E4, 683);
            if (expanded) {
                CO_WORD(bounds + 16u) += 16u;
                CO_WORD(bounds + 24u) += 16u;
                CO_WORD(bounds) -= 16u;
                CO_WORD(bounds + 8u) -= 16u;
            } else if (actor) {
                int16_t index = CO_SHORT(other + 2u);
                uint32_t weaponId = gameObjectsInfo[index].opaque24[0];
                transform = CO_WORD((uintptr_t)gWeaponInfo + 4u + 32u * weaponId);
                {
                    Bounds templateBox;
                    templateBox.lo = D_800122F0;
                    templateBox.hi = D_80012300;
                    backup = *(Bounds *)boundView;
                    *(Bounds *)boundView = templateBox;
                }
                if (transform && ((CO_WORD(CO_WORD(other + 16u)) & 0x100u) || gSysInfo == 4)) {
                    if (!(CO_WORD(transform + 40u) & 0x04000000u))
                        EGSDebugAssert(1, 0, D_800122E4, 711);
                    CO_WORD(boundView + 24u) = (uint32_t)CO_SHORT(CO_WORD(transform + 32u) + 18u) + 16u;
                }
            }
            iCobjHandleCollisionBox_RegisterBox((uint8_t *)other, (uint8_t *)entity, count, flags & 4u);
            count++;
            if (expanded) {
                CO_WORD(boundView + 16u) -= 16u;
                CO_WORD(boundView + 24u) -= 16u;
                CO_WORD(boundView) += 16u;
                CO_WORD(boundView + 8u) += 16u;
            } else if (actor) {
                *(Bounds *)boundView = backup;
            }
            if (expanded)
                *(uint16_t *)(anim + 22u) = 1;
        }
        if (flags & 4u) {
            uint32_t target = CO_RUNTIME(anim);
            int32_t type;
            int16_t id = CO_SHORT(target + 2u);
            if (id != 666) {
                uint32_t index = gameObjectsInfo[id].definition_00;
                type = gameObjectsModelInfo[index].class_00;
            } else {
                type = 666;
            }
            if (type != 32) {
                if (type == 48 || type == 37 || type == 39 || type == 90)
                    offset = 1;
                else
                    offset = -50;
            } else {
                offset = -120;
            }
            LOSSetupGTEBoth((SfMatrix32 *)CO_WORD(anim + 12u), &SfLosReverseMatrix);
            hit->owner = anim;
            InitBxv2(geometry, (void *)bounds, offset, (CO_BYTE(anim + 11u) & 8u) != 0);
            if (!LOSRotBoxV(geometry, -666, hit, losRay))
                goto next_node;
            LOSSetupGTE((uint8_t *)&gEGSIdentityMatrix);
            if (!LOSCalculateZ(hit->words[8], hit->words[9], hit->words[10]))
                goto next_node;
            __builtin_memcpy(&backup, &SfData_8012DB60, sizeof(backup));
            SfData_8012DB60 = GsWSMATRIX;
            __builtin_memcpy(&GsWSMATRIX, &backup, sizeof(backup));
            LOSSetupGTEBoth((SfMatrix32 *)CO_WORD(anim + 12u), &SfLosReverseMatrix);
            /* US writes the back owner but passes the first hit again. */
            back.owner = anim;
            if (!LOSRotBoxV(geometry, -666, hit, losRay))
                goto next_node;
            LOSSetupGTE((uint8_t *)&gEGSIdentityMatrix);
            if (!LOSCalculateZ(hit->words[8], hit->words[9], hit->words[10]))
                goto next_node;
            {
                Vec push = D_80012310[0];
                if (target) {
                    state = CO_WORD(target + 12u);
                    if (state)
                        push = *(Vec *)(state + 388u);
                }
                if ((flags & 2u) && (push.v[0] || push.v[1] || push.v[2])) {
                    uint32_t move = CO_WORD(entity + 12u);
                    CO_WORD(move + 388u) += push.v[0];
                    CO_WORD(move + 392u) += push.v[1];
                    CO_WORD(move + 396u) += push.v[2];
                }
                identity = CO_SHORT(target + 2u);
                sub_80015364(26, 1, CO_SHORT(entity + 2u), identity, 0, 0, 0, 0);
            }
        }
    next_node:
        node = CO_WORD(node + 8u);
    }
#undef CO_RUNTIME
#undef CO_RAY
#undef CO_FRAME
#undef CO_SHORT
#undef CO_BYTE
#undef CO_WORD
}
#endif
