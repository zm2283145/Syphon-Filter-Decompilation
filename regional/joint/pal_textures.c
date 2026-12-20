/* The published gMultiTextures extent also holds the bullet indices,
 * compass rectangles and eight interface animation counters. Names with
 * address suffixes are US linker labels and acquire PAL bindings at link. */
#if defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || \
    defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_S)
typedef struct {
    unsigned char bytes[44];
} SpriteRecord;

typedef struct {
    short count, pad;
    char **names;
    SpriteRecord *textures;
} TextureSet;

typedef struct {
    short x, y, w, h;
} CompassRect;

extern char *D_8010C228[], *D_8010C1E8[], *D_8010C1B8[], *D_8010C158[], *D_8010C198[];
extern SpriteRecord sf_bullet_textures[], D_8011A708[], D_8011A4F8[], D_8011A0D8[], D_8011A398[];

#define MARK(x, y, w, h) { (x), (y) + 8, (w), (h) }
#define EMPTY { 0, 0, 0, 0 }

struct {
    TextureSet sets[5];
    int bullet_ids[26];
    CompassRect directions[8][2];
    int mode_steps[8];
} gMultiTextures = {
    {
        { 6, 0, D_8010C228, sf_bullet_textures },
        { 16, 0, D_8010C1E8, D_8011A708 },
        { 12, 0, D_8010C1B8, D_8011A4F8 },
        { 16, 0, D_8010C158, D_8011A0D8 },
        { 8, 0, D_8010C198, D_8011A398 }
    },
    { 0, 0, 1, 0, 0, 5, 5, 0, 0, 0, 5, 2, 3, 0, 0, 0, 0, 0, 2, 0, 4, 5, 5, 0, 0, 0 },
    {
        { MARK(-129, 72, 3, 16), EMPTY },
        { MARK(-139, 60, 13, -2), MARK(-129, 60, 3, 8) },
        { MARK(-163, 60, 20, -2), EMPTY },
        { MARK(-180, 60, 13, -2), MARK(-177, 60, -3, 8) },
        { MARK(-177, 72, -3, 16), EMPTY },
        { MARK(-180, 100, 13, 2), MARK(-177, 100, -3, -8) },
        { MARK(-163, 100, 20, 2), EMPTY },
        { MARK(-139, 100, 13, 2), MARK(-129, 100, 3, -8) }
    },
    { -1, -1, -1, -1, -1, -1, -1, -1 }
};
#else
#error This compass layout belongs to PAL.
#endif
