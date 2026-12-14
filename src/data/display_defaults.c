/* The setter packs the base into the upper halfword and shift into the lower. */
int gFlashlightShift = (6 << 16) | 14;
int gFlashlightIntensity = 80;
int gFlashIntensity[1] = {110};
unsigned int gAmbientLight = (15 << 16) | (15 << 8) | 15;
unsigned int gCollidePolys = 0;
