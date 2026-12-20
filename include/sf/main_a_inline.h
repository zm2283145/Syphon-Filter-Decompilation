/* main-a: shared inline helper needed by the PS1 matching unit of MovementGobjUpdateVelocity.
 * Partial authored views; SfVelocityResetTemplate is an AUTHORED name for an anonymous .rdata constant. */
#ifndef SF_MAIN_A_INLINE_H
#define SF_MAIN_A_INLINE_H

/* Animate recoil/hit request table (retail 0x8011F398, 96-byte entries). AUTHORED partial view shared by
 * AnimateGobjRequestShotRecoil and AnimateGobjRequestHit. */
/* Particle emitter vectors (AUTHORED view shared by ParticleInitEmitterMask and ParticleInitEmitterXZPlane). */
typedef struct SfEmitterVec4 { int32_t x, y, z, w; } SfEmitterVec4;
typedef struct SfAnimateHitDirection { int32_t word[4]; } SfAnimateHitDirection;
typedef struct SfAnimateRecoilEntry {
    uint8_t recoil_active_00;
    uint8_t opaque_01[3];
    int32_t recoil_ticks_04;
    uint8_t hit_active_08;
    uint8_t opaque_09[3];
    int32_t hit_ticks_0c;
    SfAnimateHitDirection hit_direction_10;
    uint8_t opaque_20[64];
} SfAnimateRecoilEntry;
typedef struct SfVelocityChannel {
    uint8_t opaque_00[32];
    SfOffset4 previous_value_20;
    SfOffset4 previous_delta_30;
    uint8_t opaque_40[32];
    SfOffset4 current_value_60;
    SfOffset4 pending_delta_70;
} SfVelocityChannel;

typedef struct SfVelocityState {
    SfVelocityChannel channel[2];
} SfVelocityState;

typedef struct SfVelocityGobj {
    uint8_t opaque_00[12];
    SfVelocityState *state;
} SfVelocityGobj;

#ifdef SF_PS1_MATCHING
extern SfOffset4 SfVelocityResetTemplate; /* AUTHORED name: anonymous .rdata constant */
#define SF_VELOCITY_RESET_TEMPLATE SfVelocityResetTemplate
#else
void *sf_draft_guest_ptr(uint32_t address);
#define SF_VELOCITY_RESET_TEMPLATE (*(SfOffset4 *)sf_draft_guest_ptr(0x80011F30u))
#endif

static __inline int32_t SfVelocityStateUpdate(SfVelocityState *state, uint32_t first, uint32_t second)
{
    SfOffset4 value;
    SfOffset4 delta;
    SfOffset4 reset = SF_VELOCITY_RESET_TEMPLATE;

    if ((uint8_t)first != 0) {
        value = state->channel[0].current_value_60;
        delta = state->channel[0].pending_delta_70;
        if (delta.word[0] != 0 || delta.word[1] != 0 || delta.word[2] != 0) {
            value.word[0] += delta.word[0];
            value.word[1] += delta.word[1];
            value.word[2] += delta.word[2];
            state->channel[0].current_value_60 = value;
        }
        state->channel[0].previous_value_20 = value;
        state->channel[0].previous_delta_30 = delta;
        state->channel[0].pending_delta_70 = reset;
    }
    if ((uint8_t)second != 0) {
        value = state->channel[1].current_value_60;
        delta = state->channel[1].pending_delta_70;
        if (delta.word[0] != 0 || delta.word[1] != 0 || delta.word[2] != 0) {
            value.word[0] += delta.word[0];
            value.word[1] += delta.word[1];
            value.word[2] += delta.word[2];
            state->channel[1].current_value_60 = value;
        }
        state->channel[1].previous_value_20 = value;
        state->channel[1].previous_delta_30 = delta;
        state->channel[1].pending_delta_70 = reset;
    }
    return 1;
}

/* SF_FAR_ALIAS(type, local, symbol): (*local) is `symbol` (declared by the caller), named in the
 * PS1 unit through an unsized alias so gcc emits no .extern size for it and the assembler
 * addresses it with lui/addiu instead of gp; a separate alias also keeps gcc from sharing one
 * address register between uses. Host builds take the address directly. */
#ifdef SF_PS1_MATCHING
#define SF_FAR_ALIAS(type, local, symbol) extern type local[] __asm__(#symbol "+0")
#else
#define SF_FAR_ALIAS(type, local, symbol) type *const local = (type *)(void *)&(symbol)
#endif

/* SF_NEAR_ALIAS(type, local, symbol) / SF_NEAR(local): a sized view of a global that other
 * units declare unsized, so this PS1 unit addresses it gp-relative. */
#ifdef SF_PS1_MATCHING
#define SF_NEAR_ALIAS(type, local, symbol) extern type local __asm__(#symbol)
#define SF_NEAR(local) (local)
#else
#define SF_NEAR_ALIAS(type, local, symbol) type *const local##_host = (type *)(void *)&(symbol)
#define SF_NEAR(local) (*local##_host)
#endif

/* Bit-array set/clear as the original wrote them: a macro that evaluates the bits pointer
 * first, then the index (an inline function adds a register copy). A pointer that is not
 * word aligned folds its byte offset into the index. PS1 builds keep the GNU statement
 * expression form, which schedules surrounding stores like the original; hosts use do/while. */
#ifdef SF_PS1_MATCHING
#define SF_BIT_ARRAY_UPDATE(ptr, idx, update) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        update; \
    })
#else
#define SF_BIT_ARRAY_UPDATE(ptr, idx, update) do { \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uintptr_t tag_ = (uintptr_t)bits_ & 3; \
        if (tag_) { \
            index_ += (int32_t)(tag_ << 3); \
            bits_ = (uint32_t *)((uintptr_t)bits_ & ~(uintptr_t)3); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1u << (index_ & 0x1f); \
        update; \
    } while (0)
#endif
#ifdef SF_PS1_MATCHING
#define SF_BIT_ARRAY_TEST(ptr, idx) SF_BIT_ARRAY_UPDATE(ptr, idx, (bits_[word_] & mask_) != 0)
#else
static inline int sf_bit_array_test(const void *ptr, int32_t idx)
{
    const uint32_t *bits = (const uint32_t *)ptr;
    uintptr_t tag = (uintptr_t)bits & 3;
    if (tag) {
        idx += (int32_t)(tag << 3);
        bits = (const uint32_t *)((uintptr_t)bits & ~(uintptr_t)3);
    }
    return (bits[idx >> 5] & (1u << (idx & 0x1f))) != 0;
}
#define SF_BIT_ARRAY_TEST(ptr, idx) sf_bit_array_test((ptr), (idx))
#endif
#define SF_BIT_ARRAY_SET(ptr, idx) SF_BIT_ARRAY_UPDATE(ptr, idx, bits_[word_] |= mask_)
#define SF_BIT_ARRAY_CLEAR(ptr, idx) SF_BIT_ARRAY_UPDATE(ptr, idx, bits_[word_] &= ~mask_)

/* Host-only stand-ins for the C library routines the original calls (host DLLs link no CRT). */
#ifndef SF_PS1_MATCHING
static __inline int sf_main_a_host_strcmp(const char *a, const char *b)
{
    while (*a != 0 && *a == *b) {
        a++;
        b++;
    }
    return (int)(unsigned char)*a - (int)(unsigned char)*b;
}

static __inline char *sf_main_a_host_strcpy(char *dest, const char *source)
{
    char *start = dest;
    while ((*dest++ = *source++) != 0)
        ;
    return start;
}
#endif


/* Partial views of two globals shared by several main-a routines. One type per translation unit
 * keeps host compilers happy when two routines declare the same extern (no code impact). */
typedef struct SfMainAParticle { uint8_t opaque_00[38]; int16_t next_26; uint8_t opaque_28[64]; } SfMainAParticle;
typedef struct SfMainAChase { int32_t x, y, z; uint8_t opaque_0c[40]; uint32_t poly_tag; } SfMainAChase;

/* iMovementUpdate1: the original inlined this test (no SIPHON.MAP name; AUTHORED). */
static __inline uint8_t SfMovementGobjFrozen(uint8_t *hierarchy, uint8_t *cm)
{
    int32_t frozen = 0;
    if (((*(uint32_t *)(*(uint8_t **)(hierarchy + 16) + 40) & 0x400000) != 0
            && ((hierarchy[8] & 0x10) != 0 || cm == 0)) || cm[256] != 0)
        frozen = 1;
    return (uint8_t)frozen;
}

/* Host-only pointer laundering for views past an access-view symbol's declared size (Linux -Werror=array-bounds).
 * PS1 matching builds use the plain address so code generation is unchanged. */
#ifdef SF_PS1_MATCHING
#define SF_MAIN_A_LAUNDER(p) ((uint8_t *)(p))
#else
static inline uint8_t *sf_main_a_launder(void *p)
{
    uint8_t *volatile q = (uint8_t *)p;
    return q;
}
#define SF_MAIN_A_LAUNDER(p) sf_main_a_launder((void *)(p))
#endif

/* Interface bomb marker views (AUTHORED layouts) shared by InterfaceAddBomb, InterfaceViralRadarInit and
 * InterfaceDeleteBomb so their block-scope externs agree (Linux -Werror conflicting types). */
typedef struct SfBombPosition { int32_t x, y, z, index; } SfBombPosition;
typedef struct SfBombPoly { uint32_t tag; int32_t code; uint32_t opaque_08[2]; uint32_t xy[4]; } SfBombPoly;

#ifdef SF_PS1_MATCHING
/* Grenade bounce helpers of the prototype player.c (GrenadeSwap, GrenadeFuzzyLength, GrenadeDot, GrenadeFixDiv),
 * static inlines in the original unit; shared here so the PS1 matching unit of iWeaponGrenadeCB (iWeaponGrenadeCB)
 * can inline them as the original did (their locals take reusable inline stack slots). AUTHORED names. */
typedef struct SfGrenadeVec { int32_t vx, vy, vz, pad; } SfGrenadeVec;
int32_t EGSMathFIXDiv(int32_t a, int32_t b);

static __inline void SfGrenadeSwap(int32_t *a, int32_t *b)
{
    int32_t t = *a;

    *a = *b;
    *b = t;
}

/* Cheap |v|: largest component plus a quarter of the other two. */
static __inline int32_t SfGrenadeFuzzyLength(int32_t x, int32_t y, int32_t z)
{
    int32_t ax = abs(x);
    int32_t ay = abs(y);
    int32_t az = abs(z);

    if (ax < ay) {
        SfGrenadeSwap(&ax, &ay);
    }
    if (ax < az) {
        SfGrenadeSwap(&ax, &az);
    }
    return ax + ((ay + az) >> 2);
}

static __inline void SfGrenadeDot(SfGrenadeVec *a, SfGrenadeVec *b, int32_t *out)
{
    *out = EGSMathFIXMul(a->vx, b->vx) + EGSMathFIXMul(a->vy, b->vy) + EGSMathFIXMul(a->vz, b->vz);
}

static __inline void SfGrenadeFixDiv(int32_t a, int32_t b, int32_t *out)
{
    *out = EGSMathFIXDiv(a, b);
}
#endif

#ifdef SF_PS1_MATCHING
/* Blocking-object test of DamageRadius (0x8006A4B8): an object whose word at +0x20 masked with 0xFF0010 is 0x90000
 * stops the blast's line of sight. A static inline in the original unit (as in SF2's DamageRadius); written as a plain
 * expression the compiler hoists the 0x90000 constant out of the hit loop. AUTHORED names. */
typedef struct SfDamageGobjFlags { uint8_t opaque_00[32]; uint32_t flags; } SfDamageGobjFlags;

static __inline uint8_t SfDamageGobjBlocksBlast(void *gobj)
{
    return (((SfDamageGobjFlags *)gobj)->flags & 0xFF0010) == 0x90000;
}
#endif

#ifdef SF_PS1_MATCHING
/* Views and helpers of four small round-12 rows (claude_main_r12.c), file-scope in the original units: AUTHORED names.
 * InterfaceClampTargetCursorPoint (prototype interface.c func_8003FA60): the per-component clamp store is a static inline taking the
 * component address. ShadowGetIntensity (prototype shadow.c func_800915DC): the prototype MAX/MIN macros. DoorCheckElevatorExit and
 * DoorLiftStart (prototype pickup.c func_8008C3A4, func_8008C534): object views. */
typedef struct SfTcVec { int32_t vx, vy, vz, pad; } SfTcVec;
/* FORCED: shaping_local - authored helper used only to steer codegen (InterfaceClampTargetCursorPoint is a forced row). */
static __inline void SfTcClampAxis(int32_t *p, int32_t center, int32_t d, int32_t dist)
{
    *p = center + d * 320 / dist;
}
typedef struct SfShBox { uint8_t opaque_00[4]; int16_t x; int16_t y; int16_t z; } SfShBox;
typedef struct SfShModel { uint8_t opaque_00[40]; uint32_t flags; } SfShModel;
typedef struct SfShAnim { uint8_t opaque_00[16]; SfShModel *model; uint8_t opaque_14[8]; SfShBox *box; } SfShAnim;
typedef struct SfShObj { uint8_t opaque_00[8]; SfShAnim *anim; } SfShObj;
#define SF_SHADOW_MAX(a, b) ((a) > (b) ? (a) : (b))
#define SF_SHADOW_MIN(a, b) ((a) > (b) ? (b) : (a))
#define SF_SHADOW_MAX2(a, b) ((a) < (b) ? (b) : (a))
#define SF_SHADOW_MAX3(a, b, c) ((a) < SF_SHADOW_MAX2(b, c) ? (int16_t)SF_SHADOW_MAX2(b, c) : (a))
typedef struct SfFlInfo { uint32_t modelIndex; uint8_t opaque_04[44]; int32_t refId; struct SfFlGobj *runtime; uint8_t opaque_38[20]; } SfFlInfo;
typedef struct SfFlModel { int16_t type; uint8_t opaque_02[18]; } SfFlModel;
typedef struct SfFlGobj { uint8_t opaque_00[2]; uint16_t id; uint8_t opaque_04[30]; uint8_t npcState; } SfFlGobj;
typedef struct SfPkFrame { int16_t m[3][3]; int16_t pad; int32_t pos[3]; } SfPkFrame;
typedef struct SfPkAnim { uint8_t opaque_00[12]; SfPkFrame *frame; } SfPkAnim;
typedef struct SfPkGobj { uint8_t flags0; uint8_t opaque_01[7]; SfPkAnim *anim; } SfPkGobj;
typedef struct SfPkVec { int32_t vx, vy, vz, pad; } SfPkVec;
#endif

#ifdef SF_PS1_MATCHING
/* Views of the collision grab routines CollisionGobjUpdatePushMotion and CollisionGobjUpdateModeGrab (claude_main_r12.c; prototype collision.c func_8006D9F4,
 * func_8006EABC): AUTHORED names. SfCdActiveDetector is the prototype's static inline CollisionInfoActiveDetector (the
 * grab detector, else the current one); SF_GB_HALVE is the prototype HALVE macro. */
typedef struct SfCdVec { int32_t vx, vy, vz, pad; } SfCdVec;
typedef struct SfCdDet {
    uint8_t opaque_00[60]; SfCdVec curPos; uint8_t opaque_4C[64]; SfCdVec nextDelta; uint8_t opaque_9C[160];
    SfCdVec unk13C; SfCdVec unk14C; SfCdVec unk15C; int32_t unk16C; void *records;
} SfCdDet;
typedef struct SfCdInfo { int32_t mode; uint8_t opaque_04[32]; SfCdDet *unk20; SfCdDet *push; SfCdDet *hold; uint8_t opaque_30[4]; SfCdDet *unk30; uint8_t opaque_38[8]; SfCdVec unk3C; } SfCdInfo;
typedef struct SfCdMove { SfCdVec curPos; uint8_t opaque_10[64]; SfCdVec nextDelta; uint8_t opaque_60[320]; SfCdInfo *coll; } SfCdMove;
typedef struct SfCdAnim { uint8_t opaque_00[10]; uint8_t flags0A; } SfCdAnim;
typedef struct SfCdGobj { uint8_t opaque_00[8]; SfCdAnim *anim; SfCdMove *move; } SfCdGobj;
static __inline SfCdDet *SfCdActiveDetector(SfCdInfo *info)
{
    SfCdDet *d = info->hold;

    if (d == NULL) {
        d = info->unk20;
    }
    return d;
}typedef struct SfGbVec { int32_t vx, vy, vz, pad; } SfGbVec;
typedef struct SfGbGrab {
    uint8_t opaque_00[8]; SfGbVec offset; int32_t duration; uint8_t follow; uint8_t opaque_1D[3];
    void (*callback)(void *obj, int32_t arg); int32_t arg; uint8_t keepTarget; uint8_t opaque_29[3];
    SfGbVec target; int32_t bone; SfGbVec start; int32_t ticks;
} SfGbGrab;
typedef struct SfGbDet { uint8_t opaque_00[60]; SfGbVec curPos; uint8_t opaque_4C[240]; SfGbVec unk13C; } SfGbDet;
typedef struct SfGbInfo { uint8_t opaque_00[8]; SfGbGrab *grab; uint8_t opaque_0C[32]; SfGbDet *hold; } SfGbInfo;
typedef struct SfGbAux { uint8_t opaque_00[124]; SfGbVec a; SfGbVec b; } SfGbAux;
typedef struct SfGbMove { SfGbVec curPos; uint8_t opaque_10[64]; SfGbVec nextDelta; uint8_t opaque_60[32]; uint8_t rotation[280]; SfGbAux *aux; uint8_t opaque_19C[4]; SfGbInfo *coll; } SfGbMove;
typedef struct SfGbFrame { uint8_t opaque_00[20]; int32_t pos[3]; } SfGbFrame;
typedef struct SfGbAnim { uint8_t opaque_00[24]; SfGbFrame **frames; } SfGbAnim;
typedef struct SfGbCas { uint8_t opaque_00[8]; uint8_t active; } SfGbCas;
typedef struct SfGbGobj { uint8_t opaque_00[8]; SfGbAnim *anim; SfGbMove *move; SfGbCas *cas; } SfGbGobj;
#define SF_GB_HALVE(x) ((x) >= 0 ? (x) >> 1 : -(-(x) >> 1))
#endif

#ifdef SF_PS1_MATCHING
/* Views of TargetCalcAimScore (claude_main_r12.c; prototype target.c func_80031F6C): AUTHORED names. */
typedef struct SfAvVec { int32_t vx, vy, vz, pad; } SfAvVec;
typedef struct SfAvTarget { int16_t targetId; uint8_t opaque_02[52]; int16_t facing; int16_t angleScore; } SfAvTarget;
typedef struct SfAvFrame { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfAvFrame;
typedef struct SfAvAnim { uint8_t opaque_00[12]; SfAvFrame *frame; } SfAvAnim;
typedef struct SfAvMove { SfAvVec pos; uint8_t opaque_10[16]; SfAvVec head; } SfAvMove;
typedef struct SfAvCas { uint32_t flags; } SfAvCas;
typedef struct SfAvGobj { uint8_t opaque_00[2]; int16_t id; uint8_t opaque_04[4]; SfAvAnim *anim; SfAvMove *move; SfAvCas *cas; SfAvTarget *target; uint8_t opaque_18[10]; uint8_t npcState; } SfAvGobj;
typedef struct SfAvInfo { uint8_t opaque_00[0x24]; union { uint8_t weapon; uint32_t flags; } w; uint8_t opaque_28[12]; SfAvGobj *runtime; uint8_t opaque_38[20]; } SfAvInfo;
typedef struct SfAvWeapon { uint8_t opaque_00[12]; uint32_t unk0 : 3; uint32_t kind : 3; uint8_t opaque_10[16]; } SfAvWeapon;
#endif

#ifdef SF_PS1_MATCHING
/* Radar views and helpers of the FORCED round-12 rows InterfacePlaceRadarHeading, InterfaceModeRadarAnimate, InterfacePlaceRadarBlip (claude_main_r12_forced.c; prototype interface.c func_8003E894, func_8004146C, func_8003C724): AUTHORED names. SfRdRadarXY is the prototype's static inline iRadarXY with its leftover block (FORCED, see below), SfRdPointAdd its iPointAdd, SfRdLevelScale its iLevelScale, SF_RD_XY/SF_RD_FIX12 its XY/FIX12 macros. */
typedef struct SfRdPoint { int16_t vx, vy; } SfRdPoint;
typedef union SfRdPointW { int32_t w; SfRdPoint p; } SfRdPointW;
typedef struct SfRdRect { int16_t x, y, w, h; } SfRdRect;
typedef struct SfRdPoly4 { int32_t link; int32_t unk04; uint32_t tag; int32_t color; int32_t xy[4]; int32_t unk20; } SfRdPoly4;
typedef struct SfRdPolyG3 { int32_t link; int32_t unk04; uint32_t tag; int32_t c0; int32_t xy0; int32_t c1; int32_t xy1; int32_t c2; int32_t xy2; } SfRdPolyG3;
typedef struct SfRdVec { int32_t vx, vy, vz, pad; } SfRdVec;
typedef struct SfRdMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfRdMatrix;
typedef struct SfRdAnim { uint8_t opaque_00[12]; SfRdMatrix *frame; } SfRdAnim;
typedef struct SfRdGobj { uint8_t opaque_00[8]; SfRdAnim *anim; } SfRdGobj;
#define SF_RD_FIX12(x) ((x) >= 0 ? (x) >> 12 : -(-(x) >> 12))
static __inline void SfRdPointAdd(SfRdPointW *pt, SfRdPointW *d)
{
    pt->p.vx += d->p.vx;
    pt->p.vy += d->p.vy;
}

typedef struct SfRdSV3 { int16_t x, y, z; } SfRdSV3;
typedef struct SfRdRows { SfRdSV3 r[3]; } SfRdRows;
typedef struct SfRdT3 { int32_t x, y, z; } SfRdT3;
typedef struct SfRdMat { SfRdRows rows; int16_t : 16; SfRdT3 t; } SfRdMat;
typedef union SfRdColor { uint8_t c[4]; uint32_t w; } SfRdColor;

/* FORCED: InterfaceMetersUpdate uses two color-sized shaping slots for the inlined
 * argument area and an empty constraint to keep the output pointer live.
 * Passing both colors by value at both sites grows the second frame offset. */
static inline uint32_t sfBlendHud(SfRdColor *from, SfRdColor *to, int32_t weight)
{
    SfRdColor argumentSlots[2];
    SfRdColor color;
    int32_t i, inverse = 256 - weight;
    uint8_t *out = color.c;

    __asm__("" : : "r"(out));
    color.c[3] = 0;
    for (i = 0; i < 3; ++i)
        color.c[i] = (weight * from->c[i] + inverse * to->c[i]) >> 8;
    return color.w;
}

static inline void SfRdRadarScale(SfRdMat *out)
{
    extern int16_t sfRdScaleH __asm__("sf_upstream_radar_horizontal_scale");
    extern int16_t sfRdScaleV __asm__("sf_upstream_radar_vertical_scale");
    extern SfRdSV3 SfRadarScaleRow2;
    extern const SfRdT3 SfRadarScaleOffset;
    SfRdMat tmp;
    SfRdRows rows;
    SfRdSV3 r0, r1;

    /* FORCED: block_barrier around row zero keeps the scale reads on
       opposite sides of its copy. The four shaping_local self-copies
       flush GCC 2.7's pending memory references before heading setup. */
    do {
        r0.x = sfRdScaleH;
        r0.y = 0;
        r0.z = 0;
    } while (0);
    rows.r[0] = r0;
    r1.x = 0;
    r1.y = 0;
    r1.z = sfRdScaleV;
    rows.r[1] = r1;
    rows.r[2] = SfRadarScaleRow2;
    tmp.rows = rows;
    tmp.t = SfRadarScaleOffset;
    tmp = tmp;
    tmp = tmp;
    tmp = tmp;
    tmp = tmp;
    *out = tmp;
}

static inline void SfRdStepColor(SfRdColor *cur, SfRdColor *want)
{
    int32_t c;
    for (c = 0; c < 3; c++) {
        if (want->c[c] < cur->c[c]) {
            want->c[c] = (want->c[c] < cur->c[c] - 10) ? cur->c[c] - 10 : want->c[c];
        } else {
            int32_t v = want->c[c];
            if (cur->c[c] + 10 < v)
                v = cur->c[c] + 10;
            want->c[c] = v;
        }
    }
}

static inline void SfRdFadeBox(SfRdPoly4 *box)
{
    SfRdColor cur, want;
    cur.w = box->color;
    want.w = 0x503028;
    SfRdStepColor(&cur, &want);
    box->color = want.w | 0x28000000;
}

static inline int32_t SfRdXYAdd(int32_t xy, int32_t d)
{
    SfRdPointW pt;
    int32_t delta;
    delta = d;
    pt.w = xy;
    SfRdPointAdd(&pt, (SfRdPointW *)&delta);
    return pt.w;
}

/* FORCED: InterfaceSetup's inlined origin leaves 16 frame bytes, not
   the eight used by SfRdRadarXY (UnfilteredSyphon iRadarOrigin). */
static inline int32_t SfRdRadarOrigin(void)
{
    SfRdPointW pt, center;
    pt.w = 0;
    center.w = SF_RADAR_CENTER_XY;
    SfRdPointAdd(&pt, &center);
    {
        uint8_t unused[16];
    }
    return pt.w;
}

static __inline int32_t SfRdRadarXY(int32_t xy)
{
    SfRdPointW pt;
    int32_t center;

    pt.w = xy;
    center = SF_RADAR_CENTER_XY;
    SfRdPointAdd(&pt, (SfRdPointW *)&center);
    {
        /* FORCED: (shaping_local) unused is never referenced; it only reserves the 8 dead bytes retail's callers keep in
           their frames after pt/center, as the prototype's leftover block in iRadarXY does (round 8: gcc 2.7 gives every
           declared aggregate a slot). Without it the radar rows differ only in the frame (253/259, 458/472, 337/410). */
        uint8_t unused[8];
    }
    return pt.w;
}typedef struct SfRdLine { int32_t link; int32_t unk04; uint32_t tag; int32_t color; int32_t xy0; int32_t xy1; } SfRdLine;
typedef struct SfRdMulti { uint8_t opaque_00[12]; } SfRdMulti;
#define SF_RD_XY(x, y) ((uint16_t)(x) | ((uint16_t)(y) << 16))
static __inline int32_t SfRdLevelScale(int32_t n, int32_t lvl)
{
    return n * lvl / 12;
}typedef struct SfRdPoly30 { int32_t link; int32_t unk04; uint32_t tag; int32_t c0; int32_t xy0; int32_t c1; int32_t xy1; int32_t c2; int32_t xy2; int32_t c3; int32_t xy3; int32_t unk2C; } SfRdPoly30;
typedef struct SfRdTarget { int16_t targetId; } SfRdTarget;
typedef struct SfRdPGobj { uint8_t opaque_00[20]; SfRdTarget *target; } SfRdPGobj;
#endif

#ifdef SF_PS1_MATCHING
/* Joystick turn helpers of the prototype joystick.c (JoyAngleToMatrixYXZ, JoyAngleToForward, JoyArctan,
 * JoyGobjIsStill), static inlines in the original unit; shared here so the PS1 matching unit of JoystickGobjTurn
 * (prototype JoystickGobjTurn) inlines them as the original did (their locals take the inline stack slots, the
 * arctangent result lives in memory, the still result is copied). SfJoyGobjIsStill has the retail test (type 5, 8
 * or 9; the prototype also tested CAS flag 2). AUTHORED names. */
typedef struct SfJtVec { int32_t vx, vy, vz, pad; } SfJtVec;
typedef struct SfJtSVec { int16_t vx, vy, vz, pad; } SfJtSVec;
typedef struct SfJtMat { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfJtMat;
typedef struct SfJtTurn { int32_t turnSpeedStill; int32_t turnSpeedMoving; uint8_t opaque_08[16]; SfJtVec vel; uint8_t opaque_28[4]; SfJtVec dir; int32_t type; } SfJtTurn;
typedef struct SfJtMove { uint8_t opaque_000[128]; SfJtVec rot; uint8_t opaque_090[16]; SfJtVec unkA0; uint8_t opaque_0B0[64]; SfJtVec unkF0; uint8_t opaque_100[152]; SfJtTurn *turn; } SfJtMove;
typedef struct SfJtCas { uint32_t flags; uint8_t opaque_04[4]; uint8_t active; } SfJtCas;
typedef struct SfJtGobj { uint8_t opaque_00[12]; SfJtMove *move; SfJtCas *cas; } SfJtGobj;
extern void SfJtRotMatrixYXZ(SfJtSVec *r, SfJtMat *m) __asm__("RotMatrixYXZ");

static __inline void SfJoyAngleToMatrixYXZ(SfJtVec *angle, SfJtMat *m)
{
    SfJtSVec r;

    r.vx = -angle->vx;
    r.vy = angle->vy;
    r.vz = -angle->vz;
    SfJtRotMatrixYXZ(&r, m);
    m->m[0][1] = -m->m[0][1];
    m->m[1][0] = -m->m[1][0];
    m->m[1][2] = -m->m[1][2];
    m->m[2][1] = -m->m[2][1];
}

/* Facing direction (matrix column 2) for YXZ angles. */
static __inline void SfJoyAngleToForward(SfJtVec *angle, SfJtVec *fwd)
{
    SfJtMat m;

    SfJoyAngleToMatrixYXZ(angle, &m);
    fwd->vx = m.m[0][2];
    fwd->vy = m.m[1][2];
    fwd->vz = m.m[2][2];
}

static __inline void SfJoyArctan(int32_t y, int32_t x, int32_t *out)
{
    *out = ratan2(y, x);
}

static __inline uint8_t SfJoyGobjIsStill(SfJtGobj *gobj)
{
    int32_t type = gobj->move->turn->type;
    int32_t still = 0;

    if (type == 5 || type == 8 || type == 9) {
        still = 1;
    }
    return still;
}
#endif
#ifdef SF_PS1_MATCHING
/* Joystick helpers for the PS1 matching unit of JoystickUpdateFacing (prototype joystick.c func_800389E0): the prototype
 * JoyAngleToMatrixYXZ / JoyAngleToForward again over the unit's own vector types, and JoyGobjIsStill split the way
 * retail inlines it (turn type 5/8/9 test, then CAS flag bit 1, each result copied).
 * FORCED: shaping_local - the split into SfJpTurnIsStill / SfJpCasIsStill and the int8_t still flag are authored to
 * reproduce retail's two result copies (the prototype's single uint8_t helper gives andi copies, 472/513 r13b05). */
typedef struct SfJpVec { int32_t vx, vy, vz, pad; } SfJpVec;
typedef struct SfJpCas { uint32_t flags; uint8_t pad04[4]; uint8_t active; } SfJpCas;
typedef struct SfJpCasBits { uint32_t grounded : 1; uint32_t still : 1; } SfJpCasBits;
typedef struct SfJpTurn { uint8_t pad00[0x18]; SfJpVec vel; uint8_t pad28[4]; SfJpVec dir; int32_t type; } SfJpTurn;
typedef struct SfJpColl { int32_t mode; } SfJpColl;
typedef struct SfJpMove { uint8_t pad000[0x198]; SfJpTurn *turn; uint8_t pad19C[4]; SfJpColl *coll; } SfJpMove;
typedef struct SfJpGobj { uint8_t pad00[12]; SfJpMove *move; SfJpCas *cas; } SfJpGobj;

typedef struct SfJpMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfJpMatrix;
typedef struct SfJpAngles { int16_t vx, vy, vz, pad; } SfJpAngles;
extern SfJpMatrix *sfJpRotMatrixYXZ(SfJpAngles *r, SfJpMatrix *m) __asm__("RotMatrixYXZ");

static __inline void SfJpAngleToMatrixYXZ(SfJpVec *angle, SfJpMatrix *m)
{
    SfJpAngles r;

    r.vx = -angle->vx;
    r.vy = angle->vy;
    r.vz = -angle->vz;
    sfJpRotMatrixYXZ(&r, m);
    m->m[0][1] = -m->m[0][1];
    m->m[1][0] = -m->m[1][0];
    m->m[1][2] = -m->m[1][2];
    m->m[2][1] = -m->m[2][1];
}

static __inline void SfJpAngleToForward(SfJpVec *angle, SfJpVec *fwd)
{
    SfJpMatrix m;

    SfJpAngleToMatrixYXZ(angle, &m);
    fwd->vx = m.m[0][2];
    fwd->vy = m.m[1][2];
    fwd->vz = m.m[2][2];
}

static __inline int32_t SfJpTurnIsStill(SfJpGobj *gobj)
{
    int32_t type = gobj->move->turn->type;
    int8_t still = 0;

    if (type == 5 || type == 8 || type == 9) {
        still = 1;
    }
    return still;
}

static __inline int32_t SfJpCasIsStill(SfJpGobj *gobj)
{
    return (gobj->cas->flags >> 1) & 1;
}

static __inline int32_t SfJpGobjIsStill(SfJpGobj *gobj)
{
    int8_t still = 0;

    if (SfJpTurnIsStill(gobj) || SfJpCasIsStill(gobj)) {
        still = 1;
    }
    return still;
}
#endif
#ifdef SF_PS1_MATCHING
/* Aim-tracking types and helpers for the PS1 matching unit of AnimateAimLimbsAtPoint (retail successor of the reconstruction's
 * animate.c func_80079950): the unit's own vector/matrix/slot views, angle macros and small inline helpers; library
 * routines are declared as sfAn_* asm-label aliases over these types. FORCED constructs in this block (counted in the
 * row's marker): AnimUse (address taken only for gcc 2.7.2 temp-slot promotion), AnimSetS32 (pointer store) and the
 * unusedA/unusedB padding pair in AnimMatrixFacing - each marked FORCED below. */
typedef struct AnimVec {
    int32_t vx, vy, vz, pad;
} AnimVec;

typedef struct AnimMatrix {
    /* 0x00 */ int16_t m[3][3];
    /* 0x12 */ int16_t pad;
    /* 0x14 */ int32_t t[3];
} AnimMatrix; /* size 0x20 */

typedef struct AnimMaster {
    /* 0x00 */ uint8_t unk00[0x28];
    /* 0x28 */ uint32_t flags;
} AnimMaster;

/* Hierarchy frame: local matrix plus a pointer to the world matrix */
typedef struct AnimFrame {
    /* 0x00 */ AnimMatrix local;
    /* 0x20 */ AnimMatrix *world;
} AnimFrame;

typedef struct AnimNode {
    /* 0x00 */ uint8_t unk00[8];
    /* 0x08 */ uint8_t flags;
    /* 0x09 */ uint8_t unk09[3];
    /* 0x0C */ AnimMatrix *frame;
    /* 0x10 */ AnimMaster *master;
    /* 0x14 */ int32_t unk14;
    /* 0x18 */ AnimFrame **bones;
    /* 0x1C */ uint8_t unk1C[8];
    /* 0x24 */ int16_t (*restRot)[4]; /* per-bone rest rotation */
} AnimNode;

/* Character state as seen by the animation code */
typedef struct AnimCharState {
    /* 0x00 */ uint32_t flags;
    /* 0x04 */ uint8_t unk04[4];
    /* 0x08 */ uint8_t action;
    /* 0x09 */ uint8_t weaponPose;
} AnimCharState;

/* Game object as seen by the animation code */
typedef struct AnimGobj {
    /* 0x00 */ uint8_t unk00[2];
    /* 0x02 */ int16_t objId; /* gameObjectsInfo index */
    /* 0x04 */ uint8_t unk04[4];
    /* 0x08 */ AnimNode *anim;
    /* 0x0C */ struct AnimRuntime *runtime;
    /* 0x10 */ AnimCharState *state;
    /* 0x14 */ int16_t *id; /* gameObjectsInfo index */
    /* 0x18 */ uint8_t unk18[0xA];
    /* 0x22 */ uint8_t unk22;
} AnimGobj;

/* Per-object animation request slot */
typedef struct AnimSlot {
    /* 0x00 */ uint8_t unk00;
    /* 0x01 */ uint8_t active;
    /* 0x04 */ AnimGobj *gobj;
    /* 0x08 */ uint8_t mode;
    /* 0x0C */ int32_t aimRequest;
    /* 0x10 */ uint8_t aimArg;
    /* 0x14 */ int32_t unk14;
    /* 0x18 */ AnimVec aimPoint;
    /* 0x28 */ int32_t aimType;
    /* 0x2C */ uint8_t aimTwoHanded;
    /* 0x30 */ AnimVec aimAngle;
    /* 0x40 */ uint8_t recoil;
    /* 0x44 */ int32_t recoilTime;
    /* 0x48 */ uint8_t hit;
    /* 0x4C */ int32_t hitTime;
    /* 0x50 */ AnimVec hitDir;
} AnimSlot; /* size 0x60 */

#define ANIM_SLOT_MAX 7

typedef struct AnimGameObjectInfo {
    /* 0x00 */ uint8_t unk00[0x24];
    /* 0x24 */ uint32_t flags24; /* low byte: object class */
    /* 0x28 */ uint8_t unk28[0xC];
    /* 0x34 */ void *runtime;
    /* 0x38 */ uint8_t unk38[0x14];
} AnimGameObjectInfo; /* size 0x4C */




extern const AnimVec SfAnimZeroVec;

typedef struct AnimSVec {
    int16_t vx, vy, vz, pad;
} AnimSVec;

void sfAn_RotMatrixYXZ(AnimSVec *r, AnimMatrix *m) __asm__("RotMatrixYXZ");
int32_t sfAn_ratan2(int32_t y, int32_t x) __asm__("ratan2");
void sfAn_EGSGeometryINT_VectorGetAngleFromXZPlane(AnimVec *v, AnimVec *angle) __asm__("EGSGeometryINT_VectorGetAngleFromXZPlane");
void sfAn_EGSFrameSetRotationMatrix(AnimFrame *frame, int32_t arg1, AnimMatrix *m) __asm__("EGSFrameSetRotationMatrix");

void sfAn_LOSGetGobjLOSTestPoint(void *runtime, AnimVec *out) __asm__("LOSGetGobjLOSTestPoint");
int32_t sfAn_EGSMathFIXMul(int32_t a, int32_t b) __asm__("EGSMathFIXMul");
void sfAn_GTEMath_VectorNormal(AnimVec *in, AnimVec *out) __asm__("GTEMath_VectorNormal");
void sfAn_EGSFrameSetRotationMatrixParent(AnimFrame *frame, AnimMatrix *m) __asm__("EGSFrameSetRotationMatrixParent");
void sfAn_EGSFrameSetPositionParent(AnimFrame *frame, AnimVec *pos) __asm__("EGSFrameSetPositionParent");
void sfAn_EGSFrameSetRotationParentYXZ(AnimFrame *frame, AnimVec *rot) __asm__("EGSFrameSetRotationParentYXZ");
void sfAn_EGSFrameSetMatrix(AnimFrame *frame, int32_t arg1, AnimMatrix *m) __asm__("EGSFrameSetMatrix");
void sfAn_EGSFrameUpdateHierarchy(AnimMatrix *frame) __asm__("EGSFrameUpdateHierarchy");
int sfAn_rand(void) __asm__("rand");

/* Per-character aim tracking state (gobj->runtime->aim) */
typedef struct AnimAimState {
    /* 0x00 */ uint8_t unk00[0xC4];
    /* 0xB4 */ int32_t tick[3];   /* sfAn_gSystemTick of the last spine / head / arm update */
    /* 0xD0 */ AnimVec extra[2];
    /* 0xF0 */ AnimVec ang[4]; /* smoothed spine, head, upper-arm and forearm angles */
} AnimAimState;

typedef struct AnimRuntime {
    /* 0x000 */ uint8_t unk000[0x198];
    /* 0x198 */ AnimAimState *aim;
} AnimRuntime;

enum {
    AIM_SPINE,
    AIM_HEAD,
    AIM_UPPER_ARM,
    AIM_FOREARM,
};

extern int32_t sfAn_gSystemTick __asm__("gSystemTick");

void sfAn_EGSFrameUpdateNode(AnimFrame *frame) __asm__("EGSFrameUpdateNode");
void sfAn_MulMatrix0(AnimMatrix *a, AnimMatrix *b, AnimMatrix *out) __asm__("MulMatrix0");
void sfAn_EGSGeometry_VectorReverseRotateYXZ(AnimVec *v, AnimVec *angle, AnimVec *out) __asm__("EGSGeometry_VectorReverseRotateYXZ");
void sfAn_EGSGeometryINT_GetXZDistancePoint2Point(AnimVec *a, AnimVec *b, int32_t *out) __asm__("EGSGeometryINT_GetXZDistancePoint2Point");
void sfAn_EGSGeometry_GetFuzzyDistancePoint2Point(AnimVec *a, AnimVec *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
void sfAn_EGSGeometry_VectorToRotationMatrix(AnimVec *v, int32_t arg1, AnimMatrix *m) __asm__("EGSGeometry_VectorToRotationMatrix");

#define WRAP_ANGLE(a)          \
    if ((a) > 0x800) {         \
        (a) -= 0x1000;         \
    } else if ((a) < -0x800) { \
        (a) += 0x1000;         \
    }

/* local matrix converted to the y-up coordinate system */
#define GET_MATRIX_YUP(in, out)                \
    {                                          \
        (out)->m[0][0] = (in)->m[0][0];        \
        (out)->m[0][1] = -(in)->m[0][1];       \
        (out)->m[0][2] = (in)->m[0][2];        \
        (out)->m[1][0] = -(in)->m[1][0];       \
        (out)->m[1][1] = (in)->m[1][1];        \
        (out)->m[1][2] = -(in)->m[1][2];       \
        (out)->m[2][0] = (in)->m[2][0];        \
        (out)->m[2][1] = -(in)->m[2][1];       \
        (out)->m[2][2] = (in)->m[2][2];        \
        (out)->t[0] = (in)->t[0];              \
        (out)->t[1] = -(in)->t[1];             \
        (out)->t[2] = (in)->t[2];              \
    }

/* translation of a matrix in y-up coordinates */
#define GET_POS_YUP(m, v)      \
    {                          \
        (v).vx = (m)->t[0];    \
        (v).vy = (m)->t[1];    \
        (v).vz = (m)->t[2];    \
        (v).vy = -(v).vy;      \
    }

#define GET_COLUMNS(mat, x, y, z) \
    {                             \
        (x).vx = (mat)->m[0][0];  \
        (x).vy = (mat)->m[1][0];  \
        (x).vz = (mat)->m[2][0];  \
        (y).vx = (mat)->m[0][1];  \
        (y).vy = (mat)->m[1][1];  \
        (y).vz = (mat)->m[2][1];  \
        (z).vx = (mat)->m[0][2];  \
        (z).vy = (mat)->m[1][2];  \
        (z).vz = (mat)->m[2][2];  \
    }

#define SET_COLUMNS(mat, x, y, z) \
    {                             \
        (mat)->m[0][0] = (x).vx;  \
        (mat)->m[1][0] = (x).vy;  \
        (mat)->m[2][0] = (x).vz;  \
        (mat)->m[0][1] = (y).vx;  \
        (mat)->m[1][1] = (y).vy;  \
        (mat)->m[2][1] = (y).vz;  \
        (mat)->m[0][2] = (z).vx;  \
        (mat)->m[1][2] = (z).vy;  \
        (mat)->m[2][2] = (z).vz;  \
    }

#define NEGATE_VEC(v)       \
    {                       \
        (v).vx = -(v).vx;   \
        (v).vy = -(v).vy;   \
        (v).vz = -(v).vz;   \
    }

/* d = a - b, each component wrapped to [-0x800, 0x800] */
#define ANGLE_SUB(d, a, b)          \
    {                               \
        (d).vx = (a).vx - (b).vx;   \
        WRAP_ANGLE((d).vx);         \
        (d).vy = (a).vy - (b).vy;   \
        WRAP_ANGLE((d).vy);         \
        (d).vz = (a).vz - (b).vz;   \
        WRAP_ANGLE((d).vz);         \
    }

/* d = a + b, each component wrapped to [-0x800, 0x800] */
#define ANGLE_ADD(d, a, b)          \
    {                               \
        (d).vx = (a).vx + (b).vx;   \
        WRAP_ANGLE((d).vx);         \
        (d).vy = (a).vy + (b).vy;   \
        WRAP_ANGLE((d).vy);         \
        (d).vz = (a).vz + (b).vz;   \
        WRAP_ANGLE((d).vz);         \
    }

#define CLAMP(x, lo, hi)  \
    if ((x) < (lo)) {     \
        (x) = (lo);       \
    } else if ((x) > (hi)) { \
        (x) = (hi);       \
    }

/* arithmetic shift rounding toward zero */
#define SHIFT_DOWN(x, n) ((x) >= 0 ? (x) >> (n) : -(-(x) >> (n)))

#define ANGLE_TO_DEG(a) SHIFT_DOWN((a) * 360, 12)
#define DEG_TO_ANGLE(d) ((d) * 4096 / 360)
#define SF_AN_MIN(a, b) ((a) < (b) ? (a) : (b))
#define SF_AN_MAX(a, b) ((a) > (b) ? (a) : (b))

/* *out = dot product of v with (x, y, z) */
static __inline void AnimDotVec(AnimVec *v, int32_t x, int32_t y, int32_t z, int32_t *out) {
    *out = x * v->vx + y * v->vy + z * v->vz;
}

/* Euler (y-up) angles to a rotation matrix */
static __inline void AnimRotMatrix(AnimVec *ang, AnimMatrix *m) {
    AnimSVec r;

    r.vx = -ang->vx;
    r.vy = ang->vy;
    r.vz = -ang->vz;
    sfAn_RotMatrixYXZ(&r, m);
    m->m[0][1] = -m->m[0][1];
    m->m[1][0] = -m->m[1][0];
    m->m[1][2] = -m->m[1][2];
    m->m[2][1] = -m->m[2][1];
}

/* rotate 180 degrees about y: negate the x and z axes */
static __inline void AnimMatrixFlipXZ(AnimMatrix *m) {
    AnimVec x, y, z;

    GET_COLUMNS(m, x, y, z);
    NEGATE_VEC(x);
    NEGATE_VEC(z);
    SET_COLUMNS(m, x, y, z);
}

/* permute the axes into an arm bone's frame */
static __inline void AnimMatrixToArm(AnimMatrix *m) {
    AnimVec x, y, z;

    GET_COLUMNS(m, x, y, z);
    NEGATE_VEC(y);
    NEGATE_VEC(z);
    SET_COLUMNS(m, y, z, x);
}

static __inline void AnimMatrixFromArm(AnimMatrix *m) {
    AnimVec x, y, z;

    GET_COLUMNS(m, x, y, z);
    NEGATE_VEC(x);
    NEGATE_VEC(y);
    SET_COLUMNS(m, z, x, y);
}

/* permute the axes into the hand bone's frame */
static __inline void AnimMatrixToHand(AnimMatrix *m) {
    AnimVec x, y, z;

    GET_COLUMNS(m, x, y, z);
    NEGATE_VEC(x);
    NEGATE_VEC(z);
    SET_COLUMNS(m, y, z, x);
}

static __inline void AnimMatrixFromHand(AnimMatrix *m) {
    AnimVec x, y, z;

    GET_COLUMNS(m, x, y, z);
    NEGATE_VEC(y);
    NEGATE_VEC(z);
    SET_COLUMNS(m, z, x, y);
}

/* heading/pitch of the matrix z axis */
static __inline void AnimMatrixFacing(AnimMatrix *m, AnimVec *ang) {
    AnimVec z;
    AnimVec unusedA, unusedB; /* FORCED: shaping_local - unused padding pair: retail's inline frame here is 48 bytes */

    z.vx = m->m[0][2];
    z.vy = m->m[1][2];
    z.vz = m->m[2][2];
    ang->vy = sfAn_ratan2(z.vx, z.vz);
    sfAn_EGSGeometryINT_VectorGetAngleFromXZPlane(&z, ang);
    ang->vz = 0;
}

/* full YXZ euler angles of a matrix */
static __inline void AnimMatrixAngles(AnimMatrix *m, AnimVec *ang) {
    AnimVec x, z, y;

    x.vx = m->m[0][0];
    x.vy = m->m[1][0];
    x.vz = m->m[2][0];
    y.vx = m->m[0][1];
    y.vy = m->m[1][1];
    y.vz = m->m[2][1];
    z.vx = m->m[0][2];
    z.vy = m->m[1][2];
    z.vz = m->m[2][2];
    ang->vy = sfAn_ratan2(z.vx, z.vz);
    sfAn_EGSGeometryINT_VectorGetAngleFromXZPlane(&z, ang);
    ang->vz = 0;
    sfAn_EGSGeometry_VectorReverseRotateYXZ(&x, ang, &x);
    ang->vz = sfAn_ratan2(x.vy, x.vx);
}

/* FORCED: shaping_local - store through a pointer (scalar MEM) so the scheduler may sink it under the next load */
static __inline void AnimSetS32(int32_t *p, int32_t v) {
    *p = v;
}

/* FORCED: shaping_local - AnimUse only takes a vector's address so gcc 2.7.2 promotes its temp slot outward (frame layout) */
static __inline void AnimUse(AnimVec *v) {
    (void)v;
}

/* vector from a bone to the aim point */
#define AIM_DELTA(bone, pos, delta, target)   \
    {                                         \
        GET_POS_YUP(&(bone)->local, pos);     \
        (delta).vx = (target)->vx - (pos).vx; \
        (delta).vy = (target)->vy - (pos).vy; \
        (delta).vz = (target)->vz - (pos).vz; \
    }

/* heading/pitch of a vector */
#define VECTOR_ANGLES(v, ang)                                   \
    {                                                           \
        (ang).vy = sfAn_ratan2((v).vx, (v).vz);                      \
        sfAn_EGSGeometryINT_VectorGetAngleFromXZPlane(&(v), &(ang)); \
        (ang).vz = 0;                                           \
    }

#define AIM_ANGLES(bone, pos, delta, ang, target) \
    {                                             \
        AIM_DELTA(bone, pos, delta, target);      \
        VECTOR_ANGLES(delta, ang);                \
    }
/*
 * Aim tracking for the simple (non-scratchpad) animation mode: turns the
 * spine, head and arms of a character towards slot->aimPoint, smoothing the
 * angles kept in gobj->runtime->aim, and reacts to recoil and hits.
 *
 * The code shape is pinned by gcc 2.7.2 temp-slot behaviour (function.c): block locals and
 * inline-function frames are temp slots freed at block end; the allocator takes the first
 * exact-size free slot, else splits the smallest larger one, merging adjacent free slots; a
 * slot whose address is taken is promoted one block level outward at each statement end, so
 * it outlives its block. The AnimUse()/AnimSetS32() calls, the doubly/triply nested blocks, the
 * pad AnimVecs and the block-local x/y/z column swaps all exist to reproduce the original
 * 0x380 frame; use tools/nm/slottrace.py to see the allocation order. The empty asm uses of
 * spine/root raise their global-alloc priority (they get lower s-regs than upperArm), the
 * volatile asm after `crouched = 0` pins that store before the first lw, and AnimMatrixFacing
 * has two dummy locals so its inline frame is 48 bytes like the original's.
 */
#endif
#ifdef SF_PS1_MATCHING
/* SortHMDs (SortHMDs, egshmd.c) record views: HMD object, its info/position, the HMD sort list, the camera,
 * ordering tables, infrared images and the point-source slots. SfColorMax clamps a light colour component. */
typedef struct SfHmdPos { uint8_t pad0[4]; int16_t r, g, b; int16_t level; uint8_t pad12[6]; int16_t fade; } SfHmdPos;
typedef struct SfHmdInfo { uint8_t pad0[32]; uint32_t *hmd; uint32_t *hmdNear; uint32_t flags; } SfHmdInfo;
typedef struct SfHmdObj { uint8_t pad0[8]; uint8_t flags8, flags9, flags10, flags11; void *matrix; SfHmdInfo *info; uint16_t id; uint8_t pad22[2]; void *p24; SfHmdPos *pos; uint8_t pad32[4]; void *p36; } SfHmdObj;
typedef struct SfHmdList { SfHmdObj *obj; uint8_t pad4[4]; struct SfHmdList *next; } SfHmdList;
typedef struct SfHmdCamera { uint8_t pad0[6]; uint16_t flags; uint8_t pad8; uint8_t sniper; } SfHmdCamera;
typedef struct SfHmdOT { uint32_t length; uint32_t *org; uint32_t offset; uint32_t point; uint32_t *tag; } SfHmdOT;
typedef struct SfHmdImage { uint8_t pad0[4]; uint8_t *start; uint8_t *cur; uint8_t *base; uint8_t *packets[6]; int32_t depth[6]; int32_t count; } SfHmdImage;
typedef struct SfHmdPointSource { uint8_t pad0[8]; SfHmdObj *active; uint8_t pad12[28]; SfHmdObj *obj; } SfHmdPointSource;
typedef struct SfHmdText { char c[7]; } SfHmdText;
typedef struct SfHmdSniffer { uint8_t pad0[16]; SfHmdInfo *info; } SfHmdSniffer;
static inline int SfColorMax(int c) { if (c >= 4096) c = 4095; return c; }

typedef struct SfNpcPickVec { int32_t vx, vy, vz; uint32_t : 32; } SfNpcPickVec;
extern void sfNpVectorNormal_(SfNpcPickVec *in, SfNpcPickVec *out) __asm__("GTEMath_VectorNormal");
static inline void SfNpcPickVecDiffFlatNorm(SfNpcPickVec *out, SfNpcPickVec *a, SfNpcPickVec *b)
{
    out->vx = a->vx - b->vx;
    out->vy = a->vy - b->vy;
    out->vz = a->vz - b->vz;
    out->vy = 0;
    sfNpVectorNormal_(out, out);
}
static inline int32_t SfNpcPickVecDotXZ(SfNpcPickVec *a, SfNpcPickVec *b)
{
    return a->vx * b->vx + a->vz * b->vz;
}

/* Movement pass 5: partial US views. The caller passes the original movement
 * pointer separately; it is not interchangeable with a later gobj->move. */
typedef struct SfFeVec { int32_t x, y, z, pad; } SfFeVec;
typedef struct SfFeCm {
    uint8_t pad0[44]; SfFeVec turn;
    uint8_t pad3C[96]; int32_t lookX, lookY, lookZ;
    uint8_t padA8[140]; uint8_t shadow;
} SfFeCm;
typedef struct SfFeMove {
    uint8_t pad0[36]; int32_t velY;
    uint8_t pad28[92]; int32_t rotY;
    uint8_t pad88[76]; int32_t deltaY;
    uint8_t padD8[56]; int32_t floor;
    uint8_t pad114[24]; int32_t top;
    uint8_t pad130[100]; uint32_t edgeFlags;
    SfFeCm *charMove;
    int32_t pad19C;
    int32_t *friendly;
} SfFeMove;
typedef struct SfFeCas { uint32_t flags; uint8_t pad4[4]; uint8_t active; } SfFeCas;
typedef struct SfFeModel { uint8_t pad0[40]; uint32_t flags; } SfFeModel;
typedef struct SfFeInfo { uint8_t pad0[8]; uint8_t flags; uint8_t pad9[7]; SfFeModel *model; } SfFeInfo;
typedef struct SfFeGobj {
    int16_t pad0, id;
    int32_t pad4;
    SfFeInfo *info;
    SfFeMove *move;
    SfFeCas *cas;
} SfFeGobj;

static inline void sfFeAngle(int32_t x, int32_t z, int32_t *angle)
{
    extern int32_t sfFeAtan(int32_t y, int32_t x) __asm__("ratan2");
    *angle = sfFeAtan(x, z);
}

static inline uint8_t sfFeHolding(SfFeGobj *gobj, SfFeMove *move, uint8_t *ctl)
{
    uint32_t mask = 0x400000;
    int32_t hold = 0;
    do {} while (0);

    if ((gobj->info->model->flags & mask) && ((gobj->info->flags & 0x10) || move == NULL)) {
        hold = 1;
    } else if (ctl[256]) {
        hold = 1;
    }
    return hold;
}

static inline void sfFeTurnTowards(SfFeGobj *gobj, SfFeVec *v, uint8_t mode)
{
    extern int32_t sfFeInterp(int32_t cur, int32_t target, int32_t speed, uint8_t mode,
                              int32_t *step, int32_t *remain) __asm__("EGSGeometry_AngleInterpolate");
    SfFeVec dir = *v;
    int32_t speed, target, step, remain;

    if (dir.x != 0 || dir.y != 0 || dir.z != 0) {
        if (gobj->cas->active == 8) {
            speed = 284;
            mode = 0;
        } else {
            speed = 113;
            mode = 0;
        }
        sfFeAngle(dir.x, dir.z, &target);
        sfFeInterp(gobj->move->rotY, target, speed, mode, &step, &remain);
        gobj->move->deltaY = (uint32_t)step << 12;
    }
}
#endif
#endif
