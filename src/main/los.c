/* SF1 unit: main_a_retail part 78 of 278 */
/* LOSGetGobjLOSTestPoint: retail 0x8003A2A8, 288 bytes; prototype 0x8003A980 (SIPHON.MAP). */
void LOSGetGobjLOSTestPoint(void * gobj_view, void * point)
{
    typedef struct Matrix { int32_t opaque_00[5]; int32_t x, y, z; } Matrix;
    uint8_t *gobj = (uint8_t *)gobj_view;
    int32_t *out = (int32_t *)point;
    uint8_t *frame;
    if ((uint8_t)(gobj[34] - 1) < 2 && (*(uint32_t *)(*(uint8_t **)((frame = *(uint8_t **)(gobj + 8)) + 16) + 40) & 0x400000)
            && !(frame[8] & 0x10) && *(void **)(gobj + 12) != 0) {
        out[0] = (**(Matrix ***)(frame + 24))->x;
        out[1] = (**(Matrix ***)(*(uint8_t **)(gobj + 8) + 24))->y;
        out[2] = (**(Matrix ***)(*(uint8_t **)(gobj + 8) + 24))->z;
        out[1] = -out[1] - 8;
    } else {
        out[0] = (*(Matrix **)(*(uint8_t **)(gobj + 8) + 12))->x;
        out[1] = (*(Matrix **)(*(uint8_t **)(gobj + 8) + 12))->y;
        out[2] = (*(Matrix **)(*(uint8_t **)(gobj + 8) + 12))->z;
        out[1] = -out[1];
    }
}


/* SF1 unit: counterpart_matches part 111 of 127 */
/* 0x8003A3C8: _LOSPoint2Point (prototype MAP name). Point-to-point line-of-sight query: builds the segment context (origin, delta, midpoint, radius = half length + 0xF00) in the current gGabeSector, runs the collision walk (sub_80076C58, ignoring the source object when it is the 666 sentinel) and copies the hit flag, position, normal and info back to the request. Retail adds an optional window pass: WindowLOSLoop on the scratchpad stack, the window-hit flag from losWindowCount and a copy of dummyCobjInfo tagged with the first window object. The 16-byte stack slot below the context is unused in retail. gGabeSector is reached absolutely (--absolute-externs). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t _LOSPoint2Point(void *request)
{
    typedef struct SfLosVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfLosVec;
    typedef struct SfLosHitInfo {
        uint32_t obj;
        uint8_t kind;
        uint8_t b05;
        uint8_t b06;
        uint8_t b07;
        uint8_t b08;
        uint8_t pad09[3];
        uint32_t w0c;
        uint32_t w10;
    } SfLosHitInfo;
    typedef struct SfLosRequest {
        SfLosVec *from;
        SfLosVec *to;
        uint32_t from_obj;
        uint32_t to_obj;
        uint8_t opaque10[12];
        uint8_t *no_hit;
        SfLosVec *hit_pos;
        SfLosVec *hit_normal;
        SfLosHitInfo *hit_info;
        uint8_t *window_hit;
        SfLosHitInfo *window_info;
    } SfLosRequest;
    typedef struct SfLosContext {
        int16_t sector;
        uint8_t pad02[2];
        uint32_t w04;
        uint8_t want_none;
        uint8_t opaque09[151];
        uint32_t ignore;
        uint32_t target;
        uint8_t first;
        uint8_t pad_a9[3];
        SfLosVec from;
        SfLosVec delta;
        SfLosVec mid;
        int32_t radius;
        int32_t length;
        int32_t half_length;
        int32_t nearest;
        uint8_t hit;
        uint8_t pad_ed[3];
        SfLosVec hit_pos;
        SfLosVec hit_normal;
        SfLosHitInfo hit_info;
    } SfLosContext;
#define SF_LOS_HALF(v) ((v) >= 0 ? (v) >> 1 : -(-(v) >> 1))
#ifdef SF_PS1_MATCHING
    extern int32_t sfLosWindowCount[] __asm__("losWindowCount");
#define SF_LOS_WINDOW_COUNT sfLosWindowCount[0]
#else
    extern int32_t losWindowCount;
#define SF_LOS_WINDOW_COUNT losWindowCount
#endif
    extern int32_t losWindowArray[];
    extern SfLosHitInfo dummyCobjInfo;
    extern int16_t gGabeSector;
    extern void sub_80076C58();
    extern void WindowLOSLoop(void *ctx);
    SfLosRequest *r = (SfLosRequest *)request;
    SfLosVec from;
    SfLosVec delta;
    SfLosVec half;
    SfLosVec mid;
    SfLosVec unused_view;
    SfLosContext ctx;
    int32_t length;
    int32_t half_length;
    SfLosContext *pctx;

    (void)unused_view;
    from = *r->from;
    delta.x = r->to->x - r->from->x;
    delta.y = r->to->y - r->from->y;
    delta.z = r->to->z - r->from->z;
    EGSMath_VectorModulus(&delta, &length);
    half_length = SF_LOS_HALF(length);
    half.x = SF_LOS_HALF(delta.x);
    half.y = SF_LOS_HALF(delta.y);
    half.z = SF_LOS_HALF(delta.z);
    mid.x = from.x + half.x;
    mid.y = from.y + half.y;
    mid.z = from.z + half.z;
    ctx.w04 = 0;
    ctx.sector = gGabeSector;
    ctx.want_none = r->hit_pos == 0;
    ctx.from = from;
    ctx.delta = delta;
    ctx.mid = mid;
    ctx.ignore = r->from_obj;
    ctx.target = r->to_obj;
    ctx.radius = half_length + 0xF00;
    ctx.length = length;
    ctx.half_length = half_length;
    ctx.first = 1;
    ctx.nearest = 0x7FFFFFFF;
    ctx.hit = 0;
    ctx.hit_pos = *r->to;
    if (r->to_obj != 0) {
        ctx.hit_info.obj = r->to_obj;
        ctx.hit_info.kind = 2;
        ctx.hit_info.b05 = 0;
        ctx.hit_info.b06 = 0;
        ctx.hit_info.b07 = 0;
        ctx.hit_info.w0c = 0;
        ctx.hit_info.b08 = 0;
        ctx.hit_info.w10 = 0;
    } else {
        ctx.hit_info.obj = 0;
        ctx.hit_info.kind = 0;
        ctx.hit_info.b05 = 0;
        ctx.hit_info.b06 = 0;
        ctx.hit_info.b07 = 0;
        ctx.hit_info.w0c = 0;
        ctx.hit_info.b08 = 0;
        ctx.hit_info.w10 = 0;
    }
    sub_80076C58((void *)&ctx, 0, r->from_obj == 666);
    if (r->no_hit != 0) {
        *r->no_hit = ctx.hit != 1;
    }
    if (r->hit_pos != 0) {
        *r->hit_pos = ctx.hit_pos;
        if (r->hit_normal != 0 && ctx.hit == 1) {
            *r->hit_normal = ctx.hit_normal;
        }
        if (r->hit_info != 0) {
            *r->hit_info = ctx.hit_info;
        }
    }
    if (r->window_hit != 0 && r->window_info != 0) {
        ctx.hit = 0;
        ctx.hit_info.obj = 0;
        ctx.hit_info.kind = 0;
        ctx.hit_info.b05 = 0;
        ctx.hit_info.b06 = 0;
        ctx.hit_info.b07 = 0;
        ctx.hit_info.w0c = 0;
        ctx.hit_info.b08 = 0;
        ctx.hit_info.w10 = 0;
        pctx = &ctx;
        SF_SPAD_CALL1(WindowLOSLoop, pctx);
        *r->window_hit = SF_LOS_WINDOW_COUNT != 0;
        {
            SfLosHitInfo *dummy = &dummyCobjInfo;
            dummy->kind = 2;
            dummy->obj = (uint32_t)losWindowArray[0];
            *r->window_info = *dummy;
        }
    }
    return 0;
#undef SF_LOS_HALF
#undef SF_LOS_WINDOW_COUNT
}


/* SF1 unit: main_a_retail part 84 of 278 */
/* _LOSPointAlongDirection: retail 0x8003A7FC, 192 bytes; prototype 0x8003AF34 (SIPHON.MAP). */
int32_t _LOSPointAlongDirection(void * los_view)
{
    typedef struct Los { int32_t *from; int32_t *to; void *source; void *target; int32_t *direction; void *opaque_14; int32_t distance; } Los;
    extern int32_t _LOSPoint2Point(void *los);
    Los *los = (Los *)los_view;
    int32_t end[3];
    int32_t delta[3];
    int32_t *p = delta;
    p[0] = EGSMathFIXMul(los->direction[0], los->distance);
    p[1] = EGSMathFIXMul(los->direction[1], los->distance);
    p[2] = EGSMathFIXMul(los->direction[2], los->distance);
    end[0] = los->from[0] + delta[0];
    end[1] = los->from[1] + delta[1];
    end[2] = los->from[2] + delta[2];
    los->to = end;
    return (uint8_t)_LOSPoint2Point(los);
}

/* _LOSGobjAlongDirection: retail 0x8003AAB0, 216 bytes; prototype 0x8003B1E8 (SIPHON.MAP). */
int32_t _LOSGobjAlongDirection(void * los_view)
{
    typedef struct Los { int32_t *from; int32_t *to; void *source; void *target; int32_t *direction; void *opaque_14; int32_t distance; } Los;
    extern void LOSGetGobjLOSTestPoint(void *gobj, void *point);
    extern int32_t _LOSPoint2Point(void *los);
    Los *los = (Los *)los_view;
    SfOffset4 start;
    SfOffset4 end;
    int32_t delta[3];
    int32_t *p;
    uint8_t *gobj = (uint8_t *)los->source;
    if (gobj == 0 || *(void **)(gobj + 8) == 0)
        return 0;
    LOSGetGobjLOSTestPoint(gobj, &start);
    p = delta;
    p[0] = EGSMathFIXMul(los->direction[0], los->distance);
    p[1] = EGSMathFIXMul(los->direction[1], los->distance);
    p[2] = EGSMathFIXMul(los->direction[2], los->distance);
    end.word[0] = start.word[0] + delta[0];
    end.word[1] = start.word[1] + delta[1];
    end.word[2] = start.word[2] + delta[2];
    los->from = (int32_t *)&start;
    los->to = (int32_t *)&end;
    return (uint8_t)_LOSPoint2Point(los);
}


/* SF1 unit: main_a_retail part 220 of 278 */
/* _LOSPointAlongAngleDirectionYXZ: retail 0x8003A8BC, 248 bytes; prototype 0x8003AFF4 (SIPHON.MAP). */
int32_t _LOSPointAlongAngleDirectionYXZ(void * los_view)
{
    typedef struct Los { int32_t *from; int32_t *to; void *source; int32_t target; int32_t *direction; void *angle; int32_t distance; } Los;
    extern int32_t EGSGeometry_VectorRotateYXZ(int32_t *vector, int32_t *angles, int32_t *output);
    extern int32_t _LOSPoint2Point(void *los);
    Los *los = (Los *)los_view;
    int32_t end[3];
    SfOffset4 dir = { { 0, 0, 4096, 0 } };
    int32_t *p = (int32_t *)dir.word;
    EGSGeometry_VectorRotateYXZ((int32_t *)&dir, (int32_t *)los->angle, (int32_t *)&dir);
    p[0] = EGSMathFIXMul(dir.word[0], los->distance);
    p[1] = EGSMathFIXMul(dir.word[1], los->distance);
    p[2] = EGSMathFIXMul(dir.word[2], los->distance);
    end[0] = los->from[0] + dir.word[0];
    end[1] = los->from[1] + dir.word[1];
    end[2] = los->from[2] + dir.word[2];
    los->to = end;
    los->target = -1;
    return (uint8_t)_LOSPoint2Point(los);
}

/* _LOSGobjAlongAngleDirectionYXZ: retail 0x8003AB88, 280 bytes; prototype 0x8003B2C0 (SIPHON.MAP). */
int32_t _LOSGobjAlongAngleDirectionYXZ(void * los_view)
{
    typedef struct Los { int32_t *from; int32_t *to; void *source; int32_t target; int32_t *direction; void *angle; int32_t distance; } Los;
    extern void LOSGetGobjLOSTestPoint(void *gobj, void *point);
    extern int32_t EGSGeometry_VectorRotateYXZ(int32_t *vector, int32_t *angles, int32_t *output);
    extern int32_t _LOSPoint2Point(void *los);
    Los *los = (Los *)los_view;
    SfOffset4 start;
    SfOffset4 end;
    SfOffset4 dir = { { 0, 0, 4096, 0 } };
    int32_t *p = (int32_t *)dir.word;
    uint8_t *gobj = (uint8_t *)los->source;
    if (gobj == 0 || *(void **)(gobj + 8) == 0)
        return 0;
    LOSGetGobjLOSTestPoint(gobj, &start);
    EGSGeometry_VectorRotateYXZ((int32_t *)&dir, (int32_t *)los->angle, (int32_t *)&dir);
    p[0] = EGSMathFIXMul(p[0], los->distance);
    p[1] = EGSMathFIXMul(p[1], los->distance);
    p[2] = EGSMathFIXMul(p[2], los->distance);
    end.word[0] = start.word[0] + dir.word[0];
    end.word[1] = start.word[1] + dir.word[1];
    end.word[2] = start.word[2] + dir.word[2];
    los->from = (int32_t *)&start;
    los->to = (int32_t *)&end;
    return (uint8_t)_LOSPoint2Point(los);
}


/* SF1 unit: main_a_retail part 59 of 278 */
/* _LOSGobj2Point: retail 0x8003AA50, 96 bytes; prototype 0x8003B188 (SIPHON.MAP). */
int32_t _LOSGobj2Point(void ** los)
{
    extern void LOSGetGobjLOSTestPoint(void *gobj, void *point);
    extern int32_t _LOSPoint2Point(void *los);
    SfOffset4 point;
    uint8_t *gobj = (uint8_t *)los[2];
    if (gobj == 0 || *(void **)(gobj + 8) == 0)
        return 0;
    LOSGetGobjLOSTestPoint(gobj, &point);
    los[0] = &point;
    return (uint8_t)_LOSPoint2Point(los);
}

/* _LOSGobj2Gobj: retail 0x8003A9B4, 156 bytes; prototype 0x8003B0EC (SIPHON.MAP). */
int32_t _LOSGobj2Gobj(void ** los)
{
    extern void LOSGetGobjLOSTestPoint(void *gobj, void *point);
    extern int32_t _LOSPoint2Point(void *los);
    SfOffset4 from;
    SfOffset4 to;
    uint8_t *source = (uint8_t *)los[2];
    uint8_t *target;
    if (source == 0 || (target = (uint8_t *)los[3]) == 0 || *(void **)(source + 8) == 0 || *(void **)(target + 8) == 0)
        return 0;
    LOSGetGobjLOSTestPoint(source, &from);
    LOSGetGobjLOSTestPoint(los[3], &to);
    los[0] = &from;
    los[1] = &to;
    return (uint8_t)_LOSPoint2Point(los);
}


/* SF1 unit: counterpart_matches part 30 of 127 */
/* 0x8003ACA0: _LOSPoint2PointCollide (prototype MAP name). Builds a line-of-sight
   context for the segment between two points, runs the LOS sweep
   (sub_80076C58) and copies the requested hit results back. Built without
   --dont-force-G0. */
uint8_t _LOSPoint2PointCollide(uint8_t *req)
{
    typedef struct SfLosP2PVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfLosP2PVec;
    typedef struct SfLosP2PHit {
        uint32_t obj;
        uint8_t kind;
        uint8_t b05;
        uint8_t b06;
        uint8_t b07;
        uint8_t b08;
        uint8_t pad09[3];
        uint32_t w0c;
        uint32_t w10;
    } SfLosP2PHit;
    typedef struct SfLosP2PRequest {
        SfLosP2PVec *from;
        SfLosP2PVec *to;
        uint32_t from_obj;
        uint32_t to_obj;
        uint8_t opaque10[12];
        uint8_t *no_hit;
        SfLosP2PVec *hit_pos;
        SfLosP2PVec *hit_normal;
        SfLosP2PHit *hit_info;
    } SfLosP2PRequest;
    typedef struct SfLosP2PContext {
        int16_t sector;
        uint8_t pad02[2];
        uint32_t w04;
        uint8_t want_none;
        uint8_t opaque09[151];
        uint32_t ignore;
        uint32_t target;
        uint8_t first;
        uint8_t pad_a9[3];
        SfLosP2PVec from;
        SfLosP2PVec delta;
        SfLosP2PVec mid;
        int32_t radius;
        int32_t length;
        int32_t half_length;
        int32_t nearest;
        uint8_t hit;
        uint8_t pad_ed[3];
        SfLosP2PVec hit_pos;
        SfLosP2PVec hit_normal;
        SfLosP2PHit hit_info;
    } SfLosP2PContext;
#define SF_LOS_P2P_HALF(v) ((v) >= 0 ? (v) >> 1 : -(-(v) >> 1))
    extern int16_t gGabeSector;
    extern void sub_80076C58(SfLosP2PContext *ctx, int32_t mode, int32_t flags);
    SfLosP2PRequest *r = (SfLosP2PRequest *)req;
    SfLosP2PVec from;
    SfLosP2PVec delta;
    SfLosP2PVec half;
    SfLosP2PVec mid;
    SfLosP2PContext ctx;
    int32_t length;
    int32_t half_length;

    from = *r->from;
    delta.x = r->to->x - r->from->x;
    delta.y = r->to->y - r->from->y;
    delta.z = r->to->z - r->from->z;
    EGSMath_VectorModulus(&delta, &length);
    half_length = SF_LOS_P2P_HALF(length);
    half.x = SF_LOS_P2P_HALF(delta.x);
    half.y = SF_LOS_P2P_HALF(delta.y);
    half.z = SF_LOS_P2P_HALF(delta.z);
    mid.x = from.x + half.x;
    mid.y = from.y + half.y;
    mid.z = from.z + half.z;
    ctx.w04 = 0;
    ctx.sector = gGabeSector;
    ctx.want_none = r->hit_pos == 0 && r->hit_normal == 0 && r->hit_info == 0;
    ctx.from = from;
    ctx.delta = delta;
    ctx.mid = mid;
    ctx.ignore = r->from_obj;
    ctx.target = r->to_obj;
    ctx.radius = half_length + 0xF00;
    ctx.length = length;
    ctx.half_length = half_length;
    ctx.first = 1;
    ctx.nearest = 0x7FFFFFFF;
    ctx.hit = 0;
    ctx.hit_pos = *r->to;
    if (r->to_obj != 0) {
        ctx.hit_info.obj = r->to_obj;
        ctx.hit_info.kind = 2;
        ctx.hit_info.b05 = 0;
        ctx.hit_info.b06 = 0;
        ctx.hit_info.b07 = 0;
        ctx.hit_info.w0c = 0;
        ctx.hit_info.b08 = 0;
        ctx.hit_info.w10 = 0;
    } else {
        ctx.hit_info.obj = 0;
        ctx.hit_info.kind = 0;
        ctx.hit_info.b05 = 0;
        ctx.hit_info.b06 = 0;
        ctx.hit_info.b07 = 0;
        ctx.hit_info.w0c = 0;
        ctx.hit_info.b08 = 0;
        ctx.hit_info.w10 = 0;
    }
    sub_80076C58(&ctx, 1, 0);
    if (r->no_hit != 0) {
        *r->no_hit = ctx.hit != 1;
    }
    if (r->hit_pos != 0) {
        *r->hit_pos = ctx.hit_pos;
    }
    if (r->hit_normal != 0 && ctx.hit == 1) {
        *r->hit_normal = ctx.hit_normal;
    }
    if (r->hit_info != 0) {
        *r->hit_info = ctx.hit_info;
    }
    return 0;
#undef SF_LOS_P2P_HALF
}


/* SF1 unit: main_a_retail part 11 of 278 */
/* InterfaceSetAddLevelSpecificNPCCallback: retail 0x8003B020, 16 bytes; prototype 0x8003B758 (SIPHON.MAP). */
void * InterfaceSetAddLevelSpecificNPCCallback(void * callback)
{
    extern void * SfInterfaceAddLevelSpecificNPCCallback;
    void *previous = SfInterfaceAddLevelSpecificNPCCallback;
    SfInterfaceAddLevelSpecificNPCCallback = callback;
    return previous;
}


/* SF1 unit: counterpart_matches part 82 of 127 */
/* 0x8003B030: InterfaceForceOff (prototype and demo MAP name). Shortens every running interface fade timer (seven words at gMultiTextures+0x128, inside that MAP data span) to one tick, switches the interface mode to 0 and animates it twice, then parks the six radar line polygons off screen and snaps the four slide rows to their start positions. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void InterfaceForceOff(void)
{
    typedef struct SfIfaceLinePoly {
        uint32_t pad_0[4];
        uint32_t xy0;
        uint32_t xy1;
    } SfIfaceLinePoly;
    typedef struct SfIfaceSlideRow {
        int32_t from_a;
        int32_t to_a;
        int32_t from_b;
        int32_t to_b;
        uint8_t pad_10[20];
    } SfIfaceSlideRow;
    extern SfIfaceSlideRow SfInterfaceSlideRows[4];
#ifdef SF_PS1_MATCHING
    extern int32_t sfIfaceMulti[] __asm__("gMultiTextures");
#define SF_IFO_FADE (sfIfaceMulti + 74)
    extern SfIfaceLinePoly sfIfaceLinePolys[6] __asm__("SfRadarLinePolysC");
#define SF_IFO_POLYS sfIfaceLinePolys
#else
    extern long gMultiTextures[];
#define SF_IFO_FADE ((int32_t *)gMultiTextures + 74)
    extern uint32_t SfRadarLinePolysC[6][6];
#define SF_IFO_POLYS ((SfIfaceLinePoly *)SfRadarLinePolysC)
#endif
    extern int32_t InterfaceSetMode(int32_t mode);
    extern uint8_t InterfaceAnimate(void);
    int32_t i;
    uint32_t off;
    SfIfaceLinePoly *poly;

    for (i = 1; i < 8; i++) {
        if (SF_IFO_FADE[i - 1] > 0) {
            SF_IFO_FADE[i - 1] = 1;
        }
    }
    InterfaceSetMode(0);
    InterfaceAnimate();
    InterfaceAnimate();
    i = 0;
    off = 0x04000400;
    poly = SF_IFO_POLYS;
    for (; i < 6; i++) {
        (poly++)->xy1 = off;
        SF_IFO_POLYS[i].xy0 = off;
    }
    SfInterfaceSlideRows[1].from_a = SfInterfaceSlideRows[0].from_a;
    SfInterfaceSlideRows[1].from_b = SfInterfaceSlideRows[0].from_b;
    for (i = 0; i < 4; i++) {
        SfInterfaceSlideRows[i].to_a = SfInterfaceSlideRows[i].from_a;
        SfInterfaceSlideRows[i].to_b = SfInterfaceSlideRows[i].from_b;
    }
}

