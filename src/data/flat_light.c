/* Zero GsF_LIGHT (direction 0,0,0 and colour 0,0,0). The two bone-facing display routines
   pass it to GsSetFlatLight(2, ...). In the US SDK copy (0x800E95D4) the zero direction
   normalises to length 0, so the call returns -1 before it changes light 2; despite the
   name, the call does not switch the light off. The 12 zero bytes after it stay opaque
   target-only data; nothing observed reads them. */
typedef struct SfFlatLight {
    long vx, vy, vz;
    unsigned char r, g, b;
} SfFlatLight;

SfFlatLight SfFlatLightOff = {0};
