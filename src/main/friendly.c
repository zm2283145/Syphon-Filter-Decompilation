/* SF1 unit: demo_map_matches part 243 of 270 */
#ifdef SF_PS1_MATCHING
/* US retail 0x8008B164: queries the found edge and optionally copies its vectors. */
uint8_t sub_8008B164(void *object, int32_t edge, uint8_t take)
{
    typedef struct {
        int32_t components[4];
    } SfEdgeVector;
    typedef struct {
        SfEdgeVector position, unused_10, normal, direction;
    } SfFoundEdge;
    typedef struct {
        uint8_t pad00[104];
        SfFoundEdge *found;
    } SfEdgeSlot;
    typedef struct {
        uint8_t pad00[124];
        SfEdgeVector position, normal, direction;
    } SfEdgeOutput;
    typedef struct {
        uint8_t pad00[404];
        uint32_t edges;
        SfEdgeOutput *output;
    } SfEdgeMovement;
    extern SfEdgeSlot SfFriendlyEdges_8010D038[];
    extern void FriendlyGobjPrepareEdgeGroup(void *object, int32_t edge);
#define SF_EDGE_MOVEMENT (*(SfEdgeMovement **)((uint8_t *)object + 12))
    SfFoundEdge *found = 0;
    int32_t mode = 0;
    SfEdgeSlot *slots = SfFriendlyEdges_8010D038;
    SfEdgeMovement *movement;
    SfEdgeOutput *output;

    if (edge == 15) {
        mode = 1;
        edge = 6;
    } else if (edge == 14) {
        mode = 2;
        edge = 6;
    } else if (edge == 6) {
        mode = 3;
    }
    FriendlyGobjPrepareEdgeGroup(object, edge);
    /* The retail caller contract requires a live object and movement state here. */
    movement = SF_EDGE_MOVEMENT;
    if (!(movement->edges & (1U << edge)))
        goto no_edge;
    if (!object)
        goto no_edge;
    if (movement) {
        if (!movement->output)
            goto no_edge;
        output = movement->output;

        switch (edge) {
        case 3:
            found = slots[0].found;
            break;
        case 4:
            found = slots[1].found;
            break;
        case 5:
            found = slots[2].found;
            break;
        case 6:
            if ((mode == 1 && (SF_EDGE_MOVEMENT->edges & 0x8000)) ||
                (mode == 2 && (SF_EDGE_MOVEMENT->edges & 0x4000)) || mode == 3)
                found = slots[3].found;
            break;
        case 7:
            found = slots[4].found;
            break;
        }
        if (!found)
            goto no_edge;
        if (!take)
            return 1;
        output->position = found->position;
        output->normal = found->normal;
        output->direction = found->direction;
        return 1;
    }
no_edge:
    return 0;
#undef SF_EDGE_MOVEMENT
}
#endif


/* SF1 unit: egs_misc_b part 13 of 28 */
void FriendlyGobjCollectGameObjectBoxFaces(void *object)
{
    sub_80088244(object);
}

void FriendlyGobjNegateFaceListYs(void *object)
{
    SF_SPAD_STACK_ENTER();
    sub_80087FE4((int32_t)(uintptr_t)object, 0);
    SF_SPAD_STACK_LEAVE_WAIT();
}

void FriendlyGobjUnNegateFaceListYs(void *object)
{
    SF_SPAD_STACK_ENTER();
    sub_80087FE4((int32_t)(uintptr_t)object, 1);
    SF_SPAD_STACK_LEAVE_WAIT();
}

void sub_8008B410(void *object)
{
    SF_SPAD_STACK_ENTER();
    FriendlyGobjCollectEdges(object);
    SF_SPAD_STACK_LEAVE_WAIT();
}


/* SF1 unit: egs_misc_b part 23 of 28 */
void sub_8008B44C(void *gobj)
{
    FriendlyGobjQueryHotBoxes(gobj);
    SF_SPAD_CALL1(FriendlyGobjSnapToFloor, gobj);
    SF_SPAD_CALL1(nullsub_10, gobj);
    SF_SPAD_CALL0_WAIT(sub_80087E64);
}


/* SF1 unit: egs_misc_b part 27 of 28 */
/* FriendlyPreparePlayerAndCameraFaceListsBeforeUse / FriendlyRevertPlayerAndCameraFaceListsAfterUse (SIPHON.MAP):
 * negate (prepare) or restore (revert) the Y of the player's face lists and of the camera animation's model
 * (gCameraAnim, when its model word is set) around friendly collision use; prepare optionally also collects the
 * player's box faces (FriendlyGobjCollectGameObjectBoxFaces, SIPHON.MAP name by layout). */
void FriendlyPreparePlayerAndCameraFaceListsBeforeUse(uint8_t collect)
{
    if (gObjPlayer != 0) {
        FriendlyGobjNegateFaceListYs(gObjPlayer);
        if (collect)
            FriendlyGobjCollectGameObjectBoxFaces(gObjPlayer);
    }
    sfFriendlyCameraFaceLists(&gCameraAnim, FriendlyGobjNegateFaceListYs);
}

void FriendlyRevertPlayerAndCameraFaceListsAfterUse(void)
{
    if (gObjPlayer != 0)
        FriendlyGobjUnNegateFaceListYs(gObjPlayer);
    sfFriendlyCameraFaceLists(&gCameraAnim, FriendlyGobjUnNegateFaceListYs);
}


/* SF1 unit: claude_main_r1 part 29 of 29 */
/* 0x8008B5BC: UseMsgGetItemText (retail inventory name). Returns the use message of an item; for items 18 and 19 formats it with the plural suffix by the gWeaponInfo[19]/[20] count byte into the shared buffer SfData_80121718. Match-main round 3 (kept in this unit, where gWeaponInfo has no host array bound), reconstructed from the US retail executable. */
char *UseMsgGetItemText(int16_t item)
{
    typedef struct SfAmInfo {
        uint8_t pad00[10];
        uint8_t count;
        uint8_t pad0b[21];
    } SfAmInfo;
#ifdef SF_PS1_MATCHING
    extern SfAmInfo sfAmInfo[] __asm__("gWeaponInfo");
    extern int sprintf(char *buffer, const char *format, ...);
#define SF_AM_INFO sfAmInfo
#define SF_AM_COUNT(k) SF_AM_INFO[k].count
#define SF_AM_SPRINTF(o, f, a, b) sprintf(o, f, a, b)
#else
    extern uint8_t gWeaponInfo[];
    extern int sf_host_sprintf6(char *out, const char *format, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
#define SF_AM_INFO ((SfAmInfo *)(void *)gWeaponInfo)
#define SF_AM_COUNT(k) SF_AM_INFO[k].count
#define SF_AM_SPRINTF(o, f, a, b) sf_host_sprintf6(o, f, (uint32_t)(uintptr_t)(a), (uint32_t)(uintptr_t)(b), 0, 0)
#endif
    extern char *gUseMsgs[];
    extern const char *SfWord_80116164;
    extern char SfData_80121718[];
    char *msg = gUseMsgs[item];

    if (item == 18) {
        SF_AM_SPRINTF(SfData_80121718, SfWord_80116164, msg, SF_AM_COUNT(19) != 1 ? SfPluralSuffix : SfEmptyString);
        msg = SfData_80121718;
    } else if (item == 19) {
        SF_AM_SPRINTF(SfData_80121718, SfWord_80116164, msg, SF_AM_COUNT(20) != 1 ? SfPluralSuffix : SfEmptyString);
        msg = SfData_80121718;
    }
    return msg;
#undef SF_AM_INFO
#undef SF_AM_COUNT
#undef SF_AM_SPRINTF
}

/* SF1 unit: demo_map_matches part 76 of 270 */
/* 0x8008B668: sub_8008B668 (authored name; counterpart unnamed in both MAPs). Formats the first weapon-name table entry into the shared buffer SfData_80121718 and returns the empty string, the ' shell' or ' bullet' suffix pointer, or the formatted buffer for item 20, by the two flag bytes. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
char *sub_8008B668(int16_t id, uint8_t named, uint8_t shell)
{
    extern int sprintf(char *buffer, const char *format, ...);
    extern const char *SfWord_80116164;
    extern char SfData_80121718[];
    extern char SfData_8011637C[];
    extern char *SfWord_8010DE68[];
    extern char *SfWord_8011617C;
    extern char *SfWord_80116188;
    extern char SfEmptyString[];
    char *s;

    sprintf(SfData_80121718, SfWord_80116164, SfData_8011637C, SfWord_8010DE68[0]);
    if (named) {
        if (shell) {
            if (id != 20)
                s = SfWord_8011617C;
            else
                s = SfData_80121718;
        } else {
            s = SfWord_80116188;
        }
    } else {
        s = SfEmptyString;
    }
    return s;
}
#endif


