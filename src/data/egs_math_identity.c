/* EGS math identity matrix: retail .rdata 0x8001390C, 32 bytes.
 * Name from the prototype SIPHON.MAP (gEGSMathIdentityMatrix). The layout is the
 * PsyQ libgte MATRIX (3x3 fixed-point 1.3.12 rotation plus translation). The map
 * gives this symbol a 48-byte span; the trailing 16 zero bytes are not claimed
 * here and stay unmatched until their owner is known. */
typedef struct {
    short m[3][3];
    long t[3];
} MATRIX;

const MATRIX gEGSMathIdentityMatrix = {
    {{4096, 0, 0}, {0, 4096, 0}, {0, 0, 4096}},
    {0, 0, 0}
};