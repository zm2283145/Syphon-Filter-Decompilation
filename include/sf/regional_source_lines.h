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

/* The same releases pass different line numbers to three more assertions.
 * system.c was three lines shorter before SysStatePush/SysStatePop, and
 * egsdev.c 62 lines longer before EGSDeviceControllerRead; all six regional
 * executables agree and the surrounding code is unchanged. */
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_S)
#define SF_SYSTEM_STATE_PUSH_LINE 1527
#define SF_SYSTEM_STATE_POP_LINE 1544
#define SF_EGSDEV_CONTROLLER_READ_LINE 754
#else
#define SF_SYSTEM_STATE_PUSH_LINE 1530
#define SF_SYSTEM_STATE_POP_LINE 1547
#define SF_EGSDEV_CONTROLLER_READ_LINE 692
#endif

/* The Italian executable's EGSDisplayHMDCache asserts ten lines later in
 * egsdisp.c than US 1.0 (2485->2495, 2518->2528); the routine is otherwise
 * identical. The other regional releases have not been checked yet. */
#if defined(SF_VERSION_PAL_I)
#define SF_EGSDISP_HMD_CACHE_MISSING_LINE 2495
#define SF_EGSDISP_HMD_CACHE_NO_ENTRY_LINE 2528
#else
#define SF_EGSDISP_HMD_CACHE_MISSING_LINE 2485
#define SF_EGSDISP_HMD_CACHE_NO_ENTRY_LINE 2518
#endif
#endif