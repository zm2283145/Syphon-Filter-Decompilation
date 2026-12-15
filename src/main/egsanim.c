/* SF1 unit: claude_main_r4 part 4 of 19 */
/* 0x800D8B9C: FindMasterAnim (prototype MAP name; UnfilteredSyphon egsanim.c). Initialises the master tables on first use, looks the model up in masterAnimTMDs (up to maxMasterAnims entries) and otherwise allocates a 120-byte master (flags, -1 at +0x74, HMD registration for flag 0x400000) and appends it; clears the master's model pointers and links it into the animation when one is given. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail object layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void *FindMasterAnim(void *model, int32_t anim, uint32_t flags)
{
    typedef struct SfMaster {
        uint8_t pad00[32];
        void *model;
        void *detailModel;
        uint32_t flags;
        int32_t unk2C;
        uint8_t pad30[68];
        int32_t unk74;
    } SfMaster;
    typedef struct SfMasterUser {
        uint8_t pad00[16];
        SfMaster *master;
    } SfMasterUser;
    extern int16_t SfHalf_801165CA;
    int32_t idx;
    int32_t i;
    SfMaster *master;

    idx = -1;
    if (SfHalf_801165CA == -1)
        InitMasters();
    if ((int32_t)model != idx) {
        for (i = 0; i < maxMasterAnims; i++) {
            if (masterAnimTMDs[i] == 0)
                break;
            if (masterAnimTMDs[i] == (int32_t)model) {
                idx = i;
                break;
            }
        }
    }
    if (idx == -1) {
        idx = SfHalf_801165CA;
        master = EGSMemMalloc(120);
        masterAnims[SfHalf_801165CA] = (int32_t)master;
        masterAnimTMDs[SfHalf_801165CA++] = (int32_t)model;
        master->flags = flags;
        master->unk74 = -1;
        if (flags & 0x400000)
            EGSDisplayRegisterHMD(model);
    }
    master = (SfMaster *)masterAnims[idx];
    master->model = 0;
    master->detailModel = 0;
    master->unk2C = 0;
    if (anim != 0)
        ((SfMasterUser *)anim)->master = master;
    return master;
}
#endif


/* SF1 unit: egs_anim_b part 1 of 5 */
#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"
#ifdef _MSC_VER
#pragma warning(disable: 4244) /* narrowing stores mirror the original halfword/byte writes */
#endif

/* Retail MAIN animation/display routines shared with Syphon Filter 2 (main-b batch 15):
 * EGSAnimSimpleCreate, DoSortHMD, EGSDisplayHAStart3 and EGSTextureCreateSprite (SIPHON.MAP
 * names). Located by the compiled SF2-source search and written with SF1 declarations;
 * EGSDisplayHAStart3 keeps SF1's (void *, void *, ...) prototype and views the first two
 * parameters through local macros so the register allocation stays that of the original. */

int32_t EGSAnimSimpleCreate(SfAddress model, SfAddress source, uint32_t flags, uint8_t **out)
{
    uint8_t *master;

    if (model == 0) {
        return 1;
    }
    *out = (uint8_t *)EGSMemMalloc(28);
    master = (uint8_t *)FindMasterAnim((void *)(uintptr_t)model, (int32_t)(uintptr_t)*out, flags);
    *(uint8_t **)(*out + 16) = master;
    if (!(flags & 0x1000000)) {
        EGSAnimInitBox((SfAnimDetailOwner *)master, (void *)(uintptr_t)model);
    }
    *(SfAddress *)(master + 32) = model;
    (*out)[8] = 0;
    (*out)[9] = 64;
    (*out)[10] = 0;
    (*out)[11] = 0;
    *(SfAddress *)(*out + 12) = source;
    *(SfAddress *)(*out + 0) = 0;
    *(SfAddress *)(*out + 4) = 0;
    *(int16_t *)(*out + 20) = 0;
    *(SfAddress *)(*out + 24) = 0;
    return 0;
}


/* SF1 unit: egs_misc_b part 9 of 28 */
SfMasterAnim *EGSAnimCreateMasterAnim(void *source, uint32_t flags)
{
    SfMasterAnim *master;

    if (source == 0)
        return 0;
    master = FindMasterAnim(source, 0, flags);
    if ((flags & 0x1000000) == 0)
        EGSAnimInitBox((SfAnimDetailOwner *)master, source);
    master->source_20 = source;
    return master;
}


/* SF1 unit: animation */
#include "sf/recovered.h"

int32_t EGSAnimGetFrame(const SfAnim *animation, SfAddress *frame)
{
    if (animation == NULL)
        return 1;
    *frame = animation->frame;
    return 0;
}

int32_t EGSAnimGetBox(const SfAnim *animation, uint32_t reserved, SfBounds *output)
{
#ifdef SF_PS1_MATCHING
    const SfOffset4 *source = (const SfOffset4 *)(uintptr_t)animation->bounds;
    SfOffset4 *destination = (SfOffset4 *)output;
    (void)reserved;
    destination[0] = source[0];
    destination[1] = source[1];
#else
    const volatile uint32_t *source = (const volatile uint32_t *)(uintptr_t)animation->bounds;
    volatile uint32_t *destination = output->word;
    uint32_t a, b, c, d;
    (void)reserved;
    /* The two 16-byte groups are sequential. A single 32-byte copy would
     * change behavior for overlapping source and output buffers. */
    a = source[0]; b = source[1];
    c = source[2]; d = source[3];
    destination[0] = a; destination[1] = b;
    destination[2] = c; destination[3] = d;
    a = source[4]; b = source[5];
    c = source[6]; d = source[7];
    destination[4] = a; destination[5] = b;
    destination[6] = c; destination[7] = d;
#endif
    return 0;
}

int32_t EGSAnimSetBox(const SfAnim *animation, uint32_t reserved, const SfBounds *input)
{
#ifdef SF_PS1_MATCHING
    const SfOffset4 *source = (const SfOffset4 *)input;
    SfOffset4 *destination = (SfOffset4 *)(uintptr_t)animation->bounds;
    (void)reserved;
    destination[0] = source[0];
    destination[1] = source[1];
#else
    volatile uint32_t *destination = (volatile uint32_t *)(uintptr_t)animation->bounds;
    const volatile uint32_t *source = input->word;
    uint32_t a, b, c, d;
    (void)reserved;
    a = source[0]; b = source[1];
    c = source[2]; d = source[3];
    destination[0] = a; destination[1] = b;
    destination[2] = c; destination[3] = d;
    a = source[4]; b = source[5];
    c = source[6]; d = source[7];
    destination[4] = a; destination[5] = b;
    destination[6] = c; destination[7] = d;
#endif
    return 0;
}

/* SF1 unit: egs_ports_b part 5 of 10 */
int32_t EGSAnimInitBox(SfAnimDetailOwner *owner, void *definition)
{
    int32_t *box = (int32_t *)owner;
    int16_t *def = (int16_t *)definition;
    uint32_t flags = box[10];

    if (flags & 0x4000000) {
        box[0] = def[5];
        box[1] = def[6];
        box[2] = def[7];
        box[4] = def[8];
        box[5] = def[9];
        box[6] = def[10];
    } else if (flags & 0x1000000) {
        EGSDisplayGetSectorBox(def, box);
    }
    return 0;
}


/* SF1 unit: egs_misc_b part 2 of 28 */
int32_t EGSAnimHideDetailDef(SfAnimDetail *detail)
{
    detail->flags &= ~4;
    return EGSAnimInitBox(detail->owner, detail->owner->box);
}

int32_t EGSAnimShowDetailDef(SfAnimDetail *detail)
{
    SfAnimDetailOwner *owner = detail->owner;

    if (owner->detail_box == 0)
        EGSDebugAssert(1, 0, SfEgsanimSourceFile, 419);
    detail->flags |= 4;
    return EGSAnimInitBox(owner, owner->detail_box);
}


/* SF1 unit: claude_main_r2 part 8 of 8 */
/* 0x800D9054: InitMasters (prototype MAP name). Allocates the master animation TMD and animation tables for maxMasterAnims entries, clears the count and the TMD table. Match-main round 2, reconstructed from the US retail executable. */
void InitMasters(void)
{
    extern int16_t SfHalf_801165CA;
    int16_t i;

    masterAnimTMDs = (int32_t *)EGSMemMalloc(maxMasterAnims * 4);
    masterAnims = (int32_t *)EGSMemMalloc(maxMasterAnims * 4);
    SfHalf_801165CA = 0;
    for (i = 0; i < maxMasterAnims; i++)
        masterAnimTMDs[i] = 0;
}

/* SF1 unit: egs_misc_b part 4 of 28 */
int32_t EGSAnimGetTransformedZ(SfAnimTransform *anim)
{
    if (anim == 0)
        return -1;
    EGSDisplaySetupGTE(anim->frame_0c);
    return EGSFastCalculateZ(0, 0, 0);
}


/* SF1 unit: counterpart_matches part 42 of 127 */
/* 0x800D9110: EGSAnimHMDCreate (prototype MAP name). Allocates an HMD animation and its state, binds the master animation with
   the default bounding box and links the model animations. */
int32_t EGSAnimHMDCreate(void *model, int32_t animations, int32_t unused, uint8_t shaded, void **out, int32_t link)
{
    typedef struct { int32_t x, y, z, pad; } SfHmdBoxCorner;
    typedef struct {
        SfHmdBoxCorner min;
        SfHmdBoxCorner max;
        uint32_t opaque20[2];
        uint32_t flags;
    } SfHmdMaster;
    typedef struct {
        uint32_t word0;
        int16_t scale[3];
        int16_t pad0a;
        int16_t rotation[3];
        int16_t pad12;
    } SfHmdState;
    typedef struct {
        uint32_t word0;
        uint32_t word4;
        uint8_t byte8;
        uint8_t intensity;
        uint8_t byte10;
        uint8_t byte11;
        void *frame;
        SfHmdMaster *master;
        int16_t half20;
        int16_t half22;
        uint32_t word24;
        SfHmdState *hmd;
        uint32_t opaque20[2];
        uint32_t word40;
    } SfHmdAnim;
    extern SfHmdBoxCorner SfHmdDefaultBoxMin;
    extern SfHmdBoxCorner SfHmdDefaultBoxMax;
    extern void EGSAnimHMDLink(SfHmdAnim *anim, void *model, int32_t animations, int32_t link);
    SfHmdAnim *anim;
    SfHmdState *hmd;
    SfHmdMaster *master;

    (void)unused;
    anim = EGSMemMalloc(sizeof(SfHmdAnim));
    hmd = EGSMemMalloc(sizeof(SfHmdState));
    master = FindMasterAnim(model, (int32_t)(uintptr_t)anim, 0x400000);
    if (!shaded)
        master->flags |= 0x2000000;
    master->min = SfHmdDefaultBoxMin;
    master->max = SfHmdDefaultBoxMax;
    EGSFrameCreateWithNode(&anim->frame, 0);
    anim->intensity = 128;
    anim->word0 = 0;
    anim->word4 = 0;
    anim->byte8 = 0;
    anim->byte10 = 0;
    anim->byte11 = 0;
    anim->master = master;
    anim->half20 = 0;
    anim->half22 = 0;
    anim->word40 = 0;
    hmd->scale[2] = 500;
    hmd->scale[1] = 500;
    hmd->scale[0] = 500;
    hmd->rotation[2] = 0;
    hmd->rotation[1] = 0;
    hmd->rotation[0] = 0;
    hmd->word0 = 0;
    anim->hmd = hmd;
    EGSAnimHMDLink(anim, model, animations, link);
    *out = anim;
    return 0;
}


/* SF1 unit: egs_ports_b2 part 9 of 10 */
/* EGSAnimHMDLinkModel (SIPHON.MAP; SF2 match): find tmd in the zero-terminated masterAnimTMDs list (at most
 * maxMasterAnims entries) and link the matching masterAnims entry into the anim (+16); 0, or 15 when not found. */
int32_t EGSAnimHMDLinkModel(uint8_t *anim, int32_t tmd)
{
    struct anim_hmd { int32_t pad[4]; int32_t model; };
    int32_t i;
    int16_t count = maxMasterAnims;

    for (i = 0; i < count; i++) {
        if (masterAnimTMDs[i] == 0)
            break;
        if (masterAnimTMDs[i] == tmd) {
            ((struct anim_hmd *)anim)->model = masterAnims[i];
            return 0;
        }
    }
    return 15;
}


