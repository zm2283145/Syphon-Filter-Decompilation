/* SF1 unit: demo_map_matches part 110 of 270 */
/* 0x80030DA8: TargetUpdateLinkRange (authored name; counterpart unnamed in both MAPs). Updates a linked object's range level: takes the cached range when either side is the player's type-2 object, otherwise the fuzzy XZ distance from the object to the linked object's frame position (Y negated) through EGSGeometry_GetFuzzyXZDistancePoint2Point, and stores (reference - distance) >> 5. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void TargetUpdateLinkRange(uint8_t *objPtr)
{
    typedef struct { uint8_t pad[20]; int32_t vx, vy, vz; } SfRangeFrame;
    typedef struct { uint8_t pad[12]; SfRangeFrame *frame; } SfRangeAnim;
    typedef struct { uint8_t pad[44]; int16_t range; } SfRangeInfo;
    typedef struct { int16_t index; uint8_t pad[46]; int16_t *base; int16_t level; } SfRangeLink;
    typedef struct { uint8_t pad0[2]; int16_t id; uint8_t pad4[4]; SfRangeAnim *anim; void *move; uint8_t pad16[4]; SfRangeLink *link; uint8_t pad24[4]; SfRangeInfo *info; uint8_t pad32[2]; uint8_t type; } SfRangeObj;
    SfRangeObj *obj = (SfRangeObj *)objPtr;
    extern void EGSGeometry_GetFuzzyXZDistancePoint2Point(void *a, void *b, int32_t *distance);
    SfRangeLink *link = obj->link;
    SfRangeObj *other = (SfRangeObj *)SF_CAS_OBJECT_STATE(link->index);
    int32_t pos[3];
    int32_t dist;

    if (obj->type == 2 && other->id == gPlayerOffset) {
        dist = obj->info->range;
    } else if (other->type == 2 && obj->id == gPlayerOffset) {
        dist = other->info->range;
    } else {
        pos[0] = other->anim->frame->vx;
        pos[1] = other->anim->frame->vy;
        pos[2] = other->anim->frame->vz;
        pos[1] = -pos[1];
        EGSGeometry_GetFuzzyXZDistancePoint2Point(obj->move, pos, &dist);
    }
    link->level = (*link->base - dist) >> 5;
}
#endif


/* SF1 unit: claude_main_r3 part 28 of 35 */
/* 0x80030EEC: TargetUpdateAnimationFrame (authored name). Copies the animation frame into an actor state (or clears it for non-player actors) depending on the player mode flags and the target mode. Match-main round 3, reconstructed from the US retail executable. */
void TargetUpdateAnimationFrame(uint8_t *obj)
{
    typedef struct SfAwAnim {
        uint8_t pad00[44];
        uint16_t frame;
    } SfAwAnim;
    typedef struct SfAwState {
        int16_t target;
        uint8_t pad02[46];
        SfAwAnim *anim;
        uint8_t pad34[20];
        uint16_t frame;
    } SfAwState;
    typedef struct SfAwMode {
        uint8_t pad00[8];
        uint8_t kind;
    } SfAwMode;
    typedef struct SfAwObj {
        uint8_t pad00[2];
        int16_t id;
        uint8_t pad04[12];
        void *mode;
        SfAwState *state;
    } SfAwObj;
    typedef struct SfAwInfo {
        int32_t type;
        uint8_t pad04[48];
        SfAwObj *runtime;
        uint8_t pad38[20];
    } SfAwInfo;
#ifdef SF_PS1_MATCHING
    extern SfAwInfo *sfAwInfos __asm__("gameObjectsInfo");
#define SF_AW_INFOS sfAwInfos
#else
#define SF_AW_INFOS ((SfAwInfo *)(void *)gameObjectsInfo)
#endif
    SfAwObj *o = (SfAwObj *)obj;
    SfAwState *st = o->state;
    SfAwObj *target = SF_AW_INFOS[st->target].runtime;

    if (o->id == gPlayerOffset) {
        if ((*(uint32_t *)o->mode & 0x100002) == 0x100002)
            st->frame = st->anim->frame;
    } else {
        st->frame = 0;
    }
    if (target->mode != 0 && ((SfAwMode *)target->mode)->kind == 2)
        st->frame = st->anim->frame;
#undef SF_AW_INFOS
}


/* SF1 unit: demo_map_matches part 220 of 270 */
/* Retail 0x80030FA4, 760 bytes. Targeting movement-penalty update. The
 * prototype-oriented counterpart is func_80031C70 in target.c; it has no
 * original name in SIPHON.MAP, so the authored retail address name is kept.
 * Retail compares the saved bone/target identity, ramps the NPC penalty up to
 * 128 steps, and preserves a decaying transition through the high-bit progress
 * state. That transition divides its unsigned weighted interval by 40.
 * The movement value truncates to signed 16 bits before the profile clamp.
 * Player overrides and the original NPC activity/rate choices are retained.
 * Record layouts, new retail timing fields and unknown flag names are authored
 * access views; complete allocation extents remain unknown, with no new Data
 * credit. Native host draft and shared headers remain unchanged.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_80030FA4(void *actor)
{
    typedef struct SfMoveProfile { uint8_t opaque00[26]; int16_t maximum; uint8_t opaque1C[12]; uint16_t idle; } SfMoveProfile;
    typedef struct SfMoveTarget { int16_t id; uint8_t opaque02[2]; uint32_t flags; uint8_t opaque08[40]; SfMoveProfile *profile; uint8_t opaque34[14]; int16_t movement; uint8_t opaque44[22]; int16_t bone; uint8_t opaque5C[72]; uint32_t moveTick; int32_t progress; } SfMoveTarget;
    typedef struct SfMoveNpc { uint8_t opaque00[32]; uint32_t flags; uint8_t opaque24[46]; uint8_t active; } SfMoveNpc;
    typedef struct SfMoveActor { uint8_t opaque00[2]; int16_t id; uint8_t opaque04[16]; SfMoveTarget *target; uint8_t opaque18[4]; SfMoveNpc *npc; } SfMoveActor;
    extern int32_t gPlayerOffset;
    extern int32_t gExeTick;
    extern int16_t gSysInfo;
    extern uint8_t *sfMoveLev __asm__("gLevData");
    extern uint8_t SfByte_801168D0, SfByte_801168D1;
    SfMoveActor *rt = actor;
    SfMoveTarget *target = rt->target;
    int32_t moving = 0;
    uint32_t time;
    int32_t elapsed, rate;
    SfMoveActor *other;
    if (rt->id==gPlayerOffset) {
        other=*(SfMoveActor **)((uint8_t *)&gameObjectsInfo[target->id]+52);
        if (target->flags&2) moving=other->id==target->bone;
    } else if ((target->flags&2) && target->id==target->bone && (rt->npc->flags&256)) moving=1;
    if (moving) {
        if (rt->id!=gPlayerOffset) {
            if (target->progress<0) {
                time=target->progress&0x7fffffff;
                elapsed=gExeTick-target->moveTick;
                if (elapsed<40) target->moveTick=gExeTick-((time<<2)*(40-elapsed))/40u;
                else target->moveTick=gExeTick;
            }
            time=(uint32_t)(gExeTick-target->moveTick)>>2;
            if (time>128) time=128;
            target->progress=time;
            if ((rt->id==666 ? 666 : gameObjectsModelInfo[gameObjectsInfo[rt->id].definition_00].class_00)!=2 && !(rt->npc->flags&0x20000000)) {
                if (gSysInfo!=0 || target->id==gPlayerOffset) rate=*(int16_t *)(sfMoveLev+76);
                else rate=3;
            } else {
                rate=4;
                if (rt->npc->active!=3) rate=10;
            }
            if (SfByte_801168D0 && target->id==gPlayerOffset) rate+=6;
            target->movement=rate*time;
            if (target->movement>target->profile->maximum) target->movement=target->profile->maximum;
        } else {
            if (SfByte_801168D1) target->movement=200;
        }
    } else {
        target->movement=target->profile->idle;
        if (target->progress>=0) {
            target->progress|=0x80000000;
            target->moveTick=gExeTick;
        }
    }
}
#endif


/* SF1 unit: demo_map_matches part 198 of 270 */
/* 0x8003129C: TargetUpdateAimSway (authored name; retail-only routine with no counterpart in either MAP). Retail-only aim/sway timer update: for the player, re-arms the start tick when the aim mode bit changes and ramps the aim by rate times elapsed ticks (capped); for other objects, sets the sway from the runtime flags or decays it with the level sway rate. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void TargetUpdateAimSway(void *arg)
{
    typedef struct SfAmLimits { uint8_t pad00[20]; int16_t rate; int16_t max; uint8_t pad18[8]; int16_t low; int16_t high; } SfAmLimits;
    typedef struct SfAmMove {
        int16_t id;
        uint8_t pad02[46];
        SfAmLimits *limits;
        uint8_t pad34[12];
        int16_t aim;
        uint8_t pad42[2];
        int16_t sway;
        uint8_t pad46[134];
        int32_t start;
    } SfAmMove;
    typedef struct SfAmRt { uint8_t pad00[16]; uint32_t *flags; } SfAmRt;
    typedef struct SfAmInfo { uint8_t pad00[52]; SfAmRt *runtime; uint8_t pad38[20]; } SfAmInfo;
    typedef struct SfAmObj { uint8_t pad00[2]; int16_t id; uint8_t pad04[12]; uint32_t *flags; SfAmMove *move; } SfAmObj;
    typedef struct SfAmLev { uint8_t pad00[76]; int16_t sway; } SfAmLev;
    extern SfAmInfo *sfAmInfos __asm__("gameObjectsInfo");
    extern int32_t sfAmPlayer __asm__("gPlayerOffset");
    extern uint32_t sfAmTick __asm__("gExeTick");
    extern SfAmLev *sfAmLev __asm__("gLevData");
    extern uint32_t sfAmMode __asm__("SfWord_80116668");
    SfAmObj *obj = (SfAmObj *)arg;
    SfAmMove *move = obj->move;
    SfAmRt *rt = sfAmInfos[move->id].runtime;

    if (obj->id == sfAmPlayer) {
        uint32_t flags = *obj->flags;
        uint32_t mode = (flags & 0x100000) != 0;
        uint32_t elapsed;

        if (!(flags & 2) || mode != sfAmMode || (flags & 0x1001400)) {
            sfAmMode = mode;
            move->start = sfAmTick;
        }
        elapsed = (sfAmTick - move->start) >> 2;
        if (elapsed > 100) {
            elapsed = 100;
        }
        move->aim = move->limits->rate * elapsed;
        if (move->limits->max < move->aim) {
            move->aim = move->limits->max;
        }
    } else if (rt->flags != 0) {
        uint32_t flags = *rt->flags;

        if (flags & 0x400) {
            move->start = -sfAmTick;
            move->sway = move->limits->high;
        } else if (flags & 8) {
            move->start = sfAmTick;
            move->sway = move->limits->low;
        } else {
            int32_t start = move->start;
            int32_t limit = move->limits->low;
            int32_t elapsed;

            if (start < 0) {
                start = -start;
                limit = move->limits->high;
            }
            elapsed = (sfAmTick - start) >> 2;
            if (elapsed > 100) {
                elapsed = 100;
            }
            elapsed = -elapsed * sfAmLev->sway;
            if (limit < elapsed) {
                move->sway = limit - elapsed;
            }
        }
    } else {
        move->sway = 0;
    }
}
#endif


/* SF1 unit: claude_main_r12 part 7 of 7 */
/* 0x80031488: TargetCalcAimScore (prototype target.c func_80031F6C, a static with no MAP entry). Aim/facing score of a target pair: the angle between the shooter's heading and the bearing to the target (folded to 0..0x800; NPC shooters report it to NPCPickAimer); for the player the angle score (bonus inside 0x71, penalty past 0x400, -3000 past 0x4B0 with a kind-2 weapon); otherwise the facing score (-5000 for the radio-silenced player target, from the head-to-head bearing when the target's CAS flag 8 is set, else 0). Retail differs from the prototype in taking the target position from its frame and in testing the CAS pointer before its flags. The weapon lookup is the prototype ACT_WEAPON macro written out. Clean C. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/target.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
void TargetCalcAimScore(SfAvGobj *rt)
{
    extern SfAvInfo *sfInfo_ __asm__("gameObjectsInfo");
    extern int32_t sfPlayer_ __asm__("gPlayerOffset");
    extern int32_t sfCurWeapon_ __asm__("gCurrentWeapon");
    extern uint8_t sfRadio_ __asm__("gPlayerRadioFlag");
    extern SfAvWeapon sfWeapons_[] __asm__("gWeaponInfo");
    extern int32_t sfAtan2_(int32_t, int32_t) __asm__("ratan2");
    extern void sfPickAimer_(int16_t, int32_t) __asm__("NPCPickAimer");
    SfAvTarget *target = rt->target;
    SfAvGobj *other = sfInfo_[target->targetId].runtime;
    SfAvVec otherPos;
    SfAvVec myPos;
    SfAvVec diff;
    SfAvVec fwd;
    SfAvFrame *frame;
    int32_t heading;
    int32_t bearing;
    int32_t angle;
    int32_t score = 0;

    frame = rt->anim->frame;
    myPos = rt->move->pos;
    otherPos.vx = other->anim->frame->t[0];
    otherPos.vy = other->anim->frame->t[1];
    otherPos.vz = other->anim->frame->t[2];
    otherPos.vy = -otherPos.vy;
    fwd.vx = frame->m[0][2];
    fwd.vy = frame->m[1][2];
    fwd.vz = frame->m[2][2];
    fwd.vy = -fwd.vy;
    heading = sfAtan2_(fwd.vz, fwd.vx);
    diff.vz = otherPos.vz - myPos.vz;
    diff.vx = otherPos.vx - myPos.vx;
    diff.vy = otherPos.vy - myPos.vy;
    bearing = sfAtan2_(diff.vz, diff.vx);
    angle = heading - bearing;
    if (angle < 0) {
        angle += 0x1000;
    }
    if (angle > 0x800) {
        angle = 0x1000 - angle;
    }
    if (rt->npcState == 2) {
        sfPickAimer_(rt->id, angle);
    }
    if (rt->id == sfPlayer_) {
        if (angle < 0x71) {
            score = (0x71 - angle) >> 1;
        } else if (angle > 0x400) {
            score = (0x400 - angle) >> 5;
        }
        if (sfWeapons_[rt->id != sfPlayer_
                ? (sfInfo_[rt->id].w.weapon ? sfInfo_[rt->id].w.weapon
                    : (sfInfo_[rt->id].w.flags & 0x3000) == 0x1000 ? 19
                    : (sfInfo_[rt->id].w.flags & 0x3000) == 0x2000 ? 20
                    : 0)
                : sfCurWeapon_].kind == 2 && angle > 0x4B0) {
            score = -3000;
        }
        target->angleScore = score;
    } else if (sfRadio_ && other->id == sfPlayer_) {
        target->facing = -5000;
    } else if (other->cas != NULL && (other->cas->flags & 8)) {
        SfAvVec b;
        SfAvVec a;
        SfAvVec d;

        a = other->move->head;
        b = rt->move->head;
        d.vz = a.vz - b.vz;
        d.vx = a.vx - b.vx;
        d.vy = a.vy - b.vy;
        angle = bearing - sfAtan2_(d.vz, d.vx);
        if (angle < 0) {
            angle += 0x1000;
        }
        if (angle > 0x800) {
            angle = 0x1000 - angle;
        }
        if (angle > 0x400) {
            angle = 0x800 - angle;
        }
        score = -((angle * 120) >> 11);
        target->facing = score;
    } else {
        target->facing = 0;
    }
}
#endif

/* SF1 unit: claude_main_r18_forced part 7 of 14 */
#ifdef SF_PS1_MATCHING
/* 0x80031858: timed aim modifier (MrSapps/UnfilteredSyphon 8950f27,
 * target.c func_80032304). FORCED: the shaping_local current and tied
 * asm_barrier keep the profile reload available across the modifier store
 * but defer the maximum read until after that store. */
void TargetUpdateAimModifier(void *actor)
{
    typedef struct {
        uint8_t reserved_00[8];
        uint16_t increment;
        int16_t maximum;
        int16_t window;
    } AimTuning;
    typedef struct {
        int16_t target;
        uint8_t reserved_02[46];
        const AimTuning *tuning;
        uint8_t reserved_34[8];
        int16_t modifier;
        uint8_t reserved_3e[126];
        int16_t previousTarget;
        uint16_t reserved_be;
        uint32_t lastTick;
        uint32_t previousTick;
        uint8_t multiplier;
    } AimState;
    typedef struct {
        uint8_t reserved_00[20];
        AimState *aim;
    } AimActor;
    extern uint32_t gExeTick;
    AimState *aim = ((AimActor *)actor)->aim;
    const AimTuning *tuning = aim->tuning;
    const AimTuning *current;
    int32_t window = tuning->window;

    if (aim->previousTarget == aim->target &&
        gExeTick - aim->lastTick <= (uint32_t)window &&
        aim->lastTick - aim->previousTick <= (uint32_t)window) {
        aim->modifier = (int16_t)tuning->increment * (int8_t)aim->multiplier;
        __asm__("" : "=r"(current) : "0"(aim->tuning), "m"(aim->modifier));
        if (current->maximum < aim->modifier) {
            aim->modifier = current->maximum;
        }
        return;
    }
    aim->previousTarget = -1;
    aim->multiplier = 0;
    aim->previousTick = 0;
    aim->lastTick = 0;
    aim->modifier = 0;
}
#endif


/* SF1 unit: claude_main_r1 part 4 of 29 */
/* 0x80031918: TargetResetRecord (retail inventory name; no MAP name applied). Resets a targeting record (called twice by TargetCalcProb): index -1, cleared flags/counters, 0x80000000 sentinel and the current gExeTick. Reconstructed from the US retail executable. */
void TargetResetRecord(uint8_t *obj)
{
    extern int32_t gExeTick;
    int32_t tick;

    tick = gExeTick;
    *(int16_t *)(obj + 188) = -1;
    obj[200] = 0;
    *(int32_t *)(obj + 196) = 0;
    *(int32_t *)(obj + 192) = 0;
    *(int16_t *)(obj + 88) = 0;
    *(int32_t *)(obj + 164) = 0;
    *(uint32_t *)(obj + 168) = 0x80000000u;
    *(int32_t *)(obj + 204) = tick;
}


/* SF1 unit: counterpart_matches part 99 of 128 */
/* 0x8003194C: TargetCalcProb (prototype and demo MAP name). Recomputes the hit probability of a character target: dropping the target (TargetResetRecord) when the character is dead or tased, clearing the 15 modifier slots and running the target modifier callbacks up to the first empty one, applying a darkness penalty against small dim targets (-20 for the player without the flashlight, -40 otherwise), adding the weapon accuracy and all modifiers, clamping at 0 and giving the player a floor of 15 in target mode with a kind-1 weapon. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void TargetCalcProb(int32_t id)
{
    typedef struct SfProbTarget {
        int16_t id; uint8_t pad_2[2]; uint32_t flags;
        void (*mods[10])(void *obj);
        uint8_t pad_30[4]; int16_t bonus[15]; uint8_t pad_4e[6]; int16_t prob;
    } SfProbTarget;
    typedef struct SfProbBounds { uint8_t pad_0[4]; int16_t x; int16_t y; int16_t z; } SfProbBounds;
    typedef struct SfProbModel { uint8_t pad_0[28]; SfProbBounds *bounds; } SfProbModel;
    typedef struct SfProbHealth { uint8_t pad_0[8]; int16_t health; } SfProbHealth;
    typedef struct SfProbGobj {
        uint8_t pad_0[2]; int16_t owner; uint8_t pad_4[4]; SfProbModel *model; uint8_t pad_c[8];
        SfProbTarget *target; SfProbHealth *health;
    } SfProbGobj;
    typedef struct SfProbWeapon { uint8_t pad_0[12]; uint32_t flags; uint8_t pad_10[4]; uint8_t accuracy; uint8_t pad_15[11]; } SfProbWeapon;
#ifdef SF_PS1_MATCHING
    extern uint8_t *sfProbObjects[] __asm__("gameObjectsInfo");
    extern int32_t sfProbCurrent[] __asm__("gCurrentWeapon");
#define SF_PROB_OBJECTS sfProbObjects[0]
#define SF_PROB_CURRENT sfProbCurrent[0]
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern int32_t gCurrentWeapon[];
#define SF_PROB_OBJECTS ((uint8_t *)gameObjectsInfo)
#define SF_PROB_CURRENT gCurrentWeapon[0]
#endif
#define SF_PROB_RECORD(i) (SF_PROB_OBJECTS + (i) * 76)
#define SF_PROB_INDEX(r) ((r)[36] != 0 ? (r)[36] \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x1000 ? 19 \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x2000 ? 20 : 0)))
#ifdef SF_PS1_MATCHING
    extern SfProbWeapon sfProbWeapon[] __asm__("gWeaponInfo");
    extern int16_t sfProbTaser __asm__("gTaserGobjID");
#else
    extern uint8_t gWeaponInfo[];
    extern int32_t gTaserGobjID;
#define sfProbWeapon ((SfProbWeapon *)(void *)gWeaponInfo)
#define sfProbTaser ((int16_t)gTaserGobjID)
#endif
    extern int32_t gPlayerOffset;
    extern int32_t gPlayerFlashlight;
    extern uint8_t SfByte_80116B7C;
    extern void TargetResetRecord(SfProbTarget *target);
    SfProbGobj *obj = *(SfProbGobj **)(SF_PROB_RECORD(id) + 52);
    SfProbTarget *target = obj->target;
    SfProbGobj *other;
    int32_t penalty = 0;
    int16_t i;

    if (obj->health->health <= 0 || sfProbTaser == id) {
        TargetResetRecord(target);
        target->id = -1;
        return;
    }
    if (target->id < 0) {
        TargetResetRecord(target);
        return;
    }
    other = *(SfProbGobj **)(SF_PROB_RECORD(target->id) + 52);
    for (i = 0; i < 15; i++) {
        target->bonus[i] = 0;
    }
    for (i = 0; i < 10; i++) {
        if (target->mods[i] == NULL) {
            break;
        }
        target->mods[i](obj);
    }
    if ((uint8_t)(((uint8_t *)other)[34] - 1) < 2
        && other->model->bounds->x + other->model->bounds->y + other->model->bounds->z < 1024) {
        if (obj->owner == gPlayerOffset) {
            if (gPlayerFlashlight == 0) {
                penalty = -20;
            }
        } else {
            penalty = -40;
        }
    }
    target->prob = (sfProbWeapon[obj->owner != gPlayerOffset ? SF_PROB_INDEX(SF_PROB_RECORD(obj->owner)) : SF_PROB_CURRENT].accuracy & 0x3F) + penalty;
    for (i = 0; i < 15; i++) {
        target->prob += target->bonus[i];
    }
    if (target->prob < 0) {
        target->prob = 0;
    }
    if (id == gPlayerOffset && target->prob < 15 && (target->flags & 2) && SfByte_80116B7C
        && ((sfProbWeapon[obj->owner != gPlayerOffset ? SF_PROB_INDEX(SF_PROB_RECORD(obj->owner)) : SF_PROB_CURRENT].flags >> 3) & 7) == 1) {
        target->prob = 15;
    }
#undef SF_PROB_RECORD
#undef SF_PROB_INDEX
#undef SF_PROB_OBJECTS
#undef SF_PROB_CURRENT
#undef sfProbWeapon
#undef sfProbTaser
}


/* SF1 unit: counterpart_matches part 80 of 128 */
/* 0x80031D00: TargetSetThreatLevel (prototype and demo MAP name). Clears the threat when the target id is unset or the owner cannot threaten (an unflagged object of neither 0x1000 nor 0x2000 kind, or the unarmed player); otherwise scales the visibility percentage to 0..4096 (1 for alerted NPCs). The 0xC000 flag bits are preserved only in sniper mode. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void TargetSetThreatLevel(int32_t id)
{
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern int32_t gPlayerOffset;
    extern int32_t gCurrentWeapon[];
#ifdef SF_PS1_MATCHING
    extern uint32_t sfThreatSniper[] __asm__("gSniperMode");
#define SF_THREAT_SNIPER sfThreatSniper[0]
#else
    extern uint32_t gSniperMode;
#define SF_THREAT_SNIPER gSniperMode
#endif
    uint8_t *rt;
    uint8_t *target;
    int32_t threat;
    int32_t kind;
    int32_t owner;

    rt = *(uint8_t **)((uint8_t *)gameObjectsInfo + id * 76 + 52);
    target = *(uint8_t **)(rt + 20);
    threat = *(int32_t *)(target + 212) & 0xFFFF3FFF;
    if (*(int16_t *)target < 0 ||
        ((owner = *(int16_t *)(rt + 2)) != gPlayerOffset
             ? (*((uint8_t *)gameObjectsInfo + owner * 76 + 36) == 0 &&
                (kind = *(int32_t *)((uint8_t *)gameObjectsInfo + owner * 76 + 36) & 0x3000) != 0x1000 && kind != 0x2000)
             : gCurrentWeapon[0] == 0)) {
        threat = 0;
        *(int32_t *)(target + 184) = 0;
        *(uint32_t *)(target + 4) &= ~2;
        *(int32_t *)(target + 176) = *(int32_t *)(target + 172);
    } else if (rt[34] != 2 || (*(uint8_t **)(rt + 28))[72] == 2) {
        if (threat < 2744) {
            *(int32_t *)(target + 184) = 0;
        }
        threat = (*(int16_t *)(target + 88) << 12) / 100;
        if (threat <= 0) {
            threat = 1;
        }
    } else {
        threat = 1;
    }
    if (threat > 4096) {
        threat = 4096;
    }
    if (SF_THREAT_SNIPER != 0) {
        threat |= *(int32_t *)(target + 212) & 0xC000;
    }
    *(int32_t *)(target + 212) = threat;
#undef SF_THREAT_SNIPER
}


/* SF1 unit: claude_main_r3 part 25 of 35 */
/* 0x80031E7C: TargetCameraWatchTarget (retail inventory name). Points the game camera at the player target object (follow and watch) when SfByte_80116B7C is set and the player has a target, else resets it; restores joystick mode 6 when it was active. Match-main round 3, reconstructed from the US retail executable. */
void TargetCameraWatchTarget(void)
{
    typedef struct SfCwTarget {
        int16_t id;
    } SfCwTarget;
    typedef struct SfCwObj {
        uint8_t pad00[20];
        SfCwTarget *target;
    } SfCwObj;
    typedef struct SfCwInfo {
        int32_t type;
        uint8_t pad04[48];
        uint8_t *runtime;
        uint8_t pad38[20];
    } SfCwInfo;
#ifdef SF_PS1_MATCHING
    extern SfCwObj *sfCwPlayer __asm__("gObjPlayer");
    extern SfCwInfo *sfCwInfos __asm__("gameObjectsInfo");
#define SF_CW_PLAYER sfCwPlayer
#define SF_CW_INFOS sfCwInfos
#else
#define SF_CW_PLAYER ((SfCwObj *)(void *)gObjPlayer)
#define SF_CW_INFOS ((SfCwInfo *)(void *)gameObjectsInfo)
#endif
    extern uint8_t SfByte_80116B7C;
    int32_t mode = GameSysJoystickGetMode();
    int32_t id;

    if (SfByte_80116B7C != 0 && (id = SF_CW_PLAYER->target->id) >= 0)
        GameCameraSetModeFollowAndWatch(1, 0, (SfAddress)(uintptr_t)SF_CW_INFOS[id].runtime, 0);
    else
        GameCameraSetModeFollowAndWatch(0, 0, 0, 0);
    if (mode == 6)
        GameSysJoystickSetMode(6);
#undef SF_CW_PLAYER
#undef SF_CW_INFOS
}


/* SF1 unit: target_retention */
#include "sf/recovered.h"

#ifdef SF_PS1_MATCHING
/* US retail 0x80031F2C: validates a target and checks the player's view cone. */
uint8_t TargetCheckCandidateVisible(void *object, int32_t id, int32_t narrow)
{
    typedef struct TargetCameraMatrix {
        int16_t m[3][3];
    } TargetCameraMatrix;
    typedef struct TargetRuntimeFrame {
        int32_t present;
        uint8_t pad04[8];
        TargetCameraMatrix *matrix;
        uint8_t pad10[8];
        uint8_t *detail;
    } TargetRuntimeFrame;
    typedef struct TargetCas {
        uint32_t flags;
    } TargetCas;
    typedef struct TargetState {
        int16_t id;
        int16_t pad02;
        uint32_t flags;
    } TargetState;
    typedef struct TargetHealth {
        uint8_t pad00[8];
        int16_t value;
    } TargetHealth;
    typedef struct TargetRuntime {
        int16_t unknown;
        int16_t id;
        uint32_t pad04;
        TargetRuntimeFrame *frame;
        SfOffset4 *position;
        TargetCas *cas;
        TargetState *state;
        TargetHealth *health;
        uint8_t pad1c[7];
        uint8_t flags;
    } TargetRuntime;
    typedef struct TargetInfo {
        uint8_t pad00[52];
        TargetRuntime *runtime;
        uint8_t pad38[20];
    } TargetInfo;
    extern TargetInfo *objects __asm__("gameObjectsInfo");
    extern TargetCameraMatrix ***camera __asm__("gCamera");
    extern int32_t gPlayerOffset;
    extern uint8_t SfByte_80116B7C;
    extern int32_t checkTargetCone(int32_t, SfOffset4 *, SfOffset4 *,
                                   int32_t, int32_t, SfOffset4 *) __asm__("TargetViewConeCheck");
    TargetRuntime *target = objects[id].runtime;
    int32_t result = 0;
    uint8_t mode = narrow;
    SfOffset4 aimPoint, selfPoint;
    union {
        SfOffset4 point;
        SfVector3 orientation;
    } forward;
    SfOffset4 basis;
    SfTransformMatrix rotation;
    uint32_t heading;
#define self ((TargetRuntime *)object)

    if (target->state->flags & 1) {
        if (target->flags & 2) {
            return 0;
        }
        selfPoint = *self->position;
        aimPoint = *target->position;
        if (!target->frame->present) {
            return 0;
        }
    } else {
        return 0;
    }
    if (self->id == gPlayerOffset) {
        rotation.m[0][0] = (**camera)->m[0][0];
        rotation.m[0][1] = -(**camera)->m[0][1];
        rotation.m[0][2] = (**camera)->m[0][2];
        rotation.m[1][0] = -(**camera)->m[1][0];
        rotation.m[1][1] = (**camera)->m[1][1];
        rotation.m[1][2] = -(**camera)->m[1][2];
        rotation.m[2][0] = (**camera)->m[2][0];
        rotation.m[2][1] = -(**camera)->m[2][1];
        rotation.m[2][2] = (**camera)->m[2][2];
        basis.word[0] = rotation.m[0][0];
        basis.word[1] = rotation.m[1][0];
        basis.word[2] = rotation.m[2][0];
        forward.point.word[0] = -basis.word[2];
        forward.point.word[1] = 0;
        forward.point.word[2] = basis.word[0];
    } else if (self->cas->flags & 0x100000) {
        uint32_t z;

        forward.point.word[0] = self->frame->matrix->m[0][2];
        forward.point.word[1] = self->frame->matrix->m[1][2];
        z = self->frame->matrix->m[2][2];
        forward.point.word[1] = -forward.point.word[1];
        forward.point.word[2] = z;
    } else {
        EGSFrameGetOrientation(*(SfAddress *)(self->frame->detail + 56), 0,
                               &forward.orientation);
        forward.point.word[0] = -forward.point.word[0];
        forward.point.word[1] = -forward.point.word[1];
        forward.point.word[2] = -forward.point.word[2];
    }
    forward.point.word[1] = 0;
    EGSGeometry_VectorGetXZAngleFromZAxis(&forward.point, &heading);
    if (self->id == gPlayerOffset) {
        int32_t fov;

        if (target->health->value <= 0) {
            if (!SfByte_80116B7C) {
                result = 0;
                target->state->flags &= ~1;
                goto done;
            }
        } else if (!SfByte_80116B7C && !(target->state->flags & 0x10)) {
            result = 0;
            goto done;
        }
        fov = SfByte_80116B7C ? 2048 : 625;
        if (mode == 0) {
            fov = 4096;
        }
        result = checkTargetCone(gPlayerOffset, &selfPoint, &forward.point,
                                 32000, fov, &aimPoint);
        if (SfByte_80116B7C && (uint8_t)result == 0) {
            result = 3;
        }
    }
done:
#undef self
    return result;
}
#endif

/* SF1 unit: claude_main_r15 part 1 of 2 */
/* Claude match-main round 15 (2026-12-13): clean MAIN matches. Reconstructed from US retail SCUS_942.40, each started
   from its MrSapps/UnfilteredSyphon prototype counterpart (see each comment). */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#include "sf/main_a_inline.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x80032340: TargetPickForGobj (counterpart of the prototype target.c func_80032E24, static, no MAP name; inventory name kept). Picks a target for a game object: NPC-controlled objects (state 2) take the player, or NPCPickNPCTarget (NPCPickNPCTarget) when their NPC flags hold 1 or (retail) 0x100000 while gSysInfo is 13 (the retail test reads the NPC record without the NULL check, as compiled); otherwise the taser target, else the nearest targetable NPC from the NPC list (fully visible within gActivationDistance first, else partly visible in target mode within 32000 (retail)). Retail additions: the player also skips objects rejected by the SfWord_801169BC filter callback, and in target mode the current target is skipped. Borderline (ordinary C): the GOBJ_TYPE macro written out, the prototype's (int16_t) distance compares on the u16 best/alternate distances, FIRST_NPC/NEXT_NPC as block-local macros. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/target.c, used with the author's permission) as orientation. PS1-only: the host keeps its stand-in. */
#ifdef SF_PS1_MATCHING
int32_t TargetPickForGobj(void *rtArg)
{
    typedef struct SfTpTarget { int16_t targetId; int16_t pad02; uint32_t flags; } SfTpTarget;
    typedef struct SfTpHealth { uint8_t pad00[8]; int16_t health; } SfTpHealth;
    typedef struct SfTpNpc { uint8_t pad00[32]; uint32_t flags; uint8_t pad24[8]; int16_t dist; } SfTpNpc;
    typedef struct SfTpRt { uint8_t pad00[2]; int16_t id; uint8_t pad04[16]; SfTpTarget *target; SfTpHealth *healthInfo; SfTpNpc *npc; uint8_t pad20[2]; uint8_t npcState; } SfTpRt;
    typedef struct SfTpInfo { int32_t modelIndex; uint8_t pad04[48]; SfTpRt *runtime; uint8_t pad38[20]; } SfTpInfo;
    typedef struct SfTpModelInfo { int16_t type; uint8_t pad02[18]; } SfTpModelInfo;
    extern SfTpInfo *sfInfo_ __asm__("gameObjectsInfo");
    extern SfTpModelInfo *sfModelInfo_ __asm__("gameObjectsModelInfo");
    extern int32_t sfPlayerOffset_ __asm__("gPlayerOffset");
    extern uint16_t sfActivationDistance_ __asm__("gActivationDistance");
    extern int16_t sfTaserGobjID_ __asm__("gTaserGobjID");
    extern int16_t sfGetNPCIndex_ __asm__("getNPCIndex");
    extern int32_t sfNpcList_[] __asm__("npcList");
    extern int16_t sfSysInfo_ __asm__("gSysInfo");
    extern uint8_t sfTargetModeFlag_ __asm__("SfByte_80116B7C");
    extern uint8_t (*sfTargetFilter_)(int32_t id) __asm__("SfWord_801169BC");
    extern int32_t sfPickNPCTarget_(int32_t id) __asm__("NPCPickNPCTarget");
    extern uint8_t sfVisible_(SfTpRt *rt, int32_t id, int32_t wide) __asm__("TargetCheckCandidateVisible");
#define rt ((SfTpRt *)rtArg)
#define FIRST_NPC(id)                       \
    {                                       \
        int32_t i_;                         \
        sfGetNPCIndex_ = 0;                 \
        for (i_ = 0; i_ < 6; i_++) {        \
            (id) = sfNpcList_[i_];          \
            if ((id) >= 0) {                \
                sfGetNPCIndex_ = i_ + 1;    \
                break;                      \
            }                               \
        }                                   \
    }
#define NEXT_NPC(id)                                \
    {                                               \
        int32_t i_;                                 \
        (id) = -1;                                  \
        for (i_ = sfGetNPCIndex_; i_ < 6; i_++) {   \
            (id) = sfNpcList_[i_];                  \
            if ((id) >= 0) {                        \
                sfGetNPCIndex_ = i_ + 1;            \
                break;                              \
            }                                       \
        }                                           \
    }
    SfTpRt *other;
    int32_t best;
    int32_t alt;
    uint16_t bestDist;
    uint16_t altDist;
    int32_t id;
    int32_t type;
    uint8_t ok;
    int32_t vis;

    best = -1;
    alt = -1;
    bestDist = sfActivationDistance_;
    altDist = 32000;
    if (rt->npcState == 2) {
        best = sfPlayerOffset_;
        if ((rt->npc != 0 && (rt->npc->flags & 1)) || ((rt->npc->flags & 0x100000) && sfSysInfo_ == 13)) {
            best = sfPickNPCTarget_(rt->id);
        }
    } else {
        if (sfTaserGobjID_ >= 0) {
            return sfTaserGobjID_;
        }
        FIRST_NPC(id);
        while (id >= 0) {
            other = sfInfo_[id].runtime;
            if (other != 0 && other->healthInfo != 0) {
                type = id != 666 ? sfModelInfo_[sfInfo_[id].modelIndex].type : 666;
                if (rt->id == sfPlayerOffset_) {
                    ok = type != 53 && type != 76 && type != 92 && (sfTargetFilter_ == 0 || sfTargetFilter_(other->id));
                } else {
                    ok = 1;
                }
                if (other->healthInfo->health <= 0 || !ok) {
                    other->target->flags &= ~1;
                }
                if ((other->target->flags & 8) && other->id != rt->id && (!sfTargetModeFlag_ || other->id != rt->target->targetId)) {
                    vis = sfVisible_(rt, other->id, 1);
                    if (vis == 1 && sfTargetModeFlag_ && !(other->target->flags & 0x10)) {
                        vis = 2;
                    }
                    if (vis == 1) {
                        if (other->npc->dist < (int16_t)bestDist) {
                            best = other->id;
                            bestDist = other->npc->dist;
                        }
                    } else if (sfTargetModeFlag_ && vis != 0) {
                        if (other->npc->dist < (int16_t)altDist) {
                            alt = other->id;
                            altDist = other->npc->dist;
                        }
                    }
                }
            }
            NEXT_NPC(id);
        }
    }
    if (alt != -1 && best == -1) {
        best = alt;
    }
    return best;
#undef FIRST_NPC
#undef NEXT_NPC
#undef rt
}
#endif


/* SF1 unit: demo_map_matches part 255 of 270 */
#ifdef SF_PS1_MATCHING
/* US retail target-state reset at 0x80032730. */
void TargetResetLevelState(void)
{
    typedef struct { int16_t id; uint16_t pad; uint32_t tick; } ResetTargetSlot;
    typedef struct { uint8_t gap[76]; uint16_t targetSetting; } ResetTargetLevel;
    extern ResetTargetSlot resetTargetSlots[8] __asm__("SfTargetCasSlots");
    extern const ResetTargetLevel *resetTargetLevel __asm__("gLevData");
    extern uint16_t SfHalf_80115EAA;
    extern uint8_t SfTargetAcquireNonePending;
    extern uint32_t SfWord_801169BC;
    extern uint8_t SfTargetProfiles[];
    int32_t i;
    uint16_t setting;

    SfHalf_80115EAA = (uint16_t)-1;
    SfTargetAcquireNonePending = 0;
    for (i = 7; i >= 0; --i)
        resetTargetSlots[i].id = -1;
    setting = resetTargetLevel->targetSetting;
    SfWord_801169BC = 0;
    *(uint16_t *)&SfTargetProfiles[2 * 54 + 24] = setting;
}
#endif


/* SF1 unit: demo_map_matches part 138 of 270 */
/* 0x80032784: TargetInitGobj (placeholder name kept because src/xport host callers reference TargetInitGobj; the prototype counterpart is TargetInitGobj (target.c) in the prototype SIPHON.MAP). Initialises a game object's target record (allocating 216 bytes when none is supplied): clears the 15-entry history, selects the 54-byte profile for the target kind, installs the kind's five action handlers and resets the target ids, timers and flags. Retail stores 0x80000000 at +168 and also resets the id at +92, unlike the prototype. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void TargetInitGobj(void *object, void *info, int32_t kind, uint8_t reaction)
{
    typedef void (*SfTgAction)(void);
    typedef struct SfTgInfo {
        int16_t targetId;
        int16_t unknown_02;
        uint32_t flags;
        SfTgAction actions[5];
        SfTgAction extra;
        uint8_t unknown_20[16];
        uint8_t *profile;
        int16_t history[15];
        int16_t unknown_52;
        int16_t unknown_54;
        int16_t unknown_56;
        uint8_t unknown_58[2];
        int16_t unknown_5A;
        int16_t unknown_5C;
        int16_t unknown_5E;
        int16_t unknown_60;
        uint8_t unknown_62[66];
        int32_t unknown_A4;
        int32_t unknown_A8;
        int32_t reactionA;
        int32_t reactionB;
        uint8_t unknown_B4[8];
        int16_t unknown_BC;
        uint8_t unknown_BE[2];
        int32_t unknown_C0;
        uint8_t unknown_C4[8];
        int32_t startTick;
        int32_t lastTick;
        int32_t threat;
    } SfTgInfo;
    typedef struct SfTgObj { uint8_t unknown_00[20]; SfTgInfo *target; } SfTgObj;
    extern char SfTargetSourceFile[];
    extern uint8_t SfTargetProfiles[];
    extern int32_t sfTgTick __asm__("gExeTick");
    extern void *sfTgAlloc(int32_t size) __asm__("EGSMemMalloc");
    extern void sfTgAssert(int32_t enabled, int32_t code, char *file, int32_t line) __asm__("EGSDebugAssert");
    extern void sfTgA(void) __asm__("TargetUpdateLinkRange");
    extern void sfTgB(void) __asm__("TargetUpdateAnimationFrame");
    extern void sfTgC(void) __asm__("sub_80030FA4");
    extern void sfTgD(void) __asm__("TargetUpdateAimSway");
    extern void sfTgE(void) __asm__("TargetCalcAimScore");
    extern void sfTgF(void) __asm__("TargetUpdateAimModifier");
    SfTgInfo *target = info;
    int32_t i;

    if (target == 0) {
        target = sfTgAlloc(sizeof(SfTgInfo));
        if (target == 0) {
            sfTgAssert(1, 0, SfTargetSourceFile, 1345);
        }
    }
    ((SfTgObj *)object)->target = target;
    for (i = 0; i < 15; i++) {
        target->history[i] = 0;
    }
    target->profile = &SfTargetProfiles[kind * 54];
    if (kind == 1) {
        target->actions[0] = sfTgA;
        target->actions[1] = sfTgB;
        target->actions[2] = sfTgC;
        target->actions[3] = sfTgD;
        target->actions[4] = sfTgE;
        target->extra = 0;
    } else if (kind == 2) {
        target->actions[0] = sfTgA;
        target->actions[1] = sfTgB;
        target->actions[2] = sfTgC;
        target->actions[3] = sfTgD;
        target->actions[4] = sfTgE;
        target->extra = 0;
    } else if (kind == 3) {
        target->actions[0] = sfTgA;
        target->actions[1] = sfTgC;
        target->actions[2] = sfTgD;
        target->actions[3] = sfTgE;
        target->actions[4] = sfTgF;
        target->extra = 0;
    } else if (kind == 0) {
        target->actions[0] = 0;
    }
    target->reactionA = reaction;
    target->reactionB = reaction;
    target->unknown_A8 = 0x80000000;
    target->unknown_52 = 0;
    target->unknown_54 = 0;
    target->unknown_56 = 0;
    target->unknown_A4 = 0;
    target->unknown_60 = 0;
    target->unknown_02 = 0;
    target->threat = 0;
    target->unknown_C0 = 0;
    target->flags &= ~8;
    target->flags &= ~2;
    target->targetId = -1;
    target->unknown_BC = -1;
    target->unknown_5A = -1;
    target->unknown_5E = -1;
    target->unknown_5C = -1;
    target->startTick = sfTgTick;
    target->lastTick = sfTgTick;
    target->flags |= 1;
}
#endif


/* SF1 unit: game_shape_ports part 7 of 14 */
/* 0x800329A4: same instruction shape as Syphon Filter 2 (SCUS-94451) TargetAcquireNext at 0x8004CEE4. Retail name unknown. */
int TargetPickOrKeepCurrent(char *target)
{
    extern int TargetPickForGobj(char *);
    int found = TargetPickForGobj(target);
    if (found == -1)
        return **(short **)(target + 0x14);
    return found;
}


/* SF1 unit: main_a_retail part 170 of 278 */
/* SfTargetAcquireNoneInterrupt: retail 0x800329E8, 52 bytes; AUTHORED name. */
void SfTargetAcquireNoneInterrupt(void)
{
    extern uint8_t SfTargetAcquireNonePending;
    extern void TargetAcquire(void *gobj, int32_t mode);
#ifdef SF_PS1_MATCHING
    extern void *sfObjPlayerWord[] __asm__("gObjPlayer");
#define SF_OBJ_PLAYER sfObjPlayerWord[0]
#else
#define SF_OBJ_PLAYER ((void *)gObjPlayer)
#endif
    if (SfTargetAcquireNonePending)
        TargetAcquire(SF_OBJ_PLAYER, 2);
    SfTargetAcquireNonePending = 0;
#undef SF_OBJ_PLAYER
}


/* SF1 unit: demo_map_matches part 187 of 270 */
/* 0x80032A1C: TargetAcquireCAS (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). CAS sequence callback for auto-target acquisition. Message 2: if a re-acquire is pending, reacquires (TargetAcquire mode 1) and clears the request; otherwise releases the target (mode 0) and, if targeting was active, extends or removes the showing status text depending on whether the target id is negative, or posts the no-target status message when it is not showing and no target is held. Message 3: clears the none-pending flag, defers to a pending re-acquire if targeting is already active, requests CAS action 13 in sniper mode, then enables targeting and clears the target id. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void TargetAcquireCAS(int16_t id, int32_t message)
{
    extern uint8_t SfTargetAcquireNonePending;
    extern uint8_t SfByte_80115EAD;
    extern uint16_t SfHalf_80115EAA;
    extern uint8_t SfByte_80116B7C;
    extern uint32_t gSniperMode;
    extern char *D_80116314[2];
    extern void TargetAcquire(void *gobj, int32_t mode);
    extern int32_t TextIsStringShowing(uint16_t id);
    extern uint32_t TextExtendStringExpiry(uint16_t marker, int32_t ticks);
    extern void TextRemoveString(int32_t id);
    extern uint16_t TextStatusMessage(char *text, int32_t mode);
    extern void CASRequestAction(int32_t id, int32_t action);
    struct SfAcqTarget { int16_t id; };
    struct SfAcqGobj { uint8_t pad[20]; struct SfAcqTarget *target; } *gobj;
    uint8_t wasTargeting;

    gobj = *(struct SfAcqGobj **)((uint8_t *)&gameObjectsInfo[id] + 52);
    if (message == 2) {
        if (SfByte_80115EAD) {
            SfByte_80116B7C = 1;
            TargetAcquire(gobj, 1);
            SfByte_80115EAD = 0;
            return;
        }
        wasTargeting = SfByte_80116B7C;
        TargetAcquire(gobj, 0);
        if (wasTargeting) {
            if (TextIsStringShowing(SfHalf_80115EAA)) {
                if (gobj->target->id < 0)
                    TextExtendStringExpiry(SfHalf_80115EAA, 40);
                else
                    TextRemoveString(SfHalf_80115EAA);
            } else if (gobj->target->id < 0) {
                SfHalf_80115EAA = TextStatusMessage(D_80116314[0], 0);
            }
        }
    } else if (message == 3) {
        SfTargetAcquireNonePending = 0;
        if (SfByte_80116B7C) {
            SfByte_80115EAD = 1;
            return;
        }
        if (gSniperMode)
            CASRequestAction(id, 13);
        SfByte_80116B7C = 1;
        gobj->target->id = -1;
    }
}
#endif


/* SF1 unit: main_a_retail part 198 of 278 */
/* TargetAcquireNoneCAS: retail 0x80032BA8, 124 bytes; prototype 0x80033994 (SIPHON.MAP). */
void TargetAcquireNoneCAS(int16_t id, int32_t message)
{
    extern uint8_t SfTargetAcquireNonePending;
    extern void TargetAcquire(void *gobj, int32_t mode);
    extern void SfTargetAcquireNoneInterrupt(void);
#ifdef SF_PS1_MATCHING
    extern SfLevelObjectRecord76 *sfObjectsInfoWord[] __asm__("gameObjectsInfo");
    extern uint8_t SfTargetAcquireNonePendingView[];
#define SF_OBJECTS_INFO sfObjectsInfoWord[0]
#define SF_PENDING_ADDRESS SfTargetAcquireNonePendingView
#else
#define SF_OBJECTS_INFO gameObjectsInfo
#define SF_PENDING_ADDRESS (&SfTargetAcquireNonePending)
#endif
    void *gobj = *(void **)((uint8_t *)&SF_OBJECTS_INFO[id] + 52);
    if (message == 66) {
        SfTargetAcquireNonePending = 1;
        EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)SfTargetAcquireNoneInterrupt, 5, (uint32_t)(uintptr_t)SF_PENDING_ADDRESS);
    } else {
        TargetAcquire(gobj, 2);
    }
#undef SF_OBJECTS_INFO
#undef SF_PENDING_ADDRESS
}


/* SF1 unit: counterpart_matches part 114 of 128 */
/* 0x80032C24: TargetAimCAS (prototype MAP name). Aim callback for a character animation: skips the aim entirely for record kind 18 (and kind 21 while the flashlight is off), aims at the current target when it is a valid, live, unhidden object, and otherwise aims 10 units ahead along the joystick camera view (camera modes 0 and 2 only in retail) or the object's flattened facing. gameObjectsInfo, gPlayerFlashlight, SfByte_80116B7C and gCASJoystickGobjID are reached absolutely (--absolute-externs). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void TargetAimCAS(int16_t id)
{
    typedef struct SfAimMatrix {
        int16_t m[3][3];
        int32_t t[3];
    } SfAimMatrix;
    typedef struct SfAimTarget {
        int16_t id;
        int16_t pad02;
        uint32_t flags;
    } SfAimTarget;
    typedef struct SfAimAnim {
        uint8_t pad00[8];
        uint8_t flags08;
        uint8_t pad09[3];
        int16_t *frame;
        uint8_t *model;
    } SfAimAnim;
    typedef struct SfAimGobj {
        uint16_t pad00;
        int16_t id;
        uint8_t pad04[4];
        SfAimAnim *anim;
        SfTransformVector4 *move;
        uint32_t *cas;
        SfAimTarget *target;
        uint8_t pad18[10];
        uint8_t npc_state;
    } SfAimGobj;
#ifdef SF_PS1_MATCHING
    extern int16_t ***sfAimCamera[] __asm__("gCamera");
#define SF_AIM_CAMERA sfAimCamera[0]
#else
#define SF_AIM_CAMERA ((int16_t ***)(void *)gCamera)
#endif
#define SF_AIM_ROT (**SF_AIM_CAMERA)
#define SF_AIM_RUNTIME(i) (*(SfAimGobj **)((uint8_t *)&gameObjectsInfo[i] + 52))
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern int32_t gPlayerFlashlight;
    extern uint8_t SfByte_80116B7C;
    extern int32_t gCASJoystickGobjID;
    extern void AnimateGobjRequestAim(uint8_t *gobj, void *point, uint8_t mode, uint8_t heavy);
    extern int32_t GameCameraCheckMode(int32_t mode);
    SfTransformVector4 dir;
    SfTransformVector4 aim;
    SfTransformVector4 side;
    SfAimMatrix m;
    SfAimGobj *gobj;
    SfAimGobj *t;
    uint8_t kind;

    gobj = SF_AIM_RUNTIME(id);
    kind = *((uint8_t *)&gameObjectsInfo[gobj->id] + 36);
    t = 0;
    if (kind != 0 && kind == 18) {
        return;
    }
    if (kind != 0 && kind == 21 && gPlayerFlashlight == 0) {
        return;
    }
    if (((gobj->target->id >= 0 && (t = SF_AIM_RUNTIME(gobj->target->id), !(*gobj->cas & 0x200)) && gPlayerFlashlight == 0)
         || (SfByte_80116B7C != 0 && gobj->target->id >= 0 && (gobj->target->flags & 8)))
        && (!(t->npc_state == 1 || t->npc_state == 2)
            || ((*(uint32_t *)(t->anim->model + 40) & 0x400000) && !(t->anim->flags08 & 0x10) && t->move != 0))
        && t->target != 0 && t->move != 0) {
        AnimateGobjRequestAim((uint8_t *)gobj, 0, 0, 0);
        return;
    }
    if ((*gobj->cas & 0x300) == 0x100) {
        if (gobj->id == gCASJoystickGobjID && (int32_t)(uintptr_t)gobj == GameCameraGetPrimaryGobj()
            && ((uint8_t)GameCameraCheckMode(0) || (uint8_t)GameCameraCheckMode(2))) {
            m.m[0][0] = SF_AIM_ROT[0];
            m.m[0][1] = -SF_AIM_ROT[1];
            m.m[0][2] = SF_AIM_ROT[2];
            m.m[1][0] = -SF_AIM_ROT[3];
            m.m[1][1] = SF_AIM_ROT[4];
            m.m[1][2] = -SF_AIM_ROT[5];
            m.m[2][0] = SF_AIM_ROT[6];
            m.m[2][1] = -SF_AIM_ROT[7];
            m.m[2][2] = SF_AIM_ROT[8];
            side.x = m.m[0][0];
            side.y = m.m[1][0];
            side.z = m.m[2][0];
            dir.x = -side.z;
            dir.y = 0;
            dir.z = side.x;
        } else {
            SfTransformVector4 *pd = &dir;
            dir.x = gobj->anim->frame[2];
            dir.y = gobj->anim->frame[5];
            dir.z = gobj->anim->frame[8];
            dir.y = -dir.y;
            if (dir.y != 0) {
                dir.y = 0;
                GTEMath_VectorNormal((uint32_t)(uintptr_t)pd, (uint32_t)(uintptr_t)pd);
            }
        }
        aim.x = EGSMathFIXMul(dir.x, 0xA0000);
        aim.y = EGSMathFIXMul(dir.y, 0xA0000);
        aim.z = EGSMathFIXMul(dir.z, 0xA0000);
        aim.x = gobj->move->x + aim.x;
        aim.y = gobj->move->y + aim.y;
        aim.z = gobj->move->z + aim.z;
        AnimateGobjRequestAim((uint8_t *)gobj, &aim, 1, 0);
    }
#undef SF_AIM_CAMERA
#undef SF_AIM_ROT
#undef SF_AIM_RUNTIME
}


/* SF1 unit: counterpart_matches part 81 of 128 */
/* 0x80033090: TargetSetCAS (prototype and demo MAP name). Keeps an 8-slot table of target ids and request ticks: action 43 records or refreshes a slot, 44 frees it and 45 requests CAS action 44 once the slot is over 60 ticks old (not for the player while the flashlight is on) or when no slot exists for a non-player. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void TargetSetCAS(int16_t id, int32_t action)
{
    struct SfTargetCasSlot {
        int16_t id;
        int16_t pad;
        uint32_t tick;
    };
    extern struct SfTargetCasSlot SfTargetCasSlots[8];
#ifdef SF_PS1_MATCHING
    extern uint32_t sfCasTick[] __asm__("gExeTick");
    extern int32_t sfCasPlayer[] __asm__("gPlayerOffset");
    extern int32_t sfCasFlashlight[] __asm__("gPlayerFlashlight");
#define SF_CAS_TICK sfCasTick[0]
#define SF_CAS_PLAYER sfCasPlayer[0]
#define SF_CAS_FLASHLIGHT sfCasFlashlight[0]
#else
    extern uint32_t gExeTick;
    extern int32_t gPlayerOffset;
    extern int32_t gPlayerFlashlight;
#define SF_CAS_TICK gExeTick
#define SF_CAS_PLAYER gPlayerOffset
#define SF_CAS_FLASHLIGHT gPlayerFlashlight
#endif
    extern void CASRequestAction(int32_t id, int32_t action);
    int32_t i;
    int32_t slot;
    uint8_t found;

    slot = -1;
    found = 0;
    for (i = 0; i < 8; i++) {
        if (SfTargetCasSlots[i].id == id) {
            if (action == 43) {
                SfTargetCasSlots[i].tick = SF_CAS_TICK;
            } else if (action == 44) {
                SfTargetCasSlots[i].id = -1;
            } else if (action == 45) {
                if (SF_CAS_TICK - SfTargetCasSlots[i].tick >= 61 &&
                    (id != SF_CAS_PLAYER || SF_CAS_FLASHLIGHT == 0)) {
                    CASRequestAction(id, 44);
                }
            }
            found = 1;
            break;
        }
        if (SfTargetCasSlots[i].id == -1) {
            slot = i;
        }
    }
    if (!found) {
        if (slot != -1 && action == 43) {
            uint32_t t = SF_CAS_TICK;
            SfTargetCasSlots[slot].id = id;
            SfTargetCasSlots[slot].tick = t;
        }
        if (action == 45 && id != SF_CAS_PLAYER) {
            CASRequestAction(id, 44);
        }
    }
#undef SF_CAS_TICK
#undef SF_CAS_PLAYER
#undef SF_CAS_FLASHLIGHT
}


/* SF1 unit: demo_map_matches part 180 of 270 */
/* 0x8003320C: TargetAcquire (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Acquire or drop a target for a game object. NPC-controlled objects (state 2) with control flag 0x1000000 take their reference object when it still has health and is either the special object 666 or not of model class 55; otherwise TargetPickForGobj picks one. Player objects keep, re-validate (TargetCheckCandidateVisible), pick (mode 0 or no target), cycle (mode 1, TargetPickOrKeepCurrent, sets target flag 8) or drop (mode 2) the target. Weapons 18 and 21 (without the flashlight) request CAS action 45; otherwise, unless the CAS flags hold 0x2000000 or the flashlight is on, a valid target requests action 43 and an invalid one clears the target, requests action 45 (except mode 2) and clears the targeting-mode byte. Player objects then update the target camera (TargetCameraWatchTarget); any change of target id calls TargetResetRecord. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void TargetAcquire(void *rtArg, int32_t mode)
{
    typedef struct SfTaTarget { int16_t targetId; int16_t pad2; uint32_t flags; } SfTaTarget;
    typedef struct SfTaHealth { uint8_t pad0[8]; int16_t health; } SfTaHealth;
    typedef struct SfTaNpc { uint8_t pad0[32]; uint32_t flags; } SfTaNpc;
    typedef struct SfTaCas { uint32_t flags; } SfTaCas;
    typedef struct SfTaRt { uint8_t pad0[2]; int16_t id; uint8_t pad4[12]; SfTaCas *cas; SfTaTarget *target; SfTaHealth *health; SfTaNpc *npc; uint8_t pad32[2]; uint8_t npcState; } SfTaRt;
    typedef struct SfTaInfo { int32_t model; uint8_t pad4[44]; int32_t refId; SfTaRt *runtime; uint8_t pad56[20]; } SfTaInfo;
    typedef struct SfTaModel { int16_t type; uint8_t pad2[18]; } SfTaModel;
    extern SfTaInfo *taObjects __asm__("gameObjectsInfo");
    extern SfTaModel *taModels __asm__("gameObjectsModelInfo");
    extern int32_t gCurrentWeapon;
    extern int32_t gPlayerFlashlight;
    extern uint8_t SfByte_80116B7C;
    extern int32_t taPickTarget(SfTaRt *rt) __asm__("TargetPickForGobj");
    extern uint8_t taStillValid(SfTaRt *rt, int32_t id, int32_t arg) __asm__("TargetCheckCandidateVisible");
    extern int32_t taNextTarget(SfTaRt *rt) __asm__("TargetPickOrKeepCurrent");
    extern void taCasRequest(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern void taCameraUpdate(void) __asm__("TargetCameraWatchTarget");
    extern void taTargetChanged(SfTaTarget *target) __asm__("TargetResetRecord");
#define rt ((SfTaRt *)rtArg)
    SfTaTarget *target;
    int32_t prev;
    int32_t id;
    uint8_t targeting;

    target = rt->target;
    prev = target->targetId;
    if (rt->npcState == 2) {
        id = -1;
        if (rt->npc->flags & 0x1000000) {
            int32_t ref = taObjects[rt->id].refId;
            SfTaRt *other = taObjects[ref].runtime;
            if (other->health->health > 0) {
                if (other->id == 666 || taModels[taObjects[other->id].model].type != 55) {
                    id = ref;
                }
            }
        }
        if (id < 0) {
            id = taPickTarget(rt);
        }
        target->targetId = id;
    } else {
        targeting = SfByte_80116B7C;
        if (mode == 0 || (prev < 0 && mode != 2)) {
            if (targeting && prev >= 0) {
                if (!taStillValid(rt, prev, 0)) {
                    target->targetId = -1;
                }
            } else {
                target->targetId = taPickTarget(rt);
            }
        } else if (mode == 1) {
            target->targetId = taNextTarget(rt);
            target->flags |= 8;
        } else if (mode == 2) {
            target->targetId = -1;
            SfByte_80116B7C = 0;
        }
        if (gCurrentWeapon == 18 || (gCurrentWeapon == 21 && !gPlayerFlashlight)) {
            taCasRequest(rt->id, 45);
        } else if (!(rt->cas->flags & 0x2000000) && !gPlayerFlashlight) {
            if (rt->target->targetId >= 0 && taStillValid(rt, target->targetId, 0)) {
                taCasRequest(rt->id, 43);
            } else {
                target->targetId = -1;
                if (mode != 2) {
                    taCasRequest(rt->id, 45);
                }
                SfByte_80116B7C = 0;
            }
        }
        taCameraUpdate();
    }
    if (target->targetId != prev) {
        taTargetChanged(target);
    }
#undef rt
}
#endif


/* SF1 unit: target */
#include "sf/recovered.h"

void TargetClear(const SfTargetOwner *owner)
{
    SfTargetState *target = (SfTargetState *)(uintptr_t)owner->target_state;
    uint32_t flags, value;
    target->id_00 = -1;
    target->id_bc = -1;
    target->id_5e = -1;
    flags = target->flags;
    value = target->value_ac;
    target->counter_d4 = 0;
    target->counter_b8 = 0;
    target->counter_c0 = 0;
    target->flags = flags & ~2u;
    target->saved_value_b0 = value;
}

/* SF1 unit: claude_main_r18_forced part 4 of 14 */
#ifdef SF_PS1_MATCHING
/* TargetShoot (prototype MAP name). Both US callers pass a zero third argument.
 * FORCED: asm_barrier keeps the object live at entry and separates the shared
 * miss exit. The byte conversion and unused target direction are shaping_local.
 * The retail NPCDoNoDamage stub ignores the supplied ID (dummy_argument). */
int32_t TargetResolveShot(void *object, int32_t input, int32_t unused)
{
    typedef struct SfTsVec { int32_t x, y, z; uint32_t : 32; } SfTsVec;
    typedef struct SfTsAnim { uint8_t unknown_00[12]; SfGteMatrix *frame; } SfTsAnim;
    typedef struct SfTsMove { SfTsVec pos; } SfTsMove;
    typedef struct SfTsHealth { uint8_t unknown_00[8]; int16_t health; } SfTsHealth;
    typedef struct SfTsNpc { uint8_t unknown_00[32]; uint32_t flags; } SfTsNpc;
    typedef struct SfTsTarget {
        int16_t targetId; uint8_t unknown_02[2]; uint32_t flags; uint8_t unknown_08[80];
        int16_t value; uint8_t unknown_5A[2]; int16_t victim; int16_t extra; uint16_t fx; uint8_t unknown_62[18];
        SfTsVec hitPos; uint8_t unknown_84[16]; SfTsVec hitNormal; uint8_t unknown_A4[24];
        int16_t lastTarget; uint8_t unknown_BE[2]; int32_t tick; int32_t prevTick; int8_t hits; uint8_t unknown_C9[7]; int32_t shotTick;
    } SfTsTarget;
    typedef struct SfTsObj {
        uint8_t unknown_00[2]; int16_t id; uint8_t unknown_04[4]; SfTsAnim *anim; SfTsMove *move; uint8_t unknown_10[4];
        SfTsTarget *target; SfTsHealth *healthInfo; SfTsNpc *npc; uint8_t unknown_20[2]; uint8_t npcState;
    } SfTsObj;
    typedef struct SfTsInfo { int32_t model; uint8_t unknown_04[32]; union { uint8_t weapon; uint32_t flags; } u; uint8_t unknown_28[8]; int32_t refId; SfTsObj *runtime; uint8_t unknown_38[20]; } SfTsInfo;
    typedef struct SfTsModel { int16_t type; uint8_t unknown_02[18]; } SfTsModel;
    typedef struct SfTsKind { uint32_t unknown_00 : 3; uint32_t kind : 3; uint32_t unknown_06 : 26; uint8_t unknown_04[28]; } SfTsKind;
    typedef struct SfTsDamage { uint32_t accuracy : 6; uint32_t nearDamage : 10; uint32_t farDamage : 10; uint32_t unknown_26 : 6; uint8_t unknown_04[28]; } SfTsDamage;
    extern int32_t sfTsPlayerId __asm__("gPlayerOffset");
    extern SfTsInfo *sfTsInfos __asm__("gameObjectsInfo");
    extern SfTsModel *sfTsModels __asm__("gameObjectsModelInfo");
    extern uint16_t sfTsWeapon __asm__("gCurrentWeapon");
    extern int32_t sfTsTick __asm__("gExeTick");
    extern int16_t sfTsDefaultFx __asm__("SfHalf_80116A20");
    extern int32_t sfTsStreak __asm__("SfWord_80116938");
    extern SfTsKind sfTsKinds[] __asm__("SfWord_8010C390");
    extern SfTsDamage sfTsDamage[] __asm__("SfWord_8010C398");
    extern void sfTsRecoil(void *object, uint8_t npc) __asm__("AnimateGobjRequestShotRecoil");
    extern int32_t sfTsViewCone(int32_t id, SfTsVec *from, SfTsVec *dir, int32_t range, int32_t angle, SfTsVec *at) __asm__("TargetViewConeCheck");
    extern void sfTsRequest(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern void sfTsDamageGobj(int16_t from, int16_t owner, int16_t id, int16_t damage, int16_t action) __asm__("DamageGOBJ");
    extern int32_t sfTsDeathAction(int32_t weapon) __asm__("WeaponGetDeathAction");
    extern void sfTsDistance(SfTsVec *a, SfTsVec *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern void sfTsRegister(void *at, void *normal, void *dir, void *texture, void *extra) __asm__("EGSDisplayRegisterDamage");
    extern void sfTsTerrain(int32_t id, int32_t *at, int32_t *normal, int32_t *dir, int32_t fx) __asm__("DamageTerrain");
    extern int32_t sfTsNoDamage(int32_t id) __asm__("NPCDoNoDamage");
    extern int32_t sfTsRand(void) __asm__("rand");
    extern uint8_t sfTsMissPoint(void *t, int32_t *from, int32_t *to, int32_t *out) __asm__("TargetPickSurfacePoint");
    SfTsObj *rt = object;
    SfTsVec muzzle;
    SfTsVec me;
    SfTsVec tpos;
    SfTsVec dir;
    SfTsVec tdir;
    int32_t dist;
    SfTsTarget *target;
    SfTsObj *t;
    SfTsObj *r;
    int32_t value;
    uint16_t fx;
    int16_t weapon;
    int32_t ref;
    int32_t type;
    uint8_t visible, canHit;

    __asm__("" : : "r"(rt));
    canHit = input;
    t = 0;
    target = rt->target;
    visible = 1;
    value = target->value;
    if (rt->id == sfTsPlayerId) {
        sfTsRecoil(rt, 0);
    } else {
        sfTsRecoil(rt, 1);
    }
    fx = target->fx;
    if ((int16_t)target->fx == 0) {
        fx = sfTsDefaultFx;
    }
    weapon = rt->id != sfTsPlayerId
        ? (sfTsInfos[rt->id].u.weapon ? sfTsInfos[rt->id].u.weapon
           : ((sfTsInfos[rt->id].u.flags & 0x3000) == 0x1000 ? 19
              : ((sfTsInfos[rt->id].u.flags & 0x3000) == 0x2000 ? 20 : 0)))
        : sfTsWeapon;
    dir.x = rt->anim->frame->m[0][2];
    dir.y = rt->anim->frame->m[1][2];
    dir.z = rt->anim->frame->m[2][2];
    dir.y = -dir.y;
    me = rt->move->pos;
    if (rt->target->targetId >= 0) {
        t = sfTsInfos[rt->target->targetId].runtime;
        tdir.x = t->anim->frame->m[0][2];
        tdir.y = t->anim->frame->m[1][2];
        tdir.z = t->anim->frame->m[2][2];
        tdir.y = -tdir.y;
        tpos = t->move->pos;
        if (sfTsKinds[weapon].kind == 2) {
            visible = sfTsViewCone(rt->id, &me, &dir, 32000, 2048, &tpos);
        }
    } else {
        sfTsRequest(rt->id, 43);
    }
    target->shotTick = sfTsTick;
    if (target->extra >= 0) {
        sfTsDamageGobj(rt->id, rt->id, target->extra, sfTsDamage[weapon].farDamage, 0x892);
    }
    ref = sfTsInfos[rt->id].refId;
    if (ref >= 0 && rt->npcState == 2 && ref != target->extra && (rt->npc->flags & 0x1000000)) {
        r = sfTsInfos[ref].runtime;
        if (r->healthInfo->health > 0) {
            type = r->id == 666 ? 666 : sfTsModels[sfTsInfos[r->id].model].type;
            if (type == 55) {
                sfTsDamageGobj(rt->id, rt->id, ref, sfTsDamage[weapon].nearDamage, 0x892);
            } else {
                sfTsDamageGobj(rt->id, rt->id, ref, sfTsDamage[weapon].nearDamage, sfTsDeathAction(weapon));
                return 1;
            }
        }
    }
    if (rt->target->targetId < 0 || !visible) {
        muzzle.x = rt->anim->frame->t[0];
        muzzle.y = rt->anim->frame->t[1];
        muzzle.z = rt->anim->frame->t[2];
        muzzle.y = -muzzle.y;
        sfTsDistance(&muzzle, &target->hitPos, &dist);
        if (dist < 961) {
            ref = sfTsDamage[weapon].nearDamage;
        } else {
            ref = sfTsDamage[weapon].farDamage;
        }
        if (target->victim >= 0) {
            if (target->victim == sfTsPlayerId) {
                goto done;
            }
            sfTsDamageGobj(rt->id, rt->id, target->victim, ref, sfTsDeathAction(weapon));
            return 0;
        }
        if (weapon != 16) {
            int16_t fx16;
            int32_t id;
            void *tex;
            SfTsVec *hit;
            SfTsVec *normal;

            fx16 = fx;
            id = rt->id;
            tex = BulletTextureGet(fx16);
            hit = &target->hitPos;
            normal = &target->hitNormal;
            if (tex != 0) {
                sfTsRegister(hit, normal, &dir, tex, 0);
            }
            sfTsTerrain(id, &hit->x, &normal->x, &dir.x, fx16);
        } else {
            sfTsTerrain(rt->id, &target->hitPos.x, &target->hitNormal.x, &dir.x, (int16_t)fx);
        }
        if (rt->id == sfTsPlayerId) {
            goto missed;
        }
        return 0;
    }
    if (target->lastTarget != target->targetId) {
        target->lastTarget = target->targetId;
        target->tick = target->prevTick = sfTsTick;
        target->hits = 0;
    } else if (rt->target->flags & 2) {
        target->prevTick = target->tick;
        target->tick = sfTsTick;
        if (++target->hits > 100) {
            target->hits = 100;
        }
    }
    if (rt->npcState == 2) {
        if (t->id == sfTsPlayerId && sfTsNoDamage(rt->id)) {
            value = 0;
        }
        if (value >= 120) {
            return value;
        }
    } else if (value >= 100 || weapon == 16) {
        return 100;
    }
    if (!canHit || value <= 0 || value < sfTsRand() % 100) {
        SfTsVec v;

        if (rt->npcState == 2) {
            SfTsObj *vic;

            vic = 0;
            if (target->victim >= 0) {
                vic = sfTsInfos[rt->target->victim].runtime;
            }
            if (vic != 0 && !(vic->npcState == 1 || vic->npcState == 2) && vic->healthInfo->health > 0) {
                int32_t saved = target->targetId;

                target->targetId = -1;
                sfTsDamageGobj(rt->id, rt->id, target->victim, sfTsDamage[weapon].farDamage, sfTsDeathAction(weapon));
                target->targetId = saved;
                goto done;
            }
            if ((rt->target->flags & 2) && target->targetId == sfTsPlayerId) {
                if (sfTsMissPoint(t, &me.x, &me.x, &v.x) == 1) {
                    int16_t fx2 = sfTsDefaultFx;
                    int32_t id = rt->id;
                    void *tex = BulletTextureGet(fx2);

                    if (tex != 0) {
                        sfTsRegister(&me, &v, &v, tex, 0);
                    }
                    sfTsTerrain(id, &me.x, &v.x, &v.x, fx2);
                }
                return 0;
            }
            if (vic == 0) {
                sfTsTerrain(rt->id, &target->hitPos.x, &target->hitNormal.x, &target->hitNormal.x, (int16_t)fx);
            }
            return 0;
        }
        if (rt->target->flags & 2) {
            v.x = me.x - target->hitPos.x;
            v.y = me.y - target->hitPos.y;
            v.z = me.z - target->hitPos.z;
            target->hitPos.x += (v.x >> 4) + (sfTsRand() & 0xFF) - 127;
            target->hitPos.y += (v.y >> 4) + (sfTsRand() & 0xFF) - 127;
            target->hitPos.z += (v.z >> 4) + (sfTsRand() & 0xFF) - 127;
            sfTsTerrain(rt->id, &target->hitPos.x, &target->hitNormal.x, &v.x, (int16_t)fx);
        } else if (target->victim >= 0) {
            if (target->victim != sfTsPlayerId) {
                muzzle.x = rt->anim->frame->t[0];
                muzzle.y = rt->anim->frame->t[1];
                muzzle.z = rt->anim->frame->t[2];
                muzzle.y = -muzzle.y;
                sfTsDistance(&muzzle, &target->hitPos, &dist);
                sfTsDamageGobj(rt->id, rt->id, target->victim,
                               dist < 961 ? sfTsDamage[weapon].nearDamage : sfTsDamage[weapon].farDamage,
                               sfTsDeathAction(weapon));
            }
        } else {
            sfTsTerrain(rt->id, &target->hitPos.x, &target->hitNormal.x, &target->hitNormal.x, (int16_t)fx);
        }
missed:
        sfTsStreak = sfTsStreak > 0 ? -1 : sfTsStreak - 1;
done:
        __asm__("" : : : "memory");
        return 0;
    }
    sfTsStreak = sfTsStreak < 0 ? 1 : sfTsStreak + 1;
    return value;
}
#endif


/* SF1 unit: demo_map_matches part 166 of 270 */
/* 0x800340AC: TargetPickSurfacePoint (prototype counterpart func_80034D24 (target.c), unnamed in both MAPs). Target surface sampler: picks a random polygon from the object's animation polygon list; when an eye point is given, walks the list from there until it finds a sized polygon (data word-aligned, flag byte bit 0x40 clear) facing the eye. For the chosen polygon it returns a random point (vertex 0 plus random 12-bit fractions of each edge toward the other vertices, Y negated) and its Y-negated normal. Returns 1 when a polygon was chosen, else 0. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint8_t TargetPickSurfacePoint(void *objArg, int32_t *eye, int32_t *point, int32_t *normal)
{
    typedef struct { int16_t x, y, z, w; } SfTpSVec;
    typedef struct {
        int32_t numVerts;
        uint32_t *data;
        SfTpSVec *normal;
        int32_t pad0C[2];
        SfTpSVec *verts[4];
    } SfTpPoly;
    typedef struct SfTpNode { int32_t pad0; struct SfTpNode *next; SfTpPoly poly; } SfTpNode;
    typedef struct { uint8_t pad0[40]; SfTpNode *polys; } SfTpAnim;
    typedef struct { uint8_t pad0[8]; SfTpAnim *anim; } SfTpObj;
    extern int rand(void);
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
#define obj ((SfTpObj *)objArg)
    int32_t step[3];
    SfTpNode *node;
    SfTpNode *pick;
    SfTpPoly *poly;
    int32_t count;
    int32_t r;
    int32_t t;
    uint32_t size;
    uint8_t found;

    count = 0;
    for (node = obj->anim->polys; node != NULL; node = node->next)
        count++;
    if (count == 0)
        return 0;
    r = rand() % count;
    node = obj->anim->polys;
    for (count = 0; count < r;) {
        count++;
        node = node->next;
    }
    pick = node;
    if (eye != NULL) {
        found = 0;
        do {
            int32_t d[3];
            SfTpPoly *p;
            SfTpSVec *v;
            SfTpSVec *n;
            uint8_t *flags;
            uint32_t *data;

            p = &node->poly;
            data = p->data;
            if ((uint32_t)data & 3) {
                size = 0;
            } else {
                if (p->numVerts == 4)
                    flags = (uint8_t *)data - 1;
                else
                    flags = (uint8_t *)data - 12;
                if (*flags & 0x40)
                    size = 0;
                else
                    size = data[-1] & 0x7FFFFFFF;
            }
            if (size != 0) {
                v = p->verts[0];
                n = p->normal;
                d[0] = v->x - eye[0];
                d[1] = -v->y - eye[1];
                d[2] = v->z - eye[2];
                if (n->x * d[0] - n->y * d[1] + n->z * d[2] <= 0) {
                    found = 1;
                    pick = node;
                }
            }
            node = node->next;
            if (node == NULL)
                node = obj->anim->polys;
        } while (!found && node != NULL && node != pick);
    } else {
        found = 1;
    }
    if (found == 1) {
        poly = &pick->poly;
        point[0] = poly->verts[0]->x;
        point[1] = poly->verts[0]->y;
        point[2] = poly->verts[0]->z;
        for (count = 1; count < poly->numVerts; count++) {
            step[0] = poly->verts[count]->x - point[0];
            step[1] = poly->verts[count]->y - point[1];
            step[2] = poly->verts[count]->z - point[2];
            t = rand() & 0xFFF;
            step[0] = EGSMathFIXMul(step[0], t);
            step[1] = EGSMathFIXMul(step[1], t);
            step[2] = EGSMathFIXMul(step[2], t);
            point[0] += step[0];
            point[1] += step[1];
            point[2] += step[2];
        }
        point[1] = -point[1];
        normal[0] = poly->normal->x;
        normal[1] = -poly->normal->y;
        normal[2] = poly->normal->z;
    }
    return found;
#undef obj
}
#endif


/* SF1 unit: counterpart_matches part 97 of 128 */
/* 0x80034450: TargetViewConeCheck (prototype and demo MAP name). View-cone test from a position along a direction to a point: returns 0 beyond the range; otherwise compares the yaw to the point with the facing yaw (wrapped to +/-2048) and returns 1 inside half the field of view, or 2 for the player just outside it when holding a kind-1 weapon or closer than 641 and within 1024. For the player with a kind-2 weapon outside target mode it also checks the pitch against half the field of view and reports 0 when that fails. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t TargetViewConeCheck(int32_t id, SfFixVector3 *from, SfFixVector3 *dir, int32_t range, int32_t fov, SfFixVector3 *to)
{
    typedef struct SfConeWeapon { uint8_t pad_0[12]; uint32_t flags; uint8_t pad_10[16]; } SfConeWeapon;
    typedef struct SfConeVec { int32_t x; int32_t y; int32_t z; } SfConeVec;
    typedef struct SfConeAngles { int32_t dirYaw; int32_t toYaw; int32_t dYaw; int32_t dirPitch; int32_t toPitch; int32_t dPitch; } SfConeAngles;
#ifdef SF_PS1_MATCHING
    extern SfConeWeapon sfConeWeapon[] __asm__("gWeaponInfo");
    extern int32_t sfConeCurrent __asm__("gCurrentWeapon");
#else
    extern uint8_t gWeaponInfo[];
    extern int32_t gCurrentWeapon[];
#define sfConeWeapon ((SfConeWeapon *)(void *)gWeaponInfo)
#define sfConeCurrent (gCurrentWeapon[0])
#endif
    extern int32_t gPlayerOffset;
    extern uint8_t SfByte_80116B7C;
    int32_t dist;
    int32_t result;
    uint8_t visible;
    int32_t d;

    result = 0;
    EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)from, (uint32_t)(uintptr_t)to, (uint32_t)(uintptr_t)&dist);
    visible = 1;
    if (dist < range) {
        SfConeVec diff;
        SfConeAngles a;
        int32_t *yaw = &a.dirYaw;

        *yaw = ratan2(dir->x, dir->z);
        diff.x = to->x - from->x;
        diff.y = to->y - from->y;
        diff.z = to->z - from->z;
        a.toYaw = ratan2(diff.x, diff.z);
        a.dYaw = a.toYaw - a.dirYaw;
        if (a.dYaw > 2048) {
            a.dYaw -= 4096;
        } else if (a.dYaw < -2048) {
            a.dYaw += 4096;
        }
        if (id == gPlayerOffset && ((sfConeWeapon[sfConeCurrent].flags >> 3) & 7) == 2 && !SfByte_80116B7C) {
            EGSGeometryINT_VectorGetAngleFromXZPlane(&dir->x, &a.dirPitch);
            EGSGeometryINT_VectorGetAngleFromXZPlane(&diff.x, &a.toPitch);
            a.dPitch = a.toPitch - a.dirPitch;
            if (a.dPitch > 2048) {
                a.dPitch -= 4096;
            } else if (a.dPitch < -2048) {
                a.dPitch += 4096;
            }
            if (abs(a.dPitch) > fov >> 1) {
                visible = 0;
            }
        }
        d = abs(a.dYaw);
        if (fov >> 1 >= d) {
            result = 1;
        } else if (id == gPlayerOffset && (((sfConeWeapon[sfConeCurrent].flags >> 3) & 7) == 1 || dist < 641) && d < 1025) {
            result = 2;
        }
    }
    if (!visible) {
        result = 0;
    }
    return result;
#undef sfConeWeapon
#undef sfConeCurrent
}


