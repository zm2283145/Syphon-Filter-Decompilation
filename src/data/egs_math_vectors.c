/* EGS math constant vectors: retail .rdata 0x8001393C-0x8001397C, 64 bytes.
 * Names from the prototype SIPHON.MAP. Layout is the PsyQ libgte VECTOR
 * (32-bit x/y/z plus pad); unit length is 4096 (fixed-point 1.0). */
typedef struct {
    long vx, vy, vz, pad;
} VECTOR;

const VECTOR gEGSZeroVector = {0, 0, 0, 0};
const VECTOR gEGSUnitVectorX = {4096, 0, 0, 0};
const VECTOR gEGSUnitVectorY = {0, 4096, 0, 0};
const VECTOR gEGSUnitVectorZ = {0, 0, 4096, 0};