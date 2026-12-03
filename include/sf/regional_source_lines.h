#ifndef SF_REGIONAL_SOURCE_LINES_H
#define SF_REGIONAL_SOURCE_LINES_H
/* Assertion line numbers observed in the Japanese and PAL executables.
 * Their intrface.c had four more lines before these assertions than the
 * US 1.0 file (2847->2851, 3149->3153); the generated code is otherwise identical. */
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_S)
#define SF_INTRFACE_LINE(n) ((n) + 4)
#else
#define SF_INTRFACE_LINE(n) (n)
#endif
#endif