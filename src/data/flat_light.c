/* Zero GsF_LIGHT (direction 0,0,0 and colour 0,0,0). The two bone-facing display routines
   pass it to GsSetFlatLight(2, ...) to switch flat light 2 off. The 12 zero bytes after it
   stay opaque target-only data; nothing observed reads them. */
typedef struct SfFlatLight {
    long vx, vy, vz;
    unsigned char r, g, b;
} SfFlatLight;

SfFlatLight SfFlatLightOff = {0};
