#ifndef SF_REGIONAL_SOURCE_LINES_H
#define SF_REGIONAL_SOURCE_LINES_H

/* Independently observed PAL system and NPC assertion lines; the Japanese
 * SfSysStateApply and NPCObjDispatch pass the same lines. */
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
#define SF_STATE_APPLY_LINE 1459
#define SF_STATE_APPLY_DEFAULT_LINE 1464
#define SF_NPC_DISPATCH_LINE 5471
#else
#define SF_STATE_APPLY_LINE 1462
#define SF_STATE_APPLY_DEFAULT_LINE 1467
#define SF_NPC_DISPATCH_LINE 5470
#endif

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

/* The Italian and Japanese executables' EGSDisplayHMDCache asserts ten lines
 * later in egsdisp.c than US 1.0 (2485->2495, 2518->2528); the routine is
 * otherwise identical. The other PAL releases have not been checked yet. */
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I)
#define SF_EGSDISP_HMD_CACHE_MISSING_LINE 2495
#define SF_EGSDISP_HMD_CACHE_NO_ENTRY_LINE 2528
#else
#define SF_EGSDISP_HMD_CACHE_MISSING_LINE 2485
#define SF_EGSDISP_HMD_CACHE_NO_ENTRY_LINE 2518
#endif

/* EGSDisplayPacketAreaMalloc's two asserts sit ten lines later in the
 * Italian and Japanese egsdisp.c as well (2107->2117, 2108->2118). */
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I)
#define SF_EGSDISP_PACKET_AREA_SIZE_LINE 2117
#define SF_EGSDISP_PACKET_AREA_FULL_LINE 2118
#else
#define SF_EGSDISP_PACKET_AREA_SIZE_LINE 2107
#define SF_EGSDISP_PACKET_AREA_FULL_LINE 2108
#endif

/* Further Italian assertion lines: SysExeTickQueueTimer (system.c 1967->1968),
 * TextAddMarker (text.c 2087->2038) and DoorLiftMoveUpdate (pickup.c
 * 2361->2354). Each routine is otherwise identical to US 1.0. */
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I)
#define SF_SYSTEM_TICK_QUEUE_TIMER_LINE 1968
#else
#define SF_SYSTEM_TICK_QUEUE_TIMER_LINE 1967
#endif
/* Japan passes the Italian TextAddMarker and DoorLiftMoveUpdate lines. */
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I)
#define SF_TEXT_ADD_MARKER_LINE 2038
#define SF_PICKUP_DOOR_LIFT_MOVE_LINE 2354
#else
#define SF_TEXT_ADD_MARKER_LINE 2087
#define SF_PICKUP_DOOR_LIFT_MOVE_LINE 2361
#endif

/* EGSDeviceControllerGetStatus's invalid-port assert (egsdev.c 718->780);
 * Japan passes the Italian line. */
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I)
#define SF_EGSDEV_CONTROLLER_GET_STATUS_LINE 780
#else
#define SF_EGSDEV_CONTROLLER_GET_STATUS_LINE 718
#endif

/* Save-continue assertion lines in the Italian save.c: iSaveCreateContinue
 * (351->352, 352->353, 366->367, 397->398) and SaveRestoreContinue
 * (513->514, 514->515, 547->548). Both routines are otherwise identical
 * to US 1.0. */
/* Japan passes the Italian lines in both routines. */
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I)
#define SF_SAVE_CREATE_CONTINUE_LINE_A 352
#define SF_SAVE_CREATE_CONTINUE_LINE_B 353
#define SF_SAVE_CREATE_CONTINUE_LINE_C 367
#define SF_SAVE_CREATE_CONTINUE_LINE_D 398
#define SF_SAVE_RESTORE_CONTINUE_LINE_A 514
#define SF_SAVE_RESTORE_CONTINUE_LINE_B 515
#define SF_SAVE_RESTORE_CONTINUE_LINE_C 548
#else
#define SF_SAVE_CREATE_CONTINUE_LINE_A 351
#define SF_SAVE_CREATE_CONTINUE_LINE_B 352
#define SF_SAVE_CREATE_CONTINUE_LINE_C 366
#define SF_SAVE_CREATE_CONTINUE_LINE_D 397
#define SF_SAVE_RESTORE_CONTINUE_LINE_A 513
#define SF_SAVE_RESTORE_CONTINUE_LINE_B 514
#define SF_SAVE_RESTORE_CONTINUE_LINE_C 547
#endif

/* SysInitSound's sound-hog block-count assert (sound.c 449->454). The rest of the
 * Italian routine is identical to US 1.0. Japan passes the Italian line. */
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I)
#define SF_SYS_INIT_SOUND_LINE 454
#else
#define SF_SYS_INIT_SOUND_LINE 449
#endif
#endif