/* Claude SF1 matcher B round 15 (2026-12-13): clean MAIN matches. Reconstructed from US retail SCUS_942.40. */
#include "sf/recovered.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations */
#endif

/* 0x80075B08: sub_80075B08 = CobjLoop (SIPHON.MAP prototype CobjLoop 0x8007567C, same 888-byte size; the address name is kept because existing callers bind sub_80075B08). Runs a collision query over the two dummy sectors (game objects, rotated boxes), the query's own sector and its neighbour list in the level data: optional sector filter, then for kinds 0/4 of a terrain sector the sector's rotated boxes (kind 0: boxes with flag bit 0; kind 4: hot boxes, flag 0x10, callback HotboxCallback, inside flag = bit 9), otherwise the sector's object list for the kind; node filter + callback on enter/leave, stop on first hit when asked. Written fresh from the retail disassembly with the SF3 CobjLoop (SF3 recovered cobj_loop.c) as the structural model, without SF3's bit arrays and scratchpad call. Header byte-pointer globals (gLevData, gTerrSector, dummy sectors) are read through block-scope struct types (borderline, ordinary typed access). PS1-only. */
#ifdef SF_PS1_MATCHING
int32_t sub_80075B08(void *qv)
{
    typedef struct CobjNode {
        void *box;
        uint8_t type;
        uint8_t unk05;
        uint8_t flags;
        uint8_t pooled;
        uint8_t unk08;
        uint8_t pad09[3];
        void (*callback)(struct CobjNode *node, int32_t kind, int32_t arg);
        struct CobjNode *next;
    } CobjNode;

    typedef struct CobjTerrSector {
        void *model;
        uint8_t pad04[16];
        void *collisionModel;
        uint8_t pad18[16];
        CobjNode *lists[5];
    } CobjTerrSector;

    typedef struct CobjQuery {
        int16_t sector;
        int32_t kind;
        uint8_t stopOnHit;
        void (*sectorFilter)(void *model, void *self, uint8_t *ok);
        uint8_t pad10[0x88];
        void (*nodeFilter)(CobjNode *node, void *self, uint8_t *ok);
        int32_t arg;
    } CobjQuery;

    typedef struct CobjLevData {
        uint8_t pad00[144];
        uint8_t sectorNeighbors[64][15];
    } CobjLevData;

    typedef struct CobjRotBox {
        uint32_t flags;
        uint8_t pad04[68];
    } CobjRotBox;

    extern uint8_t *gLevData;
    extern uint8_t *gTerrSector;
    extern int32_t gTerrSectorCount;
    extern uint8_t gCobjDummySector_Gobj[];
    extern uint8_t gCobjDummySector_RotBox[64];
    extern void HotboxCallback(CobjNode *node, int32_t kind, int32_t arg);

    CobjQuery *q = qv;
    uint8_t ok;
    uint32_t count;
    CobjRotBox *boxes;
    uint8_t *links = ((CobjLevData *)gLevData)->sectorNeighbors[q->sector];
    CobjTerrSector *ts;
    CobjNode *obj;
    int32_t i;
    uint32_t j;
    uint8_t rotbox;
    uint8_t done;
    int32_t kind;
    int32_t n;
    void (*cb)(CobjNode *, int32_t, int32_t);

    for (i = -3; ; i++) {
        switch (i) {
        default:
            if (i == -1) {
                n = q->sector;
                if (n < gTerrSectorCount && n >= 0)
                    ts = &((CobjTerrSector *)gTerrSector)[n];
                else
                    ts = NULL;
            } else {
                n = links[i];
                if (n < gTerrSectorCount)
                    ts = &((CobjTerrSector *)gTerrSector)[n];
                else
                    ts = NULL;
            }
            break;
        case -2:
            ts = (CobjTerrSector *)gCobjDummySector_RotBox;
            break;
        case -3:
            ts = (CobjTerrSector *)gCobjDummySector_Gobj;
            break;
        }
        if (ts == NULL)
            return 1;
        if (q->sectorFilter != NULL && ts->collisionModel != NULL)
            q->sectorFilter(&ts->collisionModel, &q->sectorFilter, &ok);
        else
            ok = 1;
        if (!ok)
            continue;
        {
        CobjNode node;
        rotbox = 0;
        j = 0;
        kind = q->kind;
        node.box = NULL;
        node.type = 1;
        node.unk05 = 1;
        node.flags = 0;
        node.pooled = 0;
        node.callback = NULL;
        node.unk08 = 0;
        node.next = NULL;
        if (i >= -1 && (kind == 4 || kind == 0)) {
            rotbox = 1;
            EGSDisplayGetSectorRotBoxList(ts->model, &count, (uint8_t **)&boxes);
            obj = &node;
        } else {
            obj = ts->lists[kind];
        }
        while (obj != NULL) {
            done = 0;
            if (rotbox) {
                for (;;) {
                    if (j >= count) {
                        done = 1;
                        break;
                    }
                    node.box = &boxes[j];
                    if (kind == 0 && (boxes[j].flags & 1)) {
                        node.callback = NULL;
                        break;
                    }
                    if (kind == 4 && (boxes[j].flags & 0x10)) {
                        node.callback = HotboxCallback;
                        obj->unk08 = (boxes[j].flags >> 9) & 1;
                        break;
                    }
                    j++;
                }
                if (done)
                    break;
            }
            if (q->nodeFilter != NULL) {
                ok = 0;
                q->nodeFilter(obj, &q->nodeFilter, &ok);
                cb = obj->callback;
                if (cb != NULL && (ok ? obj->unk08 == 0 : obj->unk08 == 1))
                    cb(obj, q->kind, q->arg);
                if (ok && q->stopOnHit == 1)
                    return 1;
            }
            if (rotbox)
                j++;
            else
                obj = obj->next;
        }
        }
    }
}
#endif

/* 0x800C9140: sub_800C9140 = retail EGSDisplaySortFogScrim (6 arguments; called twice from sub_800C973C/EGSDisplaySort; SF2/SF3 have a shorter 784-byte EGSDisplaySortFogScrim). Sets camera 0's projection and view (counter cleared, view matrix copied from the camera frame), builds the scrim matrix at the camera position (height optionally rescaled about the fog base height, rounded toward zero), stores primitive class/flags/depth into the fog record, flips the Y axis of the matrix, then sorts the fog (EGSDisplaySortFog) and adds a draw-mode tpage packet; unless mode 4, also a full-screen semi-transparent TILE in the fog colour (infrared camera: green channel = brightest fog channel, via MAX) and a SetDrawMode packet with the fog's blend rate. Written fresh from the retail disassembly (the Copilot draft round192-render-fog-scrim.c scored 88/270). FORCED (publisher r11, delivered clean): duplicate_alias - the camera frame pointer is read through two views (local CAMERA for the matrix copy, header gCameraArray.frame_00 for the position); the delivered dead store 'pos.y = y; pos.y = y + base' was rewritten as 'pos.y = y; pos.y += base' (exact; without the first store 266/267). Borderline (ordinary C): block-scope CAMERA/FOG/OT macros view the header-typed gCameraArray prefix, the int32 header gFogInfo and the void* OT parameter through local struct types; the post-call camera-position reads use the header's gCameraArray.frame_00 (SfAddress) cast to SfMatrix32*; MAX is a block-local macro. PS1-only. */
#ifdef SF_PS1_MATCHING
void sub_800C9140(uint32_t primitiveClass, uint32_t flags, int32_t mode, int32_t depth, void *otArg,
                  uint8_t useCameraHeight)
{
    typedef struct SfFsCamera {
        SfMatrix32 *frame;
        uint16_t projection;
        uint8_t flags;
        uint8_t pad07[17];
        uint32_t counter;
        SfMatrix32 matrix;
        uint8_t pad3c[44];
        uint8_t view[1];
    } SfFsCamera;
    typedef struct SfFsFog {
        uint32_t primitiveClass;
        uint32_t flags;
        uint8_t pad08[8];
        int32_t depth;
        int32_t abr;
        uint8_t red, green, blue;
        uint8_t pad1b[37];
        int32_t baseHeight;
        int32_t heightScale;
    } SfFsFog;
    typedef struct SfFsOT {
        uint32_t length;
        uint32_t *org;
    } SfFsOT;
    typedef struct SfFsTile {
        uint8_t tag[3];
        uint8_t len;
        uint8_t r0, g0, b0, code;
        int16_t x0, y0, w, h;
    } SfFsTile;
    extern uint32_t *GsOUT_PACKET_P;
    extern void EGSDisplaySortFog(SfFsFog *fog, uint32_t *ot);
    extern void EGSMiscMemcpy(void *dst, void *src, int32_t words);
    extern void SetDrawTPage(void *p, int dfe, int dtd, int tpage);
    extern void SetDrawMode(void *p, int dfe, int dtd, int tpage, void *tw);
#define CAMERA ((SfFsCamera *)&gCameraArray)
#define FOG ((SfFsFog *)gFogInfo)
#define OT ((SfFsOT *)otArg)
#define MAX(a, b) ((a) < (b) ? (b) : (a))
    SfMatrix32 matrix;
    struct { int32_t x, y, z; } pos;
    uint32_t tpage[2];
    SfFsTile tile;
    uint32_t drawMode[3];
    uint32_t *packet;
    int32_t infrared;
    int32_t brightest;
    int32_t y;
    int32_t product;

    matrix = gEGSIdentityMatrix;
    infrared = CAMERA->flags & 0x10;
    GsSetProjection(CAMERA->projection);
    CAMERA->counter = 0;
    CAMERA->matrix = *CAMERA->frame;
    GsSetView2(CAMERA->view);
    /* FORCED: duplicate_alias (publisher r11) - the camera frame pointer is read through the local CAMERA view for the
       matrix copy above and through the header gCameraArray.frame_00 here; one view for both gives 1072 B (CAMERA->frame
       here 185/267, frame_00 for the copy 39/267). */
    pos.x = ((SfMatrix32 *)gCameraArray.frame_00)->translation[0];
    pos.y = ((SfMatrix32 *)gCameraArray.frame_00)->translation[1];
    pos.z = ((SfMatrix32 *)gCameraArray.frame_00)->translation[2];
    pos.y = -pos.y;
    if (!useCameraHeight) {
        pos.y = pos.y - FOG->baseHeight;
        product = pos.y * FOG->heightScale;
        if (product < 0)
            y = -(-product >> 12);
        else
            y = product >> 12;
        pos.y = y;
        pos.y += FOG->baseHeight;
    }
    matrix.translation[0] = pos.x;
    matrix.translation[1] = pos.y;
    matrix.translation[2] = pos.z;
    FOG->primitiveClass = primitiveClass;
    FOG->flags = flags;
    FOG->depth = depth;
    matrix.rotation[1] = -matrix.rotation[1];
    matrix.rotation[3] = -matrix.rotation[3];
    matrix.rotation[5] = -matrix.rotation[5];
    matrix.rotation[7] = -matrix.rotation[7];
    matrix.translation[1] = -matrix.translation[1];
    EGSDisplaySetupGTE(&matrix);
    EGSDisplaySortFog(FOG, OT->org + depth);
    packet = GsOUT_PACKET_P;
    SetDrawTPage(tpage, 0, 1, GetTPage(2, 1, 0, 0) & 0xffff);
    EGSMiscMemcpy(packet, tpage, 2);
    a_prim(OT->org + depth, packet);
    packet += 2;
    if (mode != 4) {
        brightest = MAX(FOG->red, MAX(FOG->green, FOG->blue));

        tile.len = 3;
        tile.code = 0x60;
        tile.x0 = -208;
        tile.y0 = -136;
        tile.w = 416;
        tile.h = 272;
        tile.code |= 2;
        tile.r0 = infrared ? 0 : FOG->red;
        tile.g0 = infrared ? brightest : FOG->green;
        tile.b0 = infrared ? 0 : FOG->blue;
        EGSMiscMemcpy(packet, &tile, 4);
        a_prim(OT->org + depth, packet);
        packet += 4;
        SetDrawMode(drawMode, 0, 1, GetTPage(2, FOG->abr, 0, 0) & 0xffff, 0);
        EGSMiscMemcpy(packet, drawMode, 3);
        a_prim(OT->org + depth, packet);
        packet += 3;
    }
    GsOUT_PACKET_P = packet;
#undef CAMERA
#undef FOG
#undef OT
#undef MAX
}
#endif
