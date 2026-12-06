/* Claude match-main round 4 (2026-12-06): MAIN routines reconstructed from US retail SCUS_942.40.
   Kept in its own translation unit so block-scope views do not collide with the earlier rounds. */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x800DF084: EGSFileOpenPC (prototype MAP name; UnfilteredSyphon egsfile.c). Joins directory and name into an 80-byte path, cuts it at the ';' version mark (asserting egsfile.c line 298 when there is none) and opens it through EGSFileOpen with the CD flag byte SfByte_80116606 cleared around the call. The directory keeps the int32_t parameter type of the existing EGSHogOpenPC caller. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail object layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t EGSFileOpenPC(int32_t dir, const char *name, uint32_t *file)
{
    extern char *strcat(char *dest, const char *src);
    extern uint8_t SfByte_80116606;
    char path[80];
    char *end;
    int32_t result;

    strcpy(path, (const char *)(uintptr_t)dir);
    strcat(path, name);
    end = strchr(path, ';');
    if (end == 0)
        sf_ui_assert(1, 0, SfEgsfileSourceFile, 298);
    *end = '\0';
    SfByte_80116606 = 0;
    result = EGSFileOpen(path, file);
    SfByte_80116606 = 1;
    return result;
}
#endif

/* 0x8004FBA0: sub_8004FBA0 (prototype MAP name ParticleFire; UnfilteredSyphon particle.c; kept under its existing binding name used by LIGHTObjDispatch and the counterpart callers). Seeds the smoke life colour (grey 0x808080 for a negative colour), sets gParticleSmokeSize 16 and spawns a type-2 burst through iParticleExplosion (owner, position, radius; flag 1 unless both red and green are zero); a created group gets the fade word 0x80000000 | r<<16 | g<<8 | b with each channel clamped to 254. Returns the group. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail object layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
uint8_t *sub_8004FBA0(int32_t owner, int32_t *position, int32_t radius, int32_t color, int32_t red, int32_t green, int32_t blue)
{
    typedef struct SfPfGroup {
        uint32_t fade;
    } SfPfGroup;
    extern int32_t gParticleSmokeSize;
    extern uint8_t *iParticleExplosion(int32_t unused, int32_t *pos, int32_t count, int32_t type, int32_t id, int32_t size, int32_t range);
    int32_t flag = 1;
    uint8_t *group;

    if (red == 0)
        flag = green == 0;
    if (color < 0)
        ParticleInitLifeColorNoInfrared(16, 0x808080);
    else
        ParticleInitLifeColorNoInfrared(16, color);
    gParticleSmokeSize = 16;
    group = iParticleExplosion(owner, position, 2, flag, 666, radius, 0);
    if (group != 0) {
        if (red >= 255)
            red = 254;
        if (green >= 255)
            green = 254;
        if (blue >= 255)
            blue = 254;
        ((SfPfGroup *)group)->fade = 0x80000000 | ((red & 0xFF) << 16) | ((green & 0xFF) << 8) | (blue & 0xFF);
    }
    return group;
}
#endif

/* 0x8006CE48: SysPlayWpnSnd (prototype MAP name; UnfilteredSyphon sound.c). Plays song+variant of a song block with its note detuned by rand()%3-1 (GetSoundNote/SetSoundNote around SysPlaySong) and then resets the note. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail object layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void SysPlayWpnSnd(int32_t type, int32_t song, void *source, int32_t variant)
{
    extern int32_t SfSongHandles[];
    extern int32_t SysPlaySong(int32_t channel, int32_t song, void *gobj, int32_t flags);
    int32_t id = song + variant;
    int16_t note;
    int32_t n;
    int32_t m;

    note = GetSoundNote((void *)SfSongHandles[type], id, -1);
    n = rand();
    m = note;
    {
        int32_t d = n % 3 - 1;

        SetSoundNote((void *)SfSongHandles[type], id, m + d, 0, 0);
    }
    SysPlaySong(type, id, source, 0);
    SetSoundNote((void *)SfSongHandles[type], id, -1, 0, 0);
}
#endif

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

/* 0x800C7D8C: EGSDisplayBuildPoly4FT (prototype MAP name; UnfilteredSyphon egsdisp.c). Builds a textured POLY_FT4 packet (length 9, code 0x2C) from four packed xy words, a colour and a texture: tpage through GetTPage, u/v from the texture position within its page (scaled by the colour mode), the CLUT word and the far texture corner. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail object layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void EGSDisplayBuildPoly4FT(uint8_t *prim, uint32_t xy0, uint32_t xy1, uint32_t xy2, uint32_t xy3, uint32_t color, uint8_t *texture, int32_t abr)
{
    typedef struct SfFt4 {
        uint32_t pad00;
        uint32_t tag;
        uint32_t len;
        uint32_t code;
        uint32_t xy0;
        uint8_t u0;
        uint8_t v0;
        uint16_t clut;
        uint32_t xy1;
        uint8_t u1;
        uint8_t v1;
        uint16_t tpage;
        uint32_t xy2;
        uint8_t u2;
        uint8_t v2;
        uint16_t pad26;
        uint32_t xy3;
        uint8_t u3;
        uint8_t v3;
        uint16_t pad2E;
    } SfFt4;
    typedef struct SfFtTex {
        uint8_t pad00[12];
        uint32_t pmode;
        int16_t px;
        int16_t py;
        uint16_t pw;
        uint16_t ph;
        uint8_t pad18[4];
        uint16_t cx;
        uint16_t cy;
    } SfFtTex;
    SfFt4 *p = (SfFt4 *)prim;
    SfFtTex *tex = (SfFtTex *)texture;
    int32_t mode;
    int32_t shift;
    int32_t tpage;
    int32_t py;
    int32_t w;
    int32_t h;
    int32_t uEnd;
    int32_t vEnd;
    int32_t u;
    int32_t v;

    p->tag = 0;
    p->len = 0x09000000;
    p->xy0 = xy0;
    p->xy1 = xy1;
    p->xy2 = xy2;
    p->code = color | 0x2C000000;
    p->xy3 = xy3;
    mode = tex->pmode & 3;
    shift = 0;
    if (mode == 0) {
        shift = 2;
    } else if (mode == 1) {
        shift = 1;
    }
    tpage = (uint16_t)GetTPage(mode, abr, tex->px, tex->py);
    if (tpage < 16) {
        u = (tex->px - (tpage << 6)) << shift;
    } else {
        u = (tex->px - ((tpage - 16) << 6)) << shift;
    }
    py = tex->py;
    if (py < 0x100) {
        v = py;
    } else {
        v = py - 0x100;
    }
    w = (tex->pw << shift) - 1;
    h = tex->ph - 1;
    p->u0 = u;
    p->v0 = v;
    p->clut = (tex->cy << 6) | ((tex->cx >> 4) & 0x3F);
    p->v1 = v;
    p->tpage = tpage;
    p->u2 = u;
    uEnd = u + w;
    vEnd = v + h;
    p->u1 = uEnd;
    p->v2 = vEnd;
    p->u3 = uEnd;
    p->v3 = vEnd;
}
#endif

/* 0x8002BDC0: ObjectSetSectorLighting (prototype MAP name; UnfilteredSyphon object.c). For the light sector of a terrain sector that has a light array, re-applies the sector light of every active (state 4), unhidden object by its reference id, killing the animated light instead for types 20, 40, 109 and 52; returns 9. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail object layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t ObjectSetSectorLighting(int32_t sector)
{
    typedef struct SfSlDisplay {
        uint8_t pad00[32];
        int32_t lightSector;
    } SfSlDisplay;
    typedef struct SfSlModel {
        uint8_t pad00[16];
        SfSlDisplay *display;
    } SfSlModel;
    typedef struct SfSlSector {
        SfSlModel *model;
        uint8_t pad04[56];
    } SfSlSector;
    typedef struct SfSlObj {
        uint8_t flags0;
        uint8_t pad01;
        int16_t id;
        uint8_t pad04[30];
        uint8_t npcState;
    } SfSlObj;
    typedef struct SfSlInfo {
        int32_t type;
        uint8_t pad04[44];
        int32_t refId;
        SfSlObj *runtime;
        uint8_t pad38[20];
    } SfSlInfo;
    typedef struct SfSlModelInfo {
        int16_t kind;
        uint8_t pad02[18];
    } SfSlModelInfo;
    extern int32_t gTerrSectorCount;
    extern uint8_t *gTerrSector;
    extern void EGSDisplaySectorLight(uint32_t sector, int32_t light, uint8_t on);
    extern void EGSDisplayKillAnimatedLight(uint32_t sector, int32_t light);
#ifdef SF_PS1_MATCHING
    extern SfSlInfo *sfSlInfos __asm__("gameObjectsInfo");
    extern SfSlModelInfo *sfSlModels __asm__("gameObjectsModelInfo");
#define SF_SL_INFOS sfSlInfos
#define SF_SL_MODELS sfSlModels
#else
#define SF_SL_INFOS ((SfSlInfo *)(void *)gameObjectsInfo)
#define SF_SL_MODELS ((SfSlModelInfo *)(void *)gameObjectsModelInfo)
#endif
    SfSlSector *ts;
    int32_t lightSector;
    int32_t i;
    SfSlObj *gobj;
    int32_t type;
    int16_t ref;

    if (sector < gTerrSectorCount && sector >= 0) {
        ts = &((SfSlSector *)gTerrSector)[sector];
    } else {
        ts = 0;
    }
    lightSector = ts->model->display->lightSector;
    if (EGSDisplayGetSectorLightArray(lightSector)) {
        for (i = 0; i < gLevelGameObjCount; i++) {
            gobj = SF_SL_INFOS[i].runtime;
            if (gobj != 0 && gobj->npcState == 4 && !(gobj->flags0 & 2)) {
                type = i == 666 ? 666 : SF_SL_MODELS[SF_SL_INFOS[i].type].kind;
                ref = SF_SL_INFOS[gobj->id].refId;
                if (type != 20 && type != 40 && type != 109 && type != 52) {
                    EGSDisplaySectorLight(lightSector, ref, 0);
                } else {
                    EGSDisplayKillAnimatedLight(lightSector, ref);
                }
            }
        }
    }
#undef SF_SL_INFOS
#undef SF_SL_MODELS
    return 9;
}
#endif

/* 0x8008D6E8: sub_8008D6E8 (prototype and demo MAP name KeyDroppedByNPC; UnfilteredSyphon pickup.c; kept under its existing binding name used by AUTOPICKUPObjDispatch). Drops the key referenced by a dying NPC: copies the NPC's third frame matrix into the key's level record, flattens it, normalises it, places it on the floor below the NPC, makes it the key's frame, clears the hidden detail bit and posts activation message 6. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail object layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void sub_8008D6E8(uint8_t *npcObj)
{
    typedef struct SfKdMatrix {
        int16_t m[3][3];
        int16_t pad;
        int32_t t[3];
    } SfKdMatrix;
    typedef struct SfKdAnim {
        uint8_t unk00[12];
        SfKdMatrix *frame;
        uint8_t pad10[8];
        SfKdMatrix **frames;
    } SfKdAnim;
    typedef struct SfKdMove {
        uint8_t pad000[300];
        int32_t unk12C;
    } SfKdMove;
    typedef struct SfKdObj {
        union {
            uint32_t word;
            struct {
                uint8_t flags0;
                uint8_t pad01;
                int16_t id;
            } b;
        } u;
        uint8_t pad04[4];
        SfKdAnim *anim;
        SfKdMove *move;
    } SfKdObj;
    typedef struct SfKdInfo {
        int32_t type;
        SfKdMatrix matrix;
        uint8_t pad24[12];
        int32_t refId;
        uint8_t pad34[24];
    } SfKdInfo;
    typedef struct SfKdVec {
        int32_t vx;
        int32_t vy;
        int32_t vz;
    } SfKdVec;
#ifdef SF_PS1_MATCHING
    extern SfKdInfo *sfKdInfos __asm__("gameObjectsInfo");
#define SF_KD_INFOS sfKdInfos
#else
#define SF_KD_INFOS ((SfKdInfo *)(void *)gameObjectsInfo)
#endif
    extern uint8_t *ObjectMatchToRefID(int16_t refID, int16_t type);
    SfKdObj *npc = (SfKdObj *)npcObj;
    SfKdVec pos;
    SfKdObj *key;
    SfKdInfo *info;
    int32_t ref = SF_KD_INFOS[npc->u.b.id].refId;

    if (ref != -1) {
        key = (SfKdObj *)ObjectMatchToRefID(ref, 99);
        if (key->u.b.id != npc->u.b.id && !(key->u.word & 0x22)) {
            key->u.b.flags0 |= 2;
            SF_KD_INFOS[key->u.b.id].matrix = *npc->anim->frames[2];
            info = &SF_KD_INFOS[key->u.b.id];
            info->matrix.m[0][0] = 0;
            info->matrix.m[2][0] = 0;
            info->matrix.m[1][1] = 0;
            info->matrix.m[1][2] = 0;
            MatrixNormal_0(&info->matrix, &info->matrix);
            info->matrix.t[1] = -(npc->move->unk12C + 40);
            key->anim->frame = &info->matrix;
            pos.vx = info->matrix.t[0];
            pos.vy = -info->matrix.t[1];
            pos.vz = info->matrix.t[2];
            EGSFrameSetPosition((SfFrame *)key->anim->frame, 0, (const SfVector3 *)&pos);
            key->anim->unk00[8] &= ~8;
            SysPostMessage(6, 5, key->u.b.id, key->u.b.id, 0, 0, 0, 0);
        }
    }
#undef SF_KD_INFOS
}
#endif

/* 0x800CD35C: EGSDisplaySetAlternateViewpoint (prototype MAP name; UnfilteredSyphon egsdisp.c). Mirrors the given matrix (negating its x and z columns), installs it as the alternate view coordinate (SfData_8013C5D8, view SfData_801311F0), stores the resulting world-screen matrix in SfData_8012DB60, then restores the matrix and stores the second world-screen matrix in SfData_8012FD48, resetting the GTE to the identity each time. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail object layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void EGSDisplaySetAlternateViewpoint(uint8_t *matrix)
{
    typedef struct SfAvMatrix {
        int16_t m[3][3];
        int16_t pad;
        int32_t t[3];
    } SfAvMatrix;
    typedef struct SfAvCoord {
        uint32_t flg;
        SfAvMatrix coord;
    } SfAvCoord;
    extern SfAvCoord SfData_8013C5D8;
    extern uint8_t SfData_801311F0[];
    extern SfAvMatrix SfData_8012FD48;
    extern SfAvMatrix SfData_8012DB60;
    extern SfAvMatrix GsWSMATRIX;
    SfAvMatrix *m = (SfAvMatrix *)matrix;

    SfData_8013C5D8.flg = 0;
    m->m[0][2] = -m->m[0][2];
    m->m[1][2] = -m->m[1][2];
    m->m[2][2] = -m->m[2][2];
    m->m[0][0] = -m->m[0][0];
    m->m[1][0] = -m->m[1][0];
    m->m[2][0] = -m->m[2][0];
    SfData_8013C5D8.coord = *m;
    GsSetView2(SfData_801311F0);
    EGSDisplaySetupGTE(&gEGSIdentityMatrix);
    SfData_8012DB60 = GsWSMATRIX;
    m->m[0][2] = -m->m[0][2];
    m->m[1][2] = -m->m[1][2];
    m->m[2][2] = -m->m[2][2];
    m->m[0][0] = -m->m[0][0];
    m->m[1][0] = -m->m[1][0];
    m->m[2][0] = -m->m[2][0];
    SfData_8013C5D8.coord = *m;
    GsSetView2(SfData_801311F0);
    SfData_8012FD48 = GsWSMATRIX;
    EGSDisplaySetupGTE(&gEGSIdentityMatrix);
}
#endif

/* 0x800CBF44: EGSAnimHMDLink (prototype MAP name; UnfilteredSyphon egsdisp.c). Links an HMD model to a display animation: marks the model hierarchical, and unless the HMD already has a frame cache allocates one frame per block (per copy, or once for the animation), sets each frame from the block's matrix and parents it to its parent block or the root frame. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail object layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void EGSAnimHMDLink(uint8_t *animPtr, uint8_t *model, void *anims, int32_t copies)
{
    typedef struct SfHlMatrix {
        int16_t m[3][3];
        int16_t pad;
        int32_t t[3];
    } SfHlMatrix;
    typedef struct SfHlBlock {
        int32_t size;
        uint8_t pad04[12];
        int16_t m[9];
        int16_t t[3];
        uint8_t pad28[16];
        int16_t parent;
        int16_t pad3A;
        SfFrame *frame;
    } SfHlBlock;
    typedef struct SfHlEntry {
        void *owner;
        SfFrame **model;
        void *rot;
        uint8_t pad0C[48];
    } SfHlEntry;
    typedef struct SfHlList {
        int32_t count;
        SfHlEntry *entries;
    } SfHlList;
    typedef struct SfHlHeader {
        int32_t id;
        int32_t numBlocks;
        int32_t primOffset;
        uint8_t pad0C[4];
        SfHlList *cache;
    } SfHlHeader;
    typedef struct SfHlModel {
        uint8_t pad00[32];
        SfHlHeader *info;
        uint8_t pad24[4];
        uint32_t flags;
        void *anims;
    } SfHlModel;
    typedef struct SfHlAnim {
        uint8_t pad00[12];
        SfFrame *frame;
        SfHlModel *model;
        uint8_t pad14[4];
        void *unk18;
        uint8_t pad1C[4];
        void *haList;
        void *rot;
    } SfHlAnim;
#define anim ((SfHlAnim *)animPtr)
    SfHlHeader *hmd = (SfHlHeader *)model;
    SfFrame *root = anim->frame;
    SfHlMatrix m;
    SfHlList *list;
    SfHlEntry *entries;
    SfHlEntry *e;
    SfFrame **frames;
    SfHlBlock *blk;
    SfFrame *parent;
    int32_t i;
    int32_t j;

    anim->model->info = hmd;
    anim->model->flags |= 0x400000;
    anim->unk18 = 0;
    anim->rot = 0;
    if (copies == 0 || hmd->cache == 0) {
        list = EGSMemMalloc(8);
        entries = EGSMemMalloc(copies * sizeof(SfHlEntry));
        if (copies != 0) {
            list->count = copies;
            list->entries = entries;
            hmd->cache = list;
        }
        for (i = 0; copies != 0 ? i < copies : i <= 0; i++) {
            frames = EGSMemMalloc(hmd->numBlocks * 4);
            if (copies != 0) {
                e = &entries[i];
                e->owner = 0;
                e->model = frames;
                e->rot = EGSMemMalloc(hmd->numBlocks * 8);
            } else {
                anim->unk18 = frames;
                anim->rot = EGSMemMalloc(hmd->numBlocks * 8);
            }
            blk = (SfHlBlock *)(hmd->primOffset * 4 + (int32_t)hmd + 0x24);
            for (j = 0; j < hmd->numBlocks; j++) {
                m.m[0][0] = blk->m[0];
                m.m[1][0] = blk->m[1];
                m.m[2][0] = blk->m[2];
                m.m[0][1] = blk->m[3];
                m.m[1][1] = blk->m[4];
                m.m[2][1] = blk->m[5];
                m.m[0][2] = blk->m[6];
                m.m[1][2] = blk->m[7];
                m.m[2][2] = blk->m[8];
                m.t[0] = blk->t[0];
                m.t[1] = blk->t[1];
                m.t[2] = blk->t[2];
                EGSFrameCreateWithNode((void **)&frames[j], 0);
                blk->frame = frames[j];
                EGSFrameSetMatrixParent(frames[j], &m);
                blk = (SfHlBlock *)((int32_t)blk + blk->size);
            }
            blk = (SfHlBlock *)(hmd->primOffset * 4 + (int32_t)hmd + 0x24);
            for (j = 0; j < hmd->numBlocks; j++) {
                if (blk->parent >= 0) {
                    parent = frames[blk->parent];
                } else {
                    parent = root;
                }
                EGSFrameLinkParent(frames[j], parent);
                blk = (SfHlBlock *)((int32_t)blk + blk->size);
            }
        }
    } else {
        anim->unk18 = 0;
        anim->rot = 0;
    }
    anim->model->anims = anims;
    anim->haList = 0;
#undef anim
}
#endif

/* 0x8002254C: PhysicsGobjRegisterForce (prototype MAP name; UnfilteredSyphon physics.c). Adds a force to an object's movement velocity, divided by the mass (EGSMathFIXDiv) unless the mass is 0x1000 or not positive; returns 0 without movement. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail object layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t PhysicsGobjRegisterForce(uint8_t *gobj, int32_t *force)
{
    typedef struct SfPfMove {
        uint8_t pad000[112];
        int32_t vel[3];
        uint8_t pad07C[136];
        int32_t mass;
    } SfPfMove;
    typedef struct SfPfObj {
        uint8_t pad00[12];
        SfPfMove *move;
    } SfPfObj;
    extern int32_t EGSMathFIXDiv(int32_t a, int32_t b);
#define obj ((SfPfObj *)gobj)
    int32_t accel[3];
    int32_t *v;
    int32_t mass;

    if (obj == 0 || obj->move == 0)
        return 0;
    mass = obj->move->mass;
    if (mass > 0 && mass != 0x1000) {
        v = &accel[0];
        v[0] = EGSMathFIXDiv(force[0], mass);
        v[1] = EGSMathFIXDiv(force[1], mass);
        v[2] = EGSMathFIXDiv(force[2], mass);
        obj->move->vel[0] += accel[0];
        obj->move->vel[1] += accel[1];
        obj->move->vel[2] += accel[2];
    } else {
        obj->move->vel[0] += force[0];
        obj->move->vel[1] += force[1];
        obj->move->vel[2] += force[2];
    }
    return 1;
#undef obj
}
#endif

/* 0x8002BF74: iObjectFindNearbyLight (prototype MAP name; UnfilteredSyphon object.c). Returns an object of the given type within fuzzy distance 128 of the object: first among the camera display's object animations (id flag 0x2000), then among all level objects; NULL when none. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail object layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
uint8_t *iObjectFindNearbyLight(uint8_t *gobjPtr, int32_t type)
{
    typedef struct SfFlVec {
        int32_t vx;
        int32_t vy;
        int32_t vz;
    } SfFlVec;
    typedef struct SfFlFrame {
        uint8_t pad00[20];
        SfFlVec pos;
    } SfFlFrame;
    typedef struct SfFlAnim {
        uint8_t pad00[12];
        SfFlFrame *frame;
        uint8_t pad10[4];
        uint16_t id;
    } SfFlAnim;
    typedef struct SfFlNode {
        SfFlAnim *anim;
        uint8_t pad04[4];
        struct SfFlNode *next;
    } SfFlNode;
    typedef struct SfFlDisplay {
        uint8_t pad00[140];
        SfFlNode *anims;
    } SfFlDisplay;
    typedef struct SfFlObj {
        uint8_t pad00[2];
        int16_t id;
        uint8_t pad04[4];
        SfFlAnim *anim;
    } SfFlObj;
    typedef struct SfFlInfo {
        int32_t type;
        uint8_t pad04[48];
        SfFlObj *runtime;
        uint8_t pad38[20];
    } SfFlInfo;
    typedef struct SfFlModel {
        int16_t kind;
        uint8_t pad02[18];
    } SfFlModel;
    extern SfFlInfo *sfFlInfos __asm__("gameObjectsInfo");
    extern SfFlModel *sfFlModels __asm__("gameObjectsModelInfo");
#define gobj ((SfFlObj *)gobjPtr)
#define SF_FL_TYPE(i) ((i) == 666 ? 666 : sfFlModels[sfFlInfos[i].type].kind)
    SfFlVec pos;
    SfFlVec other;
    SfFlDisplay *display;
    int32_t dist;
    SfFlNode *node;
    SfFlFrame *frame;
    uint16_t id;
    SfFlObj *found;
    int32_t i;
    int16_t idx;

    pos.vx = gobj->anim->frame->pos.vx;
    pos.vy = gobj->anim->frame->pos.vy;
    pos.vz = gobj->anim->frame->pos.vz;
    pos.vy = -pos.vy;
    CameraGetDisplay(gCamera, (SfAddress *)&display);
    for (node = display->anims; node != 0; node = node->next) {
        id = node->anim->id;
        frame = node->anim->frame;
        if (id & 0x2000) {
            idx = id & 0x3FF;
            if (gobj->id != idx && SF_FL_TYPE(idx) == type) {
                found = sfFlInfos[idx].runtime;
                other.vx = frame->pos.vx;
                other.vy = frame->pos.vy;
                other.vz = frame->pos.vz;
                other.vy = -other.vy;
                EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)&other, (uint32_t)(uintptr_t)&pos, (uint32_t)(uintptr_t)&dist);
                if (dist < 0x80) {
                    return (uint8_t *)found;
                }
            }
        }
    }
    for (i = 0; i < gLevelGameObjCount; i++) {
        found = sfFlInfos[i].runtime;
        if (found != 0 && i != gobj->id && SF_FL_TYPE(i) == type) {
            other.vx = found->anim->frame->pos.vx;
            other.vy = found->anim->frame->pos.vy;
            other.vz = found->anim->frame->pos.vz;
            other.vy = -other.vy;
            EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)&other, (uint32_t)(uintptr_t)&pos, (uint32_t)(uintptr_t)&dist);
            if (dist < 0x80) {
                return (uint8_t *)found;
            }
        }
    }
    return 0;
#undef gobj
#undef SF_FL_TYPE
}
#endif

/* 0x80055298: ParticleUpdateLineMeter (prototype MAP name; UnfilteredSyphon particle.c). Line-meter particle update: walks the group's particles in SfParticlePool, follows the group's object (flag 0x10000), projects the particle before and after ParticleUpdateMovement into the line primitive (depth biased by the group), frees particles that died or left the screen, and sets the line colours (white flash every 16 ticks for flag 2, halved second colour for 0x400, semi-transparency for 0x200). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail object layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void ParticleUpdateLineMeter(uint8_t *group)
{
    typedef struct SfLmVec {
        int32_t vx;
        int32_t vy;
        int32_t vz;
        int32_t pad;
    } SfLmVec;
    typedef struct SfLmGroup {
        uint32_t fade;
        uint32_t flags;
        uint8_t pad08[12];
        int16_t gobjId;
        uint8_t pad16[8];
        int16_t head;
        uint8_t pad20[6];
        int8_t unk26;
    } SfLmGroup;
    typedef struct SfLmLine {
        uint32_t tag;
        int32_t z;
        uint32_t pad08;
        union {
            uint32_t word;
            struct {
                uint8_t r;
                uint8_t g;
                uint8_t b;
                uint8_t code;
            } c;
        } rgbc0;
        uint32_t xy0;
        uint32_t rgb1;
        uint32_t xy1;
    } SfLmLine;
    typedef struct SfLmParticle {
        SfLmVec pos;
        SfLmVec vel;
        int32_t color;
        int16_t state;
        int16_t next;
        uint8_t prim[64];
    } SfLmParticle;
    typedef struct SfLmMove {
        SfLmVec pos;
        SfLmVec vel;
    } SfLmMove;
    typedef struct SfLmObj {
        uint8_t pad00[12];
        SfLmMove *move;
    } SfLmObj;
    typedef struct SfLmInfo {
        int32_t type;
        uint8_t pad04[48];
        SfLmObj *runtime;
        uint8_t pad38[20];
    } SfLmInfo;
    extern SfLmInfo *sfLmInfos __asm__("gameObjectsInfo");
    extern SfLmParticle SfParticlePool[];
    extern uint32_t gSystemTick;
    extern void ParticleFree(void *owner, void *particle, int32_t prev, int32_t index);
    extern void EGSDisplayTransformWorldToScreen(const void *world, int32_t *screen);
    extern int32_t ParticleUpdateMovement(uint8_t *group, void *particle);
#define g ((SfLmGroup *)group)
    SfLmVec screen;
    int32_t prev = 0;
    int32_t i = g->head;
    int32_t next;
    SfLmParticle *p;
    SfLmLine *line;
    SfLmMove *move;
    int32_t depth;
    int32_t bias;
    uint32_t color;

    while (i >= 0) {
        p = &SfParticlePool[i];
        next = p->next;
        if (g->flags & 0x10000) {
            move = sfLmInfos[g->gobjId].runtime->move;
            p->pos.vx += move->vel.vx >> 13;
            p->pos.vy += move->vel.vy >> 13;
            p->pos.vz += move->vel.vz >> 13;
        }
        EGSDisplayTransformWorldToScreen(&p->pos, &screen.vx);
        line = (SfLmLine *)p->prim;
        if (screen.vz <= 0 || !ParticleUpdateMovement(group, p)) {
            goto free;
        }
        line->xy1 = (uint16_t)screen.vx - (screen.vy << 16);
        depth = (screen.vz >> 2) - (screen.vz >> 4);
        depth += (bias = g->unk26 - 16);
        if (depth >= 0) {
            line->z = depth;
        } else {
            line->z = 0;
        }
        EGSDisplayTransformWorldToScreen(&p->pos, &screen.vx);
        if (screen.vz <= 0) {
        free:
            ParticleFree(group, p, prev, i);
            i = next;
        } else {
            color = p->color;
            if ((g->flags & 2) && !((gSystemTick + i) & 0xF)) {
                color = 0xFFFFFF;
            }
            line->xy0 = (uint16_t)screen.vx - (screen.vy << 16);
            if (color & 0xFF000000) {
                line->rgbc0.word = (color & 0xFFFFFF) | 0x50000000;
            } else {
                line->rgbc0.word = color | 0x50000000;
            }
            if (g->flags & 0x400) {
                line->rgb1 = (uint32_t)(p->color & 0xFEFEFE) >> 1;
            } else {
                line->rgb1 = p->color;
            }
            prev = i;
            if (g->flags & 0x200) {
                line->rgbc0.c.code |= 2;
            }
            i = next;
        }
    }
#undef g
}
#endif

/* 0x80051E08: particleGlassTexture (prototype MAP name; UnfilteredSyphon particle.c). Maps three glass-pane vertices to texture u/v within the current glass texture (SfHalf_80116750..80116774: tpage, clut, origin, size and pane extent) and stores the CLUT and tpage words of the polygon. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail object layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void particleGlassTexture(uint8_t *polyPtr, int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t x2, int32_t y2)
{
    typedef struct SfGtUV {
        uint8_t u;
        uint8_t v;
        uint16_t attr;
    } SfGtUV;
    typedef struct SfGtPoly {
        uint8_t pad00[20];
        SfGtUV uv0;
        uint8_t pad18[4];
        SfGtUV uv1;
        uint8_t pad20[4];
        SfGtUV uv2;
    } SfGtPoly;
    extern int16_t SfHalf_80116750;
    extern int16_t SfHalf_80116754;
    extern int16_t SfHalf_80116758;
    extern int16_t SfHalf_8011675C;
    extern int16_t SfHalf_80116760;
    extern int16_t SfHalf_80116764;
    extern int16_t SfHalf_80116768;
    extern int16_t SfHalf_8011676C;
    extern int16_t SfHalf_80116770;
    extern int16_t SfHalf_80116774;
#define poly ((SfGtPoly *)polyPtr)
    SfGtUV *uv;
    int32_t page;
    int32_t u;
    int32_t v;

    u = SfHalf_80116758 + (x0 - SfHalf_80116768) * SfHalf_80116760 / SfHalf_80116770;
    v = SfHalf_8011675C + SfHalf_80116764 - (y0 - SfHalf_8011676C) * SfHalf_80116764 / SfHalf_80116774;
    uv = &poly->uv0;
    page = SfHalf_80116750 & 0x1F;
    uv->u = (u - (page < 16 ? page << 6 : (page - 16) << 6)) * 2;
    uv->v = v;
    uv->attr = SfHalf_80116754;
    u = SfHalf_80116758 + (x1 - SfHalf_80116768) * SfHalf_80116760 / SfHalf_80116770;
    v = SfHalf_8011675C + SfHalf_80116764 - (y1 - SfHalf_8011676C) * SfHalf_80116764 / SfHalf_80116774;
    uv = &poly->uv1;
    uv->u = (u - (page < 16 ? page << 6 : (page - 16) << 6)) * 2;
    uv->v = v;
    uv->attr = SfHalf_80116750;
    u = SfHalf_80116758 + (x2 - SfHalf_80116768) * SfHalf_80116760 / SfHalf_80116770;
    v = SfHalf_8011675C + SfHalf_80116764 - (y2 - SfHalf_8011676C) * SfHalf_80116764 / SfHalf_80116774;
    uv = &poly->uv2;
    uv->u = (u - (page < 16 ? page << 6 : (page - 16) << 6)) * 2;
    uv->v = v;
#undef poly
}
#endif

/* 0x800CCDD0: EGSDisplayRegisterDamage (prototype MAP name; UnfilteredSyphon egsdisp.c). Takes the next of the 60 damage decals (wrapping gDamagePolyPtr, re-initialising the pool when the D_80116514 flag is set), stores owner, UVs and CLUT/tpage of the texture, and builds the decal quad around the hit position from two normalised cross products of the direction and the surface normal (scaled by 1/512, or 1/256 for owner 666). The px term is kept in a temporary as retail orders the or of 0x80 there. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail object layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void EGSDisplayRegisterDamage(void *posPtr, void *dirPtr, void *normalPtr, void *texPtr, void *ownerPtr)
{
    typedef struct SfRdVec {
        int32_t vx;
        int32_t vy;
        int32_t vz;
        int32_t pad;
    } SfRdVec;
    typedef struct SfRdSVec {
        int16_t vx;
        int16_t vy;
        int16_t vz;
        int16_t pad;
    } SfRdSVec;
    typedef struct SfRdPoly {
        SfRdSVec v[4];
        int32_t active;
        void *owner;
        int32_t uv[4];
    } SfRdPoly;
    typedef struct SfRdTex {
        uint8_t pad00[16];
        uint16_t px;
        uint16_t py;
        uint16_t pw;
        uint16_t ph;
        uint8_t pad18[4];
        uint16_t cx;
        int16_t cy;
    } SfRdTex;
    extern int32_t sfRdPtr __asm__("gDamagePolyPtr");
    extern SfRdPoly sfRdPolys[] __asm__("gDamagePolys");
    extern uint8_t D_80116514;
#define pos ((SfRdVec *)posPtr)
#define dir ((SfRdVec *)dirPtr)
#define normal ((SfRdVec *)normalPtr)
#define tex ((SfRdTex *)texPtr)
#define ownerId ((int32_t)ownerPtr)
    SfRdVec a;
    SfRdVec b;
    SfRdPoly *d;
    int32_t shift;
    int32_t u;
    int32_t w;
    uint16_t py;
    int16_t h;
    int32_t v;
    int32_t t;
    int32_t x;
    int32_t s;
    int32_t tp;

    d = &sfRdPolys[sfRdPtr++];
    shift = 9;
    u = tex->px & 0x3F;
    w = tex->pw * 2 - 1;
    py = tex->py;
    h = tex->ph - 1;
    if (ownerId == 666) {
        shift = 8;
    }
    if (D_80116514) {
        InitDamagePolys();
        D_80116514 = 0;
    }
    if (sfRdPtr == 60) {
        sfRdPtr = 0;
    }
    d->active = 1;
    d->owner = ownerPtr;
    t = ((tex->cy << 6) | ((tex->cx >> 4) & 0x3F)) << 16;
    v = py & 0xFF;
    d->uv[0] = t + (v << 8) + u * 2;
    x = ((v + h) << 8) + u * 2;
    tp = ((tex->px & 0x3FF) >> 6) | 0x80;
    s = ((((py >> 4) & 0x10) | tp | ((py & 0x200) * 4)) << 16) + (v << 8) + u * 2
        + (int16_t)w;
    d->uv[2] = x;
    d->uv[3] = x + (int16_t)w;
    d->uv[1] = s;
    OuterProduct12(dir, normal, &a);
    if (a.vx == 0 && a.vy == 0 && a.vz == 0) {
        OuterProduct12(dir, pos, &a);
    }
    GTEMath_VectorNormal((uint32_t)&a, (uint32_t)&a);
    OuterProduct12(&a, dir, &b);
    GTEMath_VectorNormal((uint32_t)&b, (uint32_t)&b);
    a.vx >>= shift;
    a.vy >>= shift;
    a.vz >>= shift;
    b.vx >>= shift;
    b.vy >>= shift;
    b.vz >>= shift;
    d->v[0].vx = pos->vx - a.vx + b.vx;
    d->v[0].vy = -(pos->vy - a.vy + b.vy);
    d->v[0].vz = pos->vz - a.vz + b.vz;
    d->v[1].vx = pos->vx + a.vx + b.vx;
    d->v[1].vy = -(pos->vy + a.vy + b.vy);
    d->v[1].vz = pos->vz + a.vz + b.vz;
    d->v[2].vx = pos->vx + a.vx - b.vx;
    d->v[2].vy = -(pos->vy + a.vy - b.vy);
    d->v[2].vz = pos->vz + a.vz - b.vz;
    d->v[3].vx = pos->vx - a.vx - b.vx;
    d->v[3].vy = -(pos->vy - a.vy - b.vy);
    d->v[3].vz = pos->vz - a.vz - b.vz;
#undef pos
#undef dir
#undef normal
#undef tex
#undef ownerId
}
#endif

/* 0x800BF158: SoundRegisterMIDI (prototype MAP name; UnfilteredSyphon snddrv.c). Registers a MIDI description in the next free gMIDIDesc slot of its sound block's VAB: opens it with SsSeqOpen (type 0) or SsSepOpen (numSeqs sequences) and installs SoundSeqCallback as mark callback; returns 0 without block or slot. Retail ends at 0x800BF288 (jr ra); the 328-byte inventory span also held ClearVABsResolvedFlag. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail object layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t SoundRegisterMIDI(uint8_t *desc)
{
    typedef struct SfRmBlock {
        uint8_t pad00[8];
        int32_t vabId;
    } SfRmBlock;
    typedef struct SfRmDesc {
        uint8_t pad00[4];
        int16_t type;
        int16_t numSeqs;
        int32_t blockId;
        int16_t seq;
        int16_t pad0E;
        uint8_t data[4];
    } SfRmDesc;
    extern SfRmDesc *sfRmDescs[] __asm__("gMIDIDesc");
    extern int16_t SsSeqOpen(void *data, int16_t vab);
    extern int16_t SsSepOpen(void *data, int16_t vab, int16_t numSeqs);
    extern void SsSetMarkCallback(int16_t seq, int16_t sep, int32_t (*func)(int16_t, int16_t, int16_t));
#define midi ((SfRmDesc *)desc)
    SfRmBlock *block = (SfRmBlock *)FindSoundBlockByID(midi->blockId);
    int32_t vab;
    int16_t slot;
    int32_t i;

    if (block == 0) {
        return 0;
    }
    vab = block->vabId;
    slot = NextFreeMIDI();
    if (slot == -1) {
        return 0;
    }
    sfRmDescs[slot] = midi;
    if (midi->type == 0) {
        sfRmDescs[slot]->seq = SsSeqOpen(midi->data, vab);
        SsSetMarkCallback(sfRmDescs[slot]->seq, 0, SoundSeqCallback);
        return 1;
    }
    sfRmDescs[slot]->seq = SsSepOpen(midi->data, vab, midi->numSeqs);
    for (i = 0; i < midi->numSeqs; i++) {
        SsSetMarkCallback(sfRmDescs[slot]->seq, i, SoundSeqCallback);
    }
    return 1;
#undef midi
}
#endif

/* 0x800BF288: ClearVABsResolvedFlag (prototype MAP name, which follows SoundRegisterMIDI there too; UnfilteredSyphon snddrv.c). Clears bit 31 of a sound block's word at +12 (24 bytes, ending at SetupAllLoaded's entry 0x800BF2A0). New inventory entry: SoundRegisterMIDI returns at 0x800BF280 and this leaf starts at 0x800BF288. */
#ifdef SF_PS1_MATCHING
void ClearVABsResolvedFlag(uint8_t *blockPtr)
{
    typedef struct SfCvBlock {
        int32_t id;
        void *sounds;
        int32_t vabId;
        uint32_t numSounds;
    } SfCvBlock;

    ((SfCvBlock *)blockPtr)->numSounds &= 0x7FFFFFFF;
}
#endif

/* 0x80018014: CameraInit (prototype MAP name; UnfilteredSyphon camera.c). Clears a 3400-byte camera, applies defaults (position D_80102D70, angle D_80102D80, params D_80102D90, fov 0x2AA, priority gDefaultDisplayPriority), creates the display camera through sub_800CB250 (EGSCameraCreate) with the next id from SfCameraInitHalfword unless one is given, sets the self motion, lead/watch frames, mode and field-of-view access, and optionally activates and shows it; returns 0 without camera or view. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail object layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
uint8_t CameraInit(uint8_t *camPtr, uint8_t *display, SfOffset4 *pos, SfOffset4 *angle, int32_t fov, void *view, uint8_t priority, int32_t a7, uint8_t *mode, uint8_t *params, uint8_t activate, uint8_t show)
{
    typedef struct SfCiVec {
        int32_t vx;
        int32_t vy;
        int32_t vz;
        int32_t pad;
    } SfCiVec;
    typedef struct SfCiDisplay {
        void *frame;
        uint8_t pad04[2];
        uint16_t flags;
        uint8_t pad08[12];
        int32_t id;
    } SfCiDisplay;
    typedef struct SfCiMotion {
        SfCiVec value;
        SfCiVec vel;
        SfCiVec accel;
    } SfCiMotion;
    typedef struct SfCiCam {
        SfCiDisplay *display;
        uint8_t pad04[8];
        void *frame;
        SfCiMotion pos;
        SfCiMotion angle;
        uint8_t pad070[3244];
        int32_t accessVx;
        uint8_t padD20[32];
        uint8_t apply;
    } SfCiCam;
    extern SfCiVec D_80102D70;
    extern SfCiVec D_80102D80;
    extern uint8_t D_80102D90[];
    extern uint8_t gDefaultDisplayPriority;
    extern uint16_t sfCiNextId __asm__("SfCameraInitHalfword");
    extern int32_t sub_800CB250(int32_t a0, void *pos, int32_t dist, void *view, int32_t priority, int32_t a5, int32_t a6, void *cam);
    extern uint8_t CameraSetMode(uint8_t *cam, uint8_t *mode, uint8_t *info);
#define cam ((SfCiCam *)camPtr)
    uint8_t ret = 1;
    uint16_t dist;
    int32_t id;
    int32_t next;

    if (cam == 0 || view == 0) {
        ret = 0;
    } else {
        memset(cam, 0, 3400);
        if (pos == 0) {
            pos = (SfOffset4 *)&D_80102D70;
        }
        if (fov < 0) {
            fov = 0x2AA;
        }
        if (priority >= 5) {
            priority = gDefaultDisplayPriority;
        }
        if (angle == 0) {
            angle = (SfOffset4 *)&D_80102D80;
        }
        if (params == 0) {
            params = D_80102D90;
        }
        EGSDisplayProjectionAngleToDistance(fov, (int32_t *)&dist);
        if (display == 0) {
            sub_800CB250(0, pos, dist, view, priority, 11, a7, cam);
            id = sfCiNextId;
            next = id + 1;
            cam->display->id = (int16_t)id;
            cam->display->flags |= 8;
            sfCiNextId = next;
            EGSFrameSetRotationYXZ(cam->display->frame, 0, angle);
        } else {
            cam->display = (SfCiDisplay *)display;
        }
        cam->frame = cam->display->frame;
        cam->pos.value = *(SfCiVec *)pos;
        cam->pos.vel.vx = 0;
        cam->pos.vel.vy = 0;
        cam->pos.vel.vz = 0;
        cam->pos.accel.vx = 0;
        cam->pos.accel.vy = 0;
        cam->pos.accel.vz = 0;
        cam->angle.value = *(SfCiVec *)angle;
        cam->angle.vel.vx = 0;
        cam->angle.vel.vy = 0;
        cam->angle.vel.vz = 0;
        cam->angle.accel.vx = 0;
        cam->angle.accel.vy = 0;
        cam->angle.accel.vz = 0;
        CameraSetLeadFrame((SfCamera *)cam, 0, 0);
        CameraSetWatchFrame((SfCamera *)cam, 0, 0);
        CameraSetMode(camPtr, mode, params);
        cam->accessVx = fov;
        CameraAccessMoveInfo((SfCamera *)cam, 1, 8, 0);
        cam->accessVx = fov;
        cam->apply = 1;
        CameraAccessMoveInfo((SfCamera *)cam, 1, 8, 1);
        if (activate == 1) {
            CameraActivate((SfCamera *)cam, 1);
        }
        CameraDisplay((SfCamera *)cam, show);
    }
    return ret;
#undef cam
}
#endif

/* 0x80082724: sub_80082724 (prototype MAP name StreamSynchronous; UnfilteredSyphon stream.c; kept under its existing binding name). Clears stream flag bit 0, then services stream requests (CheckStreamRequests twice per pass) until the active request list (gStreamReqListPause while the system state word is set, else gStreamReqListRun) is empty. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching; host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void sub_80082724(void)
{
    extern uint16_t SfStreamFlags;
    extern int32_t sfSsState[] __asm__("gSystemStateWords");
    extern int32_t sfSrPause __asm__("gStreamReqListPause");
    extern int32_t sfSrRun __asm__("gStreamReqListRun");
    extern void CheckStreamRequests(int32_t wait);

    SfStreamFlags &= ~1;
    while ((sfSsState[0] != 0 ? sfSrPause : sfSrRun) != 0) {
        CheckStreamRequests(0);
        CheckStreamRequests(0);
    }
}
#endif

/* 0x80027C54: PlayerReinit (prototype MAP name; UnfilteredSyphon player.c). Restores the player's health 150 and armour 600, re-adds the start weapons (pistol ammo x3, weapon 13, taser 99, weapon 21; weapon 18 from level 15 on), re-inits the CAS, selects and re-attaches the pistol, updates the weapon icon (sub_80040294) and, unless SfByte_80116AF0 is set, preserves the player state (sub_80092590). Retail takes the player object as its argument for the health record. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching; host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void PlayerReinit(uint8_t *player)
{
    typedef struct SfPrHealth {
        uint8_t pad00[6];
        int16_t armor;
        int16_t health;
    } SfPrHealth;
    typedef struct SfPrObj {
        uint8_t pad00[24];
        SfPrHealth *healthInfo;
    } SfPrObj;
    typedef struct SfPrWeapon {
        uint8_t pad00[10];
        uint8_t startAmmo;
        uint8_t pad0B[21];
    } SfPrWeapon;
    extern SfPrWeapon sfPrWeapons[] __asm__("gWeaponInfo");
    extern int16_t sfPrLevel[] __asm__("gSysInfo");
    extern uint8_t SfByte_80116AF0;
    extern void PlayerCASInit(uint8_t *gobj, int32_t mode);
    extern void WeaponAdd(int32_t weapon, int32_t ammo);
    extern void WeaponSelect(uint8_t *gobj, int32_t weapon, int32_t quiet);
    extern void WeaponReplace(uint8_t *gobj);
    extern void sub_80040294(void);
    extern void sub_80092590(void);

    ((SfPrObj *)player)->healthInfo->health = 150;
    ((SfPrObj *)player)->healthInfo->armor = 600;
    WeaponAdd(1, sfPrWeapons[1].startAmmo * 3);
    WeaponAdd(13, sfPrWeapons[13].startAmmo);
    WeaponAdd(14, 99);
    WeaponAdd(21, 0);
    if (sfPrLevel[0] >= 15) {
        WeaponAdd(18, 0);
    }
    PlayerCASInit(gObjPlayer, 1);
    WeaponSelect(gObjPlayer, 1, 1);
    WeaponReplace(gObjPlayer);
    sub_80040294();
    if (!SfByte_80116AF0) {
        sub_80092590();
    }
}
#endif

/* 0x80045554: WeaponAddAmmo (prototype MAP name; UnfilteredSyphon weapon.c). Adds rounds to a weapon: clip weapons fill the reserve up to clip * extra-clip count (overflow tops up the loaded clip, reloading an empty one), clipless-reserve weapons fill the loaded count up to the clip, others just add; refreshes the weapon display for the current weapon and returns the rounds taken. Retail tests the clip size where the prototype tested the taser/no-ammo flag. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching; host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t WeaponAddAmmo(int32_t weapon, int32_t rounds)
{
    typedef struct SfWaState {
        uint16_t reserve;
        uint16_t loaded;
    } SfWaState;
    typedef struct SfWaInfo {
        uint8_t pad00[9];
        uint8_t clipSize;
        uint8_t pad0A[2];
        uint32_t flags;
        uint8_t pad10[16];
    } SfWaInfo;
    extern SfWaInfo sfWaInfo[] __asm__("gWeaponInfo");
    extern SfWaState sfWaState[] __asm__("gWeaponState");
    extern int32_t gCurrentWeapon;
    extern int32_t WeaponReload(int32_t weapon);
    extern void InterfaceWeaponDisplayUpdate(void);
    SfWaState *state = &sfWaState[weapon];
    int32_t shift;
    int32_t clipSize;
    int32_t reserve;
    int32_t loaded;
    int32_t max;
    int32_t extra;

    if (sfWaInfo[weapon].clipSize != 0) {
        shift = sfWaInfo[weapon].flags & 7;
        if (shift != 0) {
            clipSize = sfWaInfo[weapon].clipSize;
            reserve = state->reserve;
            loaded = state->loaded;
            if (reserve >= clipSize * (shift + 1)) {
                return 0;
            }
            reserve += rounds;
            max = clipSize * shift;
            if (max < reserve) {
                extra = reserve - max;
                reserve = max;
                if (extra != 0) {
                    loaded += extra;
                    if (clipSize < loaded) {
                        rounds -= loaded - clipSize;
                        loaded = clipSize;
                    }
                    state->loaded = loaded;
                }
            }
            state->reserve = reserve;
            if (state->loaded == 0) {
                WeaponReload(weapon);
            }
        } else {
            state->loaded += rounds;
            if (sfWaInfo[weapon].clipSize < state->loaded) {
                rounds -= state->loaded - sfWaInfo[weapon].clipSize;
                state->loaded = sfWaInfo[weapon].clipSize;
            }
        }
    } else {
        state->loaded += rounds;
    }
    if (weapon == gCurrentWeapon) {
        InterfaceWeaponDisplayUpdate();
    }
    return rounds;
}
#endif

/* 0x8001747C: sub_8001747C (retail inventory name). Stores a new value in the sdata word D_80115CC4 and returns the previous one. Its 180-byte inventory span also held sub_8001748C (new inventory entry). */
#ifdef SF_PS1_MATCHING
int32_t sub_8001747C(int32_t value)
{
    extern int32_t D_80115CC4;
    int32_t old = D_80115CC4;

    D_80115CC4 = value;
    return old;
}
#endif

/* 0x8001748C: sub_8001748C (prototype MAP name LevelDoEOLMovie; UnfilteredSyphon level.c; kept under its existing binding name). Pops the system state, runs the optional callback D_80115CC0, formats the end-of-level movie path from gLevelNames[level] and plays it (320x240, half size 40, true colour, done message 33 to 0xFFFE/0xFFFE). Retail adds the callback to the prototype. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching; host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void sub_8001748C(int32_t movie)
{
    typedef struct SfEolInfo {
        char name[128];
        int16_t width;
        int16_t height;
        int16_t unk84;
        int16_t halfSize;
        uint8_t trueColor;
        uint8_t doneMsgId;
        uint8_t pad8A[2];
        int32_t doneMsgFrom;
        int32_t doneMsgTo;
        uint8_t pad94[12];
    } SfEolInfo;
    extern void (*D_80115CC0)(void);
    extern char D_80115D68[];
    extern char *gLevelNames[];
    extern int16_t sfEolLevel[] __asm__("gSysInfo");
    extern void SysStatePop(void);
    extern void SysPlayMovie(SfEolInfo *info);
    SfEolInfo info;

    SysStatePop();
    if (D_80115CC0 != 0) {
        D_80115CC0();
    }
    sprintf(info.name, D_80115D68, gLevelNames[sfEolLevel[0]]);
    info.width = 320;
    info.height = 240;
    info.halfSize = 40;
    info.trueColor = 1;
    info.doneMsgId = 33;
    info.unk84 = 0;
    info.doneMsgFrom = 0xFFFE;
    info.doneMsgTo = 0xFFFE;
    SysPlayMovie(&info);
}
#endif

/* 0x800C2234: SetSoundNote (prototype MAP name; UnfilteredSyphon snddrv.c). Sets the note of a bank sound: groups recurse over their idle members; one-shot/voiced sounds store it; looping sounds either retune their voices at once (SsUtChangePitch per voice) or schedule a SoundEvent slide over the given time (mode 3 rescales by the slide in progress). GetVoiceFromField is called with a 16-bit voice index, as retail truncates it. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching; host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void SetSoundNote(void *blockPtr, int16_t snd, int16_t note, int16_t time, int16_t mode)
{
    typedef struct SfSnEntry {
        uint16_t flags;
        uint8_t vab;
        uint8_t seq;
        int8_t sepNum;
        uint8_t prog;
        uint8_t firstTone;
        uint8_t tone;
        uint8_t note;
        uint8_t vol;
        int16_t pan;
        uint8_t defVol;
        uint8_t unk0D;
        int16_t defPan;
        int8_t numVoices;
        uint8_t playTone;
        uint8_t unk12;
        uint8_t unk13;
        int32_t voices;
    } SfSnEntry;
    typedef struct SfSnBlock {
        int32_t id;
        SfSnEntry *sounds;
        int32_t vabId;
        uint32_t numSounds;
    } SfSnBlock;
    typedef struct SfSnEvent {
        int16_t kind;
        int16_t id;
        void *block;
        uint16_t unk08;
        int16_t step;
        uint16_t unk0C;
        int16_t unk0E;
        int16_t value;
    } SfSnEvent;
    extern int32_t sfSnVoice(int32_t mask, int16_t index) __asm__("GetVoiceFromField");
    extern void SsUtChangePitch(int16_t voice, int16_t vab, int16_t prog, int16_t oldNote, int16_t oldFine, int16_t newNote, int16_t newFine);
#define block ((SfSnBlock *)blockPtr)
#define abs(x) __builtin_abs(x)
    SfSnEntry *sounds;
    SfSnEvent *ev;
    int32_t i;
    int32_t diff;
    int32_t target;
    int32_t d;
    int32_t type;

    if (snd != -1 && (uint8_t)block->numSounds - 1 >= snd) {
        sounds = block->sounds;
        type = sounds[snd].flags & 0x1F;
        if (type == 11) {
            for (i = 0; i < sounds[snd].prog; i++) {
                if (sounds[i + snd + 1].numVoices == -1) {
                    SetSoundNote(block, snd + (int16_t)(i + 1), note, 0, 2);
                }
            }
            return;
        }
        if (note == -1) {
            note = sounds[snd].seq;
        }
        if (note >= 0x80) {
            note = 0x7F;
        }
        switch (type) {
        case 0:
        case 14:
            sounds[snd].tone = note;
            break;
        case 1:
            if (sounds[snd].numVoices == -1) {
                sounds[snd].tone = note;
                return;
            }
            ev = (SfSnEvent *)FindSoundEvent(0, (int32_t)block, snd);
            if (time == 0) {
                RemoveSoundEvent(ev);
                sounds[snd].tone = note;
                for (i = 0; i < sounds[snd].numVoices; i++) {
                    SsUtChangePitch(sfSnVoice(sounds[snd].voices, i), sounds[snd].vab, sounds[snd].prog,
                                    sounds[snd].playTone, 0, sounds[snd].tone, sounds[snd].note);
                }
            } else {
                target = note * 127;
                diff = target - (sounds[snd].tone * 127 + sounds[snd].note);
                if (diff == 0) {
                    RemoveSoundEvent(ev);
                    return;
                }
                if (mode == 3 && ev != 0) {
                    d = target - ((ev->value >> 8) * 127 + (ev->value & 0xFF));
                    if (d != 0) {
                        time = abs(diff * time / d);
                        if (time <= 0) {
                            time = 1;
                        }
                    } else {
                        time = 1;
                    }
                }
                if (ev == 0) {
                    ev = (SfSnEvent *)NewSoundEvent(0, (int32_t)block, snd);
                }
                if (time > abs(diff)) {
                    ev->unk08 = abs(time / diff);
                    ev->unk0E = 1;
                    ev->unk0C = ev->unk08;
                    if (note >= sounds[snd].tone) {
                        ev->step = 1;
                    } else {
                        ev->step = -1;
                    }
                } else {
                    ev->step = diff / time;
                    ev->unk0E = 0;
                }
                ev->value = sounds[snd].note | (note << 8);
            }
            break;
        case 2:
            break;
        }
    }
#undef block
#undef abs
}
#endif
