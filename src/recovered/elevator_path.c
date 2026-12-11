#include "sf/recovered.h"

#ifdef SF_PS1_MATCHING
/* US retail 0x8008F964: advances the lift path and handles arrival notifications. */
void sub_8008F964(uint8_t *object, int32_t event)
{
    typedef struct Runtime {
        uint8_t fields[356];
        int32_t pathTimer;
    } Runtime;
    typedef struct Lift {
        uint8_t flags, counter;
        int16_t id;
        uint32_t tick;
        uint32_t state;
        Runtime *runtime;
    } Lift;
    typedef struct PlayerStats {
        uint8_t fields[8];
        int16_t active;
    } PlayerStats;
    typedef struct Player {
        uint8_t fields[24];
        PlayerStats *stats;
    } Player;
    extern uint8_t pathContext[] __asm__("SfElevatorPathContext");
    extern const char sourceFile[] __asm__("SfPickupSourceFile");
    extern uint32_t clockTick __asm__("gExeTick");
    extern int32_t playerId __asm__("gPlayerOffset");
    extern const Player *player __asm__("gObjPlayer");
    extern int16_t level __asm__("gSysInfo");
    extern uint8_t updatePath(Lift *, void *, int32_t, uint8_t,
                              int32_t, int32_t, uint8_t *) __asm__("PathHandleEx");
    extern void assertPath(int32_t, int32_t, const char *, int32_t) __asm__("EGSDebugAssert");
    extern void post(uint8_t, uint8_t, int32_t, int32_t,
                     int32_t, int32_t, int32_t, int32_t) __asm__("sub_80015364");
    extern void resetPlayer(int32_t) __asm__("sub_80017698");
    extern void stopSong(int32_t, int32_t) __asm__("SysStopSong");
    extern void playSong(int32_t, int32_t, Lift *, int32_t) __asm__("SysPlaySong");
    uint8_t reached;
#define SF_LIFT ((Lift *)object)

    if (SF_LIFT->flags & 8) {
        uint8_t playCue, pathResult, ready;
        if (event != 64) {
            pathResult = updatePath(SF_LIFT, pathContext, 1, 1, -1, -1, &reached);
        } else {
            pathResult = updatePath(SF_LIFT, pathContext, 1, 1, 0,
                                    (SF_LIFT->flags & 128) ? (SF_LIFT->counter & 127) - 1 : 1,
                                    &reached);
        }
        if (pathResult != 1) {
            assertPath(1, 0, sourceFile, 2361);
        }
        if (reached == 0) {
            post(10, 4, SF_LIFT->id, SF_LIFT->id, 0, 0, 0, 0);
            ready = SF_LIFT->tick >= clockTick;
            if (!ready) {
                if (SF_LIFT->flags & 2) {
                    post(38, 5, SF_LIFT->id, playerId, 0, 0, 0, 0);
                    SF_LIFT->flags &= ~2;
                }
            } else if (!(SF_LIFT->flags & 2) && (SF_LIFT->flags & 1)) {
                post(37, 5, SF_LIFT->id, playerId, 0, 0, 0, 0);
                SF_LIFT->flags |= 2;
            }
            return;
        }
        post(38, 5, SF_LIFT->id, playerId, 0, 0, 0, 0);
        playCue = 1;
        SF_LIFT->flags = (SF_LIFT->flags & 245) | 1;
        if ((SF_LIFT->flags & 128) && event == 64) {
            SF_LIFT->flags &= 127;
            SF_LIFT->runtime->pathTimer = 0;
        } else if (event == 13) {
            SF_LIFT->flags ^= 4;
            if (SF_LIFT->flags & 4) {
                SF_LIFT->counter = (SF_LIFT->counter & 128) | 60;
                post(10, 4, SF_LIFT->id, SF_LIFT->id, 0, 0, 0, 0);
            } else {
                ready = SF_LIFT->tick >= clockTick;
                if (ready && player->stats->active > 0) {
                    playCue = 0;
                    resetPlayer(0);
                }
            }
            SF_LIFT->tick = clockTick;
        } else if (level == 8) {
            ready = SF_LIFT->tick >= clockTick;
            if (ready && player->stats->active > 0) {
                playCue = 0;
                resetPlayer(0);
            }
        }
        if (playCue) {
            stopSong(0, 21);
            playSong(0, 18, SF_LIFT, 0);
        }
    } else if ((SF_LIFT->flags & 4) && event == 13) {
        uint8_t message;
        uint8_t previous = SF_LIFT->counter;
        int32_t remaining = (previous & 127) - 1;
        SF_LIFT->counter = (previous & 128) | (remaining & 127);
        if ((SF_LIFT->counter & 127) != 0) {
            message = 10;
        } else {
            message = 35;
        }
        post(message, 4, SF_LIFT->id, SF_LIFT->id, 0, 0, 0, 0);
    }
#undef SF_LIFT
}
#endif
