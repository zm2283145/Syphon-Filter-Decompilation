/* SF1 unit: main_a_retail part 139 of 278 */
/* ObjectTextureAnimationsHack: retail 0x80029E40, 8 bytes; prototype 0x8002B2B4 (SIPHON.MAP). */
void ObjectTextureAnimationsHack(void)
{
}


/* SF1 unit: claude_main_r3 part 11 of 35 */
/* 0x80029E70: ObjectResetCallbacksAndSounds (retail inventory name). Clears the six object callbacks, sets SfByte_80116B70, clears SfWord_80116640 and initialises the three object sound blocks (0x8010B694, D_8010B6D4, D_8010B714). Match-main round 3, reconstructed from the US retail executable. */
void ObjectResetCallbacksAndSounds(void)
{
    extern uint8_t SfByte_80116B70;
    extern int32_t SfWord_80116640;
#ifdef SF_PS1_MATCHING
    extern uint32_t sfObSnd0[] __asm__("SfByte_8010B694");
    extern uint32_t sfObSnd1[] __asm__("D_8010B6D4");
    extern uint32_t sfObSnd2[] __asm__("D_8010B714");
#else
    static uint32_t sfObSnd0[16];
    static uint32_t sfObSnd1[16];
    static uint32_t sfObSnd2[16];
#endif

    ObjectSetMovieDoneCallback(0);
    ObjectSetQuipObjectCallback(0);
    ObjectSetSpecialObjectCallback(0);
    ObjectSetSpecialAmbientCallback(0);
    SfObjectSetCallback8002D56C(0);
    SfObjectSetCallback8002D57C(0);
    SfByte_80116B70 = 1;
    SfWord_80116640 = 0;
    ObjectSoundBlockInit(sfObSnd0);
    ObjectSoundBlockInit(sfObSnd1);
    ObjectSoundBlockInit(sfObSnd2);
}


/* SF1 unit: main_a_retail part 265 of 278 */
/* SfObjectStartSong: authored name, retail 0x80029EF4. Stores the voice ID returned by SysPlaySong. */
int32_t SfObjectStartSong(int32_t channel, int32_t song, uint8_t *gobj)
{
    extern int32_t SysPlaySong(int32_t channel, int32_t song, void *gobj, int32_t flags);
    int32_t voice = SysPlaySong(channel, song, gobj, 0) & 0x7f;
    gobj[1] = (uint8_t)((gobj[1] & 0x80) | voice);
    return voice;
}

/* SfObjectStopSong: retail 0x80029F34, 64 bytes; AUTHORED name. */
uint32_t SfObjectStopSong(uint32_t kind, uint8_t *gobj)
{
    extern uint32_t sf_lower_stop_song_request(uint32_t kind, uint32_t channel);
    uint32_t remaining;
    sf_lower_stop_song_request(kind, gobj[1] & 0x7f);
    remaining = gobj[1] & 0x80;
    gobj[1] = (uint8_t)remaining;
    return remaining;
}


/* SF1 unit: claude_main_r1 part 18 of 29 */
/* 0x80029F74: ObjectAmbientSndAdd (retail inventory name). Stores two parameters in a 12-slot timer record, appends the object id when a slot is free and queues ObjectAmbientSndTick for the next tick. Match-main round 2, reconstructed from the US retail executable. */
void ObjectAmbientSndAdd(uint8_t *timer, int32_t a, int32_t b, uint8_t *obj)
{
    extern void ObjectAmbientSndTick(void);
    extern void SysExeTickQueueTimer(void *callback, int32_t ticks, int32_t data);
    int32_t n = *(int32_t *)(timer + 4);

    *(int32_t *)(timer + 56) = a;
    *(int32_t *)(timer + 60) = b;
    if (n != 12) {
        *(int32_t *)(timer + 8 + n * 4) = *(int16_t *)(obj + 2);
        (*(int32_t *)(timer + 4))++;
        SysExeTickQueueTimer((void *)(uintptr_t)ObjectAmbientSndTick, 1, (int32_t)(uintptr_t)timer);
    }
}


/* SF1 unit: demo_map_matches part 81 of 270 */
/* 0x80029FD4: ObjectAmbientSndRemove (authored name; counterpart unnamed in both MAPs). Removes an object's entry from a tick-timer record (the counterpart of ObjectAmbientSndAdd): finds the entry, shifts the rest down, decrements the count and stops the object's song through SfObjectStopSong when its song bits are set. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void ObjectAmbientSndRemove(uint8_t *timer, int32_t a, int32_t b, uint8_t *obj)
{
    extern uint32_t SfObjectStopSong(uint32_t kind, uint8_t *gobj);
    int32_t n;
    int32_t i;
    int32_t j;

    if (--*(int32_t *)(timer + 4) < 0)
        *(int32_t *)(timer + 4) = 0;
    n = *(int32_t *)(timer + 4);
    for (i = 0; i < n; i++) {
        if (*(int32_t *)(timer + 8 + i * 4) == *(int16_t *)(obj + 2))
            break;
    }
    for (j = i + 1; i < n; i++, j++)
        *(int32_t *)(timer + 8 + i * 4) = *(int32_t *)(timer + 8 + j * 4);
    *(int32_t *)(timer + 8 + n * 4) = -1;
    if (obj[1] & 0x7F)
        SfObjectStopSong(a, obj);
}
#endif


/* SF1 unit: demo_map_matches part 224 of 270 */
/* Retail 0x8002A0A4, 432 bytes. Ambient-sound timer callback; original MAP
 * name unknown, so its existing address name is retained. Copies the player's
 * position, visits the saved object ids and starts eligible object sounds at
 * distances below 960, stopping active ones only above 960. Equality leaves
 * state unchanged. Runtime lookup uses the full id; position lookup narrows it
 * to signed 16 bits. A nonzero count requeues the callback after five ticks,
 * including negative counts which skip the loop. Local record/member names
 * are authored views; no independent Data credit. Reconstructed from US retail
 * with the existing project's native draft as orientation. Native unchanged. */
#ifdef SF_PS1_MATCHING
void ObjectAmbientSndTick(void *record)
{
    typedef struct SfAmbObject { uint8_t flags,flags01; uint8_t opaque02[10]; SfTransformVector4 *position; } SfAmbObject;
    typedef struct SfAmbInfo { uint8_t opaque00[24]; int32_t x,y,z; uint8_t opaque24[16]; SfAmbObject *runtime; uint8_t opaque38[20]; } SfAmbInfo;
    typedef struct SfAmbQueue { int32_t word00,count; int32_t ids[12]; int32_t channel,song; } SfAmbQueue;
    extern SfAmbObject *sfAmbPlayer __asm__("gObjPlayer");
    extern SfAmbInfo *sfAmbInfo __asm__("gameObjectsInfo");
    extern void sfAmbDistance(SfTransformVector4 *,SfTransformVector4 *,int32_t *) __asm__("EGSGeometry_GetFuzzyXZDistancePoint2Point");
    extern void sfAmbStart(int32_t,int32_t,SfAmbObject *) __asm__("SfObjectStartSong");
    extern void sfAmbStop(int32_t,SfAmbObject *) __asm__("SfObjectStopSong");
    extern void sfAmbQueue(void (*)(void *),int32_t,void *) __asm__("SysExeTickQueueTimer");
    SfAmbQueue *timer=record;
    SfTransformVector4 pos,player;
    int32_t distance,count,i;
    SfAmbObject *object;
    int32_t id;
    if(timer->count) {
        player=*sfAmbPlayer->position;
        count=timer->count;
        for(i=0;i<count;i++) {
            id=timer->ids[i];
            object=sfAmbInfo[id].runtime;
            pos.x=sfAmbInfo[(int16_t)id].x;
            pos.y=sfAmbInfo[(int16_t)id].y;
            pos.z=sfAmbInfo[(int16_t)id].z;
            sfAmbDistance(&player,&pos,&distance);
            if((object->flags&64) && distance<960 && !(object->flags01&127)) sfAmbStart(timer->channel,timer->song,object);
            if(distance>960 && (object->flags01&127)) sfAmbStop(timer->channel,object);
        }
        sfAmbQueue(ObjectAmbientSndTick,5,timer);
    }
}
#endif


/* SF1 unit: demo_map_matches part 225 of 270 */
/* Retail 0x8002A254, 76 bytes. iObjectDoMovieEx (prototype SIPHON.MAP at
 * 0x8002B328). Forces the interface off, performs the retail display callback,
 * pops state and starts the prepared movie, then sets the retail latch. The
 * extra callback/latch relative to the prototype are preserved. The movie-info
 * binding is an observed access prefix with no independent Data credit.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. Native unchanged. */
#ifdef SF_PS1_MATCHING
void iObjectDoMovieEx(void)
{
    extern void sfMovieInterfaceOff(void) __asm__("InterfaceForceOff");
    extern void EGSDisplayFadeClear(void);
    extern void sfMoviePop(void) __asm__("SysStatePop");
    extern void sfMoviePlay(void *) __asm__("SysPlayMovie");
    extern uint8_t gObjectMovieInfo[148];
    extern uint8_t SfByte_80116925;
    sfMovieInterfaceOff();
    EGSDisplayFadeClear();
    sfMoviePop();
    sfMoviePlay(gObjectMovieInfo);
    SfByte_80116925=1;
}
#endif

/* Retail 0x8002A2A0, 340 bytes. ObjectDoMovieEx (prototype SIPHON.MAP at
 * 0x8002B368). Formats the movie path and sets dimensions/message fields, exits
 * sniper mode through the observed camera view at offset 3356, clears stream
 * bit 0, verifies the mode is cleared and stalls for the movie callback.
 * The retained retail assertion points to the literal s/object.c (line 384),
 * giving direct source-path evidence. Its source/format/stall strings are
 * verified bound prefixes; complete allocations/ownership remain unknown.
 * Movie/camera types and member names are authored access views. No new Data
 * credit. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream
 * 8950f27, used with the author's permission) as orientation. Native unchanged. */
#ifdef SF_PS1_MATCHING
void ObjectDoMovieEx(char *name,int32_t doneMsgId,int32_t doneMsgTo,int32_t doneMsgFrom)
{
    typedef struct SfObjMovie { char name[128]; uint16_t width,height,word84,halfSize; uint8_t trueColor,doneMsgId; uint8_t opaque8A[2]; int32_t doneMsgFrom,doneMsgTo; } SfObjMovie;
    typedef struct SfMovieCamera { uint8_t opaque00[3356]; int32_t mode; } SfMovieCamera;
    extern SfObjMovie sfMovieState __asm__("gObjectMovieInfo");
    extern SfMovieCamera sfMovieSniper __asm__("gSniperCam");
    extern const char SfMovieNameFormat[8],SfMovieStallName[6],SfObjectSourceFile[11];
    extern uint32_t gSniperMode;
    extern uint8_t mSniperCameraIsActive,SfByte_80116925;
    extern uint16_t SfStreamFlags;
    extern int32_t sprintf(char *,const char *,...);
    extern void sfMovieMode(int32_t) __asm__("SniperSetMode");
    extern void sfMovieAccess(void *,int32_t,int32_t,int32_t) __asm__("CameraAccessMoveInfo");
    extern void sfMovieActivate(void *,int32_t) __asm__("CameraActivateAndDisplay");
    extern void sfMovieAssert(int32_t,void *,const char *,int32_t) __asm__("EGSDebugAssert");
    extern void sfMovieStall(const char *,int32_t,void (*)(void)) __asm__("SysStall");
    extern void iObjectDoMovieEx(void);
    SfMovieCamera *camera;
    int32_t *view;
    sprintf(sfMovieState.name,SfMovieNameFormat,name);
    sfMovieState.halfSize=40;
    sfMovieState.width=320;
    sfMovieState.height=SF_VIEW_HEIGHT;
    sfMovieState.word84=0;
    sfMovieState.doneMsgId=doneMsgId;
    sfMovieState.doneMsgFrom=doneMsgFrom;
    sfMovieState.doneMsgTo=doneMsgTo;
    sfMovieState.trueColor=1;
    SfByte_80116925=0;
    if(gSniperMode) {
        sfMovieMode(0);
        view=&sfMovieSniper.mode;
        camera=(SfMovieCamera *)((uint8_t *)view-3356);
        *view=827;
        sfMovieAccess(camera,1,8,0);
        mSniperCameraIsActive=0;
        sfMovieActivate(camera,0);
        SfStreamFlags&=~1;
        if(gSniperMode) sfMovieAssert(1,0,SfObjectSourceFile,384);
    }
    sfMovieStall(SfMovieStallName,14,iObjectDoMovieEx);
}
#endif


/* SF1 unit: main_a_retail part 3 of 278 */
/* ObjectSetMovieDoneCallback: retail 0x8002A3F4, 16 bytes; prototype 0x8002B428 (SIPHON.MAP). */
void * ObjectSetMovieDoneCallback(void * callback)
{
    extern void * gObjectMovieDoneCallback;
    void *previous = gObjectMovieDoneCallback;
    gObjectMovieDoneCallback = callback;
    return previous;
}

/* ObjectSetQuipObjectCallback: retail 0x8002D2C8, 16 bytes; prototype 0x8002C7FC (SIPHON.MAP). */
void * ObjectSetQuipObjectCallback(void * callback)
{
    extern void * SfObjectQuipObjectCallback;
    void *previous = SfObjectQuipObjectCallback;
    SfObjectQuipObjectCallback = callback;
    return previous;
}

/* ObjectSetSpecialObjectCallback: retail 0x8002D2D8, 16 bytes; prototype 0x8002C80C (SIPHON.MAP). */
void * ObjectSetSpecialObjectCallback(void * callback)
{
    extern void * SfObjectSpecialObjectCallback;
    void *previous = SfObjectSpecialObjectCallback;
    SfObjectSpecialObjectCallback = callback;
    return previous;
}

/* ObjectSetSpecialAmbientCallback: retail 0x8002D2E8, 16 bytes; prototype 0x8002C81C (SIPHON.MAP). */
void * ObjectSetSpecialAmbientCallback(void * callback)
{
    extern void * SfObjectSpecialAmbientCallback;
    void *previous = SfObjectSpecialAmbientCallback;
    SfObjectSpecialAmbientCallback = callback;
    return previous;
}


/* SF1 unit: main_a_retail part 100 of 278 */
/* ObjectRemoveAndIgnoreBulletHoles: retail 0x8002A404, 52 bytes; prototype 0x8002B438 (SIPHON.MAP). */
void ObjectRemoveAndIgnoreBulletHoles(uint8_t * object)
{
    extern void EGSDisplayRemoveDamage(void *object);
    if (object[32] & 0x80) {
        object[32] &= 0x7f;
        EGSDisplayRemoveDamage(object);
    }
}

/* ObjectReplaceSector: retail 0x8002A438, 240 bytes; prototype 0x8002B46C (SIPHON.MAP). */
void ObjectReplaceSector(uint8_t * object)
{
    extern uint8_t * gLevData;
    extern int16_t gGabeSector;
    extern uint8_t * objActivationList;
    typedef struct ActivationList { int32_t count; uint8_t **objects; } ActivationList;
    extern int32_t TerrainGetOriginalId(int32_t sector);
    extern void TerrainReplaceSector(int32_t sector, int32_t id);
    uint8_t *sectors = gLevData + 108;
    int32_t j = 0;
    int32_t sector;
    do {
        sector = *(gGabeSector * 15 + sectors + j + 36);
        if (sector != 254) {
            ActivationList *list;
            int32_t i;
            if (sector == 255)
                sector = gGabeSector;
            list = &((ActivationList *)objActivationList)[sector];
            for (i = 0; i < list->count; i++) {
                if (object == *(uint8_t **)(list->objects[i] + 52)) {
                    TerrainReplaceSector(sector, TerrainGetOriginalId(sector) + 1);
                    return;
                }
            }
        }
        j++;
    } while (sector != gGabeSector);
}


/* SF1 unit: main_a_retail part 133 of 278 */
/* ObjectInvisibleMatchToRefID: retail 0x8002A528, 268 bytes; prototype 0x8002B55C (SIPHON.MAP). */
int32_t ObjectInvisibleMatchToRefID(int16_t refID, int16_t type)
{
    int32_t i;
#ifdef SF_PS1_MATCHING
    /* GNU statement expression: the original inlined a helper here (no SIPHON.MAP name). */
#define SF_LEVEL_OBJECT_GOBJ_INACTIVE(index) ({ int16_t _i = (index); int16_t _r = 0; \
    uint8_t *_g = *(uint8_t **)((uint8_t *)&gameObjectsInfo[_i] + 52); \
    if (_g == 0 || *(int32_t *)(_g + 8) == 0) _r = 1; _r; })
#else
#define SF_LEVEL_OBJECT_GOBJ_INACTIVE(index) \
    (*(uint8_t **)((uint8_t *)&gameObjectsInfo[(int16_t)(index)] + 52) == 0 || \
     *(int32_t *)(*(uint8_t **)((uint8_t *)&gameObjectsInfo[(int16_t)(index)] + 52) + 8) == 0)
#endif
    /* slot 666 is compared against its own index instead of its model class */
    for (i = 0; i < gLevelGameObjCount; i++) {
        if (SF_LEVEL_OBJECT_GOBJ_INACTIVE(i)
            && ((i != 666) ? (type == gameObjectsModelInfo[gameObjectsInfo[i].definition_00].class_00) : (type == i))
            && *(int32_t *)((uint8_t *)&gameObjectsInfo[i] + 48) == refID)
            return i;
    }
#undef SF_LEVEL_OBJECT_GOBJ_INACTIVE
    return refID;
}


/* SF1 unit: main_a_retail part 261 of 278 */
/* ObjectMatchToRefID: retail 0x8002A634, 336 bytes; prototype 0x8002B668 (SIPHON.MAP). */
uint8_t *ObjectMatchToRefID(int16_t refID, int16_t type)
{
    int32_t i;
#ifdef SF_PS1_MATCHING
    /* GNU statement expression: the original inlined a helper here (no SIPHON.MAP name). */
#define SF_LEVEL_OBJECT_GOBJ_INACTIVE(index) ({ int16_t _i = (index); int16_t _r = 0; \
    uint8_t *_g = *(uint8_t **)((uint8_t *)&gameObjectsInfo[_i] + 52); \
    if (_g == 0 || *(int32_t *)(_g + 8) == 0) _r = 1; _r; })
#else
#define SF_LEVEL_OBJECT_GOBJ_INACTIVE(index) \
    (*(uint8_t **)((uint8_t *)&gameObjectsInfo[(int16_t)(index)] + 52) == 0 || \
     *(int32_t *)(*(uint8_t **)((uint8_t *)&gameObjectsInfo[(int16_t)(index)] + 52) + 8) == 0)
#endif
    for (i = 0; i < gLevelGameObjCount; i++) {
        if (!SF_LEVEL_OBJECT_GOBJ_INACTIVE(i)
            && ((i != 666) ? (type == gameObjectsModelInfo[gameObjectsInfo[i].definition_00].class_00) : (type == i))
            && *(int32_t *)((uint8_t *)&gameObjectsInfo[i] + 48) == refID) {
            uint8_t *gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[i] + 52);
            if (gobj != 0 && gobj[34] != 4)
                return gobj;
        }
    }
#undef SF_LEVEL_OBJECT_GOBJ_INACTIVE
    return *(uint8_t **)((uint8_t *)&gameObjectsInfo[refID] + 52);
}


/* SF1 unit: main_a_retail part 93 of 278 */
/* ObjectMatchToRefIDByCatID: retail 0x8002A784, 268 bytes; prototype 0x8002B7A4 (SIPHON.MAP). */
uint8_t * ObjectMatchToRefIDByCatID(int16_t ref, int16_t category)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern int32_t gLevelGameObjCount;
    int32_t i;
#ifdef SF_PS1_MATCHING
    /* GNU statement expression: the original inlined a helper here (no SIPHON.MAP name). */
#define SF_LEVEL_OBJECT_GOBJ_INACTIVE(index) ({ int16_t _i = (index); int16_t _r = 0; \
    uint8_t *_g = *(uint8_t **)((uint8_t *)&gameObjectsInfo[_i] + 52); \
    if (_g == 0 || *(int32_t *)(_g + 8) == 0) _r = 1; _r; })
#else
#define SF_LEVEL_OBJECT_GOBJ_INACTIVE(index) \
    (*(uint8_t **)((uint8_t *)&gameObjectsInfo[(int16_t)(index)] + 52) == 0 || \
     *(int32_t *)(*(uint8_t **)((uint8_t *)&gameObjectsInfo[(int16_t)(index)] + 52) + 8) == 0)
#endif
    for (i = 0; i < gLevelGameObjCount; i++) {
        if (!SF_LEVEL_OBJECT_GOBJ_INACTIVE(i)) {
            uint8_t *gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[i] + 52);
            if (gobj != 0 && category == gobj[34] && *(int32_t *)((uint8_t *)&gameObjectsInfo[i] + 48) == ref)
                return gobj;
        }
    }
#undef SF_LEVEL_OBJECT_GOBJ_INACTIVE
    return *(uint8_t **)((uint8_t *)&gameObjectsInfo[ref] + 52);
}


/* SF1 unit: main_a_retail part 215 of 278 */
/* ObjectBigExplosionFX: retail 0x8002A9A8, 268 bytes; prototype 0x8002BC38 (SIPHON.MAP). */
void ObjectBigExplosionFX(int16_t id, int32_t *position, int32_t radius, int32_t shake, int32_t flash)
{
    extern int32_t gExploShakeVector[4];
    extern int32_t gExploDir[4];
    extern void ParticleExplosion(int32_t particle_group, int32_t *position, int32_t *direction, int32_t radius, int32_t count);
    extern void EGSDisplaySetFlashTime(int32_t frames);
#define SF_EXPLO_MATRIX (*(uint8_t **)(*(uint8_t **)(*(uint8_t **)((uint8_t *)record + 52) + 8) + 12))
    if (position != 0) {
        uint8_t *record = (uint8_t *)((uintptr_t)(id * 76) + (uintptr_t)gameObjectsInfo);
        position[0] = *(int32_t *)(SF_EXPLO_MATRIX + 20);
        position[1] = *(int32_t *)(SF_EXPLO_MATRIX + 24);
        position[2] = *(int32_t *)(SF_EXPLO_MATRIX + 28);
        position[1] = -position[1];
        ParticleExplosion(-1, position, gExploDir, radius, 1);
    }
#undef SF_EXPLO_MATRIX
    GameCameraShakeStart(0, shake, 1, gExploShakeVector, 0, position);
    EGSDisplaySetFlashTime(flash);
}

/* ObjectRefMultiSYSPOSTMSG0: retail 0x8002A890, 280 bytes; prototype 0x8002BB20 (SIPHON.MAP). */
void ObjectRefMultiSYSPOSTMSG0(int16_t id, uint8_t type, uint8_t message)
{
    extern void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
    int16_t ref = id;
    uint8_t more = 1;
    do {
        ref = (int16_t)*(int32_t *)((uint8_t *)&gameObjectsInfo[ref] + 48);
        if (ref != -1) {
            uint8_t *gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[ref] + 52);
            if (gobj != 0 && gobj[34] == 4)
                more = 0;
            SysPostMessage(type, message, id, ref, 0, 0, 0, 0);
        } else {
            more = 0;
        }
    } while (more);
}


/* SF1 unit: main_a_retail part 223 of 278 */
/* ObjectUpdateAmbientSndObjectSetting: retail 0x8002D3F8, 372 bytes; prototype 0x8002C92C (SIPHON.MAP). */
void ObjectUpdateAmbientSndObjectSetting(int32_t index, int32_t type)
{
    typedef struct {
        uint32_t definition_00;
        uint8_t pad04[32];
        uint16_t flags_24;
        uint8_t pad26[2];
        int32_t setting_28;
        uint8_t pad2c[32];
    } SfAmbientObjectView;
#define SF_AMBIENT_OBJECTS ((SfAmbientObjectView *)gameObjectsInfo)
#ifdef SF_PS1_MATCHING
    /* GNU statement expression: the original inlined a helper here (no SIPHON.MAP name). */
#define SF_LEVEL_OBJECT_INFO(index) ({ int16_t _i = (index); &SF_AMBIENT_OBJECTS[_i]; })
#else
#define SF_LEVEL_OBJECT_INFO(index) (&SF_AMBIENT_OBJECTS[(int16_t)(index)])
#endif
    int32_t i;
    int32_t setting = SF_AMBIENT_OBJECTS[index].setting_28;
    int32_t other = 104;

    if (type == 104)
        other = 105;
    for (i = 0; i < gLevelGameObjCount; i++) {
        if ((i != 666) ? (type == gameObjectsModelInfo[SF_AMBIENT_OBJECTS[i].definition_00].class_00) : (type == i)) {
            SfAmbientObjectView *obj = SF_LEVEL_OBJECT_INFO(i);
            if (setting == SF_AMBIENT_OBJECTS[i].setting_28)
                obj->flags_24 = (uint16_t)(obj->flags_24 | 0x20);
        } else if ((i != 666) ? (other == gameObjectsModelInfo[SF_AMBIENT_OBJECTS[i].definition_00].class_00) : (other == i)) {
            SfAmbientObjectView *obj = SF_LEVEL_OBJECT_INFO(i);
            if (setting == SF_AMBIENT_OBJECTS[i].setting_28)
                obj->flags_24 = (uint16_t)(obj->flags_24 & ~0x20);
        }
    }
#undef SF_LEVEL_OBJECT_INFO
#undef SF_AMBIENT_OBJECTS
}

/* SfObjectRestoreAnimRateCB: retail 0x8002AAB4, 56 bytes; AUTHORED name. */
void SfObjectRestoreAnimRateCB(int32_t data)
{
    uint8_t *gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[data >> 16] + 52);
    *(int16_t *)(*(uint8_t **)(gobj + 24) + 8) = (int16_t)data;
}

/* SfNullObjDispatch: retail 0x8002AB2C, 8 bytes; AUTHORED name. */
void SfNullObjDispatch(void)
{
}


/* SF1 unit: claude_main_r6_forced part 3 of 4 */
/* 0x8002AAEC: ObjectFreezeAnim (no prototype MAP name). Freezes an object's animation: saves its rate (low half) and id (high half) as the argument of SfObjectRestoreAnimRateCB, queued with EGSDisplayQueueInterrupt after delay ticks, and sets the rate to 0x7FFF. Retail leaves the runtime pointer in a3, which the 3-argument callee ignores. FORCED (register_hint): see the comment in the body. */
#ifdef SF_PS1_MATCHING
void ObjectFreezeAnim(uint8_t *objPtr, int32_t delay)
{
    typedef struct SfArRuntime {
        uint8_t pad00[8];
        uint16_t rate;
    } SfArRuntime;
    typedef struct SfArObj {
        uint8_t pad00[2];
        int16_t id;
        uint8_t pad04[20];
        SfArRuntime *runtime;
    } SfArObj;
    extern void SfObjectRestoreAnimRateCB(int32_t data);
#define obj ((SfArObj *)objPtr)
    /* FORCED: id is pinned to $3 so that the halfword id and the rate take $3/$6 as in retail; 15 natural forms
       (operand orders, separate locals, a 4-argument binding) reach 12-15/16 words with the two registers swapped. */
    SfArRuntime *runtime = obj->runtime;
    register int32_t id __asm__("$3") = obj->id;
    uint32_t arg = runtime->rate | (id << 16);

    runtime->rate = 0x7FFF;
    EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)SfObjectRestoreAnimRateCB, delay, arg);
#undef obj
}
#endif


/* SF1 unit: claude_main_r7_forced part 1 of 10 */
/* Claude match-main round 7 (2026-12-13): FORCED MAIN matches (owner decision 2026-12-13: compiler-steering constructs
   allowed as a last resort, declared with forced_match on the row and a FORCED: comment in the body).
   Kept apart from the clean C units so they can be counted and cleaned up separately. */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x8002AB34: EFFECTSObjDispatch (prototype MAP name; UnfilteredSyphon object.c). Message dispatcher of effect objects: activation (6) sets the active flag 0x40 and shows the fire of types 54/83 through sub_8004FD20 (ParticleFireShow) at the negated frame position, or for type 117 starts the scrim scroll at its rate byte on the first activation (counter SfWord_80116640); deactivation (5) hides the fire or stops the scrim when the counter drops to zero; message 2 calls overlay code 0x8014F344. FORCED (dummy_argument, duplicate_alias): see the comment in the body. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void EFFECTSObjDispatch(uint8_t *message)
{
    typedef struct SfEfVec {
        int32_t x;
        int32_t y;
        int32_t z;
    } SfEfVec;
    typedef struct SfEfFrame {
        uint8_t pad00[20];
        SfEfVec pos;
    } SfEfFrame;
    typedef struct SfEfAnim {
        uint8_t pad00[12];
        SfEfFrame *frame;
    } SfEfAnim;
    typedef struct SfEfObj {
        uint8_t flags;
        uint8_t flags1;
        int16_t id;
        uint8_t pad04[4];
        SfEfAnim *anim;
    } SfEfObj;
    typedef struct SfEfInfo {
        int32_t type;
        uint8_t pad04[48];
        SfEfObj *runtime;
        uint8_t pad38[20];
    } SfEfInfo;
    typedef struct SfEfModel {
        int16_t kind;
        uint8_t pad02[18];
    } SfEfModel;
    typedef struct SfEfMsg {
        uint16_t id;
        uint16_t priority;
        int16_t from;
        int16_t pad06;
        int32_t to;
    } SfEfMsg;
    extern SfEfInfo *sfEfInfos __asm__("gameObjectsInfo");
    extern SfEfModel *sfEfModels __asm__("gameObjectsModelInfo");
    /* FORCED: ParticleFireHide takes only the id, but it is called here through a three-argument alias that also
       passes the type and the object (dummy arguments). Retail keeps type in a1 and obj in a2 at the call as if
       they were arguments; with the one-argument call gcc allocates them elsewhere. Best natural result 110/136. */
    extern void sfEfFireHide(int16_t id, int32_t type, SfEfObj *obj) __asm__("ParticleFireHide");
#define SF_EF_INFOS sfEfInfos
#define SF_EF_MODELS sfEfModels
    extern int32_t SfWord_80116640;
    extern void sub_8004FD20(int16_t id, SfEfVec *pos, int32_t size, int32_t kind);
    extern void GameCameraSetScrimScrollRate(int32_t rate);
    extern void SfOvlEntry_8014F344(SfEfObj *obj);
    SfEfMsg *msg = (SfEfMsg *)(void *)message;
    SfEfObj *obj = SF_EF_INFOS[msg->to].runtime;
    int32_t type = obj->id == 666 ? 666 : SF_EF_MODELS[SF_EF_INFOS[obj->id].type].kind;
    SfEfVec pos;

    switch (msg->id) {
    case 6:
        obj->flags |= 0x40;
        if (type != 117) {
            pos.x = obj->anim->frame->pos.x;
            pos.y = obj->anim->frame->pos.y;
            pos.z = obj->anim->frame->pos.z;
            pos.y = -pos.y;
            if (type == 54) {
                sub_8004FD20(obj->id, &pos, 3072, 1);
            } else if (type == 83) {
                sub_8004FD20(obj->id, &pos, 4096, 2);
            }
        } else {
            if (SfWord_80116640 == 0) {
                GameCameraSetScrimScrollRate(obj->flags1);
            }
            SfWord_80116640++;
        }
        break;
    case 5:
        obj->flags &= ~0x40;
        if (type != 117) {
            sfEfFireHide(obj->id, type, obj);
        } else if (--SfWord_80116640 <= 0) {
            GameCameraSetScrimScrollRate(0);
            SfWord_80116640 = 0;
        }
        break;
    case 2:
        SfOvlEntry_8014F344(obj);
        break;
    }
}
#endif


/* SF1 unit: demo_map_matches part 205 of 270 */
/* 0x8002AD54: EFFECTS2ObjDispatch (authored name kept because the routine is referenced from the object dispatch data table; its prototype and demo SIPHON.MAP counterpart at the aligned position is EFFECTS2ObjDispatch). Effects object message dispatcher (switch on the message id through a 41-entry jump table): spark shower with a random colour from the spark table, start and stop of the object song, get and set of the object value and the overlay call for message 2. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void EFFECTS2ObjDispatch(void *arg)
{
    typedef struct SfE2Frame { uint8_t pad00[20]; int32_t x, y, z; } SfE2Frame;
    typedef struct SfE2Anim { uint8_t pad00[12]; SfE2Frame *frame; } SfE2Anim;
    typedef struct SfE2Obj { uint8_t flags0; uint8_t flags1; int16_t id; int32_t value; SfE2Anim *anim; } SfE2Obj;
    typedef struct SfE2Info { int32_t type; uint8_t pad04[48]; SfE2Obj *runtime; uint8_t pad38[20]; } SfE2Info;
    typedef struct SfE2Model { int16_t kind; uint8_t pad02[18]; } SfE2Model;
    typedef struct SfE2Msg { uint16_t id; uint8_t pad02[6]; int32_t to; int32_t *data; } SfE2Msg;
    extern SfE2Info *sfE2Infos __asm__("gameObjectsInfo");
    extern SfE2Model *sfE2Models __asm__("gameObjectsModelInfo");
    extern uint32_t gExeTick;
    extern int32_t SfData_8010B754[2];
    extern void ParticleSparkShower(SfTransformVector4 *pos, int32_t count, int32_t color);
    extern void sfE2Ovl(SfE2Obj *gobj) __asm__("SfOvlEntry_8014F400");
    SfE2Msg *msg = (SfE2Msg *)arg;
    SfE2Obj *gobj = sfE2Infos[msg->to].runtime;
    int32_t type = gobj->id == 666 ? 666 : sfE2Models[sfE2Infos[gobj->id].type].kind;
    SfTransformVector4 pos;

    switch (msg->id) {
    case 10:
        if (gobj->flags0 & 0x40) {
            pos.x = gobj->anim->frame->x;
            pos.y = gobj->anim->frame->y;
            pos.z = gobj->anim->frame->z;
            pos.y = -pos.y;
            if (rand() & 1) {
                ParticleSparkShower(&pos, 16, SfData_8010B754[(gExeTick ^ 1) & 1]);
            }
            SysPostMessage(10, 4, gobj->id, gobj->id, 0, 0, 0, 0);
        }
        break;
    case 6:
        gobj->flags0 |= 0x40;
        SfObjectStartSong(1, type == 47 ? 38 : 24, (uint8_t *)gobj);
        SysPostMessage(10, 4, gobj->id, gobj->id, 0, 0, 0, 0);
        break;
    case 5:
        gobj->flags0 &= ~0x40;
        SfObjectStopSong(1, (uint8_t *)gobj);
        break;
    case 41:
        *msg->data = gobj->value;
        break;
    case 42:
        gobj->value = *msg->data;
        break;
    case 2:
        sfE2Ovl(gobj);
        break;
    }
}
#endif


/* SF1 unit: game_shape_ports part 6 of 14 */
/* 0x8002AF78: same instruction shape as Syphon Filter 2 (SCUS-94451) ObjectSmallFireSndStart at 0x80047460. Retail name unknown. */
void ObjectSmallFireSndStart(int object)
{
    extern unsigned char SfByte_8011692C;
    extern char SfByte_8010B694[];
    extern void ObjectAmbientSndAdd(char *, int, int, int);
    if (!SfByte_8011692C)
        ObjectAmbientSndAdd(SfByte_8010B694, 2, 29, object);
}

/* 0x8002AFB4: same instruction shape as Syphon Filter 2 (SCUS-94451) ObjectSmallFireSndStart at 0x80047460. Retail name unknown. */
void ObjectSmallFireSndStop(int object)
{
    extern unsigned char SfByte_8011692C;
    extern char SfByte_8010B694[];
    extern void ObjectAmbientSndRemove(char *, int, int, int);
    if (!SfByte_8011692C)
        ObjectAmbientSndRemove(SfByte_8010B694, 2, 29, object);
}


/* SF1 unit: demo_map_matches part 247 of 270 */
/* US retail 0x8002AFF0: dispatches events for fire-effect objects. */
#ifdef SF_PS1_MATCHING
void ObjectFireDispatch(void *event)
{
    typedef struct {
        uint8_t flags;
        uint8_t pad01;
        int16_t id;
        uint8_t pad04[4];
        uint8_t *runtime;
        uint8_t pad0c[12];
        uint8_t *health;
        uint8_t pad1c[7];
        uint8_t effect_flags;
    } SfEffectObject;
    typedef struct {
        int32_t model;
        uint8_t pad04[48];
        SfEffectObject *object;
        uint8_t pad38[20];
    } SfEffectLevelObject;
    typedef struct {
        int16_t class_id;
        uint8_t pad02[18];
    } SfEffectModel;
    extern SfEffectLevelObject *sfEffectObjects __asm__("gameObjectsInfo");
    extern SfEffectModel *sfEffectModels __asm__("gameObjectsModelInfo");
    extern SfEffectObject *sfEffectPlayer __asm__("gObjPlayer");
    extern uint8_t gPlayerOnFireFlag;
    extern uint32_t sfEffectPlayerOffset __asm__("gPlayerOffset");
    extern void *ParticleFireShow(int16_t, void *, int32_t, int32_t);
    extern void ParticleFireHide(int16_t);
    extern void ObjectSmallFireSndStart(void *);
    extern void ObjectSmallFireSndStop(void *);
    extern void SfInitFireObject_8014F5CC(void *, int32_t);
    extern void SysPostMessage(int32_t, int32_t, int32_t, int32_t,
                               int32_t, int32_t, int32_t, int32_t);
    SfEffectObject *obj = sfEffectObjects[*(int32_t *)((uint8_t *)event + 8)].object;
    int32_t class_id = obj->id == 666 ? 666 :
        sfEffectModels[sfEffectObjects[obj->id].model].class_id;
    SfTransformVector4 pos;
    int32_t size, type;

    switch (*(uint16_t *)event) {
    case 6:
        CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)obj, 1, 0, 0, 1);
        pos.x = *(int32_t *)(*(uint8_t **)(obj->runtime + 12) + 20);
        pos.y = *(int32_t *)(*(uint8_t **)(obj->runtime + 12) + 24);
        pos.z = *(int32_t *)(*(uint8_t **)(obj->runtime + 12) + 28);
        pos.y = -pos.y;
        obj->flags = (obj->flags & 0x7f) | 0x40;
        type = 0;
        switch (class_id) {
        case 48: size = 2457; break;
        case 37: size = 2048; break;
        case 90: size = 300; type = 3; break;
        case 39: size = 1228; break;
        default: return;
        }
        ParticleFireShow(obj->id, &pos, size, type);
        ObjectSmallFireSndStart(obj);
        break;
    case 5:
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)obj);
        obj->flags &= ~0x40;
        if (class_id == 48 || class_id == 37 || class_id == 39 || class_id == 90) {
            ParticleFireHide(obj->id);
            ObjectSmallFireSndStop(obj);
        }
        break;
    case 26:
        if (*(int16_t *)(sfEffectPlayer->health + 8) > 0 && !gPlayerOnFireFlag)
            SysPostMessage(13, 4, 666, sfEffectPlayerOffset, 0, 0, 0, 0);
        break;
    case 42:
        if (*(int16_t *)(obj->health + 8) > 0)
            break;
        /* Fall through when the object is already out of health. */
    case 20:
        obj->effect_flags |= 2;
        *(int16_t *)(obj->health + 8) = -1;
        break;
    case 2:
        SfInitFireObject_8014F5CC(obj, class_id);
        break;
    default:
        break;
    }
}
#endif


/* SF1 unit: main_a_retail part 103 of 278 */
/* GENObjDispatch: retail 0x8002B2C0, 204 bytes; prototype 0x8002E03C (SIPHON.MAP). */
void GENObjDispatch(uint8_t * message)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern int32_t CobjRemoveBulletCollisionBoxGobj(void *gobj);
    extern void GENObjInit(void *gobj);
    uint8_t *gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[*(int32_t *)(message + 8)] + 52);
    switch (*(uint16_t *)message) {
    case 6:
        CobjAddBulletCollisionBoxGobj(gobj, 1, 0, 0);
        CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)gobj, 1, 0, 1, 0);
        break;
    case 5:
        CobjRemoveBulletCollisionBoxGobj(gobj);
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)gobj);
        break;
    case 2:
        GENObjInit(gobj);
        break;
    }
}


/* SF1 unit: demo_map_matches part 62 of 270 */
/* 0x8002B38C: GLASSObjDispatch (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Message dispatcher for glass objects: initialises and resets the pane, handles damage, shatter and gas-cloud messages through a 41-entry jump table and notifies the overlay handler bound at 0x8014F818. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void GLASSObjDispatch(void *message)
{
    typedef struct SfGlassHealth { uint8_t pad00[8]; int16_t health; } SfGlassHealth;
    typedef struct SfGlassFrame { uint8_t pad00[20]; int32_t x; int32_t y; int32_t z; } SfGlassFrame;
    typedef struct SfGlassAnim { uint8_t pad00[10]; uint8_t flags; uint8_t pad0B; SfGlassFrame *frame; } SfGlassAnim;
    typedef struct SfGlassCas { uint32_t flags; uint8_t pad04[4]; uint8_t active; } SfGlassCas;
    typedef struct SfGlassObj {
        uint8_t flags0;
        uint8_t flags1;
        int16_t id;
        uint8_t pad04[4];
        SfGlassAnim *anim;
        uint8_t pad0C[4];
        SfGlassCas *cas;
        uint8_t pad14[4];
        SfGlassHealth *healthInfo;
        uint8_t pad1C[7];
        uint8_t flags23;
    } SfGlassObj;
    typedef struct SfGlassInfo { int32_t model; uint8_t pad04[48]; SfGlassObj *runtime; uint8_t pad38[20]; } SfGlassInfo;
    typedef struct SfGlassModel { int16_t type; uint8_t pad02[18]; } SfGlassModel;
    typedef struct SfGlassMsg { uint16_t id; uint16_t priority; int32_t from; int32_t to; } SfGlassMsg;
    typedef struct SfGlassVec { int32_t x; int32_t y; int32_t z; } SfGlassVec;
    extern SfGlassInfo *sfGlassInfos __asm__("gameObjectsInfo");
    extern SfGlassModel *sfGlassModels __asm__("gameObjectsModelInfo");
    extern SfGlassObj *sfGlassPlayer __asm__("gObjPlayer");
    extern int32_t gPlayerOffset;
    extern int16_t sfGlassLevel __asm__("gSysInfo");
    extern int32_t CobjAddBulletCollisionBoxGobj(void *gobj, uint8_t kind, int32_t box, uint8_t enabled);
    extern int32_t CobjRemoveBulletCollisionBoxGobj(void *gobj);
    extern void DamageGOBJ(int16_t from, int16_t by, int16_t to, int16_t amount, int16_t type);
    extern void DamageGasCloudStart(int32_t from, void *pos, uint8_t arg);
    extern void SfOvlEntry_8014F818(SfGlassObj *obj, int32_t type);
#define msg ((SfGlassMsg *)message)
    SfGlassObj *obj = sfGlassInfos[msg->to].runtime;
    int32_t type;
    SfGlassVec pos;
    SfGlassVec player;

    if (obj->id != 666) {
        type = sfGlassModels[sfGlassInfos[obj->id].model].type;
    } else {
        type = 666;
    }

    switch (msg->id) {
    case 6:
        if (type == 0x56) {
            break;
        }
        if (!(obj->anim->flags & 8)) {
            CobjAddWindowGobj(obj, 1, 0, 0);
        } else {
            CobjAddBulletCollisionBoxGobj(obj, 1, 0, 0);
        }
        if (!(obj->flags0 & 1)) {
            CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)obj, 1, 0, type != 0x56 || sfGlassLevel != 6, 1);
        }
        break;
    case 5:
        if (type == 0x56) {
            break;
        }
        if (!(obj->anim->flags & 8)) {
            CobjRemoveWindowGobj(obj);
        } else {
            CobjRemoveBulletCollisionBoxGobj(obj);
        }
        if (!(obj->flags0 & 1)) {
            CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)obj);
        }
        break;
    case 26:
        if (obj->healthInfo->health > 0) {
            if (type == 0x20) {
                SysPostMessage(26, 4, obj->id, gPlayerOffset, 0, 0, 0, 0);
            } else if (type != 0x55) {
                pos.x = obj->anim->frame->x;
                pos.y = obj->anim->frame->y;
                pos.z = obj->anim->frame->z;
                pos.y = -pos.y;
                player.x = sfGlassPlayer->anim->frame->x;
                player.y = sfGlassPlayer->anim->frame->y;
                player.z = sfGlassPlayer->anim->frame->z;
                player.y = -player.y;
                if (type == 0x2D
                    || ((type == 0x37 || pos.y < player.y + 105)
                        && ((sfGlassPlayer->cas->flags & 8) || sfGlassPlayer->cas->active == 8 || (sfGlassPlayer->cas->flags & 0x400)))) {
                    DamageGOBJ(-1, msg->from, obj->id, obj->healthInfo->health, 15);
                }
            }
        }
        break;
    case 42:
        if (obj->healthInfo->health > 0) {
            break;
        }
        obj->flags1 |= 0x80;
    case 13:
        if (obj->healthInfo->health <= 0 && !(obj->flags0 & 0x80)) {
            obj->flags0 |= 0x80;
            if (!(obj->anim->flags & 8)) {
                obj->flags23 |= 2;
            } else {
                EGSAnimShowDetailDef((SfAnimDetail *)obj->anim);
            }
            if (type == 0x70 && msg->id == 13) {
                pos.x = obj->anim->frame->x;
                pos.y = obj->anim->frame->y;
                pos.z = obj->anim->frame->z;
                pos.y = -pos.y;
                DamageGasCloudStart(msg->from, &pos, 0);
            }
        }
        break;
    case 2:
        SfOvlEntry_8014F818(obj, type);
        break;
    }
#undef msg
}
#endif


/* SF1 unit: demo_map_matches part 32 of 270 */
/* 0x8002B820: LASERObjDispatch (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Laser object message dispatcher: on/off messages toggle the collision box and timer, the trigger message damages the player, kill messages hide or flag the model, and the init message calls the INIT overlay entry (SfOvlEntry_8014FCA0). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void LASERObjDispatch(void *message)
{
    typedef struct SfLaserHealth { uint8_t pad00[8]; int16_t health; } SfLaserHealth;
    typedef struct SfLaserObj {
        uint8_t flags0;
        uint8_t pad01[7];
        uint8_t *anim;
        uint8_t pad0C[12];
        SfLaserHealth *healthInfo;
        uint8_t pad1C[7];
        uint8_t flags23;
    } SfLaserObj;
    typedef struct SfLaserInfo { uint8_t pad00[52]; SfLaserObj *runtime; uint8_t pad38[20]; } SfLaserInfo;
    typedef struct SfLaserMsg { uint16_t id; uint16_t priority; int16_t from; int16_t pad06; int32_t to; } SfLaserMsg;
    extern SfLaserInfo *sfLaserInfos __asm__("gameObjectsInfo");
    extern SfLaserObj *sfLaserPlayer __asm__("gObjPlayer");
    extern uint8_t D_8010B6D4[];
    extern void ObjectAmbientSndAdd(uint8_t *timer, int32_t a, int32_t b, SfLaserObj *obj);
    extern void ObjectAmbientSndRemove(uint8_t *timer, int32_t a, int32_t b, uint8_t *obj);
    extern void ObjectPlayShockSnd(SfLaserObj *obj);
    extern void DamageKillGobjWithKind(SfLaserObj *player, SfLaserObj *obj, int32_t kind);
    extern void SfOvlEntry_8014FCA0(SfLaserObj *obj);
    SfLaserObj *obj = sfLaserInfos[((SfLaserMsg *)message)->to].runtime;

    switch (((SfLaserMsg *)message)->id) {
    case 6:
        if (obj->healthInfo->health > 0) {
            CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)obj, 1, 0, 0, 1);
            obj->flags0 = (obj->flags0 & 0x7F) | 0x40;
            ObjectAmbientSndAdd(D_8010B6D4, 0, 31, obj);
        }
        break;
    case 5:
        ObjectAmbientSndRemove(D_8010B6D4, 0, 31, (uint8_t *)obj);
        if (obj->healthInfo->health > 0) {
            CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)obj);
            obj->flags0 &= ~0x40;
        }
        break;
    case 26:
        if (obj->healthInfo->health > 0 && sfLaserPlayer->healthInfo->health > 0) {
            ObjectPlayShockSnd(sfLaserPlayer);
            DamageKillGobjWithKind(sfLaserPlayer, obj, 89);
        }
        break;
    case 42:
        if (obj->healthInfo->health > 0) {
            break;
        }
    case 20:
    case 21:
        if (!(obj->anim[10] & 8)) {
            obj->flags23 |= 2;
        } else {
            EGSAnimShowDetailDef((SfAnimDetail *)obj->anim);
        }
        obj->healthInfo->health = -1;
        break;
    case 2:
        SfOvlEntry_8014FCA0(obj);
        break;
    }
}
#endif


/* SF1 unit: counterpart_matches part 30 of 128 */
/* 0x8002BA08: ObjectSetLightState (prototype MAP name). Toggles a light object's
   lit flag and animation state, then switches (or, for animated light types,
   kills) its light in the player's sector and each linked sector. Built
   without --dont-force-G0. */
void ObjectSetLightState(uint8_t *gobj, int32_t on)
{
#ifdef SF_PS1_MATCHING
    extern struct SfObjectLightObjectsWord sfObjectLightObjects __asm__("gameObjectsInfo");
#define SF_OBJ_LIGHT_OBJECTS (*(uint8_t **)&sfObjectLightObjects)
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern SfLevelModelRecord20 *gameObjectsModelInfo;
#define SF_OBJ_LIGHT_OBJECTS ((uint8_t *)gameObjectsInfo)
#endif
#define SF_OBJ_LIGHT_SECTOR(s) ((s) < gTerrSectorCount && (s) >= 0 ? gTerrSector + (s) * 60 : 0)
    extern int16_t gGabeSector;
    extern uint8_t *gLevData;
    extern int32_t gTerrSectorCount;
    extern uint8_t *gTerrSector;
    extern void EGSDisplaySectorLight(uint32_t sector, int32_t light, uint8_t on);
    extern void EGSDisplayKillAnimatedLight(uint32_t sector, int32_t light);
    int32_t ref;
    uint8_t *links;
    uint8_t *p;
    uint8_t *ts;
    uint8_t *model;
    int32_t i;
    int32_t s;
    int16_t type;
    int16_t id;

    ref = *(int32_t *)(SF_OBJ_LIGHT_OBJECTS + *(int16_t *)(gobj + 2) * 76 + 48);
    links = gLevData + (gGabeSector * 15 + 144);
    if (on && (gobj[0] & 2)) {
        return;
    }
    if (!on && !(gobj[0] & 2)) {
        return;
    }
    if (on) {
        gobj[0] |= 2;
        *(uint32_t *)(*(uint8_t **)(gobj + 8) + 24) = 0;
        (*(uint8_t **)(gobj + 8))[9] = 23;
        if ((*(uint8_t **)(gobj + 8))[10] & 8) {
            EGSAnimHideDetailDef(*(SfAnimDetail **)(gobj + 8));
        }
    } else {
        gobj[0] &= ~2;
        (*(uint8_t **)(gobj + 8))[9] = 64;
        if ((*(uint8_t **)(gobj + 8))[10] & 8) {
            EGSAnimShowDetailDef(*(SfAnimDetail **)(gobj + 8));
        }
    }
    for (i = -1, p = links - 1;; p++, i++) {
        if (i == -1) {
            s = gGabeSector;
            ts = SF_OBJ_LIGHT_SECTOR(s);
        } else {
            s = *p;
            ts = SF_OBJ_LIGHT_SECTOR(s);
        }
        if (ts == 0) {
            break;
        }
        model = *(uint8_t **)ts;
        if (EGSDisplayFindSectorWithLight((SfLightAnim *)model, ref) == 0) {
            id = *(int16_t *)(gobj + 2);
            if (id != 666) {
                type = *(uint16_t *)((uint8_t *)gameObjectsModelInfo
                    + *(int32_t *)(SF_OBJ_LIGHT_OBJECTS + id * 76) * 20);
            } else {
                type = 666;
            }
            if (type != 20 && type != 40 && type != 109 && type != 52) {
                EGSDisplaySectorLight(*(uint32_t *)(*(uint8_t **)(model + 16) + 32), ref, on);
            } else {
                EGSDisplayKillAnimatedLight(*(uint32_t *)(*(uint8_t **)(model + 16) + 32), ref);
            }
        }
    }
#undef SF_OBJ_LIGHT_OBJECTS
#undef SF_OBJ_LIGHT_SECTOR
}


/* SF1 unit: main_a_retail part 82 of 278 */
/* ObjectSetLights: retail 0x8002BCBC, 260 bytes; prototype 0x8002BEFC (SIPHON.MAP). */
void ObjectSetLights(int32_t state)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern int32_t gLevelGameObjCount;
    extern SfLevelModelRecord20 * gameObjectsModelInfo;
    extern void ObjectSetLightState(void *object, int32_t state);
    int32_t i;
    for (i = 0; i < gLevelGameObjCount; i++) {
        SfLevelObjectRecord76 *record = (SfLevelObjectRecord76 *)((uintptr_t)(i * 76) + (uintptr_t)gameObjectsInfo);
        uint8_t *object = *(uint8_t **)((uint8_t *)record + 52);
        uint16_t model;
        if (i == 666)
            model = 666;
        else
            model = gameObjectsModelInfo[record->definition_00].class_00;
        if (object != 0 && *(int16_t *)(*(uint8_t **)(object + 24) + 8) > 0 && object[34] == 4
                && (int16_t)model != 20 && (int16_t)model != 40 && (int16_t)model != 109 && (int16_t)model != 52)
            ObjectSetLightState(object, state);
    }
}


/* SF1 unit: claude_main_r4 part 6 of 19 */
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


/* SF1 unit: claude_main_r4 part 10 of 19 */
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


/* SF1 unit: claude_main_r2 part 2 of 8 */
/* 0x8002C264: ObjectLightApplyState (retail inventory name). Switches a light object on (flag bit 3 set: clears the dead bit, light on, active) or off. Match-main round 2, reconstructed from the US retail executable. */
void ObjectLightApplyState(uint8_t *obj)
{
    extern void ObjectSetLightState(uint8_t *gobj, int32_t on);

    if (obj[0] & 8) {
        obj[35] &= ~2;
        ObjectSetLightState(obj, 1);
        obj[0] |= 0x40;
    } else {
        obj[0] &= ~0x40;
        ObjectSetLightState(obj, 0);
        obj[35] |= 2;
    }
}


/* SF1 unit: claude_main_r3 part 16 of 35 */
/* 0x8002C2E8: ObjectLightSetAlive (retail inventory name). Revives (health = max, alive) or kills (health -1) a light object and switches it with ObjectLightApplyState when the other object is active or its state word is set. Match-main round 3, reconstructed from the US retail executable. */
void ObjectLightSetAlive(uint8_t *obj, uint8_t *other, uint8_t on)
{
    typedef struct SfLsHealth {
        uint8_t pad00[6];
        int16_t max;
        int16_t health;
    } SfLsHealth;
    typedef struct SfLsObj {
        uint8_t flags;
        uint8_t pad01[7];
        int32_t *state;
        uint8_t pad0c[12];
        SfLsHealth *health;
    } SfLsObj;
    extern void ObjectLightApplyState(uint8_t *obj);
    SfLsObj *o = (SfLsObj *)obj;
    SfLsObj *p = (SfLsObj *)other;

    if (on) {
        o->flags = (o->flags | 8) & 0x7F;
        o->health->health = o->health->max;
    } else {
        o->flags = (o->flags & ~8) | 0x80;
        o->health->health = -1;
    }
    if ((p->flags & 0x40) || *p->state != 0)
        ObjectLightApplyState(obj);
}


/* SF1 unit: claude_main_r2 part 1 of 8 */
/* Claude match-main round 2 (2026-12-06): MAIN routines reconstructed from US retail SCUS_942.40.
   Kept in its own translation unit so block-scope views do not collide with claude_main_r1.c. */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x8002C3E8: LIGHTObjDispatch (prototype MAP name; UnfilteredSyphon object.c). Message dispatcher of light objects: flickering lamps 107/111 (message 10 countdown toggles ObjectSetLightState and the detail mesh), falling lamp 109 (damages nearby actives while falling, smokes every fourth tick, and on landing glass, fire, radius damage, camera shake and sounds), collision boxes on activate/deactivate (6/5), shooting and save/restore (20, 21, 26, 41, 42) and death (13). Retail differs from the prototype: landing also smokes and passes the landed flag to ParticleExplosion, activation of 107/111 calls ObjectLightApplyState, and the falling lamp plays/stops songs and calls ObjectSmallFireSndStart/ObjectSmallFireSndStop. The landing test is a GNU C nested inline helper in the matching build (retail inlined it); the explosion direction initializer is the existing .rdata object D_80010F24 (gcc emits it in .rdata, apart from the jump table). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void LIGHTObjDispatch(uint8_t *message)
{
    typedef struct SfLtFrame {
        uint8_t pad00[20];
        int32_t x;
        int32_t y;
        int32_t z;
    } SfLtFrame;
    typedef struct SfLtAnim {
        uint8_t pad00[10];
        uint8_t flags;
        uint8_t pad0b;
        SfLtFrame *frame;
    } SfLtAnim;
    typedef struct SfLtMove {
        SfTransformVector4 pos;
        uint8_t pad010[16];
        int32_t velX;
        int32_t velY;
        int32_t velZ;
        uint8_t pad02c[213];
        uint8_t airborne;
        uint8_t pad102[6];
        uint8_t grounded;
        uint8_t pad109[35];
        int32_t floorY;
        uint8_t pad130[100];
        uint32_t collFlags;
    } SfLtMove;
    typedef struct SfLtHealth {
        uint8_t pad00[6];
        int16_t armor;
        int16_t health;
    } SfLtHealth;
    typedef struct SfLtObj {
        uint8_t flags;
        uint8_t count;
        int16_t id;
        int32_t level;
        SfLtAnim *anim;
        SfLtMove *move;
        uint8_t pad10[8];
        SfLtHealth *health;
        uint8_t pad1c[7];
        uint8_t flags23;
    } SfLtObj;
    typedef struct SfLtInfo {
        int32_t type;
        uint8_t pad04[48];
        SfLtObj *runtime;
        uint8_t pad38[20];
    } SfLtInfo;
    typedef struct SfLtModel {
        int16_t kind;
        uint8_t pad02[18];
    } SfLtModel;
    typedef struct SfLtList {
        int32_t count;
        SfLtInfo **infos;
    } SfLtList;
    typedef struct SfLtMsg {
        uint16_t id;
        uint16_t priority;
        int16_t from;
        int16_t pad06;
        int32_t to;
        int32_t *data;
    } SfLtMsg;
#ifdef SF_PS1_MATCHING
    extern SfLtInfo *sfLtInfos __asm__("gameObjectsInfo");
    extern SfLtModel *sfLtModels __asm__("gameObjectsModelInfo");
    extern SfLtList *sfLtActivation __asm__("objActivationList");
    extern const SfTransformVector4 sfLtZeroDir __asm__("D_80010F24");
#define SF_LT_INFOS sfLtInfos
#define SF_LT_MODELS sfLtModels
#define SF_LT_ACTIVATION sfLtActivation
#define SF_LT_ZERO_DIR sfLtZeroDir
#else
    extern uint8_t *objActivationList;
    static const SfTransformVector4 sfLtZeroDir = {0, 0, 0, 0};
#define SF_LT_INFOS ((SfLtInfo *)(void *)gameObjectsInfo)
#define SF_LT_MODELS ((SfLtModel *)(void *)gameObjectsModelInfo)
#define SF_LT_ACTIVATION ((SfLtList *)(void *)objActivationList)
#define SF_LT_ZERO_DIR sfLtZeroDir
#endif
    extern uint32_t gExeTick;
    extern uint32_t SfWord_8010C5F8;
    extern int32_t gExploShakeVector[];
    extern void DamageGOBJ(int32_t attacker, int32_t damage, int32_t id, int32_t kind, int32_t type);
    extern void ParticleGlassPoint(int32_t id, int32_t gobjId, SfTransformVector4 *point);
    extern void ParticleFire(int32_t owner, int32_t *position, int32_t radius, uint32_t color, int32_t a4, int32_t a5, int32_t a6);
    extern int32_t DamageRadius(int32_t id, SfTransformVector4 *pos, int32_t damage, int32_t inner, int32_t outer, int32_t kind, int32_t self);
    extern int32_t SysPlaySong(int32_t channel, int32_t song, void *gobj, int32_t flags);
    extern void ObjectSetLightState(uint8_t *gobj, int32_t on);
    extern void ObjectSmallFireSndStart(uint8_t *obj);
    extern void ObjectSmallFireSndStop(uint8_t *obj);
    extern void ObjectLightApplyState(uint8_t *obj);
    extern void SfOvlEntry_8014FD78(uint8_t *obj, int32_t type);
#ifdef SF_PS1_MATCHING
    /* GNU C nested helper: retail inlines the landing test (velocity within +-0x2000 on each axis). */
    auto inline uint8_t sfLightHasLanded(SfLtMove *move);
    inline uint8_t sfLightHasLanded(SfLtMove *move)
    {
        if ((move->grounded == 0 || !(move->collFlags & 0x100000)) && move->airborne != 0)
            return 0;
        if (move->velX < -8192 || move->velX > 8192)
            return 0;
        if (move->velY < -8192 || move->velY > 8192)
            return 0;
        if (move->velZ < -8192 || move->velZ > 8192)
            return 0;
        return 1;
    }
#else
#define sfLightHasLanded(m) (!(((m)->grounded == 0 || !((m)->collFlags & 0x100000)) && (m)->airborne != 0) \
    && (m)->velX >= -8192 && (m)->velX <= 8192 && (m)->velY >= -8192 && (m)->velY <= 8192 \
    && (m)->velZ >= -8192 && (m)->velZ <= 8192)
#endif
#define SF_LT_MSG ((SfLtMsg *)(void *)message)
    SfLtObj *obj = SF_LT_INFOS[SF_LT_MSG->to].runtime;
    int32_t type = obj->id == 666 ? 666 : SF_LT_MODELS[SF_LT_INFOS[obj->id].type].kind;
    SfTransformVector4 pos;
    SfTransformVector4 other;
    int32_t dist;
    SfLtList *list;
    int32_t i;
    SfLtObj *it;
    uint8_t done;
    uint8_t landed;

    switch (SF_LT_MSG->id) {
    case 10:
        if (type == 107 || type == 111) {
            if ((*(uint32_t *)obj & 0xC8) == 0x48 && obj->health->health > 0) {
                if (--obj->count == 0) {
                    obj->count = obj->level;
                    ObjectSetLightState((uint8_t *)obj, ((obj->flags >> 1) ^ 1) & 1);
                    if (obj->anim->flags & 8) {
                        if (!(obj->flags & 2))
                            EGSAnimShowDetailDef((SfAnimDetail *)(void *)obj->anim);
                        else
                            EGSAnimHideDetailDef((SfAnimDetail *)(void *)obj->anim);
                    }
                }
                SysPostMessage(10, 4, obj->id, obj->id, 0, 0, 0, 0);
            }
        } else if (type == 109) {
            done = 0;
            landed = sfLightHasLanded(obj->move);
            pos = obj->move->pos;
            list = &SF_LT_ACTIVATION[obj->level];
            for (i = 0; i < list->count; i++) {
                it = list->infos[i]->runtime;
                if (it->health->health > 0) {
                    other.x = it->anim->frame->x;
                    other.y = it->anim->frame->y;
                    other.z = it->anim->frame->z;
                    other.y = -other.y;
                    EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)&pos, (uint32_t)(uintptr_t)&other, (uint32_t)(uintptr_t)&dist);
                    if (dist < 96)
                        DamageGOBJ(-1, SF_LT_MSG->from, it->id, it->health->health, 17);
                }
            }
            if ((gExeTick & 3) == (uint32_t)(obj->id & 3) || landed) {
                SfTransformVector4 at;
                SfTransformVector4 dir = SF_LT_ZERO_DIR;

                at.x = obj->anim->frame->x;
                at.y = obj->anim->frame->y;
                at.z = obj->anim->frame->z;
                at.y = -at.y;
                ParticleExplosion(-1, &at.x, &dir.x, 2048, landed);
            }
            if (landed) {
                SfTransformVector4 hit;

                if (obj->flags & 2)
                    ObjectSetLightState((uint8_t *)obj, 0);
                obj->flags &= ~8;
                MovementRemoveGobj((uint8_t *)obj);
                hit.x = obj->anim->frame->x;
                hit.y = obj->anim->frame->y;
                hit.z = obj->anim->frame->z;
                hit.y = -hit.y;
                ParticleGlassPoint(-1, obj->id, &hit);
                ParticleFire(-1, &hit.x, 4096, (uint32_t)-1, 0, 10, 30);
                DamageRadius(-1, &hit, (SfWord_8010C5F8 >> 6) & 0x3FF, 320, 320, 17, 1);
                GameCameraShakeStart(0, 5, 1, gExploShakeVector, 0, &hit.x);
                obj->flags23 |= 2;
                SysPlaySong(0, 1, (uint8_t *)obj, 0);
                SysPlaySong(0, 4, (uint8_t *)obj, 0);
                ObjectSmallFireSndStop((uint8_t *)obj);
                done = 1;
            }
            if (!done)
                SysPostMessage(10, 4, obj->id, obj->id, 0, 0, 0, 0);
        }
        break;
    case 6:
        obj->flags |= 0x40;
        if (type != 111) {
            if (type != 52)
                CobjAddWindowGobj(obj, 1, 0, 0);
            else
                CobjAddBulletCollisionBoxGobj(obj, 1, 0, 0);
            if (type == 94)
                CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)(void *)obj, 1, 0, 1, 1);
        }
        if (type == 107 || type == 111) {
            ObjectLightApplyState((uint8_t *)obj);
            if ((*(uint32_t *)obj & 0xC8) == 0x48 && obj->health->health > 0)
                SysPostMessage(10, 4, obj->id, obj->id, 0, 0, 0, 0);
        }
        break;
    case 5:
        obj->flags &= ~0x40;
        if (type != 111) {
            if (type != 52)
                CobjRemoveWindowGobj(obj);
            else
                CobjRemoveBulletCollisionBoxGobj(obj);
            if (type == 94)
                CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)(void *)obj);
        }
        break;
    case 20:
    case 21:
        if (obj->health->health > 0) {
            if (obj->flags & 2)
                ObjectSetLightState((uint8_t *)obj, 0);
            if (type != 111) {
                if (!(obj->flags & 2))
                    DamageGOBJ(-1, SF_LT_MSG->from, obj->id, obj->health->health, 15);
            } else {
                obj->flags &= ~8;
                if (obj->anim->flags & 8)
                    EGSAnimShowDetailDef((SfAnimDetail *)(void *)obj->anim);
            }
        }
        break;
    case 26:
        if (obj->health->health > 0 && type == 94)
            DamageGOBJ(-1, SF_LT_MSG->from, obj->id, obj->health->health, 15);
        break;
    case 41:
        if (obj->health->health > 0 && type == 107)
            *SF_LT_MSG->data = obj->flags & 8;
        break;
    case 42:
        if (obj->health->health > 0) {
            if (type == 107) {
                if (*SF_LT_MSG->data != 0) {
                    obj->flags |= 8;
                } else if (obj->anim->flags & 8) {
                    ObjectSetLightState((uint8_t *)obj, 0);
                    EGSAnimShowDetailDef((SfAnimDetail *)(void *)obj->anim);
                }
            }
            break;
        }
        obj->count |= 0x80;
        /* fall through */
    case 13:
        if (obj->health->health <= 0 && !(obj->flags & 0x80)) {
            if (type != 52) {
                obj->flags |= 0x80;
                if (type != 109 || SF_LT_MSG->id != 13) {
                    if (obj->flags & 2)
                        ObjectSetLightState((uint8_t *)obj, 0);
                }
                if (type == 107)
                    obj->flags &= ~8;
                if (type == 109 && SF_LT_MSG->id != 42) {
                    if (!(obj->flags & 8)) {
                        SfTransformVector4 at;

                        obj->flags |= 8;
                        MovementAddGobj((uint8_t *)obj);
                        PathGetPoint(obj, PathGetNumPoints((int16_t *)(void *)obj) - 1, &at.x);
                        obj->move->floorY = at.y;
                        obj->level = EGSDisplayGetAnimSector((uint32_t)(uintptr_t)obj->anim);
                        SysPlaySong(0, 0, (uint8_t *)obj, 0);
                        SysPlaySong(0, 4, (uint8_t *)obj, 0);
                        ObjectSmallFireSndStart((uint8_t *)obj);
                        SysPostMessage(10, 4, obj->id, obj->id, 0, 0, 0, 0);
                    }
                } else {
                    obj->flags23 |= 2;
                }
            } else if (SF_LT_MSG->id != 42) {
                if (obj->flags & 2)
                    ObjectSetLightState((uint8_t *)obj, 0);
                if (obj->level == 0) {
                    obj->level = 1;
                    if (obj->anim->flags & 8)
                        EGSAnimShowDetailDef((SfAnimDetail *)(void *)obj->anim);
                    if (obj->level == 0)
                        obj->health->health = obj->health->armor;
                    else
                        obj->flags |= 0x80;
                }
            } else {
                if (obj->flags & 2)
                    ObjectSetLightState((uint8_t *)obj, 0);
                obj->flags |= 0x80;
                if (obj->anim->flags & 8)
                    EGSAnimShowDetailDef((SfAnimDetail *)(void *)obj->anim);
            }
        } else {
            obj->flags23 |= 2;
        }
        break;
    case 2:
        SfOvlEntry_8014FD78((uint8_t *)obj, type);
        break;
    }
#undef SF_LT_MSG
#undef SF_LT_INFOS
#undef SF_LT_MODELS
#undef SF_LT_ACTIVATION
#undef SF_LT_ZERO_DIR
#ifndef SF_PS1_MATCHING
#undef sfLightHasLanded
#endif
}


/* SF1 unit: claude_main_r3 part 1 of 35 */
/* Claude match-main round 3 (2026-12-06): MAIN routines reconstructed from US retail SCUS_942.40.
   Kept in its own translation unit so block-scope views do not collide with the earlier rounds. */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x8002CE64: ROTATINGObjDispatch (prototype MAP name; UnfilteredSyphon object.c). Message dispatcher of rotating objects: activation (6) adds the bullet collision box and movement with a constant rotation velocity 0x2AAAAA about z and registers the object in the timer record D_8010B714 through ObjectAmbientSndAdd; deactivation (5) removes them through ObjectAmbientSndRemove; message 2 calls overlay code 0x801502F0. Retail adds the timer-record calls and the active flag 0x40 to the prototype. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void ROTATINGObjDispatch(uint8_t *message)
{
    typedef struct SfRtMove {
        uint8_t pad000[224];
        SfTransformVector4 rotVel;
    } SfRtMove;
    typedef struct SfRtObj {
        uint8_t flags;
        uint8_t pad01[11];
        SfRtMove *move;
    } SfRtObj;
    typedef struct SfRtInfo {
        int32_t type;
        uint8_t pad04[48];
        SfRtObj *runtime;
        uint8_t pad38[20];
    } SfRtInfo;
    typedef struct SfRtMsg {
        uint16_t id;
        uint16_t priority;
        int16_t from;
        int16_t pad06;
        int32_t to;
    } SfRtMsg;
#ifdef SF_PS1_MATCHING
    extern SfRtInfo *sfRtInfos __asm__("gameObjectsInfo");
    extern int32_t sfRtTimer[] __asm__("D_8010B714");
#define SF_RT_INFOS sfRtInfos
#else
    static int32_t sfRtTimer[16];
#define SF_RT_INFOS ((SfRtInfo *)(void *)gameObjectsInfo)
#endif
    extern void ObjectAmbientSndAdd(uint8_t *timer, int32_t a, int32_t b, uint8_t *obj);
    extern void ObjectAmbientSndRemove(uint8_t *timer, int32_t a, int32_t b, uint8_t *obj);
    extern void SfOvlEntry_801502F0(uint8_t *obj);
#define SF_RT_MSG ((SfRtMsg *)(void *)message)
    SfRtObj *obj = SF_RT_INFOS[SF_RT_MSG->to].runtime;
    SfTransformVector4 rotVel;

    switch (SF_RT_MSG->id) {
    case 6:
        CobjAddBulletCollisionBoxGobj(obj, 1, 0, 0);
        obj->flags &= 0x7F;
        MovementAddGobj((uint8_t *)obj);
        rotVel.y = 0;
        rotVel.x = 0;
        rotVel.z = 0x2AAAAA;
        obj->move->rotVel = rotVel;
        ObjectAmbientSndAdd((uint8_t *)sfRtTimer, 0, 15, (uint8_t *)obj);
        obj->flags |= 0x40;
        break;
    case 5:
        CobjRemoveBulletCollisionBoxGobj(obj);
        MovementRemoveGobj((uint8_t *)obj);
        ObjectAmbientSndRemove((uint8_t *)sfRtTimer, 0, 15, (uint8_t *)obj);
        obj->flags &= ~0x40;
        break;
    case 2:
        SfOvlEntry_801502F0((uint8_t *)obj);
        break;
    }
#undef SF_RT_MSG
#undef SF_RT_INFOS
}


/* SF1 unit: counterpart_matches part 45 of 128 */
#ifndef SF_PS1_MATCHING
#undef gObjectives
#undef gLevelInnocentsKilled
#endif

/* 0x8002CFAC: ObjectTeleportPlayer (prototype MAP name). Teleports the player to an object position and facing; for negative
   sectors it keeps the player height, mirrors through a linked door when the
   player is on its other side, and uses the current sector. */
void ObjectTeleportPlayer(int16_t id, int32_t sector)
{
#ifndef SF_PS1_MATCHING
    extern SfLevelObjectRecord76 *gameObjectsInfo;
#endif
    extern uint8_t *gObjPlayer;
    extern int16_t gGabeSector;
    extern uint8_t *ObjectMatchToRefIDByCatID(int16_t ref, int16_t category);
    extern void TerrainZoom(int32_t *position, int32_t sector);
    extern void TerrainZoomAndOrient(int32_t *position, void *orientation, int32_t sector);
    SfTransformVector4 dir;
    SfTransformVector4 door_dir;
    SfTransformVector4 pos;
    SfTransformVector4 door_pos;
    SfTransformVector4 local;
    SfTransformVector4 player;
    SfGteMatrix *frame;
    uint8_t *door;
    uint8_t orient = 1;

    dir.x = ((SfGteMatrix *)(void *)((uint8_t *)gameObjectsInfo + id * (int32_t)sizeof(SfLevelObjectRecord76) + 4))->m[0][2];
    dir.y = ((SfGteMatrix *)(void *)((uint8_t *)gameObjectsInfo + id * (int32_t)sizeof(SfLevelObjectRecord76) + 4))->m[1][2];
    dir.z = ((SfGteMatrix *)(void *)((uint8_t *)gameObjectsInfo + id * (int32_t)sizeof(SfLevelObjectRecord76) + 4))->m[2][2];
    pos.x = ((SfGteMatrix *)(void *)((uint8_t *)gameObjectsInfo + id * (int32_t)sizeof(SfLevelObjectRecord76) + 4))->t[0];
    pos.y = ((SfGteMatrix *)(void *)((uint8_t *)gameObjectsInfo + id * (int32_t)sizeof(SfLevelObjectRecord76) + 4))->t[1];
    pos.z = ((SfGteMatrix *)(void *)((uint8_t *)gameObjectsInfo + id * (int32_t)sizeof(SfLevelObjectRecord76) + 4))->t[2];
    if (sector < 0) {
        player = *(SfTransformVector4 *)*(uint8_t **)(gObjPlayer + 12);
        pos.y = player.y;
        if (sector < -1) {
            orient = 0;
        } else {
            door = ObjectMatchToRefIDByCatID(id, 9);
            if (door != 0 && id != *(int16_t *)(door + 2)) {
                frame = *(SfGteMatrix **)(*(uint8_t **)(door + 8) + 12);
                door_dir.x = frame->m[0][2];
                door_dir.y = frame->m[1][2];
                door_dir.z = frame->m[2][2];
                door_dir.y = -door_dir.y;
                door_pos.x = frame->t[0];
                door_pos.y = frame->t[1];
                door_pos.z = frame->t[2];
                door_pos.y = -door_pos.y;
                if (((player.x - door_pos.x) * door_dir.x + (player.z - door_pos.z) * door_dir.z > 0)
                    != ((pos.x - door_pos.x) * door_dir.x + (pos.z - door_pos.z) * door_dir.z > 0)) {
                    EGSFrameTransformPoint((SfVector3 *)&pos, 0,
                                           (SfAddress)*(uint32_t *)(*(uint8_t **)(door + 8) + 12), (SfVector3 *)&local);
                    local.z = -local.z;
                    EGSFrameTransformPoint((SfVector3 *)&local,
                                           (SfAddress)*(uint32_t *)(*(uint8_t **)(door + 8) + 12), 0, (SfVector3 *)&pos);
                    dir.x = -dir.x;
                    dir.y = -dir.y;
                    dir.z = -dir.z;
                }
            }
        }
        sector = gGabeSector;
    }
    if (orient)
        TerrainZoomAndOrient(&pos.x, &dir, sector);
    else
        TerrainZoom(&pos.x, sector);
}


/* SF1 unit: main_a_retail part 112 of 278 */
/* ObjectDoQuip: retail 0x8002D224, 164 bytes; prototype 0x8002C758 (SIPHON.MAP). */
uint16_t ObjectDoQuip(int32_t id)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern int16_t gSysInfo;
    extern int32_t gPlayerOffset;
    extern void SysSoundQueueXA(int32_t level, int32_t quip);
    extern void SysSoundPlayQueuedXA(int32_t channel, int32_t gobj);
    extern uint16_t StringContactMeiXingMsg(void);
    uint16_t result = 0xffff;
    int32_t quip = *(int32_t *)((uint8_t *)&gameObjectsInfo[id] + 40);
    if (quip > 100) {
        SysSoundQueueXA(gSysInfo, quip - 100);
        SysSoundPlayQueuedXA(-1, gPlayerOffset);
    } else if (quip > 0) {
        SysSoundQueueXA(gSysInfo, quip);
        result = StringContactMeiXingMsg();
    }
    return result;
}


/* SF1 unit: main_a_retail part 135 of 278 */
/* ObjectUpdateAmbientObjectSetting: retail 0x8002D2F8, 256 bytes; prototype 0x8002C82C (SIPHON.MAP). */
void ObjectUpdateAmbientObjectSetting(int32_t index, int32_t type)
{
    typedef struct {
        uint32_t definition_00;
        uint8_t pad04[32];
        uint16_t flags_24;
        uint8_t pad26[2];
        int32_t setting_28;
        uint8_t pad2c[32];
    } SfAmbientObjectView;
#define SF_AMBIENT_OBJECTS ((SfAmbientObjectView *)gameObjectsInfo)
#ifdef SF_PS1_MATCHING
    /* GNU statement expression: the original inlined a helper here (no SIPHON.MAP name). */
#define SF_LEVEL_OBJECT_INFO(index) ({ int16_t _i = (index); &SF_AMBIENT_OBJECTS[_i]; })
#else
#define SF_LEVEL_OBJECT_INFO(index) (&SF_AMBIENT_OBJECTS[(int16_t)(index)])
#endif
    int32_t i;
    int32_t setting = SF_AMBIENT_OBJECTS[index].setting_28;

    for (i = 0; i < gLevelGameObjCount; i++) {
        if ((i != 666) ? (type == gameObjectsModelInfo[SF_AMBIENT_OBJECTS[i].definition_00].class_00) : (type == i)) {
            SfAmbientObjectView *obj = SF_LEVEL_OBJECT_INFO(i);
            if (setting == SF_AMBIENT_OBJECTS[i].setting_28)
                obj->flags_24 = (uint16_t)(obj->flags_24 | 0x20);
            else
                obj->flags_24 = (uint16_t)(obj->flags_24 & ~0x20);
        }
    }
#undef SF_LEVEL_OBJECT_INFO
#undef SF_AMBIENT_OBJECTS
}


/* SF1 unit: main_a_retail part 14 of 278 */
/* SfObjectSetCallback8002D56C: retail 0x8002D56C, 16 bytes; no prototype map counterpart (authored name). */
void * SfObjectSetCallback8002D56C(void * callback)
{
    extern void * SfObjectCallback_80115E60;
    void *previous = SfObjectCallback_80115E60;
    SfObjectCallback_80115E60 = callback;
    return previous;
}

/* SfObjectSetCallback8002D57C: retail 0x8002D57C, 16 bytes; no prototype map counterpart (authored name). */
void * SfObjectSetCallback8002D57C(void * callback)
{
    extern void * SfObjectCallback_80115E64;
    void *previous = SfObjectCallback_80115E64;
    SfObjectCallback_80115E64 = callback;
    return previous;
}


/* SF1 unit: demo_map_matches part 64 of 270 */
/* 0x8002D58C: SPECIALObjDispatch (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Message dispatcher for special level objects (switch on the message id, then on the object's model type): handles quip, door/teleport, song, end-of-level, ambient, scrim, snap-to-wall camera and level-callback triggers for activate (18) and deactivate (19) messages, reports and restores the object flag word (41/42) and forwards movie-done (45). Retail adds the snap-to-wall (119) and callback (127) types and the mission-failed checkpoint path to the prototype routine. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SPECIALObjDispatch(void *msgp)
{
    typedef struct SfSpVec { int32_t x, y, z, w; } SfSpVec;
    typedef struct SfSpMsg { uint16_t id; uint16_t pad2; int32_t w4; int32_t to; void *data; } SfSpMsg;
    typedef struct SfSpHealth { uint8_t pad0[8]; int16_t health; } SfSpHealth;
    typedef struct SfSpState { uint8_t pad0[8]; uint8_t mode; } SfSpState;
    typedef struct SfSpGobj { int16_t h0; int16_t id; uint32_t time; uint8_t pad8[8]; SfSpState *state; uint8_t pad20[4]; SfSpHealth *health; uint8_t pad28[6]; uint8_t kind; } SfSpGobj;
    typedef struct SfSpRec { int32_t model; uint8_t pad4[20]; int32_t t[3]; uint16_t flags; uint8_t pad38[2]; int32_t path; uint8_t pad44[4]; int32_t ref; SfSpGobj *runtime; uint8_t pad56[20]; } SfSpRec;
    typedef struct SfSpModel { int16_t type; uint8_t pad2[18]; } SfSpModel;
    extern SfSpRec *sfSpInfo __asm__("gameObjectsInfo");
    extern SfSpModel *sfSpModels __asm__("gameObjectsModelInfo");
    extern SfSpGobj *sfSpPlayer __asm__("gObjPlayer");
    extern uint32_t gExeTick;
    extern uint8_t gAddingObjectiveViaQuip;
    extern uint8_t SfByte_80116B24;
    extern char *sfSpCheckpointMsg __asm__("SfWord_801162E0");
    extern uint8_t (*SfObjectQuipObjectCallback)(int16_t id);
    extern void (*SfObjectSpecialObjectCallback)(int16_t id);
    extern void (*SfObjectSpecialAmbientCallback)(int16_t id, int32_t type);
    extern int32_t (*SfObjectCallback_80115E60)(int16_t id);
    extern void (*SfObjectCallback_80115E64)(void *data, int32_t on);
    extern void (*sfSpMovieDone)(int16_t id) __asm__("gObjectMovieDoneCallback");
    extern void sfSpQuip(int32_t id) __asm__("ObjectDoQuip");
    extern uint8_t LevelDoEOL(int32_t a) __asm__("sub_80017698");
    extern void sfSpAmbient(int32_t id, int32_t type) __asm__("ObjectUpdateAmbientObjectSetting");
    extern void sfSpScrim(int32_t on) __asm__("GameCameraSetScrimOnFlag");
    extern void sfSpSnap(int32_t enabled, int32_t object, SfSpVec *pos, int32_t extra, int32_t option) __asm__("GameCameraSetModeSnapToWall");
    extern uint8_t sfSpCheckMode(int32_t mode) __asm__("GameCameraCheckMode");
    extern void sfSpGetBehind(void) __asm__("GameCameraRequestGetBehind");
    extern void sfSpTeleport(int16_t id, int32_t sector) __asm__("ObjectTeleportPlayer");
    extern void sfSpPlaySong(int32_t a, int32_t song, void *obj, int32_t d) __asm__("SysPlaySong");
    extern int32_t sfSpStrlen(char *s) __asm__("strlen");
    extern void sfSpCtrMsg(char *s, int32_t len) __asm__("LevelMissionCtrMsg");
    extern void sfSpContinue(void) __asm__("SaveCreateContinue");
    extern void sfSpPost(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h) __asm__("SysPostMessage");
#define SF_SP_TYPE(i) ((i) == 666 ? 666 : sfSpModels[sfSpInfo[i].model].type)
    SfSpMsg *msg = msgp;
    int32_t id = msg->to;
    SfSpRec *info = &sfSpInfo[(int16_t)msg->to];
    int32_t type = SF_SP_TYPE(id);
    int32_t kind;
    uint8_t ok;
    uint8_t v;
    SfSpGobj *obj;
    SfSpVec pos;
    SfSpVec pos2;

    switch (msg->id) {
    case 18:
        switch (type) {
        case 93:
            if (!(info->flags & 0x20) && (SfObjectQuipObjectCallback == NULL || SfObjectQuipObjectCallback((int16_t)id))) {
                gAddingObjectiveViaQuip = 0;
                info->flags |= 0x20;
                sfSpQuip(id);
            }
            break;
        case 95:
        case 34:
            if (!(info->flags & 0x20)) {
                int32_t ref = sfSpInfo[id].ref;

                info->flags |= 0x20;
                if (type == 95 && sfSpInfo[id].path == 99) {
                    if (!SfByte_80116B24 && sfSpPlayer->health->health > 0 && sfSpPlayer->state->mode != 6) {
                        sfSpCtrMsg(sfSpCheckpointMsg, sfSpStrlen(sfSpCheckpointMsg) * 2 + 24);
                        sfSpContinue();
                    }
                    break;
                }
                obj = (type == 34 && ref != -1) ? sfSpInfo[ref].runtime : NULL;
                if (obj != NULL && obj->kind == 13) {
                    ok = obj->time >= gExeTick;
                    if (ok) {
                        info->flags &= ~0x20;
                        sfSpTeleport((int16_t)id, -1);
                    }
                } else if (SfObjectSpecialObjectCallback != NULL) {
                    SfObjectSpecialObjectCallback((int16_t)id);
                }
            }
            break;
        case 104:
            {
            int32_t song = -1;

            if (SfObjectCallback_80115E60 != NULL)
                song = SfObjectCallback_80115E60((int16_t)id);
            if (song >= 0)
                sfSpPlaySong(0, song, info->runtime, 0);
            }
            break;
        case 105:
            break;
        case 14:
            if (!(info->flags & 0x20) && LevelDoEOL(0))
                info->flags |= 0x20;
            break;
        case 115:
            sfSpAmbient(id, 115);
            if (SfObjectSpecialAmbientCallback != NULL)
                SfObjectSpecialAmbientCallback((int16_t)id, 115);
            break;
        case 116:
            {
            int32_t path = sfSpInfo[id].path;
            sfSpAmbient(id, 116);
            if (path != 1)
                sfSpScrim(1);
            else
                sfSpScrim(0);
            }
            break;
        case 119:
            {
                int32_t ref = sfSpInfo[id].ref;

                pos.x = sfSpInfo[(int16_t)id].t[0];
                pos.y = sfSpInfo[(int16_t)id].t[1];
                pos.z = sfSpInfo[(int16_t)id].t[2];
                sfSpSnap(1, 0, &pos, 0, 1);
                if (ref != -1 && SF_SP_TYPE(ref) == 34) {
                    ok = 1;
                    if (sfSpInfo[ref].ref != -1) {
                        obj = sfSpInfo[sfSpInfo[ref].ref].runtime;
                        if (obj->kind == 13)
                            ok = obj->time >= gExeTick;
                    }
                    if (ok)
                        sfSpTeleport((int16_t)ref, -1);
                }
            }
            break;
        case 127:
            if (!(info->flags & 0x40)) {
                info->flags |= 0x40;
                if (SfObjectCallback_80115E64 != NULL)
                    SfObjectCallback_80115E64(msg->data, 1);
            }
            break;
        }
        break;
    case 19:
        if (type == 119) {
            pos2.x = sfSpInfo[(int16_t)id].t[0];
            pos2.y = sfSpInfo[(int16_t)id].t[1];
            pos2.z = sfSpInfo[(int16_t)id].t[2];
            if (sfSpCheckMode(4))
                sfSpGetBehind();
            sfSpSnap(0, 0, &pos2, 0, 1);
        } else if (type == 127) {
            if (info->flags & 0x40) {
                info->flags &= ~0x40;
                if (SfObjectCallback_80115E64 != NULL)
                    SfObjectCallback_80115E64(msg->data, 0);
            }
        }
        break;
    case 45:
        kind = SF_SP_TYPE(id);
        if ((kind == 95 || kind == 34) && sfSpMovieDone != NULL)
            sfSpMovieDone((int16_t)id);
        break;
    case 41:
        *(int32_t *)msg->data = (int16_t)info->flags;
        break;
    case 42:
        type = SF_SP_TYPE(id);
        v = *(uint8_t *)msg->data;
        info->flags = v;
        if (((v & 0x20) && type == 116) || ((v & 0x40) && type == 127))
            sfSpPost(18, 3, id, id, 0, 0, 0, 0);
        break;
    case 2:
        info->flags &= ~0x60;
        if (type == 104)
            sfSpPost(18, 3, id, id, 0, 0, 0, 0);
        break;
    }
#undef SF_SP_TYPE
}
#endif


/* SF1 unit: game_control_callers part 3 of 4 */
uint32_t iElectronicStopShockSnd(uint32_t channel)
{
    return sf_lower_stop_song_request(1u, channel);
}


/* SF1 unit: claude_main_r3 part 6 of 35 */
/* 0x8002DDBC: ObjectPlayShockSnd (inventory boundary unidentified_code_8002DDBC). Plays song 24 on channel 1 for an object and queues iElectronicStopShockSnd ten ticks later with the song handle. Match-main round 3, reconstructed from the US retail executable. */
void ObjectPlayShockSnd(uint8_t *gobj)
{
    extern int32_t SysPlaySong(int32_t channel, int32_t song, void *gobj, int32_t flags);

    SysExeTickQueueTimer((void *)iElectronicStopShockSnd, 10, (int16_t)SysPlaySong(1, 24, gobj, 0));
}


/* SF1 unit: demo_map_matches part 222 of 270 */
/* Retail 0x8002DE00, 184 bytes. ObjectElectronicDestruction (prototype
 * SIPHON.MAP at 0x8002BD68, object.c). Emits smoke at the animation-frame
 * position with inverted y, optionally shows the detail definition, then uses
 * retail's shared sound-stop/timer helper. The position's padding is unwritten.
 * Local views and field names are authored; no independent Data credit.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void ObjectElectronicDestruction(void *object)
{
    typedef struct SfElectronicFrame { uint8_t opaque00[20]; int32_t x, y, z; } SfElectronicFrame;
    typedef struct SfElectronicAnim { uint8_t opaque00[10]; uint8_t flags; uint8_t opaque0B; SfElectronicFrame *frame; } SfElectronicAnim;
    typedef struct SfElectronicObject { uint8_t opaque00[8]; SfElectronicAnim *anim; } SfElectronicObject;
    extern SfTransformVector4 gExploDir;
    extern void sfElectronicSmoke(int32_t, SfTransformVector4 *, SfTransformVector4 *, int32_t, int32_t) __asm__("ParticleSmoke");
    extern void sfElectronicShow(SfElectronicAnim *) __asm__("EGSAnimShowDetailDef");
    extern void ObjectPlayShockSnd(void *);
    SfElectronicObject *gobj=object;
    SfTransformVector4 pos;
    pos.x=gobj->anim->frame->x;
    pos.y=gobj->anim->frame->y;
    pos.z=gobj->anim->frame->z;
    pos.y=-pos.y;
    sfElectronicSmoke(-1,&pos,&gExploDir,1433,1);
    if (gobj->anim->flags&8) sfElectronicShow(gobj->anim);
    ObjectPlayShockSnd(gobj);
}
#endif

/* Retail 0x8002DEB8, 644 bytes. Breakable-object explosion and launch handler,
 * corresponding to unnamed prototype object.c func_8002CAB0. Keeps its authored
 * address name because no original MAP name is known. Applies explosion damage
 * at the y-inverted frame position. Types 61 and 102 enter movement, receive
 * the original random upward/spin impulses, lose their bullet holes, clear the
 * caller's state byte and post message 10/subtype 4 with the object's signed id.
 * Record/vector/member names are authored access views; untouched padding and
 * unknown allocations remain unclaimed, with no independent Data credit.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void ObjectExplodeAndLaunch(void *object,int16_t type,int32_t from,uint8_t *intact)
{
    typedef struct SfExplodeFrame { uint8_t opaque00[20]; int32_t x, y, z; } SfExplodeFrame;
    typedef struct SfExplodeAnim { uint8_t opaque00[12]; SfExplodeFrame *frame; } SfExplodeAnim;
    typedef struct SfExplodeMove { uint8_t opaque00[112]; SfTransformVector4 velocity; uint8_t opaque80[112]; SfTransformVector4 rotationVelocity; } SfExplodeMove;
    typedef struct SfExplodeObject { uint8_t flags,byte01; int16_t id; uint8_t opaque04[4]; SfExplodeAnim *anim; SfExplodeMove *move; } SfExplodeObject;
    extern void sfExplodeDamage(int32_t id, void *position, uint8_t fired) __asm__("DamageExplosion");
    extern void sfExplodeMove(void *) __asm__("MovementAddGobj");
    extern void sfExplodeRemove(void *) __asm__("ObjectRemoveAndIgnoreBulletHoles");
    extern void sfExplodePost(int32_t,int32_t,int32_t,int32_t,int32_t,int32_t,int32_t,int32_t) __asm__("SysPostMessage");
    extern int32_t rand(void);
    SfExplodeObject *gobj=object;
    SfTransformVector4 pos,vel;
    pos.x=gobj->anim->frame->x;
    pos.y=gobj->anim->frame->y;
    pos.z=gobj->anim->frame->z;
    pos.y=-pos.y;
    sfExplodeDamage(from,&pos,0);
    if (type==61 || type==102) {
        gobj->flags|=8;
        sfExplodeMove(gobj);
        vel.z=0;
        vel.x=0;
        vel.y=((rand()%10)*327+3276)<<5;
        gobj->move->velocity.x+=vel.x;
        gobj->move->velocity.y+=vel.y;
        gobj->move->velocity.z+=vel.z;
        vel.x=(((rand()%15)<<12)/360)<<12;
        vel.y=0;
        vel.z=(((rand()%15)<<12)/360)<<12;
        gobj->move->rotationVelocity.x+=vel.x;
        gobj->move->rotationVelocity.y+=vel.y;
        gobj->move->rotationVelocity.z+=vel.z;
        sfExplodeRemove(gobj);
        *intact=0;
        sfExplodePost(10,4,gobj->id,gobj->id,0,0,0,0);
    }
}
#endif


/* SF1 unit: demo_map_matches part 90 of 270 */
/* 0x8002E13C: ObjectShowDamageFire (authored name; counterpart unnamed in both MAPs). Takes an object's frame translation and the third column of its rotation (both with y negated), steps 192 units back along that axis with EGSMathFIXMul, raises the point by 48 and uses it with the object's id to show fire through ParticleFireShow (1024, 1). Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void ObjectShowDamageFire(uint8_t *obj)
{
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern void *ParticleFireShow(int16_t id, void *pos, int32_t size, int32_t type);
    SfGteVector scaled;
    SfGteVector pos;
    SfGteVector out;
    SfGteVector dir;
    SfGteMatrix *mat;

    mat = *(SfGteMatrix **)(*(uint8_t **)(obj + 8) + 12);
    pos.vx = mat->t[0];
    pos.vy = mat->t[1];
    pos.vz = mat->t[2];
    pos.vy = -pos.vy;
    dir.vx = mat->m[0][2];
    dir.vy = mat->m[1][2];
    dir.vz = mat->m[2][2];
    dir.vy = -dir.vy;
    scaled.vx = EGSMathFIXMul(dir.vx, 192);
    scaled.vy = EGSMathFIXMul(dir.vy, 192);
    scaled.vz = EGSMathFIXMul(dir.vz, 192);
    out.vx = pos.vx - scaled.vx;
    out.vy = pos.vy - scaled.vy;
    out.vz = pos.vz - scaled.vz;
    out.vy -= 48;
    ParticleFireShow(*(int16_t *)(obj + 2), &out, 1024, 1);
}
#endif


/* SF1 unit: demo_map_matches part 104 of 270 */
/* 0x8002E230: ObjectFireOn (authored name; already bound under this name for its callers). Shows fire once (flag bit 1): derives the same y-inverted, offset frame point as ObjectShowDamageFire, calls ParticleFireShow with the object's id (1024, 0), then refreshes the object through ObjectSmallFireSndStart. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void ObjectFireOn(uint8_t *obj)
{
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern void *ParticleFireShow(int16_t id, void *pos, int32_t size, int32_t type);
    extern void ObjectSmallFireSndStart(uint8_t *obj);
    SfGteVector scaled;
    SfGteVector pos;
    SfGteVector out;
    SfGteVector dir;
    SfGteMatrix *mat;

    if (!(obj[0] & 2)) {
        mat = *(SfGteMatrix **)(*(uint8_t **)(obj + 8) + 12);
        obj[0] |= 2;
        pos.vx = mat->t[0];
        pos.vy = mat->t[1];
        pos.vz = mat->t[2];
        pos.vy = -pos.vy;
        dir.vx = mat->m[0][2];
        dir.vy = mat->m[1][2];
        dir.vz = mat->m[2][2];
        dir.vy = -dir.vy;
        scaled.vx = EGSMathFIXMul(dir.vx, 192);
        scaled.vy = EGSMathFIXMul(dir.vy, 192);
        scaled.vz = EGSMathFIXMul(dir.vz, 192);
        out.vx = pos.vx - scaled.vx;
        out.vy = pos.vy - scaled.vy;
        out.vz = pos.vz - scaled.vz;
        out.vy -= 48;
        ParticleFireShow(*(int16_t *)(obj + 2), &out, 1024, 0);
        ObjectSmallFireSndStart(obj);
    }
}
#endif


/* SF1 unit: claude_main_r1 part 9 of 29 */
/* 0x8002E344: ObjectFireOff (retail inventory name). Clears object flag bit 1, hides its fire particle (ParticleFireHide on the object id) and calls ObjectSmallFireSndStop. Reconstructed from the US retail executable. */
void ObjectFireOff(uint8_t *obj)
{
    extern void ParticleFireHide(int32_t id);
    extern void ObjectSmallFireSndStop(uint8_t *obj);

    if (obj[0] & 2) {
        obj[0] &= ~2;
        ParticleFireHide(*(int16_t *)(obj + 2));
        ObjectSmallFireSndStop(obj);
    }
}


/* SF1 unit: demo_map_matches part 132 of 270 */
/* 0x8002E390: ObjectSetStateAndRef (authored name; the prototype counterpart func_8002CFC4 (object.c) is unnamed in the prototype SIPHON.MAP). Sets an object's state and propagates it to the linked reference object: posts message 20/5 when the reference is flagged, and when the new state is higher marks the reference, kills model type 52 references for state 0, records the attacker and applies DamageGOBJ type 15. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void ObjectSetStateAndRef(void *object, uint32_t state)
{
    typedef struct SfLsHealth { uint8_t unknown_00[4]; int16_t lastAttacker; uint8_t unknown_06[2]; int16_t health; uint8_t unknown_0A[2]; int16_t unknown_0C; } SfLsHealth;
    typedef struct SfLsAnim { uint8_t unknown_00[10]; uint8_t flags; } SfLsAnim;
    typedef struct SfLsObj { uint8_t flags0; uint8_t unknown_01; int16_t id; uint32_t state; SfLsAnim *anim; uint8_t unknown_0C[12]; SfLsHealth *health; } SfLsObj;
    typedef struct SfLsInfo { int32_t model; uint8_t unknown_04[44]; int32_t ref; SfLsObj *runtime; uint8_t unknown_38[20]; } SfLsInfo;
    typedef struct SfLsModel { int16_t type; uint8_t unknown_02[18]; } SfLsModel;
    extern SfLsInfo *sfLsInfos __asm__("gameObjectsInfo");
    extern SfLsModel *sfLsModels __asm__("gameObjectsModelInfo");
    extern void sfLsShowDetail(void *anim) __asm__("EGSAnimShowDetailDef");
    extern void sfLsPost(int32_t id, int32_t kind, int32_t from, int32_t to, int32_t a, int32_t b, int32_t c, int32_t d) __asm__("SysPostMessage");
    extern void sfLsDamage(int16_t from, int16_t by, int16_t to, int16_t amount, int16_t type) __asm__("DamageGOBJ");
    SfLsObj *gobj = object;
    SfLsAnim *anim = gobj->anim;
    int32_t ref = sfLsInfos[gobj->id].ref;
    SfLsObj *target;

    gobj->state = state;
    if (anim->flags & 8) {
        sfLsShowDetail(anim);
    }
    if (ref != -1) {
        target = sfLsInfos[ref].runtime;
        if (target->flags0 & 2) {
            sfLsPost(20, 5, gobj->id, ref, 0, 0, 0, 0);
        }
        if (target->state < state) {
            target->state = state;
            if (ref != 666 && sfLsModels[sfLsInfos[ref].model].type == 52 && state == 0) {
                if (target->anim->flags & 8) {
                    sfLsShowDetail(target->anim);
                }
                target->flags0 |= 0x80;
                target->health->health = 0;
            }
            target->health->unknown_0C = 0;
            target->health->lastAttacker = gobj->id;
            sfLsDamage(-1, gobj->id, target->id, target->health->health, 15);
        }
    }
}
#endif


/* SF1 unit: demo_map_matches part 125 of 270 */
/* 0x8002E55C: ObjectUpdateDamageState (authored name already used by existing callers; counterpart is an unnamed static in the prototype (UnfilteredSyphon object.c func_8002D190)). Updates a two-part object's damage state from its armor: state 2 below a third, 1 below two thirds, else 0. It copies the health between the type-0x2C main part and its 0x38 part (ObjectMatchToRefID or the linked record), stores a changed state in both parts and, on leaving state 0, starts the damage effect (ObjectShowDamageFire). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void ObjectUpdateDamageState(void *gobj, int16_t type)
{
    typedef struct SfDsHealth {
        uint8_t opaque00[6];
        int16_t armor;
        int16_t health;
    } SfDsHealth;
    typedef struct SfDsFrame {
        int16_t opaque00[2];
        int16_t m2;
        int16_t opaque06[2];
        int16_t m5;
        int16_t opaque0C[2];
        int16_t m8;
        int16_t opaque12;
        int32_t pos[3];
    } SfDsFrame;
    typedef struct SfDsAnim {
        uint8_t opaque00[12];
        SfDsFrame *frame;
    } SfDsAnim;
    typedef struct SfDsGobj {
        uint8_t opaque00[2];
        int16_t id;
        int32_t state;
        SfDsAnim *anim;
        uint8_t opaque0C[12];
        SfDsHealth *health;
    } SfDsGobj;
    extern void ObjectShowDamageFire(SfDsGobj *gobj);
    SfDsHealth *armor = ((SfDsGobj *)gobj)->health;
    int32_t state;
    int32_t old;
    SfDsGobj *main;
    SfDsGobj *part;
    SfDsFrame *frame;
    int32_t dir[3];
    int32_t pos[3];
    int32_t hp = armor->armor;
    int32_t third = hp / 3;
    int32_t twoThirds = hp * 2 / 3;

    if (armor->health < third) {
        state = 2;
    } else if (armor->health < twoThirds) {
        state = 1;
    } else {
        state = 0;
    }
    if (type == 0x2C) {
        main = gobj;
        part = (SfDsGobj *)ObjectMatchToRefID(main->id, 0x38);
        part->health->health = main->health->health;
    } else {
        main = *(SfDsGobj **)((uint8_t *)&gameObjectsInfo[*(int32_t *)((uint8_t *)&gameObjectsInfo[((SfDsGobj *)gobj)->id] + 0x30)] + 0x34);
        part = gobj;
        main->health->health = part->health->health;
    }
    old = main->state;
    if (state != old) {
        frame = main->anim->frame;
        part->state = state;
        main->state = state;
        pos[0] = frame->pos[0];
        pos[1] = frame->pos[1];
        pos[2] = frame->pos[2];
        pos[1] = -pos[1];
        dir[0] = frame->m2;
        dir[1] = frame->m5;
        dir[2] = frame->m8;
        dir[1] = -dir[1];
        if (old == 0) {
            ObjectShowDamageFire(main);
        }
    }
}
#endif


/* SF1 unit: demo_map_matches part 170 of 270 */
/* 0x8002E6F4: ObjectExplodeTwoPart (prototype counterpart func_8002D328 (object.c, static), unnamed in both MAPs). Object explosion kick: when a two-part breakable object (main object plus its refId-linked part, message type 0x2C selecting which half was hit) blows up, copies the hit half's health to the other half and flags both, hides any fire on the main object, puts both halves in state 3 (ObjectSetStateAndRef), spawns two ParticleExplosion bursts 0xC0 units either side of the object's forward axis, applies DamageExplosion from the attacker at the object position, hands the main object to MovementAddGobj, flags it, removes and ignores bullet holes on the main, part and linked objects, then adds a random entry from a static eight-entry {upward velocity, spin} table (retail rodata 0x80010F34) to its velocity and rotational velocity and posts message 10 subtype 4. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void ObjectExplodeTwoPart(void *gobjArg, int16_t type, int32_t from)
{
    typedef struct { int16_t m[3][3]; int16_t pad12; int32_t pos[3]; } SfOkFrame;
    typedef struct { uint8_t pad00[12]; SfOkFrame *frame; } SfOkAnim;
    typedef struct { uint8_t pad00[8]; int16_t health; } SfOkHealth;
    typedef struct { uint8_t pad00[112]; int32_t vel[3]; uint8_t pad7C[116]; int32_t rotVel[3]; } SfOkMove;
    typedef struct { uint8_t flags0; uint8_t pad01; int16_t id; int32_t state; SfOkAnim *anim; SfOkMove *move; uint8_t pad10[8]; SfOkHealth *healthInfo; } SfOkGobj;
    typedef struct { uint8_t pad00[48]; int32_t refId; SfOkGobj *runtime; uint8_t pad38[20]; } SfOkInfo;
    typedef struct { int32_t up; int32_t spin; } SfOkKick;
    extern SfOkInfo *sfOkInfos __asm__("gameObjectsInfo");
    extern SfGteVector sfOkExploDir __asm__("gExploDir");
    extern SfOkGobj *SfOkObjectMatchToRefID(int32_t id, int32_t ref) __asm__("ObjectMatchToRefID");
    extern void SfOkParticleFireHide(int32_t id) __asm__("ParticleFireHide");
    extern void SfOkSetState(SfOkGobj *gobj, int32_t state) __asm__("ObjectSetStateAndRef");
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern void SfOkParticleExplosion(int32_t id, SfGteVector *at, SfGteVector *dir, int32_t scale, int32_t flags) __asm__("ParticleExplosion");
    extern void SfOkDamageExplosion(int32_t from, void *pos, uint8_t flags) __asm__("DamageExplosion");
    extern void SfOkMovementAddGobj(SfOkGobj *gobj) __asm__("MovementAddGobj");
    extern void SfOkRemoveHoles(SfOkGobj *gobj) __asm__("ObjectRemoveAndIgnoreBulletHoles");
    extern int rand(void);
    extern void SfOkSysPostMessage(int32_t msg, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g) __asm__("SysPostMessage");
    static const SfOkKick kicks[8] = {
        { 0x1EB80, 0x8B000 }, { 0x1EB80, -0x8B000 }, { 0x33320, 0x57000 }, { 0x33320, -0x57000 },
        { 0x33320, 0xAE000 }, { 0x33320, -0xAE000 }, { 0x33320, 0x105000 }, { 0x33320, -0x105000 },
    };
#define gobj ((SfOkGobj *)gobjArg)
    SfGteVector v;
    SfGteVector pos;
    SfGteVector at;
    SfGteVector dir;
    SfOkGobj *main;
    SfOkGobj *part;
    int32_t i;
    int16_t ref;

    pos.vx = gobj->anim->frame->pos[0];
    pos.vy = gobj->anim->frame->pos[1];
    pos.vz = gobj->anim->frame->pos[2];
    pos.vy = -pos.vy;
    if (type == 0x2C) {
        main = gobj;
        part = SfOkObjectMatchToRefID(main->id, 0x38);
        part->healthInfo->health = main->healthInfo->health;
        part->flags0 |= 0x80;
    } else {
        part = gobj;
        main = sfOkInfos[sfOkInfos[part->id].refId].runtime;
        main->healthInfo->health = part->healthInfo->health;
        main->flags0 |= 0x80;
    }
    if (main->state != 0)
        SfOkParticleFireHide(main->id);
    part->state = 3;
    SfOkSetState(main, 3);
    dir.vx = main->anim->frame->m[0][2];
    dir.vy = main->anim->frame->m[1][2];
    dir.vz = main->anim->frame->m[2][2];
    dir.vy = -dir.vy;
    v.vx = EGSMathFIXMul(dir.vx, 0xC0);
    v.vy = EGSMathFIXMul(dir.vy, 0xC0);
    v.vz = EGSMathFIXMul(dir.vz, 0xC0);
    at.vx = pos.vx + v.vx;
    at.vy = pos.vy + v.vy;
    at.vz = pos.vz + v.vz;
    SfOkParticleExplosion(-1, &at, &sfOkExploDir, 0x1000, 0);
    at.vx = pos.vx - v.vx;
    at.vy = pos.vy - v.vy;
    at.vz = pos.vz - v.vz;
    SfOkParticleExplosion(-1, &at, &sfOkExploDir, 0x1000, 0);
    SfOkDamageExplosion(from, &pos, 0);
    SfOkMovementAddGobj(main);
    main->flags0 |= 8;
    SfOkRemoveHoles(main);
    SfOkRemoveHoles(part);
    ref = sfOkInfos[main->id].refId;
    if (ref != -1)
        SfOkRemoveHoles(sfOkInfos[ref].runtime);
    i = rand() & 7;
    v.vz = 0;
    v.vx = 0;
    v.vy = kicks[i].up;
    main->move->vel[0] += v.vx;
    main->move->vel[1] += v.vy;
    main->move->vel[2] += v.vz;
    v.vx = 0;
    v.vy = 0;
    v.vz = kicks[i].spin;
    main->move->rotVel[0] += v.vx;
    main->move->rotVel[1] += v.vy;
    main->move->rotVel[2] += v.vz;
    SfOkSysPostMessage(10, 4, main->id, main->id, 0, 0, 0, 0);
#undef gobj
}
#endif


/* SF1 unit: claude_main_r1 part 3 of 29 */
/* 0x8002EAF8: ObjectUprightFrameMatrix (retail inventory name; no MAP name applied). Clears the off-axis terms m[0][1], m[2][1], m[1][0] and m[1][2] of the object frame matrix and renormalises it in place (MatrixNormal_0). Reconstructed from the US retail executable. */
void ObjectUprightFrameMatrix(uint8_t *gobj)
{
    int16_t *m;

    m = *(int16_t **)(*(uint8_t **)(gobj + 8) + 12);
    m[1] = 0;
    m[7] = 0;
    m[3] = 0;
    m[5] = 0;
    MatrixNormal_0(m, m);
}

/* 0x8002F568: ObjectAimModeReset (retail inventory name; no MAP name applied). Resets a block of small-data state: -1 / 0xFFFF markers, three cleared words, sniper mode off and a set byte flag. Reconstructed from the US retail executable. */
void ObjectAimModeReset(void)
{
    extern int32_t SfWord_8011664C;
    extern uint16_t SfHalf_80115E98;
    extern int32_t SfWord_80116648;
    extern int32_t SfWord_80116650;
    extern int32_t SfWord_80116654;
    extern uint8_t SfByte_80116925;

    SfWord_8011664C = -1;
    SfHalf_80115E98 = 0xFFFF;
    SfWord_80116648 = 0;
    SfWord_80116650 = 0;
    SfWord_80116654 = 0;
    gSniperMode = 0;
    SfByte_80116925 = 1;
}

/* 0x8002F598: ObjectAimModeGetHighest (retail inventory name; no MAP name applied). Returns the highest set bit index (2..0) of the small-data mask word 0x80116654, or -1 when none of the low three bits is set. Reconstructed from the US retail executable. */
int32_t ObjectAimModeGetHighest(void)
{
    extern int32_t SfWord_80116654;
    int32_t i;

    i = 2;
    while (!((SfWord_80116654 >> i) & 1)) {
        i--;
        if (i < 0) {
            break;
        }
    }
    return i;
}


/* SF1 unit: claude_publisher part 4 of 6 */
/* 0x8002EB38: TGTObjDispatch (prototype MAP name). Message dispatcher for TGT (target) objects: 41-case switch over messages 2..42 through the jump table at 0x80011370 (164 bytes; gcc emits 168 with 4 bytes of unowned alignment zero-fill, accepted under the unowned-alignment-pad rule), with the settled-motion test sfTgtHasSettled inlined as retail does (helper in main_b.h) and three overlay entries bound as SfOvlEntry_ symbols. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void TGTObjDispatch(uint8_t *message)
{
    typedef struct SfTgFrame {
        uint8_t pad00[20];
        int32_t x;
        int32_t y;
        int32_t z;
    } SfTgFrame;
    typedef struct SfTgAnim {
        uint8_t pad00[10];
        uint8_t flags;
        uint8_t pad0b;
        SfTgFrame *frame;
    } SfTgAnim;
    typedef struct SfTgMove {
        SfTransformVector4 pos;
        uint8_t pad010[16];
        SfTransformVector4 vel;
        uint8_t pad030[112];
        int32_t spin[3];
        uint8_t pad0ac[85];
        uint8_t airborne;
        uint8_t pad102[6];
        uint8_t grounded;
        uint8_t pad109[139];
        uint32_t flags;
    } SfTgMove;
    typedef struct SfTgHealth {
        uint8_t pad00[8];
        int16_t health;
    } SfTgHealth;
    typedef struct SfTgObj {
        uint8_t flags;
        uint8_t pad01;
        int16_t id;
        int32_t level;
        SfTgAnim *anim;
        SfTgMove *move;
        uint8_t pad10[8];
        SfTgHealth *health;
        uint8_t pad1c[4];
        uint8_t mark;
        uint8_t pad21[2];
        uint8_t flags23;
    } SfTgObj;
    typedef struct SfTgInfo {
        int32_t type;
        uint8_t pad04[44];
        int16_t refId;
        uint8_t pad32[2];
        SfTgObj *runtime;
        uint8_t pad38[20];
    } SfTgInfo;
    typedef struct SfTgModel {
        int16_t kind;
        uint8_t pad02[18];
    } SfTgModel;
    typedef struct SfTgMsg {
        uint16_t id;
        uint16_t priority;
        int32_t from;
        int32_t to;
    } SfTgMsg;
#ifdef SF_PS1_MATCHING
    extern SfTgInfo *sfTgInfos __asm__("gameObjectsInfo");
    extern SfTgModel *sfTgModels __asm__("gameObjectsModelInfo");
    extern int32_t sfTgPlayer __asm__("gPlayerOffset");
    extern SfTgObj *sfTgPlayerObj __asm__("gObjPlayer");
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern SfLevelModelRecord20 *gameObjectsModelInfo;
#define sfTgInfos ((SfTgInfo *)(void *)gameObjectsInfo)
#define sfTgModels ((SfTgModel *)(void *)gameObjectsModelInfo)
#define sfTgPlayer gPlayerOffset
#define sfTgPlayerObj ((SfTgObj *)(void *)gObjPlayer)
#endif
    extern uint32_t gExeTick;
    extern uint8_t gPlayerOnFireFlag;
    extern uint8_t SfByte_80116B70;
    extern SfTransformVector4 gExploDir;
    extern void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
    extern void ParticleExplosion(int32_t shooter, SfTransformVector4 *pos, SfTransformVector4 *dir, int32_t size, int32_t flags);
    extern int32_t MovementRemoveGobj(uint8_t *gobj);
    extern void SysSoundGetSongVolPan(int32_t a, int32_t b, void *gobj, int16_t *vol, int16_t *pan);
    extern void SysPlaySongVolPanPitch(int32_t a, int32_t b, int16_t vol, int16_t pan);
    extern void EGSGeometry_GetFuzzyXZDistancePoint2Point(SfTransformVector4 *a, SfTransformVector4 *b, int32_t *dist);
    extern uint8_t *ObjectMatchToRefID(int16_t refID, int16_t type);
    extern void ObjectFireOn(SfTgObj *obj);
    extern void ObjectFireOff(SfTgObj *obj);
    extern void ObjectUprightFrameMatrix(SfTgObj *obj);
    extern int32_t CobjAddBulletCollisionBoxGobj(void *gobj, uint8_t kind, int32_t box, uint8_t enabled);
    extern int32_t CobjRemoveBulletCollisionBoxGobj(void *gobj);
    extern void DamageKillGobjWithKind(SfTgObj *player, SfTgObj *obj, int32_t kind);
    extern void sub_8002DE00(void *obj, int32_t from);
    extern void ObjectExplodeAndLaunch(SfTgObj *obj, int32_t type, int32_t from, uint8_t *intact);
    extern void ObjectExplodeTwoPart(SfTgObj *obj, int32_t type, int32_t from);
    extern void ObjectUpdateDamageState(SfTgObj *obj, int32_t type);
    extern void SfOvlEntry_801468D8(SfTgObj *obj);
    extern void SfOvlEntry_80146958(SfTgObj *obj, int32_t from);
    extern void SfOvlEntry_80150C64(SfTgObj *obj, int32_t type);
    extern int32_t DamageGOBJHierarchy(int16_t id, int16_t from);
    extern int32_t ObjectRemoveAndIgnoreBulletHoles(void *obj);
#define SF_TG_MSG ((SfTgMsg *)(void *)message)
    SfTransformVector4 pos;
    SfTransformVector4 at;
    SfTransformVector4 hit;
    int16_t vol;
    int16_t pan;
    int32_t dist;
    uint8_t intact;
    SfTgObj *obj = sfTgInfos[SF_TG_MSG->to].runtime;
    int16_t type = obj->id == 666 ? 666 : sfTgModels[sfTgInfos[obj->id].type].kind;
    uint8_t done;
    SfTgObj *ref;
    SfTgObj *other;
    SfTgMove *move;
    int32_t speed;
    int16_t rid;

    switch (SF_TG_MSG->id) {
    case 10:
        if (obj->move != 0 && (obj->flags & 8)) {
            done = 0;
            if (type == 61 || type == 102) {
                if ((gExeTick & 3) == (obj->id & 3)) {
                    at.x = obj->anim->frame->x;
                    at.y = obj->anim->frame->y;
                    at.z = obj->anim->frame->z;
                    at.y = -at.y;
                    ParticleExplosion(-1, &at, &gExploDir, 2048, 0);
                }
                pos = obj->move->vel;
                if (pos.y <= 0) {
                    hit.x = obj->anim->frame->x;
                    hit.y = obj->anim->frame->y;
                    hit.z = obj->anim->frame->z;
                    hit.y = -hit.y;
                    ParticleExplosion(-1, &hit, &gExploDir, 4096, 0);
                    done = 1;
                    MovementRemoveGobj((uint8_t *)obj);
                    obj->flags23 |= 2;
                    obj->flags &= ~8;
                }
            } else if (type == 44) {
                pos.x = obj->anim->frame->x;
                pos.y = obj->anim->frame->y;
                pos.z = obj->anim->frame->z;
                pos.y = -pos.y;
                if ((gExeTick & 3) == (obj->id & 3))
                    ParticleExplosion(-1, &pos, &gExploDir, 4096, 0);
                move = obj->move;
                if (move->flags & 4) {
                    speed = move->vel.y;
                    SysSoundGetSongVolPan(0, 1, obj, &vol, &pan);
                    vol = (vol * (speed >> 9)) >> 7;
                    SysPlaySongVolPanPitch(0, 1, vol, pan);
                }
                if (SfByte_80116B70) {
                    at = sfTgPlayerObj->move->pos;
                    EGSGeometry_GetFuzzyXZDistancePoint2Point(&pos, &at, &dist);
                    if ((uint32_t)dist < 256 && sfTgPlayerObj->health->health > 0 && !gPlayerOnFireFlag)
                        SysPostMessage(13, 4, 666, sfTgPlayer, 0, 0, 0, 0);
                }
                if (sfTgtHasSettled((uint8_t *)obj->move)) {
                    ref = (SfTgObj *)ObjectMatchToRefID(obj->id, 56);
                    obj->flags &= ~8;
                    obj->mark |= 0x80;
                    ref->mark |= 0x80;
                    rid = sfTgInfos[obj->id].refId;
                    if (rid != -1) {
                        other = sfTgInfos[rid].runtime;
                        other->mark |= 0x80;
                    } else {
                        other = 0;
                    }
                    MovementRemoveGobj((uint8_t *)obj);
                    obj->flags &= ~8;
                    ObjectFireOn(obj);
                    ObjectUprightFrameMatrix(obj);
                    done = 1;
                    if (ref->id != obj->id)
                        ObjectUprightFrameMatrix(ref);
                    if (other != 0)
                        ObjectUprightFrameMatrix(other);
                }
            }
            if (!done)
                SysPostMessage(10, 4, obj->id, obj->id, 0, 0, 0, 0);
        }
        break;
    case 6:
        obj->flags |= 0x40;
        if ((*(uint32_t *)obj & 0x88) == 0x80 && type == 44) {
            ObjectFireOn(obj);
            SysPostMessage(10, 4, obj->id, obj->id, 0, 0, 0, 0);
        }
        CobjAddBulletCollisionBoxGobj(obj, 1, 0, 0);
        CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)(void *)obj, 1, 0, 1, type == 44);
        break;
    case 5:
        obj->flags &= ~0x40;
        if ((*(uint32_t *)obj & 0x88) == 0x80 && type == 44)
            ObjectFireOff(obj);
        CobjRemoveBulletCollisionBoxGobj(obj);
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)(void *)obj);
        break;
    case 26:
        if ((obj->flags & 8) && type == 44 && SfByte_80116B70) {
            SfByte_80116B70 = 0;
            if (gPlayerOnFireFlag)
                gPlayerOnFireFlag = 2;
            DamageKillGobjWithKind(sfTgPlayerObj, obj, 17);
        }
        break;
    case 13:
        if (obj->health->health <= 0) {
            if (!(obj->flags & 0x80)) {
                intact = 1;
                obj->flags |= 0x80;
                if (type == 69) {
                    intact = 0;
                    sub_8002DE00(obj, SF_TG_MSG->from);
                } else if (type == 33 || type == 102 || type == 103 || type == 61) {
                    ObjectExplodeAndLaunch(obj, type, SF_TG_MSG->from, &intact);
                } else if (type == 44 || type == 56) {
                    intact = 0;
                    ObjectExplodeTwoPart(obj, type, SF_TG_MSG->from);
                } else {
                    if (type == 66) {
                        rid = sfTgInfos[obj->id].refId;
                        sfTgInfos[rid].runtime->health->health = 1;
                        SysPostMessage(13, 4, obj->id, rid, 0, 0, 0, 0);
                        SfOvlEntry_801468D8(obj);
                    }
                    DamageGOBJHierarchy(obj->id, SF_TG_MSG->from);
                }
                if (intact) {
                    if (!(obj->anim->flags & 8)) {
                        obj->flags23 |= 2;
                        ObjectRemoveAndIgnoreBulletHoles(obj);
                    } else {
                        EGSAnimShowDetailDef((SfAnimDetail *)(void *)obj->anim);
                    }
                }
            }
        } else {
            if (type == 44 || type == 56)
                ObjectUpdateDamageState(obj, type);
            else if (type != 33 && !(type == 102 || type == 103))
                DamageGOBJHierarchy(obj->id, SF_TG_MSG->from);
            if (type == 66 && obj->health->health != 32767)
                SfOvlEntry_80146958(obj, SF_TG_MSG->from);
        }
        break;
    case 42:
        if (obj->health->health <= 0) {
            obj->flags |= 0x80;
            if (!(obj->anim->flags & 8)) {
                obj->flags23 |= 2;
                ObjectRemoveAndIgnoreBulletHoles(obj);
            } else {
                EGSAnimShowDetailDef((SfAnimDetail *)(void *)obj->anim);
            }
        }
        break;
    case 2:
        SfOvlEntry_80150C64(obj, type);
        break;
    }
#undef SF_TG_MSG
}

/* SF1 unit: demo_map_matches part 209 of 270 */
/* Retail 0x8002F5D8. Enters a requested aiming mode, configures its camera and
 * interface, and updates the active-mode bitset. Retail additionally loads the
 * texture-cache overlay for weapon 13 and restores the player animation for
 * out-of-range modes. The prototype counterpart is the unnamed helper at
 * 0x8003041C in UnfilteredSyphon sniper.c, whose AIM_NONE state is -1.
 * Local record fields and SF_AIM_NONE are authored views of reviewed accesses.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void ObjectAimModeEnter(int32_t mode)
{
    enum { SF_AIM_NONE = -1 };
    typedef struct SfAimCamera { uint32_t display; uint8_t pad004[3352]; uint32_t saved_view; uint8_t padD20[32]; uint8_t pending; } SfAimCamera;
    typedef struct SfAimAnimation { uint8_t pad00[8]; uint8_t flags; } SfAimAnimation;
    typedef struct SfAimPlayer { uint8_t pad00[8]; SfAimAnimation *animation; } SfAimPlayer;
    typedef struct SfAimWeapon { uint8_t pad00; uint8_t aiming; uint8_t pad02[30]; } SfAimWeapon;
    extern SfAimCamera *sfAimCamera __asm__("gCamera");
    extern SfAimCamera sfAimSniper __asm__("gSniperCam");
    extern SfAimPlayer *sfAimPlayer __asm__("gObjPlayer");
    extern SfAimWeapon sfAimWeapons[] __asm__("sf_ui_weapon_view");
    extern int32_t sfAimWeapon __asm__("gCurrentWeapon");
    extern uint32_t sfAimSavedView __asm__("SfSniperViewFov");
    extern uint32_t sfAimSavedCameraView __asm__("SfSniperViewFovTarget");
    extern uint32_t SfWord_80116654;
    extern int32_t ObjectAimModeGetHighest(void);
    extern void sfAimTarget(int32_t on, int32_t object, int32_t flags) __asm__("GameCameraSetModeTarget");
    extern void sfAimHead(int32_t on, int32_t object, int32_t flags) __asm__("GameCameraSetModeHead");
    extern void sfAimStrafe(int32_t on, int32_t object, int32_t flags) __asm__("GameCameraSetModeStrafe");
    extern void sfAimDelete(uint32_t display, SfAimAnimation *animation) __asm__("EGSDisplayDeleteAnim");
    extern void sfAimAdd(uint32_t display, SfAimAnimation *animation) __asm__("EGSDisplayAddAnim");
    extern void sfAimMove(SfAimCamera *camera, int32_t a, int32_t b, int32_t c) __asm__("CameraAccessMoveInfo");
    extern void sfAimLoad(int32_t unused, int32_t buffered) __asm__("SysLoadTextureCacheOverlay");
    extern void InterfaceSetMode(int32_t mode);

    if (ObjectAimModeGetHighest() < mode) {
        switch (mode) {
        case 0:
            sfAimTarget(1, 0, 0);
            gSniperMode = 1;
            break;
        case 1:
            sfAimHead(1, 0, 0);
            gSniperMode = sfAimWeapons[sfAimWeapon].aiming ? 1 : 5;
            sfAimDelete(sfAimCamera->display, sfAimPlayer->animation);
            break;
        case 2:
            sfAimStrafe(1, 0, 0);
            if (sfAimWeapon == 12) {
                gSniperMode = 3;
                InterfaceSetMode(3);
                sfAimCamera->saved_view = sfAimSavedCameraView;
                sfAimCamera->pending = 1;
                sfAimMove(sfAimCamera, 1, 8, 1);
            } else if (sfAimWeapon == 13) {
                gSniperMode = mode;
                sfAimLoad(0, 0);
                InterfaceSetMode(2);
                sfAimSniper.saved_view = sfAimSavedView;
                sfAimSniper.pending = 1;
                sfAimMove(&sfAimSniper, 1, 8, 1);
            } else if (sfAimWeapon == 18) {
                gSniperMode = 4;
                InterfaceSetMode(5);
            }
            sfAimDelete(sfAimCamera->display, sfAimPlayer->animation);
            break;
        case SF_AIM_NONE:
        default:
            return;
        }
    }
    if ((uint32_t)mode < 3) {
        SfWord_80116654 |= 1u << mode;
    } else {
        sfAimAdd(sfAimCamera->display, sfAimPlayer->animation);
        sfAimPlayer->animation->flags &= 0xef;
    }
}
#endif

/* Retail 0x8002F804. Exits the active aiming mode, saves its camera view,
 * restores player animation and interface state, then resumes the remaining
 * active mode. The prototype counterpart is the unnamed helper at 0x800305C4
 * in UnfilteredSyphon sniper.c. Retail restores animation even in the no-mode
 * case and checks camera mode 8. The four-word saves preserve the original
 * 16-byte stores starting at the saved-view words; complete allocation extents
 * and original local field names remain unknown. --absolute-la reproduces the
 * absolute addresses used for these block saves while scalar stores use GP.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void ObjectAimModeExit(void)
{
    enum { SF_AIM_NONE = -1 };
    typedef struct SfAimQuad { int32_t word[4]; } SfAimQuad;
    typedef struct SfAimExitCamera { uint32_t display; uint8_t pad004[3024]; int32_t view_mode; uint8_t padBD8[52]; SfAimQuad view; } SfAimExitCamera;
    typedef struct SfAimExitAnimation { uint8_t pad00[8]; uint8_t flags; } SfAimExitAnimation;
    typedef struct SfAimExitPlayer { uint8_t pad00[8]; SfAimExitAnimation *animation; } SfAimExitPlayer;
    extern SfAimExitCamera *sfAimCamera __asm__("gCamera");
    extern SfAimExitCamera sfAimSniper __asm__("gSniperCam");
    extern SfAimExitPlayer *sfAimPlayer __asm__("gObjPlayer");
    extern int32_t sfAimWeapon __asm__("gCurrentWeapon");
    extern int32_t sfAimInterface __asm__("gInterfaceCurrentMode");
    extern int32_t sfAimSavedView __asm__("SfSniperViewFov");
    extern int32_t sfAimSavedCameraView __asm__("SfSniperViewFovTarget");
    extern uint32_t SfWord_80116654;
    extern int32_t ObjectAimModeGetHighest(void);
    extern void ObjectAimModeEnter(int32_t mode);
    extern void sfAimTarget(int32_t on, int32_t object, int32_t flags) __asm__("GameCameraSetModeTarget");
    extern void sfAimHead(int32_t on, int32_t object, int32_t flags) __asm__("GameCameraSetModeHead");
    extern void sfAimStrafe(int32_t on, int32_t object, int32_t flags) __asm__("GameCameraSetModeStrafe");
    extern uint8_t sfAimCheck(int32_t mode) __asm__("GameCameraCheckMode");
    extern void sfAimAdd(uint32_t display, SfAimExitAnimation *animation) __asm__("EGSDisplayAddAnim");
    extern void InterfaceSetMode(int32_t mode);
    int32_t mode = ObjectAimModeGetHighest();
    uint8_t changed = 0;

    switch (mode) {
    case 0:
        sfAimTarget(0, 0, 0);
        changed = 1;
        break;
    case 1:
        sfAimHead(0, 0, 0);
        changed = 1;
        break;
    case 2:
        if (sfAimCheck(8)) {
            if (sfAimWeapon == 12) {
                if (sfAimCamera->view_mode == 0)
                    sfAimSavedCameraView = sfAimCamera->view.word[0];
                else
                    *(SfAimQuad *)&sfAimSavedCameraView = sfAimCamera->view;
            } else if (sfAimWeapon == 13) {
                if (sfAimSniper.view_mode == 0)
                    sfAimSavedView = sfAimSniper.view.word[0];
                else
                    *(SfAimQuad *)&sfAimSavedView = sfAimSniper.view;
            }
        }
        sfAimStrafe(0, 0, 0);
        changed = 1;
        break;
    case SF_AIM_NONE:
    default:
        break;
    }
    gSniperMode = 0;
    sfAimAdd(sfAimCamera->display, sfAimPlayer->animation);
    sfAimPlayer->animation->flags &= 0xef;
    if (sfAimInterface)
        InterfaceSetMode(1);
    if (changed)
        SfWord_80116654 &= ~(1u << mode);
    mode = ObjectAimModeGetHighest();
    if (mode >= 0) {
        SfWord_80116654 &= ~(1u << mode);
        ObjectAimModeEnter(mode);
    }
}
#endif


