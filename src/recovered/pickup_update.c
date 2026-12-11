#include "sf/recovered.h"

#ifdef SF_PS1_MATCHING
/* US retail 0x8008E764: advance pickup paths, rotations, and motion events. */
void sub_8008E764(uint8_t *object, int32_t event)
{
    typedef struct Vec {
        int32_t x, y, z, pad;
    } Vec;
    typedef struct Motion {
        uint8_t fields[128];
        Vec velocity;
        uint8_t pad144[16];
        Vec nominal;
        uint8_t pad176[48];
        Vec target, accumulated;
        uint8_t pad256[60];
        int32_t gain;
    } Motion;
    typedef struct Child {
        uint8_t fields[8];
        uint8_t flags;
        uint8_t pad[3];
        void *frame;
    } Child;
    typedef struct Pickup {
        uint8_t flags, timer;
        int16_t id;
        uint8_t fields[4];
        Child *child;
        Motion *motion;
        uint8_t pad[16];
        uint8_t displayFlags;
    } Pickup;
    typedef struct PathStatus {
        uint8_t arrived;
    } PathStatus;
    extern const Vec launchTarget __asm__("SfPickupLaunchTarget");
    extern void followPath(Pickup *, void *, int32_t, uint8_t,
                           int32_t, int32_t, uint8_t *) __asm__("PathHandleEx");
    extern uint8_t wideDoor(Pickup *) __asm__("IsWideDoor");
    extern void rotateFrame(void *, const Vec *) __asm__("EGSFrameRotateLocalYXZ");
    extern void movedCue(Pickup *) __asm__("sub_8008E51C");
    extern void stoppedCue(Pickup *) __asm__("sub_8008E3F0");
    extern int32_t triggerChain(Pickup *) __asm__("sub_8008E5D4");
    extern void removeMotion(Pickup *) __asm__("MovementRemoveGobj");
    extern void post(uint8_t, uint8_t, int32_t, int32_t,
                     int32_t, int32_t, int32_t, int32_t) __asm__("sub_80015364");
    extern void *clearBytes(void *, int32_t, uint32_t) __asm__("memset");
    uint8_t finished;
#define pickup ((Pickup *)object)

    switch (event) {
    case 6:
    case 10:
    case 73:
    case 96:
    case 113:
    case 118:
    case 126:
        if (pickup->motion != 0) {
            PathStatus reached;
            followPath(pickup, 0, 1, 1, -1, -1, &reached.arrived);
            if (!reached.arrived) {
                goto repeat;
            }
            pickup->flags = (pickup->flags ^ 1) & ~8;
            if (!(pickup->timer & 128)) {
                pickup->flags |= 128;
                pickup->displayFlags |= 128;
                if (event == 126) {
                    pickup->flags ^= 4;
                    if (pickup->flags & 1) {
                        pickup->child->flags |= 8;
                    }
                }
            }
            goto moved;
        }
        {
            /* Rotation and event 62 share the velocity temporary. */
            Vec angles, velocity;
            uint8_t wide, timer;
            int32_t remaining;
            clearBytes(&velocity, 0, sizeof(velocity));
            velocity.x = 0;
            velocity.y = !(pickup->flags & 2) ? -170 : 170;
            velocity.z = 0;
            angles = velocity;
            wide = wideDoor(pickup);
            if (wide) {
                angles.y = !(pickup->flags & 2) ? -68 : 68;
            }
            rotateFrame(pickup->child->frame, &angles);
            timer = pickup->timer;
            remaining = (timer & 127) - 1;
            pickup->timer = (timer & 128) | (remaining & 127);
            if (pickup->timer & 127) {
                goto repeat;
            }
            pickup->flags = (pickup->flags ^ 3) & ~8;
            pickup->timer &= 128;
            if (!wide) {
                pickup->timer |= 6;
            } else {
                pickup->timer |= 15;
            }
            if (!(pickup->timer & 128)) {
                pickup->displayFlags |= 128;
            }
        moved:
            movedCue(pickup);
            triggerChain(pickup);
            return;

        case 7:
        case 59: {
            PathStatus returning;
            uint8_t timer, remaining;
            if (pickup->motion == 0) {
                return;
            }
            timer = pickup->timer;
            remaining = timer & 127;
            if (!remaining) {
                followPath(pickup, 0, 1, 1, -1, -1, &returning.arrived);
                if (!returning.arrived) {
                    goto repeat;
                }
                if (!(pickup->timer & 128)) {
                    pickup->flags |= 128;
                }
                pickup->flags ^= 5;
                if (pickup->flags & 1) {
                    returning.arrived = 0;
                    pickup->timer = (pickup->timer & 128) | 72;
                } else {
                    pickup->flags &= ~8;
                    if (!(pickup->timer & 128)) {
                        pickup->displayFlags |= 128;
                    }
                    triggerChain(pickup);
                }
                movedCue(pickup);
            } else {
                --remaining;
                pickup->timer = (timer & 128) | (remaining & 127);
                if (!(pickup->timer & 127)) {
                    stoppedCue(pickup);
                }
                returning.arrived = 0;
            }
            if (returning.arrived) {
                return;
            }
            goto repeat;
        }
        case 62: {
            Vec nominal;
            velocity = pickup->motion->velocity;
            finished = 0;
            if ((pickup->timer & 7) == 2) {
                if (velocity.x > 0) {
                    velocity.y = 0;
                    velocity.z = 0;
                    velocity.x = 699050;
                } else {
                    velocity.y = 0;
                    velocity.z = 0;
                    velocity.x = -279620;
                    pickup->motion->gain = 2662;
                    pickup->motion->target = launchTarget;
                    pickup->timer = (pickup->timer & ~7) | 3;
                }
                pickup->motion->accumulated.x += velocity.x;
                pickup->motion->accumulated.y += velocity.y;
                pickup->motion->accumulated.z += velocity.z;
            } else if ((pickup->timer & 7) == 3) {
                if (velocity.x >= 228) {
                    nominal = pickup->motion->nominal;
                    nominal.x = -nominal.x;
                    pickup->motion->target = nominal;
                    pickup->timer = (pickup->timer & ~7) | 4;
                }
            } else {
                if (velocity.x <= 0) {
                    nominal = pickup->motion->nominal;
                    nominal.x = -nominal.x;
                    pickup->motion->target = nominal;
                    pickup->motion->gain = 4096;
                }
                nominal = pickup->motion->nominal;
                if (nominal.x > 0 && velocity.x > 0) {
                    pickup->flags ^= 1;
                    removeMotion(pickup);
                    finished = 1;
                    triggerChain(pickup);
                }
            }
            break;
        }
        }

    default:
        return;
    }
    if (finished) {
        return;
    }
repeat:
    post(10, 4, pickup->id, pickup->id, 0, 0, 0, 0);
#undef pickup
}
#endif
