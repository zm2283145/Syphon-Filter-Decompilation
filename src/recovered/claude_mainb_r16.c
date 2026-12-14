/* Claude SF1 matcher B round 16 (2026-12-13): MAIN matches written from the US retail SCUS_942.40.
   Rows here are clean C. */
#include "sf/recovered.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations */
#endif

/* 0x80080930: TerrainUpdateActivation (prototype SIPHON.MAP 0x80080130, 3848 B there). Per frame: picks the player's sector (forced: the camera sector after clearing the face-collision counts; otherwise the sector with the most collision faces, with the runner-up taken when the player stands in its model box), deactivates the old neighbourhood (FindSectorInNewMap) and activates the new one, then walks the neighbour list activating/deactivating objects by fuzzy distance (every other object on alternate frames, remembering the sector anim on each object anim), faces billboard objects (flags 8/0x20) to the camera, and finally services the SH request list (add/delete display anims with the 6/5 messages and NPCActivationOK). Retail differences from the prototype: no sniper camera, no CheckStreamRequests, the object-anim sector store, the id range checks in the request loop, sub_80082724 when forced. Written from the reconstruction's terrain.c version with the SF3 port as reference; the neighbour walk is a for(;;) loop and the neighbour/activation sector anims are separate block locals (both visible in the retail register allocation). The never-set reset flag test is real retail code (move $2,$0; bnez). Clean C; block-scope struct types over the header globals (existing __asm__ view convention). PS1-only. */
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
    extern void sub_80082724(void);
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
        sub_80082724();
        SfByte_80116088 = 0;
    }
#undef TU_FRAME
#undef TU_CAM_FRAME
#undef TU_IN_BOX
#undef TU_AXES
#undef TU_SET_ROTATION
}
#endif

/* 0x8008A41C: retail form of the prototype friendly.c edge collector func_80088EE4; no MAP name.
 * sub_8008B410 forwards the object through the scratchpad stack switch. Snapshot its movement,
 * collect up to 32 distinct oriented edges, and classify five 0x6C-byte face groups.
 * Retail also clears the move flags and derives solidity from the object type and flags. */
#ifdef SF_PS1_MATCHING
void sub_8008A41C(void *gobjv)
{
    typedef struct EmVec {
        int32_t vx, vy, vz, pad;
    } EmVec;
    typedef struct EmVertex {
        int16_t x, y, z, pad;
    } EmVertex;
    typedef struct EmFace {
        int32_t count;
        uint8_t *flags;
        int16_t *normalPtr;
        int16_t normal[3];
        int16_t pad;
        EmVertex *verts[4];
    } EmFace;
    typedef struct EmFakeFace {
        struct EmFakeFace *prev;
        struct EmFakeFace *next;
        EmFace face;
    } EmFakeFace;
    typedef struct EmFound {
        EmVec p0;
        EmVec p1;
        EmVec delta;
        EmVec normal;
        int32_t midY;
        int32_t facing;
        uint8_t left, right, pad4A[2];
        uint32_t kind;
        uint8_t pad50[8];
    } EmFound;
    typedef struct EmGroup {
        int32_t flagBit;
        int32_t leftBit;
        int32_t rightBit;
        int32_t facingMin, facingMax, distMin, distMax;
        int32_t unk1C, unk20;
        int32_t count;
        EmFound *faces[16];
        EmFound *best;
    } EmGroup;
    typedef struct EmCollect {
        EmGroup groups[5];
        uint8_t unk21C;
        uint8_t pad21D[3];
        EmVec pos;
        int32_t dir[3];
        uint8_t pad23C[4];
        int32_t vel[3];
        uint8_t pad24C[4];
        EmVec ref;
        EmVec head;
        EmVec chest;
        EmFound found[32];
        int32_t foundCount;
    } EmCollect;
    typedef struct EmMatrix {
        int16_t m[3][3];
        int16_t pad;
        int32_t t[3];
    } EmMatrix;
    typedef struct EmAnim {
        uint8_t pad00[12];
        EmMatrix *frame;
        uint8_t pad10[8];
        EmMatrix **frames;
        uint8_t pad1C[12];
        EmFakeFace *faceList;
    } EmAnim;
    typedef struct EmMove {
        EmVec pos;
        uint8_t pad010[0x50];
        EmVec unk60;
        EmVec unk70;
        uint8_t pad080[0x114];
        uint32_t flags194;
    } EmMove;
    typedef struct EmType {
        uint32_t flags;
        uint8_t pad04[4];
        uint8_t kind;
    } EmType;
    typedef struct EmGobj {
        uint8_t pad00[8];
        EmAnim *anim;
        EmMove *move;
        EmType *type;
    } EmGobj;
    extern EmCollect SfFriendlyEdges_8010D038;
    extern int32_t FriendlyGobjGetReferenceY(EmGobj *gobj, uint8_t useMove);
    extern void sub_80088E58(EmGobj *gobj, EmCollect *c, EmFound *found, uint8_t flag);
    extern void sub_8008A0AC(EmGobj *gobj, EmCollect *c, uint8_t flag);
#define EM_CLEAR(bit)                                \
    if (bit) {                                       \
        gobj->move->flags194 &= ~(1 << (bit));       \
    }
#define EM_WHOLE(v) ((v) >= 0 ? (v) >> 12 : -(-(v) >> 12))
    EmGobj *gobj = gobjv;
    EmCollect *c = &SfFriendlyEdges_8010D038;
    EmFakeFace *f;
    EmFace *cf;
    EmFound *found;
    EmVertex **verts;
    EmVec normal;
    EmVec v;
    uint8_t *edgeFlags;
    uint8_t flags;
    uint8_t solid;
    int32_t n, i, j, k;

    c->unk21C = 0;
    c->foundCount = 0;
    EM_CLEAR(c->groups[0].flagBit);
    EM_CLEAR(c->groups[0].rightBit);
    EM_CLEAR(c->groups[0].leftBit);
    EM_CLEAR(c->groups[1].flagBit);
    EM_CLEAR(c->groups[1].rightBit);
    EM_CLEAR(c->groups[1].leftBit);
    EM_CLEAR(c->groups[2].flagBit);
    EM_CLEAR(c->groups[2].rightBit);
    EM_CLEAR(c->groups[2].leftBit);
    EM_CLEAR(c->groups[3].flagBit);
    EM_CLEAR(c->groups[3].rightBit);
    EM_CLEAR(c->groups[3].leftBit);
    EM_CLEAR(c->groups[4].flagBit);
    EM_CLEAR(c->groups[4].rightBit);
    EM_CLEAR(c->groups[4].leftBit);
    c->pos = gobj->move->pos;
    c->head.vx = gobj->anim->frames[8]->t[0];
    c->head.vy = gobj->anim->frames[8]->t[1];
    c->head.vz = gobj->anim->frames[8]->t[2];
    c->head.vy = -c->head.vy;
    c->chest.vx = gobj->anim->frames[2]->t[0];
    c->chest.vy = gobj->anim->frames[2]->t[1];
    c->chest.vz = gobj->anim->frames[2]->t[2];
    c->chest.vy = -c->chest.vy;
    c->ref = c->pos;
    c->ref.vy = FriendlyGobjGetReferenceY(gobj, 0);
    c->dir[0] = gobj->anim->frame->m[0][2];
    c->dir[1] = gobj->anim->frame->m[1][2];
    c->dir[2] = gobj->anim->frame->m[2][2];
    c->dir[1] = -c->dir[1];
    c->vel[0] = gobj->move->unk60.vx + gobj->move->unk70.vx;
    c->vel[1] = gobj->move->unk60.vy + gobj->move->unk70.vy;
    c->vel[2] = gobj->move->unk60.vz + gobj->move->unk70.vz;
    c->vel[0] = EM_WHOLE(c->vel[0]);
    c->vel[1] = EM_WHOLE(c->vel[1]);
    c->vel[2] = EM_WHOLE(c->vel[2]);
    for (f = gobj->anim->faceList; f != NULL; f = f->next) {
        flags = *f->face.flags;
        cf = &f->face;
        if (flags == 0) {
            continue;
        }
        if (f->face.count == 4) {
            edgeFlags = f->face.flags - 1;
        } else {
            edgeFlags = f->face.flags - 12;
        }
        if (*edgeFlags & 8) {
            continue;
        }
        n = cf->count;
        normal.vx = cf->normalPtr[0];
        normal.vy = cf->normalPtr[1];
        normal.vz = cf->normalPtr[2];
        verts = cf->verts;
        for (i = 0; i < n; i++) {
            if (!((flags >> (i * 2)) & 3)) {
                continue;
            }
            if (c->foundCount >= 32) {
                return;
            }
            found = &c->found[c->foundCount];
            k = i + 1;
            if (k == n) {
                k = 0;
            }
            if (normal.vy > 0x800) {
                found->p0.vx = verts[i]->x;
                found->p0.vy = verts[i]->y;
                found->p0.vz = verts[i]->z;
                found->p1.vx = verts[k]->x;
                found->p1.vy = verts[k]->y;
                found->p1.vz = verts[k]->z;
            } else {
                found->p0.vx = verts[k]->x;
                found->p0.vy = verts[k]->y;
                found->p0.vz = verts[k]->z;
                found->p1.vx = verts[i]->x;
                found->p1.vy = verts[i]->y;
                found->p1.vz = verts[i]->z;
            }
            found->delta.vx = found->p1.vx - found->p0.vx;
            found->delta.vy = found->p1.vy - found->p0.vy;
            found->delta.vz = found->p1.vz - found->p0.vz;
            for (j = 0; j < c->foundCount; j++) {
                if (c->found[j].p0.vx == found->p0.vx && c->found[j].p0.vy == found->p0.vy &&
                    c->found[j].p0.vz == found->p0.vz && c->found[j].p1.vx == found->p1.vx &&
                    c->found[j].p1.vy == found->p1.vy && c->found[j].p1.vz == found->p1.vz) {
                    break;
                }
            }
            if (j < c->foundCount) {
                continue;
            }
            v.vx = -found->delta.vz;
            v.vy = 0;
            v.vz = found->delta.vx;
            GTEMath_VectorNormal((uint32_t)&v, (uint32_t)&found->normal);
            found->kind = (flags >> (i * 2)) & 3;
            c->foundCount++;
        }
    }
    solid = 0;
    if (gobj->type->kind == 4 || (gobj->type->flags & 0x1000) || gobj->type->kind == 10 ||
        (gobj->type->flags & 0x8000) || gobj->type->kind == 12) {
        solid = 1;
    }
    c->groups[0].count = 0;
    for (i = 0; i < c->foundCount; i++) {
        sub_80088E58(gobj, c, &c->found[i], solid);
    }
    sub_8008A0AC(gobj, c, solid);
#undef EM_CLEAR
#undef EM_WHOLE
}
#endif

/* US 0x80089684, friendly edge selection (Claude ef6). All four wrappers
 * dispatch for side effects in sub_8008AD30; no result is consumed.
 * FORCED: shaping_local. The per-item threshold update is dead, but removing
 * it adds a word. The dot helpers use addressable outputs, and the second
 * pass reuses its probe for the selected segment's endpoints. */
#ifdef SF_PS1_MATCHING
void sub_80089684(SfEfGobj *gobj, SfEfCollect *c, SfEfGroup *g)
{
    typedef SfEfVec Vec;
    typedef SfEfEdge Edge;
    extern Vec SfFriendlyScratch_8010DDBC;
    extern void sub_8006E6A8(void *gobj, int32_t probe, int32_t height, void *offset, void *pos, void *dir,
                             uint8_t *left, uint8_t *right, void *push);
    SfEfLine edge;
    int32_t facing;
    int32_t dist;
    uint8_t hit;
    uint8_t left, right;
    int32_t index = 0;
    Edge *best;
    Edge *e;
    Edge *it;
    uint32_t pass;
#define DROP()                                                                \
    {                                                                         \
        Edge *t = g->items[index];                                            \
        g->items[index] = g->items[g->count - 1];                             \
        g->items[g->count - 1] = t;                                           \
        g->count--;                                                           \
    }
#define SOLVE(u, v, t) iFriendlySolveForYOn2dLine(best->a.u, best->a.v, best->dir.u, best->dir.v, t)

    best = 0;
    for (; index < g->count;) {
        e = g->items[index];
        sfEfDotWhole(&c->dir, &e->normal, &facing);
        if (facing < g->dotMin || facing > g->dotMax) {
            DROP();
            continue;
        }
        e->dot = facing;
        edge.start = e->a;
        edge.dir = e->normal;
        dist = sfEfPlaneDist(&c->pos, &edge.start, &edge.dir);
        if (dist < g->distMin || dist > g->distMax) {
            DROP();
            continue;
        }
        index++;
    }
    {
        SfEfLine probe;

        for (pass = 0; !best && pass < 2; pass++) {
            for (index = 0; index < g->count; index++) {
                int32_t threshold = 0x7fffffff;

                e = g->items[index];
                edge.start = e->a;
                edge.dir = e->dir;
                if (!pass) {
                    probe.start = c->pos;
                    probe.dir = e->normal;
                    sfEfSegment(&probe, &edge, &hit, 0);
                } else {
                    Vec offset;

                    offset.x = e->normal.z;
                    offset.y = 0;
                    offset.z = -e->normal.x;
                    offset.x = EGSMathFIXMul(offset.x, 40);
                    offset.y = EGSMathFIXMul(offset.y, 40);
                    offset.z = EGSMathFIXMul(offset.z, 40);
                    probe.start.x = c->pos.x - offset.x;
                    probe.start.y = c->pos.y - offset.y;
                    probe.start.z = c->pos.z - offset.z;
                    probe.dir = e->normal;
                    sfEfSegment(&probe, &edge, &hit, 0);
                    if (!hit) {
                        probe.start.x = c->pos.x + offset.x;
                        probe.start.y = c->pos.y + offset.y;
                        probe.start.z = c->pos.z + offset.z;
                        sfEfSegment(&probe, &edge, &hit, 0);
                    }
                }
                if (hit && (!best || e->dot < threshold)) {
                    best = e;
                    threshold = e->dot;
                }
            }
        }
        gobj->move->flags194 &= ~(1 << g->flagBit);
        gobj->move->flags194 &= ~(1 << g->leftBit);
        gobj->move->flags194 &= ~(1 << g->rightBit);
        g->best = best;
        if (best) {
            Vec size;
            int32_t low, high;

            size.x = abs(best->dir.x);
            size.y = abs(best->dir.y);
            size.z = abs(best->dir.z);
            low = 0x7fffffff;
            high = -0x7fffffff;
            for (it = best->head; it; it = it->next) {
                int32_t a, b;

                if (size.x > size.z) {
                    a = it->a.x;
                    b = it->b.x;
                } else {
                    a = it->a.z;
                    b = it->b.z;
                }
                if (a < low)
                    low = a;
                if (b < low)
                    low = b;
                if (a > high)
                    high = a;
                if (b > high)
                    high = b;
            }
            if (size.x > size.z) {
                if (best->dir.x < 0)
                    sfEfSwap(&low, &high);
                probe.start.x = low;
                probe.start.y = SOLVE(x, y, low);
                probe.start.z = SOLVE(x, z, low);
                probe.dir.x = high;
                probe.dir.y = SOLVE(x, y, high);
                probe.dir.z = SOLVE(x, z, high);
            } else {
                if (best->dir.z < 0)
                    sfEfSwap(&low, &high);
                probe.start.x = SOLVE(z, x, low);
                probe.start.y = SOLVE(z, y, low);
                probe.start.z = low;
                probe.dir.x = SOLVE(z, x, high);
                probe.dir.y = SOLVE(z, y, high);
                probe.dir.z = high;
            }
            best->a = probe.start;
            best->b = probe.dir;
            best->dir.x = probe.dir.x - probe.start.x;
            best->dir.y = probe.dir.y - probe.start.y;
            best->dir.z = probe.dir.z - probe.start.z;
            gobj->move->flags194 |= 1 << g->flagBit;
            sub_8006E6A8(gobj, g->probe, (gobj->type->flags & 2) ? 24 : 12, &SfFriendlyScratch_8010DDBC, &best->a, &best->dir,
                         &left, &right, 0);
            if (left) {
                best->left = 0;
            } else {
                best->left = 1;
                gobj->move->flags194 |= 1 << g->leftBit;
            }
            if (right) {
                best->right = 0;
            } else {
                best->right = 1;
                gobj->move->flags194 |= 1 << g->rightBit;
            }
        }
    }
#undef DROP
#undef SOLVE
}
#endif
