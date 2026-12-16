/* SF1 unit: main_a_retail part 206 of 278 */
/* SYSCasInit: retail 0x80027E2C, 36 bytes; prototype 0x80029274 (SIPHON.MAP). */
void SYSCasInit(void)
{
    extern uint8_t SfCASNotifyData[16];
    extern int16_t mCASDelayGobjID;
    extern uint32_t mCASDelayTime;
    extern uint32_t mCASDelayStartTime;
#ifdef SF_PS1_MATCHING
    extern uint32_t sfCASGobjListWord __asm__("mCASGobjList");
#define SF_CAS_GOBJ_LIST sfCASGobjListWord
#else
#define SF_CAS_GOBJ_LIST mCASGobjList[0]
#endif
    *(uint32_t *)(SfCASNotifyData + 4) = 0;
    SF_CAS_GOBJ_LIST = 0;
    mCASDelayGobjID = -1;
    mCASDelayTime = 0;
    mCASDelayStartTime = 0;
#undef SF_CAS_GOBJ_LIST
}


/* SF1 unit: demo_map_matches part 172 of 270 */
/* 0x80027E50: CASAnimEventCB (prototype counterpart func_80029298 (cas.c, static), unnamed in both MAPs). CAS animation event callback: clears the event bit in the action's animation header, runs the start hook on animation start, walks the action's event list for a matching frame event (0x04xxxxxx) or end event, re-arms the next frame event (or the first, when the sequence's terminal entry for the current blend mode is -1) and calls the event handler; then, if the action occupies a pending queue slot whose done-event matches, marks that slot done, records its set/request/sub, and on animation start requests the sequence's next action and queues a deferred start record, requesting CAS action 0x5B (0x5A in the prototype). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void CASAnimEventCB(int32_t unused, uint32_t event, void *infoArg)
{
    typedef struct { uint8_t pad00[4]; uint8_t setId; } SfCeSet;
    typedef struct { int32_t id; int32_t action; uint8_t req0; uint8_t mode; uint8_t pad0A[2]; int32_t sub; SfCeSet *set; } SfCeInfo;
    typedef struct { uint8_t pad00[9]; int8_t ends[3]; uint8_t pad0C[3]; uint8_t nextAction; void *onStart; uint8_t startMsg; } SfCeSeq;
    typedef struct { uint8_t pad00[32]; uint32_t eventMask; uint8_t pad24[4]; int32_t unk28; } SfCeHA;
    typedef struct { int32_t code; void (*fn)(int32_t id, int32_t set, int32_t i); } SfCeEvent;
    typedef struct { uint8_t pad00[4]; uint32_t event; } SfCeDone;
    typedef struct { uint8_t hasEvents; uint8_t pad01[19]; SfCeDone done; SfCeEvent *events; } SfCeAction;
    typedef struct { int32_t id; uint8_t pad04[4]; uint8_t req0; uint8_t mode; uint8_t pad0A[2]; int32_t sub; SfCeSet *set; } SfCeDeferred;
    typedef struct { uint8_t pad00[4]; int32_t action[3]; int32_t state[3]; int32_t set[3]; uint8_t req[3][2]; uint8_t pad2E[2]; int32_t sub[3]; uint8_t pad3C[40]; int16_t numDeferred; uint8_t pad66[2]; SfCeDeferred deferred[1]; } SfCeSlots;
    typedef struct { uint8_t pad00[8]; SfCeSlots slots; } SfCeQueue;
    typedef struct { uint8_t pad00[12]; SfCeQueue *queue; uint8_t pad10[4]; SfCeAction *actionTable; } SfCeCas;
    typedef struct { uint8_t pad00[2]; int16_t id; uint8_t pad04[4]; void *anim; uint8_t pad0C[4]; SfCeCas *cas; } SfCeRt;
    typedef struct { uint8_t pad00[52]; SfCeRt *runtime; uint8_t pad38[20]; } SfCeObjInfo;
    extern SfCeObjInfo *sfCeInfos __asm__("gameObjectsInfo");
    extern SfCeHA *SfCeGetHA(void *anim, int32_t action) __asm__("EGSDisplayGetHA");
    extern void SfCeStart(SfCeRt *rt, int32_t action, int32_t flag) __asm__("CASSwapActionFlags");
    extern SfCeSeq *SfCeGetSeq(SfCeSet *set, int32_t mode, int32_t sub) __asm__("CASGetAnimSequence");
    extern void SfCeRequest(int32_t id, int32_t action) __asm__("CASRequestAction");
#define info ((SfCeInfo *)infoArg)
    int32_t slot;
    SfCeRt *rt;
    SfCeHA *ha;
    SfCeSlots *t;
    SfCeAction *action;
    SfCeDone *done;
    SfCeEvent *events;
    SfCeSeq *seq;
    int32_t i;
    int32_t j;
    int32_t hit;
    uint8_t found;

    rt = sfCeInfos[info->id].runtime;
    ha = SfCeGetHA(rt->anim, info->action);
    ha->eventMask &= ~event;
    slot = -1;
    t = &rt->cas->queue->slots;
    action = rt->cas->actionTable;
    if (action == NULL) {
        return;
    }
    action = &action[info->action];
    done = &action->done;
    events = action->events;
    if (action->hasEvents) {
        if (event == 0x80000000) {
            SfCeStart(rt, info->action, -1);
        }
        if (events != NULL) {
            i = 0;
            hit = -1;
            found = 0;
            if (events->code != -1) {
                do {
                    uint32_t kind = event & 0xFFFF0000;
                    int32_t code = event & 0xFF;

                    if ((event & 0xFFFF0000) == 0x04000000 && (event & 0xFF) == events[i].code) {
                        found = 1;
                        if (events[i + 1].code != -1) {
                            hit = i + 1;
                        } else {
                            SfCeSeq *s = SfCeGetSeq(info->set, info->mode, info->sub);
                            if ((ha->unk28 == 0x8000 && s->ends[0] == -1)
                                || (ha->unk28 == 0x4000 && s->ends[1] == -1) || s->ends[2] == -1) {
                                hit = 0;
                            }
                        }
                        if (hit != -1) {
                            uint32_t m = ha->eventMask & ~0xFF;
                            int32_t c = events[hit].code | 0x04000000;
                            ha->eventMask = m | c;
                        }
                    } else if ((event & 0xFFFF0000) == 0x80000000 && events[i].code == -1) {
                        found = 1;
                    }
                    if (found) {
                        events[i].fn(rt->id, info->set->setId, i);
                        break;
                    }
                    i++;
                } while (events[i].code != -1);
            }
        }
    }
    for (j = 0; j < 3; j++) {
        if (t->action[j] != 0xFF && t->action[j] == info->action) {
            slot = j;
            break;
        }
    }
    if (slot != -1 && t->state[slot] == 1 && (event & 0xFFFF0000) == done->event) {
        t->state[slot] = 2;
        t->set[slot] = info->set->setId;
        t->req[slot][0] = info->req0;
        t->req[slot][1] = info->mode;
        t->sub[slot] = info->sub;
        SfCeRequest(rt->id, 0x5B);
    }
    if (event == 0x80000000) {
        seq = SfCeGetSeq(info->set, info->mode, info->sub);
        if (seq->nextAction != 0) {
            SfCeRequest(rt->id, seq->nextAction);
        }
        if (seq->onStart != NULL || seq->startMsg != 0) {
            int32_t n = t->numDeferred;

            t->deferred[n].id = info->id;
            t->deferred[n].req0 = info->req0;
            t->deferred[n].mode = info->mode;
            t->deferred[n].sub = info->sub;
            t->deferred[n].set = info->set;
            t->numDeferred++;
            SfCeRequest(rt->id, 0x5B);
        }
    }
#undef info
}
#endif


/* SF1 unit: main_a_retail part 125 of 278 */
/* CASGetAnimSequence: retail 0x800282C4, 120 bytes; prototype 0x8002971C (SIPHON.MAP). */
int16_t * CASGetAnimSequence(uint8_t * obj, int32_t action, int32_t variant)
{
    extern int16_t gNullSequence[];
    int16_t *sequences = *(int16_t **)(obj + 24);
    int32_t i = 0;
    if (sequences == 0)
        return gNullSequence;
    for (;; i++) {
        int16_t *sequence = sequences + i * 12;
        if (sequence[0] < 0 || sequence[0] == 0)
            return sequence;
        if (sequence[0] == action && (sequence[1] == 0 || sequence[1] == variant))
            return sequence;
    }
}


/* SF1 unit: demo_map_matches part 158 of 270 */
/* US 0x8002833C. CAS sequence eligibility, called by CASStartSequence.
 * The November routine at 0x80029794 is unnamed in the MAP. See
 * func_80029794 in MrSapps/UnfilteredSyphon 8950f27, src/main/cas.c.
 * A completed slot blocks lookup. The sequence's block mask applies
 * only when at least one bit of its required mask is present. */
#ifdef SF_PS1_MATCHING
uint8_t CASSequenceCanStart(void *context, void *setArg, const uint8_t *req, int32_t sub)
{
    typedef struct { int32_t current; int32_t action[3]; int32_t state[3]; } Slots;
    typedef struct { int32_t pad00[2]; Slots slots; } Queue;
    typedef struct { uint32_t flags; uint32_t flags2; uint8_t pad08[4]; Queue *queue; } Cas;
    typedef struct { uint8_t pad00[16]; Cas *cas; } Runtime;
    typedef struct { int16_t action; int16_t sub; uint8_t needFlags2; uint8_t blockFlags2; } Seq;
    extern Seq *sfCasFindSequence(uint8_t *, int32_t, int32_t) __asm__("CASGetAnimSequence");
    Runtime *rt = context;
    Slots *slots = &rt->cas->queue->slots;
    uint8_t *set = setArg;
    Seq *seq;

    if (slots->current != -1 && slots->state[slots->current] == 2)
        return 0;
    seq = sfCasFindSequence(set, req[1], sub);
    if ((rt->cas->flags2 & seq->needFlags2) && (rt->cas->flags2 & seq->blockFlags2))
        return 0;
    return 1;
}
#endif

/* 0x800283E0: CASRuleCheckFlags (prototype counterpart func_80029838 (cas.c), unnamed in both MAPs). CAS rule gate: returns 1 when the queue's current slot is already in state 2; otherwise returns 0 when the rule's state mask excludes the requested state, when the rule forbids every flag (-1) and any CAS flag is set, when a required flag is missing, or when a forbidden flag is set, and 1 otherwise. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint8_t CASRuleCheckFlags(uint8_t *gobj, uint8_t *rule, uint8_t *req)
{
    typedef struct SfCrSlots { int32_t current; int32_t action[3]; int32_t state[3]; } SfCrSlots;
    typedef struct SfCrQueue { int32_t pad00[2]; SfCrSlots slots; } SfCrQueue;
    typedef struct SfCrCas { uint32_t flags; int32_t pad04[2]; SfCrQueue *queue; } SfCrCas;
    typedef struct SfCrRule { uint32_t stateMask; int32_t pad04; uint32_t require; int32_t forbid; } SfCrRule;
#define SF_CR_CAS (*(SfCrCas **)(gobj + 16))
#define SF_CR_RULE ((SfCrRule *)rule)
    SfCrSlots *slots;
    uint32_t flags;
    uint32_t have;
    int32_t result;

    slots = &SF_CR_CAS->queue->slots;
    if (slots->current != -1 && slots->state[slots->current] == 2) {
        return 1;
    }
    if (SF_CR_RULE->stateMask != 0 && !(SF_CR_RULE->stateMask & (1 << *req))) {
        return 0;
    }
    if (SF_CR_RULE->forbid == -1 && SF_CR_CAS->flags != 0) {
        return 0;
    }
    result = 0;
    flags = SF_CR_CAS->flags;
    have = flags & SF_CR_RULE->require;
    if (have != SF_CR_RULE->require) {
        return result;
    }
    if (SF_CR_RULE->forbid == -1 && flags != have) {
        return result;
    }
    if (SF_CR_CAS->flags & SF_CR_RULE->forbid) {
        return result;
    }
    return 1;
#undef SF_CR_CAS
#undef SF_CR_RULE
}
#endif


/* SF1 unit: demo_map_matches part 213 of 270 */
/* Retail 0x800284C8, 600 bytes. Enters an animation set by applying
 * each selected sequence action's set/clear flags, falling back to the set's
 * flags when no action applies, and copying the optional model header.
 * A state-1 request also clears the pending 0x100000 flag. Corresponds to
 * the unnamed prototype helper at 0x80029920 in cas.c. The retail function
 * name and minimum record access views are authored; complete extents of
 * object, state and animation records remain unknown.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_800284C8(void *object, void *set, uint8_t *request, int32_t sub)
{
    typedef struct SfEnterModel { int32_t words[8]; } SfEnterModel;
    typedef struct SfEnterAnim { uint8_t pad00[16]; SfEnterModel *model; } SfEnterAnim;
    typedef struct SfEnterAction { uint32_t events, set_flags, clear_flags, other[5]; } SfEnterAction;
    typedef struct SfEnterSlots { int32_t current, action[3], state[3]; } SfEnterSlots;
    typedef struct SfEnterQueue { uint8_t pad00[8]; SfEnterSlots slots; } SfEnterQueue;
    typedef struct SfEnterCas { uint32_t flags; uint8_t pad04[8]; SfEnterQueue *queue; void *sets; SfEnterAction *actions; } SfEnterCas;
    typedef struct SfEnterObject { uint8_t pad00[8]; SfEnterAnim *anim; uint8_t pad0c[4]; SfEnterCas *cas; } SfEnterObject;
    typedef struct SfEnterSet { uint8_t pad00[16]; uint32_t set_flags, clear_flags; uint8_t pad18[12]; SfEnterModel *model; } SfEnterSet;
    typedef struct SfEnterSequence { uint8_t pad00[6]; uint8_t actions[3]; } SfEnterSequence;
    extern SfEnterSequence *sfEnterSequence(SfEnterSet *, int32_t, int32_t) __asm__("CASGetAnimSequence");
    SfEnterSlots *slots;
    SfEnterSequence *sequence;
    SfEnterAction *action;
    uint8_t applied;

    slots = &((SfEnterObject *)object)->cas->queue->slots;
    action = ((SfEnterObject *)object)->cas->actions;
    applied = 0;
    if (action != 0 && slots->current != -1 && slots->state[slots->current] == 2) {
        sequence = sfEnterSequence((SfEnterSet *)set, request[1], sub);
        if (sequence->actions[0] != 255) {
            action = &((SfEnterObject *)object)->cas->actions[sequence->actions[0]];
            applied = 1;
            ((SfEnterObject *)object)->cas->flags |= action->set_flags;
            ((SfEnterObject *)object)->cas->flags &= ~action->clear_flags;
        }
        if (sequence->actions[1] != 255) {
            action = &((SfEnterObject *)object)->cas->actions[sequence->actions[1]];
            applied = 1;
            ((SfEnterObject *)object)->cas->flags |= action->set_flags;
            ((SfEnterObject *)object)->cas->flags &= ~action->clear_flags;
        }
        if (sequence->actions[2] != 255) {
            action = &((SfEnterObject *)object)->cas->actions[sequence->actions[2]];
            applied = 1;
            ((SfEnterObject *)object)->cas->flags |= action->set_flags;
            ((SfEnterObject *)object)->cas->flags &= ~action->clear_flags;
        }
    }
    if (!applied) {
        ((SfEnterObject *)object)->cas->flags |= ((SfEnterSet *)set)->set_flags;
        ((SfEnterObject *)object)->cas->flags &= ~((SfEnterSet *)set)->clear_flags;
    }
    if (((SfEnterSet *)set)->model != 0)
        *((SfEnterObject *)object)->anim->model = *((SfEnterSet *)set)->model;
    if (request[0] == 1 && (((SfEnterObject *)object)->cas->flags & 0x100000))
        ((SfEnterObject *)object)->cas->flags &= ~0x100000;
}
#endif


/* SF1 unit: claude_main_r3 part 15 of 35 */
/* 0x80028720: CASSwapActionFlags (retail inventory name). Clears the two mask words of the entry clear and sets those of entry set (32-byte table) in an object state. Match-main round 3, reconstructed from the US retail executable. */
void CASSwapActionFlags(uint8_t *obj, int32_t clear, int32_t set)
{
    typedef struct SfMkEntry {
        uint32_t pad00;
        uint32_t setA;
        uint32_t clearA;
        uint32_t setB;
        uint32_t clearB;
        uint8_t pad14[12];
    } SfMkEntry;
    typedef struct SfMkState {
        uint32_t maskA;
        uint32_t maskB;
        uint8_t pad08[12];
        SfMkEntry *table;
    } SfMkState;
    typedef struct SfMkObj {
        uint8_t pad00[16];
        SfMkState *state;
    } SfMkObj;
    SfMkEntry *table = ((SfMkObj *)obj)->state->table;

    if (clear != -1) {
        ((SfMkObj *)obj)->state->maskB &= ~table[clear].clearB;
        ((SfMkObj *)obj)->state->maskA &= ~table[clear].clearA;
    }
    if (set != -1) {
        ((SfMkObj *)obj)->state->maskB |= table[set].setB;
        ((SfMkObj *)obj)->state->maskA |= table[set].setA;
    }
}


/* SF1 unit: demo_map_matches part 101 of 270 */
/* 0x800287AC: CASSelectSequence (authored name; counterpart is an unnamed static CAS helper in the prototype). Selects the CAS sequence for a request: among the set's sequences whose sub-index bit is enabled in the runtime CAS mask, whose action matches the request (or is unrestricted) and which are not empty placeholders, returns the sub-index of the lowest priority value (later entries win ties), or 0 when none qualifies. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t CASSelectSequence(uint8_t *runtime, uint8_t *set, uint8_t *request)
{
    typedef struct SfCasSequence {
        int16_t action_00;
        int16_t sub_02;
        uint8_t pad04[2];
        uint8_t actions_06[3];
        uint8_t pad09[3];
        uint8_t prio_0c;
        uint8_t byte_0d;
        uint8_t byte_0e;
        uint8_t next_0f;
        void *on_start_10;
        uint8_t start_msg_14;
        uint8_t pad15[3];
    } SfCasSequence;
    typedef struct SfCasRuntime {
        uint8_t pad00[16];
        uint32_t *cas_10;
    } SfCasRuntime;
    typedef struct SfCasSet {
        uint8_t pad00[24];
        SfCasSequence *sequences_18;
        uint8_t pad1c[14];
        int16_t count_2a;
    } SfCasSet;
    uint8_t best = 0xFF;
    int32_t found = -1;
    int32_t count = ((SfCasSet *)set)->count_2a;
    int32_t i;

    for (i = 0; i < count; i++) {
        SfCasSequence *seq = &((SfCasSet *)set)->sequences_18[i];

        if ((*((SfCasRuntime *)runtime)->cas_10 & (1 << seq->sub_02)) && seq->prio_0c <= best
            && (seq->action_00 < 0 || seq->action_00 == 0 || seq->action_00 == request[1])
            && !(seq->actions_06[0] == 0xFF && seq->actions_06[1] == 0xFF && seq->actions_06[2] == 0xFF
                 && seq->byte_0d == 0 && seq->byte_0e == 0 && seq->next_0f == 0
                 && seq->on_start_10 == 0 && seq->start_msg_14 == 0)) {
            best = seq->prio_0c;
            found = seq->sub_02;
        }
    }
    return found == -1 ? 0 : found;
}
#endif


/* SF1 unit: counterpart_matches part 24 of 127 */
/* 0x800288BC: CASInit (prototype MAP name). Counts each animation set's
   sequences, allocates the object's CAS state and request queue, and lazily
   allocates the shared notify list. */
void CASInit(int32_t id, uint8_t *sets, uint8_t *actions, int32_t maxRequests)
{
    extern const char SfCasSourceFile[];
    extern uint8_t SfCASNotifyData[16];
#ifdef SF_PS1_MATCHING
    extern SfLevelObjectRecord76 *sfCasInitObjects[] __asm__("gameObjectsInfo");
#define SF_OBJECTS_INFO sfCasInitObjects[0]
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
#define SF_OBJECTS_INFO gameObjectsInfo
#endif
    uint8_t *base = sets;
    uint8_t *act = actions;
    int32_t max = maxRequests;
    uint8_t *runtime;
    uint8_t *cas;
    uint8_t *queue;
    int16_t *seq;
    int16_t n;
    int32_t i;

    runtime = *(uint8_t **)((uint8_t *)&SF_OBJECTS_INFO[id] + 52);
    i = 0;
next_set:
    n = 0;
    seq = *(int16_t **)(sets + 24);
count:
    if (*seq >= 0) {
        seq += 12;
        n++;
        goto count;
    }
    *(int16_t *)(sets + 42) = n;
    i++;
    sets += 44;
    if (i < 108) {
        goto next_set;
    }
    cas = EGSMemMalloc(24);
    if (cas == 0) {
        EGSDebugAssert(1, 0, SfCasSourceFile, 615);
    }
    queue = EGSMemMalloc(172);
    if (queue == 0) {
        EGSDebugAssert(1, 0, SfCasSourceFile, 619);
    }
    *(void **)(queue + 4) = EGSMemMalloc(max * 4);
    if (*(void **)(queue + 4) == 0) {
        EGSDebugAssert(1, 0, SfCasSourceFile, 622);
    }
    queue[0] = 0;
    queue[1] = max;
    *(int32_t *)(queue + 8) = -1;
    *(int16_t *)(queue + 108) = 0;
    for (i = 0; i < 3; i++) {
        ((int32_t *)(queue + 12))[i] = 255;
        ((int32_t *)(queue + 24))[i] = 0;
    }
    cas[8] = 1;
    cas[9] = 1;
    *(uint8_t **)(cas + 12) = queue;
    *(uint8_t **)(cas + 16) = base;
    *(uint8_t **)(cas + 20) = act;
    *(uint8_t **)(runtime + 16) = cas;
    *(int32_t *)cas = 0;
    *(int32_t *)(*(uint8_t **)(runtime + 16) + 4) = 0;
    if (*(void **)(SfCASNotifyData + 4) == 0) {
        SfCASNotifyData[0] = 0;
        SfCASNotifyData[1] = 20;
        *(void **)(SfCASNotifyData + 4) = EGSMemMalloc(172);
        if (*(void **)(SfCASNotifyData + 4) == 0) {
            EGSDebugAssert(1, 0, SfCasSourceFile, 663);
        }
    }
#undef SF_OBJECTS_INFO
}


/* SF1 unit: main_a_retail part 27 of 278 */
/* CASReset: retail 0x80028A98, 136 bytes; prototype 0x80029EF0 (SIPHON.MAP). */
void CASReset(int32_t index)
{
    extern uint32_t gameObjectsInfoWords[];
    uint8_t *cas = *(uint8_t **)((uint8_t *)(uintptr_t)gameObjectsInfoWords[0] + index * 76 + 52);
    uint8_t *state = *(uint8_t **)(cas + 16);
    int32_t *anim = *(int32_t **)(state + 12);
    int32_t i;
    anim[2] = -1;
    *(int16_t *)((uint8_t *)anim + 108) = 0;
    for (i = 0; i < 3; i++) {
        anim[3 + i] = 255;
        anim[6 + i] = 0;
    }
    state[8] = 1;
    state[9] = 2;
    (*(int32_t **)(cas + 16))[0] = 0;
    (*(int32_t **)(cas + 16))[1] = 0;
}


/* SF1 unit: character_animation_controls part 1 of 2 */
#include "sf/recovered.h"

void CASGetCurrentAnim(int32_t index, int32_t *animation, uint32_t *frame)
{
    uint32_t current;
    current = EGSDisplayGetHAWithType(
        SF_CAS_WORD(SF_CAS_OBJECT_STATE(index) + 8u), 0);
    *animation = SF_CAS_HALF(current + 4u);
    *frame = SF_CAS_WORD(current + 0x14u);
}


/* SF1 unit: main_a_retail part 105 of 278 */
/* CASSetAnimFrame: retail 0x80028B98, 228 bytes; prototype 0x80029FF0 (SIPHON.MAP). */
void CASSetAnimFrame(int32_t id, int32_t anim, int32_t frame)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern void EGSFrameUpdateHierarchy(void *frame);
    uint8_t *gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[id] + 52);
    EGSDisplayHAStartUnique((void *)(*(uint8_t **)(gobj + 8)), (void *)(uintptr_t)(anim), 0);
    EGSDisplayHASetCurrentFrame(*(uint8_t **)(gobj + 8), anim, frame);
    if ((*(uint8_t **)(gobj + 8))[8] & 0x10) {
        EGSDisplayAnimateHMD(*(uint8_t **)(gobj + 8));
        EGSFrameUpdateHierarchy(*(void **)(*(uint8_t **)(gobj + 8) + 12));
        (*(uint8_t **)(gobj + 8))[8] |= 4;
        (*(uint8_t **)(gobj + 8))[8] &= ~0x10;
    }
}


/* SF1 unit: counterpart_matches part 48 of 127 */
/* 0x80028C7C: CASGetHipMotion (prototype MAP name). Returns the hip-motion entry for the
   object animation frame, using a generated sway table for the default
   human hierarchy. */
uint8_t *CASGetHipMotion(int32_t id)
{
#ifdef SF_PS1_MATCHING
    extern SfLevelObjectRecord76 *sfCasHipObjects[] __asm__("gameObjectsInfo");
    extern SfLevelModelRecord20 *sfCasHipModels[] __asm__("gameObjectsModelInfo");
#define SF_CAS_OBJECTS sfCasHipObjects[0]
#define SF_CAS_MODELS sfCasHipModels[0]
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern SfLevelModelRecord20 *gameObjectsModelInfo;
#define SF_CAS_OBJECTS gameObjectsInfo
#define SF_CAS_MODELS gameObjectsModelInfo
#endif
    extern uint8_t SfCasHipTableDirty;
    extern uint8_t SfCasHipTable[14][4];
    extern int32_t EGSDisplayGetHAWithType(int32_t a1, int32_t a2);
    extern uint32_t EGSDisplayHAGetHipMotionArray(int32_t a1);
    extern int32_t rcos(int32_t angle);
    uint8_t *rt;
    uint8_t *ha;
    int32_t frame;
    uint8_t *hips;
    uint8_t *model;
    uint8_t *data;
    int32_t i;
    int32_t t;

    rt = *(uint8_t **)((uint8_t *)&SF_CAS_OBJECTS[id] + 52);
    ha = (uint8_t *)(uintptr_t)EGSDisplayGetHAWithType(*(int32_t *)(rt + 8), 0x4000);
    if (ha != 0 || (ha = (uint8_t *)(uintptr_t)EGSDisplayGetHAWithType(*(int32_t *)(rt + 8), 0)) != 0) {
        frame = *(int32_t *)(ha + 20);
        hips = (uint8_t *)(uintptr_t)EGSDisplayHAGetHipMotionArray((int32_t)(uintptr_t)ha);
        if (hips != 0) {
            if (id == 666 || SF_CAS_MODELS[SF_CAS_OBJECTS[id].definition_00].class_00 != 60) {
                model = *(uint8_t **)(*(uint8_t **)(rt + 8) + 16);
                if (*(uint32_t *)(model + 40) & 0x2000000) {
                    data = *(uint8_t **)(model + 44);
                } else {
                    data = *(uint8_t **)(*(uint8_t **)(model + 44) + 348);
                }
                if (data[0] == 0xEA) {
                    data += data[1] + (data[2] << 8);
                }
                if (*(uint8_t **)(ha + 12) == data) {
                    if (SfCasHipTableDirty != 0) {
                        for (i = 0; i < 14; i++) {
                            t = (i + 1) * 4096;
                            SfCasHipTable[i][0] = rcos(t / 14) / 4096;
                            SfCasHipTable[i][1] = 98 - rcos(t / 7) / 2048;
                            SfCasHipTable[i][2] = 25 - rcos(t / 7) / 1024;
                        }
                        SfCasHipTableDirty = 0;
                    }
                    return SfCasHipTable[frame - 1];
                }
            }
            if (frame == 1 && *(int32_t *)(ha + 44) == 0) {
                return hips + 4;
            }
            return hips + (frame * 4 - 4);
        }
    }
    return 0;
#undef SF_CAS_OBJECTS
#undef SF_CAS_MODELS
}


/* SF1 unit: main_a_retail part 267 of 278 */
/* iCASRequest: retail 0x80028F04, 56 bytes. Name from SF2 disc 8.1 SYPHON.MAP
 * at 0x800427A8. The same 56 bytes occur once in the SF1 prototype, at 0x8002A35C, immediately before CASRequestAction. */
uint32_t iCASRequest(uint8_t *queue, int32_t action)
{
    uint32_t current = queue[0];
    uint32_t slot = (uint8_t)current;
    if (slot < queue[1]) {
        uint32_t next = current + 1;
        uint32_t base = *(uint32_t *)(queue + 4);
        queue[0] = (uint8_t)next;
#ifdef SF_HOST_TEST
        extern void *sf_draft_guest_ptr(uint32_t address);
        *(uint32_t *)sf_draft_guest_ptr(base + slot * 4) = (uint32_t)action;
#else
        *(uint32_t *)(uintptr_t)(base + slot * 4) = (uint32_t)action;
#endif
    }
    return 1;
}

/* ObjectSoundBlockInit: retail 0x80029E48, 40 bytes. Name from SF2 disc 8.1 SYPHON.MAP
 * at 0x80044A70. The retail SF1, SF2 and SF3 routines have identical instruction bytes. */
int32_t ObjectSoundBlockInit(uint32_t *block)
{
    int32_t slot;
    uint32_t empty;
    block[1] = 0;
    empty = (uint32_t)-1;
    for (slot = 11; slot >= 0; --slot)
        block[2 + slot] = empty;
    return slot;
}


/* SF1 unit: main_a_retail part 94 of 278 */
/* CASRequestAction: retail 0x80028F3C, 240 bytes; prototype 0x8002A394 (SIPHON.MAP). */
void CASRequestAction(int32_t id, int32_t action)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern uint32_t mCASGobjList[];
    extern int16_t mCASDelayGobjID;
    extern uint32_t mCASDelayTime;
    extern uint32_t mCASDelayStartTime;
    extern uint32_t gSystemTick[];
    extern uint32_t iCASRequest(uint8_t *request, int32_t action);
    SF_FAR_ALIAS(SfLevelObjectRecord76 *, records, gameObjectsInfo);
    uint8_t *gobj = *(uint8_t **)((uint8_t *)&(*records)[id] + 52);
    uint8_t *request = *(uint8_t **)(*(uint8_t **)(gobj + 16) + 12);
    if (!action)
        return;
    if (mCASDelayTime && mCASDelayGobjID == *(int16_t *)(gobj + 2)) {
        if (mCASDelayTime < gSystemTick[0] - mCASDelayStartTime) {
            mCASDelayTime = 0;
            mCASDelayStartTime = 0;
        }
        return;
    }
    if ((uint8_t)iCASRequest(request, action)) {
        if (!(uint8_t)EGSListFind(mCASGobjList, 0, (uint32_t)(uintptr_t)gobj))
        {
            SF_FAR_ALIAS(uint32_t, list, mCASGobjList);
            EGSListAdd(list, (uint32_t)(uintptr_t)gobj);
        }
    }
}

/* CASRequestDelay: retail 0x8002902C, 28 bytes; prototype 0x8002A484 (SIPHON.MAP). */
void CASRequestDelay(int16_t id, uint32_t time)
{
    extern int16_t mCASDelayGobjID;
    extern uint32_t mCASDelayTime;
    extern uint32_t mCASDelayStartTime;
    extern uint32_t gSystemTick[];
    mCASDelayGobjID = id;
    mCASDelayTime = time;
    mCASDelayStartTime = gSystemTick[0];
}


/* SF1 unit: demo_map_matches part 175 of 270 */
/* 0x80029048: CASStartSequence (prototype counterpart func_8002A4A0 (cas.c, static), unnamed in both MAPs). CAS sequence start: looks up the requested animation sequence, applies its active/mode bytes, and for an empty sequence requests its follow-on action and queues a deferred start record; otherwise, once the action table and CASSequenceCanStart allow it (and the object has an animation or is the player), walks the base, upper (0x4000) and lower (0x8000) layers, stopping a mismatched hierarchical animation, starting the new one with a 20-frame blend, carrying the other layer's animation across, claiming a free event slot for done events, and installing CASAnimEventCB as the layer's event handler with the combined event mask; finally re-animates and refreshes the hierarchy when bit 0x10 of the animation flags asks for it. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void CASStartSequence(void *rtArg, void *set, uint8_t *req, int32_t sub)
{
    typedef struct { uint8_t pad00[4]; uint8_t needFlags2; uint8_t blockFlags2; uint8_t actions[3]; int8_t frames[3]; uint8_t pad0C; uint8_t active; uint8_t mode; uint8_t nextAction; void *onStart; uint8_t startMsg; } SfCsSeq;
    typedef struct { int32_t id; int32_t action; uint8_t req0; uint8_t mode; uint8_t pad0A[2]; int32_t sub; void *set; } SfCsEvt;
    typedef struct { int32_t id; uint8_t pad04[4]; uint8_t req0; uint8_t mode; uint8_t pad0A[2]; int32_t sub; void *set; } SfCsDef;
    typedef struct { int32_t current; int32_t action[3]; int32_t state[3]; uint8_t pad1C[32]; SfCsEvt events[2]; int16_t numDeferred; uint8_t pad66[2]; SfCsDef deferred[1]; } SfCsSlots;
    typedef struct { uint8_t pad00[8]; SfCsSlots slots; } SfCsQueue;
    typedef struct { uint8_t hasEvents; uint8_t pad01[23]; uint32_t doneEvent; uint8_t *events; } SfCsAction;
    typedef struct { uint8_t pad00[4]; uint32_t flags2; uint8_t active; uint8_t mode; uint8_t pad0A[2]; SfCsQueue *queue; uint8_t pad10[4]; SfCsAction *table; } SfCsCas;
    typedef struct { uint8_t pad00[4]; int16_t anim; uint8_t pad06[22]; void *handler; uint32_t eventMask; void *handlerArg; uint8_t pad28[4]; int32_t frame; } SfCsHa;
    typedef struct { void *first; uint8_t pad04[4]; uint8_t flags; uint8_t pad09[3]; void *frame; } SfCsAnim;
    typedef struct { uint8_t pad00[2]; int16_t id; uint8_t pad04[4]; SfCsAnim *anim; uint8_t pad0C[4]; SfCsCas *cas; } SfCsRt;
    extern int32_t sfCsPlayer __asm__("gPlayerOffset");
    extern SfCsSeq *sfCsSequence(void *, int32_t, int32_t) __asm__("CASGetAnimSequence");
    extern void sfCsRequest(int32_t, int32_t) __asm__("CASRequestAction");
    extern uint8_t sfCsPrepare(SfCsRt *, void *, uint8_t *, int32_t) __asm__("CASSequenceCanStart");
    extern void sfCsEvents(SfCsRt *, int32_t, int32_t) __asm__("CASSwapActionFlags");
    extern SfCsHa *sfCsGetHa(SfCsAnim *, int32_t) __asm__("EGSDisplayGetHAWithType");
    extern void sfCsHaStop(SfCsAnim *, int32_t) __asm__("EGSDisplayHAStop");
    extern void sfCsHaStart(SfCsAnim *, int32_t, int32_t, int32_t, int32_t) __asm__("EGSDisplayHAStart3");
    extern void sfCsAnimate(SfCsAnim *) __asm__("EGSDisplayAnimateHMD");
    extern void sfCsHierarchy(void *) __asm__("EGSFrameUpdateHierarchy");
    extern void sfCsCallback(void) __asm__("CASAnimEventCB");
#define rt ((SfCsRt *)rtArg)
    uint8_t r[2];
    int16_t idx;
    int16_t lower;
    SfCsAction *table;
    uint8_t keep;
    uint8_t started;
    SfCsQueue *queue;
    SfCsSlots *t;
    SfCsSeq *seq;
    SfCsHa *ha;
    int32_t layer;
    uint32_t mask;
    int16_t action;
    int32_t frame;
    int16_t upper;
    int32_t i;

    idx = 0;
    lower = 0xFF;
    table = rt->cas->table;
    queue = rt->cas->queue;
    frame = 0;
    r[0] = req[0];
    action = 0xFF;
    r[1] = req[1];
    upper = 0xFF;
    keep = 0;
    started = 0;
    seq = sfCsSequence(set, req[1], sub);
    t = &queue->slots;
    if (seq->active != 0) {
        rt->cas->active = seq->active;
        rt->cas->mode = seq->mode;
    }
    if (seq->actions[0] == 0xFF && seq->actions[1] == 0xFF && seq->actions[2] == 0xFF) {
        if (seq->nextAction != 0) {
            sfCsRequest(rt->id, seq->nextAction);
        }
        if (seq->onStart != 0 || seq->startMsg != 0) {
            i = queue->slots.numDeferred;
            t->deferred[i].id = rt->id;
            t->deferred[i].req0 = r[0];
            t->deferred[i].mode = r[1];
            t->deferred[i].sub = sub;
            t->deferred[i].set = set;
            queue->slots.numDeferred++;
        }
    } else if (table != 0 && sfCsPrepare(rt, set, r, sub)
               && (rt->anim->first != 0 || rt->id == sfCsPlayer)) {
        layer = 0;
        do {
            mask = 0;
            if (layer == 0) {
                idx = 0;
                action = seq->actions[2];
                frame = seq->frames[2];
            } else if (layer == 0x4000) {
                if (upper != 0xFF && upper != -666) {
                    action = upper;
                    keep = 1;
                } else {
                    action = seq->actions[1];
                    frame = seq->frames[1];
                }
                idx = 1;
            } else if (layer == 0x8000) {
                if (lower != 0xFF && lower != -666) {
                    action = lower;
                    keep = 1;
                } else {
                    action = seq->actions[0];
                    frame = seq->frames[0];
                }
                idx = 0;
            }
            if (((layer == 0 || layer == 0x8000) && (rt->cas->flags2 & seq->needFlags2))
                || (layer == 0x4000 && (rt->cas->flags2 & seq->blockFlags2))) {
                action = 0xFF;
            }
            if (action != 0xFF) {
                ha = sfCsGetHa(rt->anim, layer);
                if (ha == 0 || ha->anim != action || frame == -2 || lower != 0xFF || upper != 0xFF
                    || frame == -3) {
                    if (frame == -3) {
                        frame = 0;
                    }
                    if (ha != 0) {
                        if (keep) {
                            frame = ha->frame;
                        }
                        sfCsHaStop(rt->anim, ha->anim);
                    }
                    if (frame != -2) {
                        sfCsHaStart(rt->anim, action, frame, layer, 20);
                        started = 1;
                        if (layer == 0x8000 && lower == 0xFF) {
                            if (seq->actions[1] == 0xFF) {
                                ha = sfCsGetHa(rt->anim, 0x4000);
                                if (ha != 0) {
                                    upper = ha->anim;
                                }
                            } else {
                                upper = -666;
                            }
                        } else if (layer == 0x4000 && upper == 0xFF) {
                            if (seq->actions[0] == 0xFF) {
                                ha = sfCsGetHa(rt->anim, 0x8000);
                                if (ha != 0) {
                                    lower = ha->anim;
                                }
                            } else {
                                lower = -666;
                            }
                        }
                        if (table[action].hasEvents) {
                            sfCsEvents(rt, -1, action);
                            if (table[action].doneEvent != 0) {
                                if (t->current == -1) {
                                    int32_t j;

                                    for (j = 0; j < 3; j++) {
                                        if (t->state[j] == 0) {
                                            t->current = j;
                                            break;
                                        }
                                    }
                                }
                                t->state[t->current] = 1;
                                t->action[t->current] = action;
                                mask |= table[action].doneEvent;
                            }
                            if (table[action].events != 0) {
                                mask |= 0x04000000 | table[action].events[0];
                            }
                        }
                        mask |= 0x80000000;
                        if (!keep) {
                            t->events[idx].id = rt->id;
                            t->events[idx].action = action;
                            t->events[idx].set = set;
                            t->events[idx].req0 = r[0];
                            t->events[idx].mode = r[1];
                            t->events[idx].sub = sub;
                        }
                        ha = sfCsGetHa(rt->anim, layer);
                        ha->handler = sfCsCallback;
                        ha->eventMask = mask;
                        ha->handlerArg = &t->events[idx];
                    }
                }
            }
            if (keep || (layer == 0x8000 && lower == -666) || (layer == 0x4000 && upper == -666)) {
                layer = -1;
            } else if (layer == 0) {
                layer = 0x4000;
            } else if (layer == 0x4000 || lower != 0xFF) {
                layer = 0x8000;
            } else if (upper != lower) {
                layer = 0x4000;
            } else {
                layer = -1;
            }
        } while (layer != -1);
        if (started && (rt->anim->flags & 0x10)) {
            sfCsAnimate(rt->anim);
            sfCsHierarchy(rt->anim->frame);
            rt->anim->flags |= 4;
            rt->anim->flags &= ~0x10;
        }
    }
#undef rt
}
#endif


/* SF1 unit: demo_map_matches part 117 of 270 */
/* 0x800297A8: SfCASApply_800297A8 (authored name already used by existing callers; counterpart is an unnamed static in the prototype (UnfilteredSyphon cas.c func_8002AC1C)). Applies a CAS (camera/action sequence) entry: starts the sequence through sub_800284C8 and posts the resulting system message (SysPostMessage with a byte message id). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SfCASApply_800297A8(uint8_t *rtPtr, void *queue)
{
    typedef struct SfCASSlots {
        int32_t current;
        int32_t action[3];
        int32_t state[3];
        int32_t set[3];
        uint8_t req[3][2];
        uint8_t opaque2e[2];
        int32_t sub[3];
    } SfCASSlots;
    typedef struct SfCASAnimSet {
        uint8_t opaque00[28];
        void (*onDone)(int16_t id, int32_t set);
        int32_t doneMsg;
        uint8_t opaque24[8];
    } SfCASAnimSet;
    typedef struct SfCASAction {
        uint8_t opaque00[20];
        uint8_t doneCall;
        uint8_t donePost;
        uint8_t opaque16[10];
    } SfCASAction;
    typedef struct SfCASQueueHead {
        uint8_t opaque00[8];
        SfCASSlots slots;
    } SfCASQueueHead;
    typedef struct SfCASState {
        uint8_t opaque00[12];
        SfCASQueueHead *queue;
        SfCASAnimSet *animSets;
        SfCASAction *actionTable;
    } SfCASState;
    typedef struct SfCASRuntime {
        uint8_t opaque00[2];
        int16_t id;
        uint8_t opaque04[12];
        SfCASState *cas;
    } SfCASRuntime;
    extern void sfCASStartSequence(SfCASRuntime *rt, SfCASAnimSet *set, uint8_t *req, int32_t sub) __asm__("sub_800284C8");
    extern void sfCASPost(uint8_t msg, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h) __asm__("SysPostMessage");
    SfCASRuntime *rt = (SfCASRuntime *)rtPtr;
    SfCASSlots *t;
    SfCASAnimSet *set;
    SfCASAction *action;
    int32_t idx;
    int32_t sub;
    int32_t i;

    t = &rt->cas->queue->slots;
    for (i = 0; i < 3; i++) {
        if (t->state[i] == 2) {
            idx = t->set[i];
            sub = t->sub[i];
            set = &rt->cas->animSets[idx];
            action = &rt->cas->actionTable[t->action[i]];
            t->current = i;
            sfCASStartSequence(rt, set, t->req[i], sub);
            if (action->doneCall && set->onDone != 0) {
                set->onDone(rt->id, idx);
            }
            if (action->donePost && set->doneMsg != 0) {
                sfCASPost(set->doneMsg, 5, rt->id, rt->id, 0, 0, 0, 0);
            }
            t->state[i] = 0;
            t->action[i] = 0xFF;
            t->set[i] = 0;
            t->req[i][0] = 0;
            t->req[i][1] = 0;
            t->sub[i] = 0;
        }
    }
}
#endif


/* SF1 unit: demo_map_matches part 149 of 270 */
/* 0x80029924: SfCASNotify_80029924 (authored ledger name kept because main_a_retail.c binds it; the prototype counterpart func_8002AD98 (cas.c) is unnamed in the prototype SIPHON.MAP). CAS queue notify: when the object's action queue holds a current action, posts the finished sequence's done message (or runs its completion callback), advances to the next action of the set, starts the next sequence (posting its start message or running its start callback) and, when the set is exhausted, replays the first deferred request and clears the per-action pending flags of the queue list. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SfCASNotify_80029924(void *rtArg, void *list)
{
    typedef struct SfCqSeq { uint8_t pad00[6]; uint8_t actions[3]; uint8_t pad09[7]; void (*onStart)(int32_t, int32_t); uint8_t startMsg; } SfCqSeq;
    typedef struct SfCqSet { uint8_t pad00[4]; uint8_t unk04; uint8_t pad05[19]; void *sequences; void (*onDone)(int32_t, int32_t); int32_t doneMsg; uint8_t pad24[8]; } SfCqSet;
    typedef struct SfCqDeferred { int16_t id; uint8_t pad02[7]; uint8_t mode; uint8_t pad0a[2]; int32_t sub; SfCqSet *set; } SfCqDeferred;
    typedef struct SfCqSlots { int32_t current; int32_t action[3]; int32_t state[3]; uint8_t pad1c[72]; int16_t numDeferred; int16_t pad66; SfCqDeferred deferred[1]; } SfCqSlots;
    typedef struct SfCqQueue { uint8_t pad00[8]; SfCqSlots slots; } SfCqQueue;
    typedef struct SfCqCas { uint8_t pad00[8]; uint8_t active[4]; SfCqQueue *queue; SfCqSet *animSets; void *actionTable; } SfCqCas;
    typedef struct SfCqRt { int16_t pad00; int16_t id; uint8_t pad04[12]; SfCqCas *cas; } SfCqRt;
    typedef struct SfCqList { uint8_t count; uint8_t pad01[3]; int32_t *items; } SfCqList;
    extern uint8_t sfCqPending[] __asm__("SfByte_80119440");
    extern int32_t sfCqSelect(SfCqRt *, SfCqSet *, uint8_t *) __asm__("CASSelectSequence");
    extern SfCqSeq *sfCqSequence(SfCqSet *, int32_t, int32_t) __asm__("CASGetAnimSequence");
    extern uint8_t sfCqReady(SfCqRt *, SfCqSet *, uint8_t *) __asm__("CASRuleCheckFlags");
    extern void sfCqStop(SfCqRt *, SfCqSet *, uint8_t *, int32_t) __asm__("CASStartSequence");
    extern void sfCqStart(SfCqRt *, SfCqSet *, uint8_t *, int32_t) __asm__("sub_800284C8");
    extern void sfCqPost(uint8_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t) __asm__("SysPostMessage");
    SfCqRt *rt = rtArg;
    int32_t i;
    void *table;
    uint8_t again;
    SfCqSlots *t;
    SfCqSet *set;
    SfCqSeq *seq;
    SfCqDeferred *e;
    uint8_t *req;
    int32_t action;
    int32_t sub;
    int32_t j;

    t = &rt->cas->queue->slots;
    table = rt->cas->actionTable;
    do {
        again = 0;
        for (i = 0; i < ((SfCqList *)list)->count; i++) {
            uint8_t post;
            uint8_t call;

            call = 0;
            action = ((SfCqList *)list)->items[i];
            post = 0;
            if (action != 0) {
                sub = 0;
                set = &rt->cas->animSets[action];
                req = rt->cas->active;
                sfCqPending[action] = 0;
                if (set->sequences != 0) {
                    sub = sfCqSelect(rt, set, req);
                }
                t->current = -1;
                for (j = 0; j < 3; j++) {
                    if (t->action[j] != 0xFF
                        && (t->action[j] == sfCqSequence(set, req[1], sub)->actions[0]
                            || t->action[j] == sfCqSequence(set, req[1], sub)->actions[1]
                            || t->action[j] == sfCqSequence(set, req[1], sub)->actions[2])) {
                        t->current = j;
                        break;
                    }
                }
                if (sfCqReady(rt, set, req)) {
                    sfCqStop(rt, set, req, sub);
                    sfCqStart(rt, set, req, sub);
                    if (table == 0) {
                        call = 1;
                        post = 1;
                    } else if (t->current == -1) {
                        call = 1;
                        post = 1;
                    } else if (t->state[t->current] != 1) {
                        call = 1;
                        post = 1;
                    }
                    if (call && set->onDone != 0) {
                        set->onDone(rt->id, action);
                    }
                    if (post && set->doneMsg != 0) {
                        sfCqPost(set->doneMsg, 2, rt->id, rt->id, 0, 0, 0, 0);
                    }
                    again = 1;
                    ((SfCqList *)list)->items[i] = 0;
                }
                if (t->numDeferred != 0) {
                    for (j = 0; j < t->numDeferred; j++) {
                        e = &t->deferred[j];
                        seq = sfCqSequence(e->set, e->mode, e->sub);
                        if (seq->onStart != 0) {
                            seq->onStart(e->id, e->set->unk04);
                        }
                        if (seq->startMsg != 0) {
                            sfCqPost(seq->startMsg, 5, rt->id, rt->id, 0, 0, 0, 0);
                        }
                    }
                    t->numDeferred = 0;
                }
            }
        }
    } while (again);
    ((SfCqList *)list)->count = 0;
}
#endif


/* SF1 unit: game_shape_ports part 5 of 14 */
/* 0x80029CC4: same instruction shape as Syphon Filter 2 (SCUS-94451) iCASCopyRequestList at 0x80043AC0. Retail name unknown. */
void SfCASFinish_80029CC4(uint8_t *req)
{
    extern struct { uint8_t count; int *list; } SfCASNotifyData;
    extern uint8_t SfByte_80119440[];
    int i;
    SfCASNotifyData.count = req[0];
    for (i = 0; i < req[0]; i++) {
        if (!SfByte_80119440[(*(int **)(req + 4))[i]]) {
            SfByte_80119440[(*(int **)(req + 4))[i]] = 1;
            SfCASNotifyData.list[i] = (*(int **)(req + 4))[i];
        } else {
            SfCASNotifyData.list[i] = 0;
        }
        (*(int **)(req + 4))[i] = 0;
    }
    req[0] = 0;
}


/* SF1 unit: main_a_retail part 130 of 278 */
/* CASProcess: retail 0x80029D88, 184 bytes; prototype 0x8002B1FC (SIPHON.MAP). */
void CASProcess(void)
{
    extern uint32_t SfCASPendingList;
    extern int32_t gPlayerOffsetWords[];
    extern void SfCASApply_800297A8(void *object, void *matrix);
    extern void SfCASFinish_80029CC4(void *matrix);
    extern void SfCASNotify_80029924(void *object, void *data);
    extern uint8_t SfCASNotifyData[16];
    /* retail takes the list address with lui/addiu while the head load is gp-relative */
#ifdef SF_PS1_MATCHING
    extern uint32_t SfCASListHead[] __asm__("mCASGobjList");
#else
    uint32_t *const SfCASListHead = &SfCASPendingList;
#endif
    uint32_t *node = (uint32_t *)(uintptr_t)SfCASPendingList;
    while (node != 0) {
        uint8_t *object = (uint8_t *)(uintptr_t)node[0];
        void *matrix = *(void **)(*(uint8_t **)(object + 16) + 12);
        uint32_t *next = (uint32_t *)(uintptr_t)node[2];
        EGSListRemove(SfCASListHead, (uint32_t)(uintptr_t)node);
        node = next;
        if (*(int16_t *)(object + 2) == gPlayerOffsetWords[0] || (*(uint32_t *)(*(uint8_t **)(object + 28) + 32) & 0x200)) {
            SfCASApply_800297A8(object, matrix);
            SfCASFinish_80029CC4(matrix);
            SfCASNotify_80029924(object, SfCASNotifyData);
        }
    }
}


