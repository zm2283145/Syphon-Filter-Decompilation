/* The PAL camera initializer passes the pointer and the adjacent display
 * rectangle as two arguments. The original US label covers both. */
#if defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || \
    defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_S)
extern char D_8011844C[];

struct {
    char *camera;
    short x, y;
    short width, height;
} gCamera = { D_8011844C, 0, 0, 384, 256 };
#else
#error This display rectangle belongs to the PAL joint links.
#endif
