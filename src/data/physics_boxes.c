/* Physics constants: retail .data 0x80103F04-0x80103F94, 144 bytes.
 * Names from the prototype SIPHON.MAP. The VECTOR layout is PsyQ libgte's;
 * EGSBox (minimum and maximum corner) is an authored name for the 32-byte
 * collision box shape the map gives each gBox* symbol. */
typedef struct {
    long vx, vy, vz, pad;
} VECTOR;

typedef struct {
    VECTOR min;
    VECTOR max;
} EGSBox;

VECTOR gPhysicsGravityAcceleration = {0, -10518, 0, 0};
EGSBox gBoxStand = {{-32, -96, -128, 0}, {32, 96, 128, 0}};
EGSBox gBoxKneel = {{-32, -96, -128, 0}, {32, 64, 128, 0}};
EGSBox gBoxCrouch = {{-32, -64, -128, 0}, {32, 96, 128, 0}};
EGSBox gBoxRoll = {{-32, -96, -128, 0}, {32, 0, 128, 0}};