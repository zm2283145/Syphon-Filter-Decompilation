/* SF1 unit: main_a_retail part 114 of 278 */
/* StreamVramPage: retail 0x8008040C, 136 bytes; prototype 0x8007FB8C (SIPHON.MAP). */
void StreamVramPage(int32_t page, int32_t row)
{
    extern uint32_t gTextureCache;
    extern uint8_t gVRAMMap[];
    extern int32_t CdPosToInt(void *position);
    extern uint32_t *StreamRequest(uint32_t destination, int32_t sector, uint32_t sectors, int32_t flags, void *callback, uint32_t context);
    extern void VramSwap(void *request);
    extern void SysLoadTextureCacheOverlay(const char *name, uint32_t flags);
    uint8_t *entry = gVRAMMap + row * 0x210 + page * 0x10;
    StreamRequest(gTextureCache, CdPosToInt(entry + 4), 16, 0, (void *)VramSwap, page + (row << 5));
    SysLoadTextureCacheOverlay(0, 0);
}


/* SF1 unit: main_a_retail part 169 of 278 */
/* SectorActivated: retail 0x80080494, 236 bytes; prototype 0x8007FC14 (SIPHON.MAP). */
void SectorActivated(int32_t index)
{
    typedef struct { uint8_t flags; uint8_t pad; int16_t index; } SfTerrSectorData;
    extern uint8_t *gTerrSector;
    extern int16_t gVramHogCount;
    extern uint8_t gTexturePageMap[][32];
    extern const char SfTerrainSourceFile[];
    extern void EGSDebugAssert(uint8_t halt, const char *message, const char *file, int32_t line);
    extern void StreamVramPage(int32_t page, int32_t clut);
    uint8_t *sector = gTerrSector + index * 60;
    uint8_t *terr = *(uint8_t **)(sector + 0);
    uint8_t *data = *(uint8_t **)(sector + 4);
    uint32_t pages = *(uint32_t *)(data + 136);
    int32_t clut;
    int32_t i;
    *(uint8_t **)(*(uint8_t **)(terr + 16) + 32) = data;
    ((SfTerrSectorData *)data)->index = (int16_t)index;
    clut = data[0] >> 4;
    if (clut >= gVramHogCount)
        EGSDebugAssert(1, 0, SfTerrainSourceFile, 345);
    for (i = 0; i < 32; i++, pages >>= 1) {
        if ((pages & 1) && gTexturePageMap[clut][i] == 0)
            StreamVramPage(i, clut);
    }
    GSAddAnim((uint32_t)(uintptr_t)terr);
}

/* ClearTerrainCachePending: retail 0x80080674, 212 bytes; prototype 0x8007FDF4 (SIPHON.MAP). */
void ClearTerrainCachePending(int32_t sector)
{
    typedef struct { uint8_t opaque_00[12]; int32_t sector; int32_t pending; } SfTerrainCacheBlock;
    extern int32_t gNumTerrainDataBlocks;
    extern uint8_t *gTerrainCache;
    extern int32_t gTerrainCacheFreeBlocks;
    extern const char SfTerrainSourceFile[];
    extern void EGSDebugAssert(uint8_t halt, const char *message, const char *file, int32_t line);
    int32_t i;
    for (i = 0; i < gNumTerrainDataBlocks; i++) {
        if (((SfTerrainCacheBlock *)gTerrainCache)[i].sector == sector) {
            if (((SfTerrainCacheBlock *)gTerrainCache)[i].pending >= 0)
                EGSDebugAssert(1, 0, SfTerrainSourceFile, 387);
            if (((SfTerrainCacheBlock *)gTerrainCache)[i].pending == 1)
                gTerrainCacheFreeBlocks--;
            ((SfTerrainCacheBlock *)gTerrainCache)[i].pending = 0;
        }
    }
}


/* SF1 unit: main_a_retail part 120 of 278 */
/* FixupTerrain: retail 0x80080580, 244 bytes; prototype 0x8007FD00 (SIPHON.MAP). */
void FixupTerrain(void)
{
    extern uint8_t *gTerrSector;
    extern uint8_t *gTerrainCache;
    extern int32_t gNumTerrainDataBlocks;
    extern void SectorActivated(int32_t index);
    extern void DeactivateCurrentTerrain(void);
    int32_t i;
    for (i = 0; i < gNumTerrainDataBlocks; i++) {
        uint8_t *block = gTerrainCache + i * 20;
        uint8_t *sector = *(uint8_t **)(block + 4);
        int32_t mode = *(int32_t *)(block + 16);
        int32_t index = *(int32_t *)(block + 12);
        if (mode == 0 && *(uint32_t *)(*(uint8_t **)(sector + 16) + 32) == 0)
            SectorActivated(index);
        if (mode >= 2) {
            uint8_t *data = *(uint8_t **)(sector + 16);
            if (*(uint32_t *)(data + 32) == 0)
                *(uint32_t *)(data + 32) = *(uint32_t *)(gTerrSector + index * 60 + 4) & 0x7FFFFFFF;
        }
    }
    DeactivateCurrentTerrain();
}


/* SF1 unit: main_a_retail part 140 of 278 */
/* TerrainPartCallback: retail 0x80080748, 8 bytes; prototype 0x8007FEC8 (SIPHON.MAP). */
void TerrainPartCallback(uint8_t *request)
{
    *(int32_t *)(request + 24) = 0;
}

/* FlushedStreamCallback: retail 0x80080750, 8 bytes; prototype 0x8007FED0 (SIPHON.MAP). */
void FlushedStreamCallback(uint8_t *request)
{
    *(int32_t *)(request + 24) = 0;
}


/* SF1 unit: main_a_retail_state part 11 of 15 */
/* US retail 0x80080758: relocates streamed sector offsets and initializes the loaded sector. */
void TerrainStreamCallback(uint8_t *request)
{
#ifdef SF_PS1_MATCHING
    typedef struct {
        uint8_t reserved[16];
        SfAddress box;
    } TerrainGeometry;
    typedef struct {
        TerrainGeometry *geometry;
        uint32_t pages[4];
        uint8_t reserved[40];
    } TerrainSector;
    typedef struct {
        uint32_t header;
        uint32_t offsets[33];
        uint32_t reserved;
        uint32_t pages[4];
    } TerrainDefinition;
    extern TerrainSector *sectors __asm__("gTerrSector");
    extern int32_t gSectorsPerBlock;
    extern const char SfTerrainSourceFile[];
    extern void SectorActivated(int32_t), HotboxInit(void *), InitBxv(SfAddress);
    extern void ClearTerrainCachePending(int32_t);
    extern int32_t ObjectSetSectorLighting(int32_t);
    int32_t sector = *(int32_t *)(request + 24);
    TerrainSector *entry = &sectors[sector];
    TerrainDefinition *definition = (TerrainDefinition *)(uintptr_t)entry->pages[0];
    TerrainGeometry *geometry = entry->geometry;
    int32_t i;

    for (i = 0; i < 4; ++i) {
        definition->pages[i] = entry->pages[i];
    }

    for (i = 0; i < 33; ++i) {
        uint32_t offset = definition->offsets[i];
        int32_t page = offset / ((uint32_t)gSectorsPerBlock << 11);

        if (offset != (uint32_t)-1 && offset != 0) {
            uint32_t remainder = offset;

            if (page >= 4) {
                EGSDebugAssert(1, 0, SfTerrainSourceFile, 486);
            }
            remainder %= (uint32_t)gSectorsPerBlock << 11;
            definition->offsets[i] = definition->pages[page] + remainder;
        }
    }

    SectorActivated(sector);
    HotboxInit(geometry);
    EGSDisplayGetSectorBox((int16_t *)definition, (int32_t *)(uintptr_t)geometry->box);
    InitBxv(geometry->box);
    ObjectSetSectorLighting(sector);
    ClearTerrainCachePending(sector);
#else
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)request;
    (void)sf_draft_call(0x80080758u, 1u, args);
#endif
}

/* SF1 unit: main_a_retail part 127 of 278 */
/* FindSectorInNewMap: retail 0x800808C4, 108 bytes; prototype 0x800800C4 (SIPHON.MAP). */
int32_t FindSectorInNewMap(int16_t sector, uint8_t * map, uint8_t flag)
{
    int32_t i = 0;
    for (;;) {
        int16_t v = *map;
        if (v == 0xFF || i == 14 || (flag == 0 && v == 0xFE))
            return 0;
        if (v == sector)
            return 1;
        map++;
        i++;
    }
}


/* SF1 unit: claude_mainb_r16 part 1 of 2 */
/* Claude SF1 matcher B round 16 (2026-12-13): MAIN matches written from the US retail SCUS_942.40.
   Rows here are clean C. */
#include "sf/recovered.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations */
#endif

/* 0x80080930: TerrainUpdateActivation (prototype SIPHON.MAP 0x80080130, 3848 B there). Per frame: picks the player's sector (forced: the camera sector after clearing the face-collision counts; otherwise the sector with the most collision faces, with the runner-up taken when the player stands in its model box), deactivates the old neighbourhood (FindSectorInNewMap) and activates the new one, then walks the neighbour list activating/deactivating objects by fuzzy distance (every other object on alternate frames, remembering the sector anim on each object anim), faces billboard objects (flags 8/0x20) to the camera, and finally services the SH request list (add/delete display anims with the 6/5 messages and NPCActivationOK). Retail differences from the prototype: no sniper camera, no CheckStreamRequests, the object-anim sector store, the id range checks in the request loop, StreamSynchronous when forced. Written from the reconstruction's terrain.c version with the SF3 port as reference; the neighbour walk is a for(;;) loop and the neighbour/activation sector anims are separate block locals (both visible in the retail register allocation). The never-set reset flag test is real retail code (move $2,$0; bnez). Clean C; block-scope struct types over the header globals (existing __asm__ view convention). PS1-only. */
#ifdef SF_PS1_MATCHING
void TerrainUpdateActivation(uint8_t force)
{
    typedef struct TuFrame {
        uint16_t m[3][3];
        uint16_t pad12;
        int32_t t[3];
        void *node;
    } TuFrame;
    typedef struct TuMatrix {
        int16_t m[3][3];
        int16_t pad12;
        int32_t t[3];
    } TuMatrix;
    typedef struct TuVec {
        int32_t vx, vy, vz;
    } TuVec;
    typedef struct TuModel {
        int32_t box[8];
    } TuModel;
    typedef struct TuSectorAnim {
        int32_t unk00;
        uint8_t pad04[12];
        TuModel *model;
    } TuSectorAnim;
    typedef struct TuSector {
        TuSectorAnim *anim;
        uint8_t pad04[56];
    } TuSector;
    typedef struct TuObjAnim {
        int32_t unk00;
        TuSectorAnim *sector;
        uint8_t pad08[4];
        TuFrame *frame;
    } TuObjAnim;
    typedef struct TuGobj {
        uint8_t pad00[2];
        int16_t id;
        uint8_t pad04[4];
        TuObjAnim *anim;
        uint8_t pad0C[20];
        uint8_t unk20[2];
        uint8_t npcState;
        uint8_t flags23;
    } TuGobj;
    typedef struct TuInfo {
        uint8_t pad00[52];
        TuGobj *runtime;
        uint8_t pad38[20];
    } TuInfo;
    typedef struct TuList {
        int32_t count;
        TuInfo **infos;
    } TuList;
    typedef struct TuLevData {
        uint8_t pad00[144];
        uint8_t sectorNeighbors[64][15];
    } TuLevData;
    typedef struct TuRequest {
        int16_t id;
        uint8_t activate;
        uint8_t pad03;
    } TuRequest;
    typedef struct TuNodeAnim {
        uint8_t pad00[20];
        int16_t owner;
    } TuNodeAnim;
    typedef struct TuNode {
        TuNodeAnim *anim;
        int32_t unk04;
        struct TuNode *next;
    } TuNode;
    typedef struct TuDisplay {
        TuFrame *frame;
        uint8_t pad04[136];
        TuNode *anims;
    } TuDisplay;
    extern TuInfo *tuInfo_ __asm__("gameObjectsInfo");
    extern TuDisplay **tuCamera_ __asm__("gCamera");
    extern TuLevData *tuLevData_ __asm__("gLevData");
    extern TuSector *tuSector_ __asm__("gTerrSector");
    extern TuList *tuActivation_ __asm__("objActivationList");
    extern TuRequest tuRequests_[] __asm__("gSHArray");
    extern int32_t gPlayerOffset, gTUTime, gTerrSectorCount, gSHCount, gActivationDistance;
    extern int16_t gGabeSector;
    extern uint8_t mFaceCollisionSectors[];
    extern uint8_t SfByte_80116088; /* force-stream flag (prototype D_8010F9FC) */
    extern TuSectorAnim *SfWord_80116070; /* camera sector anim (prototype gGabeSectorAnim) */
    extern void ActivateSector(int32_t index, uint8_t kind);
    extern void DeactivateSector(int32_t index);
    extern uint8_t FindSectorInNewMap(int16_t sector, uint8_t *map, uint8_t flag);
    extern void FindBadCacheEntries(void);
    extern void SHReq(int32_t id, uint8_t active);
    extern int32_t GameSysFuzzyDistPt2Pt(TuVec *a, TuVec *b);
    extern int32_t NPCActivationOK(int32_t id);
    extern void StreamSynchronous(void);
#define TU_FRAME(rt) ((rt)->anim->frame)
#define TU_CAM_FRAME ((*tuCamera_)->frame)
#define TU_IN_BOX(model, x, z) ((x) >= (model)->box[0] && (x) < (model)->box[4] && (z) >= (model)->box[2] && (z) < (model)->box[6])
#define TU_AXES(x, y, z, mat)       \
    {                               \
        (mat).m[0][0] = (x).vx;     \
        (mat).m[1][0] = (x).vy;     \
        (mat).m[2][0] = (x).vz;     \
        (mat).m[0][1] = (y).vx;     \
        (mat).m[1][1] = (y).vy;     \
        (mat).m[2][1] = (y).vz;     \
        (mat).m[0][2] = (z).vx;     \
        (mat).m[1][2] = (z).vy;     \
        (mat).m[2][2] = (z).vz;     \
    }
#define TU_SET_ROTATION(obj, mat)                                                  \
    {                                                                              \
        if (TU_FRAME(obj)->node == NULL) {                                         \
            TU_FRAME(obj)->m[0][0] = (mat).m[0][0];                                \
            TU_FRAME(obj)->m[0][1] = -(mat).m[0][1];                               \
            TU_FRAME(obj)->m[0][2] = (mat).m[0][2];                                \
            TU_FRAME(obj)->m[1][0] = -(mat).m[1][0];                               \
            TU_FRAME(obj)->m[1][1] = (mat).m[1][1];                                \
            TU_FRAME(obj)->m[1][2] = -(mat).m[1][2];                               \
            TU_FRAME(obj)->m[2][0] = (mat).m[2][0];                                \
            TU_FRAME(obj)->m[2][1] = -(mat).m[2][1];                               \
            TU_FRAME(obj)->m[2][2] = (mat).m[2][2];                                \
        } else {                                                                   \
            EGSFrameSetRotationMatrix((SfFrame *)TU_FRAME(obj), 0, (SfMatrix32 *)&(mat)); \
        }                                                                          \
    }
    int32_t sector = -1;
    int32_t best = 0;
    int32_t second = -1;
    int32_t secondCount = 0;
    TuDisplay *display = *tuCamera_;
    uint8_t done = 0;
    uint8_t reset = 0;
    TuVec pos;
    TuVec x;
    TuGobj *rt;
    int32_t i, j, k, newIdx, idx;
    TuObjAnim *objAnim;
    int16_t s, cur;
    uint8_t far;
    uint8_t *oldNbr, *newNbr, *nbr;
    TuList *oldList, *list;

    if (force) {
        SfByte_80116088 = 1;
    }
    gTUTime++;
    rt = tuInfo_[gPlayerOffset].runtime;
    pos.vx = TU_FRAME(rt)->t[0];
    pos.vy = TU_FRAME(rt)->t[1];
    pos.vz = TU_FRAME(rt)->t[2];
    pos.vy = -pos.vy;
    if (SfByte_80116088) {
        for (i = 0; i < gTerrSectorCount; i++) {
            mFaceCollisionSectors[i] = 0;
        }
        EGSDisplayRegisterSectorFaceCollisionArray(mFaceCollisionSectors);
        sector = gGabeSector;
        ActivateSector(sector, SfByte_80116088);
        gGabeSector = -1;
    } else {
        for (i = 0; i < gTerrSectorCount; i++) {
            uint8_t n = mFaceCollisionSectors[i];

            if (best < n) {
                secondCount = best;
                second = sector;
                best = n;
                sector = i;
            } else if (secondCount < n && second != sector) {
                secondCount = n;
                second = i;
            }
        }
        if (secondCount >= 2 && second >= 0) {
            TuModel *m1 = tuSector_[sector].anim->model;
            TuModel *m2 = tuSector_[second].anim->model;
            int32_t px = pos.vx;
            int32_t pz = pos.vz;
            uint8_t in1 = TU_IN_BOX(m1, px, pz);
            uint8_t in2 = TU_IN_BOX(m2, px, pz);

            if (!in1) {
                if (mFaceCollisionSectors[gGabeSector] != 0) {
                    sector = gGabeSector;
                } else if (in2 || second == gGabeSector) {
                    sector = second;
                }
            }
        }
    }
    if (sector < 0) {
        return;
    }
    far = 0;
    if (force || reset || sector != gGabeSector) {
        oldNbr = tuLevData_->sectorNeighbors[gGabeSector];
        newNbr = tuLevData_->sectorNeighbors[sector];
        if (gGabeSector >= 0) {
            FindBadCacheEntries();
            k = 0;
            do {
                s = *oldNbr;
                if (s == 0xFF || k == 14) {
                    s = gGabeSector;
                }
                if (s != 0xFE) {
                    if (!FindSectorInNewMap(s, newNbr, 0) && s != sector) {
                        oldList = &tuActivation_[s];
                        DeactivateSector(s);
                        for (i = 0; i < oldList->count; i++) {
                            TuGobj *obj = oldList->infos[i]->runtime;

                            if (obj->id != gPlayerOffset && obj->anim->unk00 != 0) {
                                SHReq(obj->id, 0);
                            }
                        }
                    }
                    mFaceCollisionSectors[s] = 0;
                }
                oldNbr++;
                k++;
            } while (s != gGabeSector);
        }
        ActivateSector(sector, SfByte_80116088);
        for (newIdx = 0; newIdx < 14; newIdx++, newNbr++) {
            uint8_t n = *newNbr;
            TuSectorAnim *neighbor;

            if (n == 0xFF) {
                break;
            }
            if (n == 0xFE) {
                far = 1;
                continue;
            }
            neighbor = tuSector_[n].anim;
            if (neighbor->unk00 == 0) {
                ActivateSector(n, SfByte_80116088);
            }
            if (far && neighbor->unk00 != 0) {
                DeactivateSector(n);
            }
        }
        gGabeSector = sector;
        SfWord_80116070 = tuSector_[sector].anim;
    }
    idx = 0;
    nbr = tuLevData_->sectorNeighbors[sector];
    secondCount = gTUTime;
    for (;;) {
        cur = *nbr;
        if (cur == 0xFE || cur == 0xFF || idx == 14) {
            done = 1;
            cur = sector;
        }
        list = &tuActivation_[cur];
        if (tuSector_[cur].anim->unk00 != 0) {
            TuSectorAnim *sectorAnim = tuSector_[cur].anim;

            for (j = 0; j < list->count; j++) {
                TuGobj *obj = list->infos[j]->runtime;

                if (obj == NULL) {
                    continue;
                }
                if (!(obj->flags23 & 4) && obj->npcState != 2 && (j & 1) == (secondCount & 1)) {
                    continue;
                }
                objAnim = obj->anim;
                if (objAnim != NULL) {
                    int32_t dist;
                    int32_t range;

                    x.vx = objAnim->frame->t[0];
                    x.vy = objAnim->frame->t[1];
                    x.vz = objAnim->frame->t[2];
                    x.vy = -x.vy;
                    dist = GameSysFuzzyDistPt2Pt(&pos, &x);
                    if (obj->unk20[1]) {
                        range = obj->unk20[1] << 5;
                    } else {
                        range = gActivationDistance;
                    }
                    if (objAnim->sector == NULL) {
                        objAnim->sector = sectorAnim;
                    }
                    if (range >= dist && objAnim != NULL && !(obj->flags23 & 2)) {
                        SHReq(obj->id, 1);
                    } else if (obj->id != gPlayerOffset && objAnim != NULL && objAnim->unk00 != 0) {
                        SHReq(obj->id, 0);
                    }
                }
            }
        }
        if (done) {
            TuNode *node = display->anims;

            if (node != NULL) {
                TuMatrix face;
                TuMatrix upright;
                TuMatrix cam;
                TuVec y;
                TuVec z;

                cam.m[0][0] = TU_CAM_FRAME->m[0][0];
                cam.m[0][1] = -TU_CAM_FRAME->m[0][1];
                cam.m[0][2] = TU_CAM_FRAME->m[0][2];
                cam.m[1][0] = -TU_CAM_FRAME->m[1][0];
                cam.m[1][1] = TU_CAM_FRAME->m[1][1];
                cam.m[1][2] = -TU_CAM_FRAME->m[1][2];
                cam.m[2][0] = TU_CAM_FRAME->m[2][0];
                cam.m[2][1] = -TU_CAM_FRAME->m[2][1];
                cam.m[2][2] = TU_CAM_FRAME->m[2][2];
                cam.t[0] = TU_CAM_FRAME->t[0];
                cam.t[1] = -TU_CAM_FRAME->t[1];
                cam.t[2] = TU_CAM_FRAME->t[2];
                x.vx = cam.m[0][0];
                x.vy = cam.m[1][0];
                x.vz = cam.m[2][0];
                y.vx = cam.m[0][1];
                y.vy = cam.m[1][1];
                y.vz = cam.m[2][1];
                z.vx = cam.m[0][2];
                z.vy = cam.m[1][2];
                z.vz = cam.m[2][2];
                x.vx = -x.vx;
                x.vy = -x.vy;
                x.vz = -x.vz;
                z.vx = -z.vx;
                z.vy = -z.vy;
                z.vz = -z.vz;
                TU_AXES(x, y, z, face);
                if (x.vy != 0) {
                    x.vy = 0;
                    GTEMath_VectorNormal((uint32_t)&x, (uint32_t)&x);
                }
                z.vy = 0;
                y.vx = 0;
                y.vz = 0;
                z.vx = -x.vz;
                z.vz = x.vx;
                y.vy = 0x1000;
                TU_AXES(x, y, z, upright);
                for (; node != NULL; node = node->next) {
                    int32_t owner = node->anim->owner;
                    TuGobj *obj;

                    if (!(owner & 0x2000)) {
                        continue;
                    }
                    obj = tuInfo_[owner & 0x3FF].runtime;
                    if (obj->unk20[0] & 0x40) {
                        SysPostMessage(0xA, 2, 0xFFFE, obj->id, 0, 0, 0, 0);
                    }
                    if (obj->unk20[0] & 8) {
                        TU_SET_ROTATION(obj, face);
                    } else if (obj->unk20[0] & 0x20) {
                        TU_SET_ROTATION(obj, upright);
                    }
                }
            }
            break;
        }
        nbr++;
        idx++;
    }
    for (i = 0; i < gSHCount; i++) {
        TuRequest *req = &tuRequests_[i];
        TuGobj *obj = tuInfo_[req->id].runtime;
        TuObjAnim *objAnim = obj->anim;

        if (req->activate) {
            if (objAnim->unk00 == 0) {
                uint8_t ok = 0;

                if (req->id != gPlayerOffset && req->id >= 0 && req->id < gLevelGameObjCount) {
                    if (obj->npcState == 2) {
                        ok = NPCActivationOK(obj->id);
                    }
                    if (obj->id != gPlayerOffset && (obj->npcState != 2 || ok)) {
                        if (obj->unk20[0] & 2) {
                            SysPostMessage(6, 1, 0xFFFE, req->id, 0, 0, 0, 0);
                        }
                        EGSDisplayAddAnim((uint32_t)display, (uint32_t)objAnim);
                    }
                }
            }
        } else if (objAnim->unk00 != 0) {
            if (obj->unk20[0] & 4) {
                SysPostMessage(5, 4, 0xFFFE, req->id, 0, 0, 0, 0);
            }
            if (req->id != gPlayerOffset && req->id >= 0 && req->id < gLevelGameObjCount) {
                EGSDisplayDeleteAnim((uint8_t *)display, (uint8_t *)objAnim);
                if (obj->flags23 & 8) {
                    obj->flags23 = (obj->flags23 & ~8) | 2;
                }
            }
        }
    }
    gSHCount = 0;
    if (SfByte_80116088) {
        StreamSynchronous();
        SfByte_80116088 = 0;
    }
#undef TU_FRAME
#undef TU_CAM_FRAME
#undef TU_IN_BOX
#undef TU_AXES
#undef TU_SET_ROTATION
}
#endif


/* SF1 unit: main_a_retail part 184 of 278 */
/* SHReq: retail 0x80081790, 236 bytes; prototype 0x80081038 (SIPHON.MAP). */
void SHReq(int32_t id, uint32_t active)
{
    typedef struct { int16_t id; uint8_t active; uint8_t pad; } SfSHRequest;
#ifdef SF_PS1_MATCHING
    extern SfLevelObjectRecord76 *sfObjectsInfoWord[] __asm__("gameObjectsInfo");
#define SF_OBJECTS_INFO sfObjectsInfoWord[0]
#else
#define SF_OBJECTS_INFO gameObjectsInfo
#endif
    extern int32_t gSHCount;
    extern uint8_t gSHArray[];
    extern const char SfTerrainSourceFile[];
    extern void EGSDebugAssert(uint8_t halt, const char *message, const char *file, int32_t line);
    uint8_t *gobj = *(uint8_t **)((uint8_t *)&SF_OBJECTS_INFO[id] + 52);
    SfSHRequest *request;
    int32_t i;
    if ((uint8_t)active == 0 && (gobj[35] & 1))
        return;
    for (i = 0; i < gSHCount; i++) {
        if (((SfSHRequest *)gSHArray)[i].id == id) {
            ((SfSHRequest *)gSHArray)[i].active = (uint8_t)active;
            return;
        }
    }
    request = &((SfSHRequest *)gSHArray)[gSHCount++];
    request->active = (uint8_t)active;
    request->id = (int16_t)id;
    if (gSHCount == 125)
        EGSDebugAssert(1, 0, SfTerrainSourceFile, 919);
#undef SF_OBJECTS_INFO
}


/* SF1 unit: main_a_retail part 34 of 278 */
/* GSActivateGameObject: retail 0x8008187C, 36 bytes; prototype 0x80081124 (SIPHON.MAP). */
void GSActivateGameObject(const uint8_t * object)
{
    extern void SHReq(int32_t object_id, uint32_t active);
    SHReq(*(const int16_t *)(object + 2), 1);
}

/* GSDeactivateGameObject: retail 0x800818A0, 56 bytes; prototype 0x80081148 (SIPHON.MAP). */
void GSDeactivateGameObject(const uint8_t * object)
{
    extern void SHReq(int32_t object_id, uint32_t active);
    if (!(object[35] & 1))
        SHReq(*(const int16_t *)(object + 2), 0);
}


/* SF1 unit: main_a_retail part 232 of 278 */
/* DeactivateCurrentTerrain: retail 0x800818D8, 344 bytes; prototype 0x80081180 (SIPHON.MAP). */
void DeactivateCurrentTerrain(void)
{
    typedef struct { int32_t count; uint8_t **objects; } SfActivation;
    extern uint8_t * gLevData;
    extern int16_t gGabeSector;
    extern uint8_t * objActivationList;
    extern int32_t gPlayerOffset;
    extern uint8_t mFaceCollisionSectors[];
    extern void DeactivateSector(int32_t index);
    int32_t k = 0;
    int32_t n = 0;
    int32_t sector;
    int32_t i;
    SfActivation *list;
    uint8_t *gobj;
    uint8_t *adjacent = gLevData + 108;

    do {
        sector = (adjacent + gGabeSector * 15 + k)[36];
        if (sector == 255 || n == 14)
            sector = gGabeSector;
        if (sector != 254) {
            list = &((SfActivation *)objActivationList)[sector];
            DeactivateSector(sector);
            for (i = 0; i < list->count; i++) {
                gobj = *(uint8_t **)(list->objects[i] + 52);
                if (gobj && *(int16_t *)(gobj + 2) != gPlayerOffset && **(int32_t **)(gobj + 8))
                    SHReq(*(int16_t *)(gobj + 2), 0);
            }
            mFaceCollisionSectors[sector] = 0;
        }
        k++;
        n++;
    } while (sector != gGabeSector);
}


/* SF1 unit: main_a_retail part 202 of 278 */
/* ActivateSector: retail 0x80081A30, 644 bytes; prototype 0x800812D8 (SIPHON.MAP). */
void ActivateSector(int32_t index, uint8_t kind)
{
    typedef struct SfAsTerr {
        uint8_t *sector;
        SfAddress parts[14];
    } SfAsTerr;
    typedef struct SfAsCounts { int16_t c[4]; } SfAsCounts;
    typedef struct SfAsMap { int32_t w0; uint8_t loc[4]; uint8_t pad_08[8]; } SfAsMap;
    extern uint8_t *gTerrSector;
    extern uint8_t *gSectorMap;
    extern int32_t gSectorsPerBlock;
    extern uint8_t gUsePCFiles;
    extern int32_t AllocateFromTerrainCache(uint8_t *sector, uint8_t *map, SfAddress **blocks);
    extern int32_t CdPosToInt(void *position);
    extern void SectorActivated(int32_t index);
    extern void TerrainPartCallback(uint8_t *request);
    extern void TerrainStreamCallback(uint8_t *request);
    extern uint32_t *StreamRequest(uint32_t destination, int32_t sector, uint32_t sectors, int32_t flags, void *callback, uint32_t context);
    SfAsTerr *terr = &((SfAsTerr *)gTerrSector)[index];
    uint8_t *sector = terr->sector;
    SfAddress *blocks[4];
    SfAsCounts counts;
    SfAsMap *map;
    int32_t n;
    int32_t last;
    int32_t pos;
    int32_t i;

    if (*(int8_t *)(*(uint8_t **)(sector + 16) + 35) == -128)
        goto activated;
    map = &((SfAsMap *)gSectorMap)[index];
    n = AllocateFromTerrainCache(sector, (uint8_t *)map, blocks);
    if (n == 0)
        return;
    if (n < 0) {
        *(uint32_t *)(*(uint8_t **)(sector + 16) + 32) |= 0x80000000;
        SectorActivated(index);
        return;
    }
    last = n - 1;
    {
        SfAsCounts init;
        init.c[0] = (int16_t)gSectorsPerBlock;
        init.c[1] = (int16_t)gSectorsPerBlock;
        init.c[2] = (int16_t)gSectorsPerBlock;
        init.c[3] = (int16_t)gSectorsPerBlock;
        counts = init;
    }
    pos = CdPosToInt(map->loc);
    for (i = 0; i < n; i++)
        terr->parts[i] = *blocks[i];
    for (i = last; i > 0; i--) {
        if (*blocks[i - 1] + (gSectorsPerBlock << 11) == *blocks[i]) {
            counts.c[i - 1] = (int16_t)(counts.c[i - 1] + counts.c[i]);
            counts.c[i] = 0;
            if (i == last) {
                last = i - 1;
                n--;
            }
        }
    }
    for (i = 0; i < n;) {
        if (counts.c[i] != 0)
            StreamRequest(*blocks[i], pos, (uint32_t)counts.c[i], kind, i < last ? (void *)TerrainPartCallback : (void *)TerrainStreamCallback, (uint32_t)index);
        i++;
        if (gUsePCFiles)
            pos += gSectorsPerBlock << 11;
        else
            pos += gSectorsPerBlock;
    }
    return;
activated:
    SectorActivated(index);
}


/* SF1 unit: main_a_retail part 87 of 278 */
/* DeactivateSector: retail 0x80081CB4, 264 bytes; prototype 0x8008155C (SIPHON.MAP). */
void DeactivateSector(int32_t index)
{
    extern uint8_t *gTerrSector;
    extern uint8_t *gTerrainCache;
    extern int32_t gNumTerrainDataBlocks;
    extern int32_t gTUTime;
    extern int32_t gTerrainCacheInactiveBlocks;
    extern int32_t gTerrainCacheFreeBlocks;
    typedef struct TerrainBlock { int32_t opaque_00; uint8_t *sector; int32_t opaque_08; int32_t owner; int32_t time; } TerrainBlock;
    extern int32_t GSDeleteAnim(uint32_t animation);
    uint8_t *sector = *(uint8_t **)(gTerrSector + index * 60);
    int32_t i;
    uint8_t *frame;
    int32_t flags;
    for (i = 0; i < gNumTerrainDataBlocks; i++) {
        TerrainBlock *block = &((TerrainBlock *)gTerrainCache)[i];
        if (block->sector == sector) {
            if (block->time == 0) {
                block->time = gTUTime;
                gTerrainCacheInactiveBlocks++;
            } else if (block->time < 0) {
                block->sector = 0;
                block->owner = -1;
                block->time = 1;
                gTerrainCacheInactiveBlocks++;
                gTerrainCacheFreeBlocks++;
            }
        }
    }
    FlushStreamRequests(index);
    frame = *(uint8_t **)(sector + 16);
    flags = *(int32_t *)(frame + 32);
    if ((flags >> 24) == -128)
        *(int32_t *)(frame + 32) = flags & 0x7fffffff;
    GSDeleteAnim((uint32_t)(uintptr_t)sector);
}


/* SF1 unit: game_control_callers part 1 of 4 */
#include "sf/recovered.h"

int32_t GSAddAnim(uint32_t animation)
{
    uint32_t secondary_display = gSniperCam.display;
    EGSDisplayAddAnim(gCamera->display, animation);
    if (gSniperMode == 2)
        return EGSDisplayAddAnim(secondary_display, animation);
    return 2;
}


/* SF1 unit: demo_map_matches part 17 of 270 */
/* 0x80081E20: GSDeleteAnim (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Deletes an animation from the main camera display and, when the animation is still referenced, from the sniper camera display. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void GSDeleteAnim(uint8_t *anim)
{
    extern uint8_t **sfGsCamera[] __asm__("gCamera");
    extern uint8_t *sfGsSniperDisplay[] __asm__("gSniperCam");
    extern int32_t EGSDisplayDeleteAnim(uint8_t *display, uint8_t *animation);
    uint8_t *sniper = sfGsSniperDisplay[0];

    EGSDisplayDeleteAnim(*sfGsCamera[0], anim);
    if (*(void **)anim != NULL) {
        EGSDisplayDeleteAnim(sniper, anim);
    }
}
#endif


/* SF1 unit: demo_map_matches part 27 of 270 */
/* 0x80081E80: FlushSectorFromCache (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Releases every terrain cache block owned by a sector back to the free pool and clears the sector's cache link, asserting on an inconsistent block count. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void FlushSectorFromCache(int32_t sector)
{
    typedef struct { uint8_t pad0[32]; int32_t data; } SfTerrModel;
    typedef struct { uint8_t pad0[16]; SfTerrModel *model; } SfTerrAnim;
    typedef struct { SfTerrAnim *anim; uint8_t pad4[56]; } SfTerrSector;
    typedef struct { int32_t pad0; SfTerrAnim *owner; int32_t pad8; int32_t sector; int32_t state; } SfTerrCacheEntry;
    extern SfTerrSector *sfFlushTerrSector __asm__("gTerrSector");
    extern SfTerrCacheEntry *sfFlushTerrainCache __asm__("gTerrainCache");
    extern int32_t gNumTerrainDataBlocks;
    extern int32_t gTerrainCacheFreeBlocks;
    extern const char SfTerrainSourceFile[28];
    SfTerrAnim *anim = sfFlushTerrSector[sector].anim;
    SfTerrCacheEntry *entry;
    int32_t i;

    anim->model->data = -1;
    for (i = 0; i < gNumTerrainDataBlocks; i++) {
        entry = &sfFlushTerrainCache[i];
        if (entry->owner == anim) {
            if (entry->state < 2) {
                EGSDebugAssert(1, 0, SfTerrainSourceFile, 1171);
            }
            entry->owner = NULL;
            entry->sector = -1;
            entry->state = 1;
            gTerrainCacheFreeBlocks++;
        }
    }
}
#endif


/* SF1 unit: main_a_retail part 102 of 278 */
/* TerrainReplaceSector: retail 0x80081F6C, 216 bytes; prototype 0x80081824 (SIPHON.MAP). */
void TerrainReplaceSector(int32_t sector, int32_t id)
{
    extern uint8_t * objActivationList;
    extern uint8_t * gSectorMap;
    extern uint8_t * generatorActivationList;
    typedef struct SectorMap { int32_t opaque_00; uint8_t opaque_04[5]; uint8_t id; uint8_t opaque_0a[2]; int32_t opaque_0c; } SectorMap;
    typedef struct ActivationList { int32_t count; uint8_t **objects; } ActivationList;
    extern void DeactivateSector(int32_t index);
    extern void FlushSectorFromCache(int32_t index);
    extern void ActivateSector(int32_t index, uint8_t kind);
    DeactivateSector(sector);
    FlushSectorFromCache(sector);
    ((SectorMap *)gSectorMap)[sector] = ((SectorMap *)gSectorMap)[id];
    ((SectorMap *)gSectorMap)[sector].id = (uint8_t)sector;
    ((ActivationList *)objActivationList)[sector] = ((ActivationList *)objActivationList)[id];
    ((ActivationList *)generatorActivationList)[sector] = ((ActivationList *)generatorActivationList)[id];
    ActivateSector(sector, 1);
}


/* SF1 unit: main_a_retail part 210 of 278 */
/* TerrainGetSectorIdByName: retail 0x80082044, 116 bytes; prototype 0x800818FC (SIPHON.MAP). */
int32_t TerrainGetSectorIdByName(char *name)
{
    typedef struct { char *name; uint8_t loc[4]; uint8_t pad_08[8]; } SfSectorMapEntry;
    extern uint8_t *gSectorMap;
    extern int32_t gTerrSectorCount;
#ifdef SF_PS1_MATCHING
    extern int strcmp(const char *a, const char *b);
#define SF_STRCMP strcmp
#else
#define SF_STRCMP sf_main_a_host_strcmp
#endif
    int32_t i;
    for (i = 0; i < gTerrSectorCount; i++) {
        SfSectorMapEntry *entry = &((SfSectorMapEntry *)gSectorMap)[i];
        if (SF_STRCMP(entry->name, name) == 0)
            return i;
    }
    return -1;
#undef SF_STRCMP
}

/* TerrainGetOriginalId: retail 0x800820B8, 28 bytes; prototype 0x80081970 (SIPHON.MAP). */
int32_t TerrainGetOriginalId(int32_t sector)
{
    typedef struct { char *name; uint8_t loc[4]; uint8_t pad_08[2]; uint8_t original_id; uint8_t pad_0b[5]; } SfSectorMapEntry;
    extern uint8_t *gSectorMap;
    return ((SfSectorMapEntry *)gSectorMap)[sector].original_id;
}


/* SF1 unit: main_a_retail part 225 of 278 */
/* SfTerrainZoomToSector: retail 0x800820D4, 164 bytes; AUTHORED name. */
void SfTerrainZoomToSector(int32_t sector)
{
    extern uint8_t * gLevData;
    extern int16_t gGabeSector;
    extern uint16_t SfStreamFlags;
    extern const char SfTerrainSourceFile[];
    extern void SniperSetMode(int32_t mode);
    extern void CobjHotboxSweepGabeSector(void);
    extern void DeactivateCurrentTerrain(void);
    extern void TerrainUpdateActivation(uint8_t flag);
    extern void StreamSynchronous(void);
    extern void EGSDebugAssert(uint8_t halt, const char *message, const char *file, int32_t line);
    if (sector >= *(int32_t *)(gLevData + 136))
        EGSDebugAssert(1, 0, SfTerrainSourceFile, 1213);
    SniperSetMode(0);
    SfStreamFlags &= ~1;
    if (gGabeSector != sector) {
        CobjHotboxSweepGabeSector();
        DeactivateCurrentTerrain();
        gGabeSector = (int16_t)sector;
        TerrainUpdateActivation(1);
    }
    StreamSynchronous();
}

/* TerrainZoom: retail 0x80082178, 92 bytes; prototype 0x80081A18 (SIPHON.MAP). */
void TerrainZoom(int32_t * position, int32_t sector)
{
    extern uint8_t * gObjPlayer;
    extern int16_t gGabeSector;
    extern void JoystickGobjTeleport(void *gobj, int32_t *position, void *orientation, int32_t flags);
    extern void SfTerrainZoomToSector(int32_t sector);
    JoystickGobjTeleport(gObjPlayer, position, 0, 0);
    if (gGabeSector != sector)
        SfTerrainZoomToSector(sector);
}

/* TerrainZoomAndOrient: retail 0x800821D4, 96 bytes; prototype 0x80081A60 (SIPHON.MAP). */
void TerrainZoomAndOrient(int32_t * position, void * orientation, int32_t sector)
{
    extern uint8_t * gObjPlayer;
    extern int16_t gGabeSector;
    extern void JoystickGobjTeleport(void *gobj, int32_t *position, void *orientation, int32_t flags);
    extern void SfTerrainZoomToSector(int32_t sector);
    JoystickGobjTeleport(gObjPlayer, position, orientation, 0);
    if (gGabeSector != sector)
        SfTerrainZoomToSector(sector);
}


/* SF1 unit: demo_map_matches part 40 of 270 */
/* 0x80082234: FixupEMDGameObject (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Relocates an EMD model's offsets and segment pointers to absolute addresses once and fetches its sector bounding box. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void FixupEMDGameObject(void *emdp, void *ownerp)
{
    typedef struct SfFxEmd { int16_t pad00; int16_t fixed; int32_t offsets[33]; int32_t pad88; uint8_t *segments[4]; } SfFxEmd;
    typedef struct SfFxOwner { uint8_t pad00[16]; int32_t *model; } SfFxOwner;
    SfFxEmd *emd = emdp;
    SfFxOwner *owner = ownerp;
    extern char SfTerrainSourceFile[];
    int32_t off;
    SfFxEmd *hdr = emd;
    int32_t seg;
    int32_t i;

    if (emd->fixed == -1) {
        EGSDisplayGetSectorBox((int16_t *)hdr, owner->model);
        return;
    }
    emd->fixed = -1;
    for (i = 3; i >= 0; i--) {
        emd->segments[i] = (uint8_t *)emd + i * 0x10000;
    }
    for (i = 0; i < 33; i++) {
        off = hdr->offsets[i];
        seg = (uint32_t)off >> 14;
        if (off == -1) {
            continue;
        }
        if (off != 0 && off > 0) {
            if (!(seg < 4)) {
                EGSDebugAssert(1, 0, SfTerrainSourceFile, 1285);
            }
            hdr->offsets[i] = (int32_t)(hdr->segments[seg] + (off & 0x3FFF));
        }
    }
    EGSDisplayGetSectorBox((int16_t *)hdr, owner->model);
}
#endif


