/* MOVIE.OVL routines reconstructed from the US retail overlay (load 0x8013D630), paired by opcode
 * shape with their Nov 11 1998 prototype counterparts in MrSapps/UnfilteredSyphon (upstream 8950f27;
 * used with the author's permission via Discord, per the user; see docs/UPSTREAM.md) as orientation.
 * Retail decides: bodies follow the retail disassembly where it differs from the prototype.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. Original translation
 * unit, types and most names are unknown: prototype MAP names are used where the prototype has one,
 * other names are authored. */
#include "sf/overlay_movie.h"

#ifdef SF_PS1_MATCHING
/* MOVIE 0x8013D8E8; authored name (header call boundary MovieSetupDecode); prototype static func_80137A98 (decode buffer and slice setup). */
sint32 MovieSetupDecode(sint32 size, sint32 x, sint32 y, sint32 buf, sint32 bufSize, sint32 numDecode, sint32 trueColor, void *rect, void *slice, void *slices, void *sliceSize, void *decode, void *decodeSize)
{
    struct SfMovieStHeader { uint16 id; uint16 type; uint16 sectorOffset; uint16 sectorCount; uint32 frame; uint32 frameSize; uint16 width; uint16 height; };
    struct SfMovieDrawEnv { SfMovieRect clip; };
    extern char sf_movie_source_file[];
    struct SfMovieDrawEnv *env;
    SfMovieRect clip;
    sint32 n;

    EGSDeviceGraphicsGetDrawingEnvironment((uint32_t *)&env);
    clip = env->clip;
    ((SfMovieRect *)rect)->w = ((((struct SfMovieStHeader *)size)->width < ((0 > clip.w - x) ? 0 : clip.w - x)) ? ((struct SfMovieStHeader *)size)->width : ((0 > clip.w - x) ? 0 : clip.w - x));
    {
        sint32 w = ((SfMovieRect *)rect)->w;

        if (trueColor == 1) {
            ((SfMovieRect *)rect)->w = w * 24 / 16;
        } else {
            ((SfMovieRect *)rect)->w = w;
        }
    }
    ((SfMovieRect *)rect)->h = ((((struct SfMovieStHeader *)size)->height < ((0 > clip.h - y) ? 0 : clip.h - y)) ? ((struct SfMovieStHeader *)size)->height : ((0 > clip.h - y) ? 0 : clip.h - y));
    ((SfMovieRect *)slice)->w = 16;
    if (trueColor == 1) {
        ((SfMovieRect *)slice)->w = 24;
    } else {
        ((SfMovieRect *)slice)->w = ((SfMovieRect *)slice)->w;
    }
    ((SfMovieRect *)slice)->h = ((SfMovieRect *)rect)->h / 16 * 16;
    {
        sint32 hh = ((struct SfMovieStHeader *)size)->height;

        if (trueColor == 1) {
            *(sint32 *)sliceSize = hh * 12;
        } else {
            *(sint32 *)sliceSize = hh * 8;
        }
    }
    if (!(buf != 0)) EGSDebugAssert(1, 0, sf_movie_source_file, 214);
    for (n = 0; n < 2; n++) {
        ((sint32 *)slices)[n] = buf;
        bufSize -= *(sint32 *)sliceSize * 4;
        buf += *(sint32 *)sliceSize * 4;
        if (bufSize < 0) {
            MovieClose();
            return 0x1F;
        }
    }
    *(sint32 *)decodeSize = ((struct SfMovieStHeader *)size)->sectorCount * 1710;
    for (n = 0; n < numDecode; n++) {
        ((sint32 *)decode)[n] = buf;
        bufSize -= *(sint32 *)decodeSize * 4;
        buf += *(sint32 *)decodeSize * 4;
        if (bufSize < 0) {
            MovieClose();
            return 0x1F;
        }
    }
    return 0;
}

/* MOVIE 0x8013E28C; prototype MAP name MovieOpen (prototype 0x8013842C). */
sint32 MovieOpen(char *path, sint32 x, sint32 y, sint32 lastFrame, void (*done)(void), uint8 *buf, sint32 bufSize)
{
    extern void (*sf_movie_done_callback)(void);
    extern sint32 sf_movie_ring_buffer;
    extern sint32 sf_movie_ring_sectors;
    extern char sf_movie_source_file[];
    extern void DecDCTvlcBuild(uint32 *table);
    extern void StSetRing(uint32 *ring, sint32 size);
    extern void StSetStream(sint32 mode, sint32 start, sint32 end, void *a, void *b);
    extern void MovieOutCallback(void);
    sint32 err;
    sint32 ringSize;

    if (path == 0) {
        return 1;
    }
    if (EGSFileOpen(path, (uint32 *)&sf_movie_file) != 0) {
        return 5;
    }
    sf_movie_vlc_table = (sint32)(buf + bufSize);
    if (x < 0 || y < 0) {
        return 1;
    }
    if (sf_movie_open) {
        err = (sint32)MovieClose();
        if (err != 0) {
            MovieClose();
            return err;
        }
    }
    sf_movie_word_801419E4 = x;
    sf_movie_word_801419E8 = y;
    sf_movie_stream_end = lastFrame;
    if (lastFrame <= 0) {
        sf_movie_stream_end = -1;
    }
    sf_movie_done_callback = done;
    sf_movie_word_801419F4 = (sint32)buf;
    sf_movie_word_801419F8 = bufSize;
    sf_movie_buffer_index = 0;
    sf_movie_flag_80141A28 = 1;
    sf_movie_flag_80141A29 = 1;
    sf_movie_frame_done = 1;
    sf_movie_flag_80141A2B = 0;
    sf_movie_paused = 0;
    sf_movie_unpause_request = 1;
    EGSDeviceGraphicsGetColorMode(&sf_movie_mode_80141A30);
    if (sf_movie_word_801419F4 == 0) {
        EGSDebugAssert(1, 0, sf_movie_source_file, 519);
    }
    DecDCTvlcBuild((uint32 *)sf_movie_vlc_table);
    sf_movie_ring_buffer = sf_movie_word_801419F4;
    ringSize = sf_movie_ring_sectors << 11;
    sf_movie_word_801419F4 = sf_movie_word_801419F4 + ringSize;
    sf_movie_word_801419F8 -= ringSize;
    if (sf_movie_word_801419F8 < 0) {
        MovieClose();
        return 0x1F;
    }
    StSetRing((uint32 *)sf_movie_ring_buffer, sf_movie_ring_sectors);
    StClearRing();
    StSetStream(sf_movie_mode_80141A30 == 1, 1, sf_movie_stream_end, 0, 0);
    DecDCTReset(0);
    DecDCToutCallback((void *)MovieOutCallback);
    sf_movie_open = 1;
    return 0;
}

/* MOVIE 0x8013E578; prototype MAP name MoviePlayNextFrame (prototype 0x80138718). */
sint32 MoviePlayNextFrame(void)
{
    extern void (*sf_movie_done_callback)(void);
    extern uint8 sf_movie_flag_80141A2D;
    extern sint32 MovieReadFrame(void);
    extern sint32 MovieStartFrame(void);
    extern sint32 MovieWaitTillFinishDrawFrame(void);
    sint32 err;
    sint32 tries;

    if (!sf_movie_open) {
        return 0x1C;
    }
    if (sf_movie_unpause_request && !sf_movie_paused) {
        err = (sint32)MovieRestartStream();
        if (err != 0) {
            goto fail;
        }
        sf_movie_unpause_request = 0;
    }
    if (sf_movie_flag_80141A29 && !sf_movie_paused) {
        tries = 0;
        while (1) {
            sf_movie_flag_80141A2B = 0;
            err = MovieReadFrame();
            if (err != 0) {
                goto fail;
            }
            if (!sf_movie_flag_80141A2B) {
                break;
            }
            err = MovieStreamStart(sf_movie_file);
            if (err != 0) {
                goto fail;
            }
            err = (sint32)MovieRestartStream();
            if (err != 0) {
                goto fail;
            }
            tries++;
            if (!sf_movie_flag_80141A2B) {
                break;
            }
            if (tries >= 10) {
                return 4;
            }
        }
        sf_movie_flag_80141A29 = 0;
        sf_movie_flag_80141A28 = 0;
    }
    err = MovieStartFrame();
    if (err != 0) {
        goto fail;
    }
    if (!sf_movie_paused) {
        err = MovieReadFrame();
        if (err != 0) {
            goto fail;
        }
    }
    err = MovieWaitTillFinishDrawFrame();
    if (err != 0) {
        goto fail;
    }
    if (sf_movie_flag_80141A2B) {
        err = MovieWaitTillFinishDrawFrame();
        if (err != 0) {
            goto fail;
        }
        err = (sint32)MovieRewind();
        if (err != 0) {
            goto fail;
        }
        if (!sf_movie_flag_80141A2D) {
            err = (sint32)MoviePause();
            if (err != 0) {
                goto fail;
            }
        }
        sf_movie_flag_80141A2B = 0;
        if (sf_movie_done_callback != 0 && !sf_movie_flag_80141A2D) {
            sf_movie_done_callback = 0;
            MovieClose();
        }
    }
    return 0;
fail:
    MovieClose();
    return err;
}

/* MOVIE 0x8013E7BC; prototype MAP name MovieWaitTillFinishDrawFrame (prototype 0x8013895C). */
sint32 MovieWaitTillFinishDrawFrame(void)
{
    extern uint8 sf_movie_open;
    extern uint8 sf_movie_frame_done;
    uint32 i = 0;

    if (!sf_movie_open) {
        return 0x1C;
    }
    if (sf_movie_frame_done) {
        return 0;
    }
    do {
    } while (i++ <= 1000000 && !sf_movie_frame_done);
    if (!sf_movie_frame_done) {
        sf_movie_frame_done = 1;
        return 0x27;
    }
    return 0;
}

/* MOVIE 0x8013E950; prototype MAP name EGSMovieWaitTillFinishDrawFrame (prototype 0x80138AF0); same body as MovieWaitTillFinishDrawFrame but a separate routine of the linked overlay. */
sint32 EGSMovieWaitTillFinishDrawFrame(void)
{
    extern uint8 sf_movie_open;
    extern uint8 sf_movie_frame_done;
    uint32 i = 0;

    if (!sf_movie_open) {
        return 0x1C;
    }
    if (sf_movie_frame_done) {
        return 0;
    }
    do {
    } while (i++ <= 1000000 && !sf_movie_frame_done);
    if (!sf_movie_frame_done) {
        sf_movie_frame_done = 1;
        return 0x27;
    }
    return 0;
}

/* MOVIE 0x8013DBD0; authored name (header call boundary MovieGetStreamFrame); prototype static func_80137D80 (next stream frame). Needs the reviewed --expand-div (divu trap). */
sint32 MovieGetStreamFrame(uint32 **frame, sint32 *size)
{
    struct SfMovieStHeader { uint16 id; uint16 type; uint16 sectorOffset; uint16 sectorCount; uint32 frame; uint32 frameSize; uint16 width; uint16 height; };
    extern uint32 sf_movie_current_frame;
    extern uint32 sf_movie_last_frame;
    extern uint32 sf_movie_previous_frame;
    extern sint32 StGetNext(uint32 **addr, sint32 *header);
    uint32 limit = 300000;
    uint32 tries;
    sint32 ret;
    uint32 f;

    if (sf_movie_previous_frame == sf_movie_last_frame && !sf_movie_flag_80141A28) {
        sf_movie_flag_80141A2B = 1;
    }
    if (sf_movie_flag_80141A2B) {
        f = 0;
    } else {
        ret = 1;
        tries = 0;
        do {
        } while (tries++ < limit && (ret = StGetNext(frame, size)) == 1);
        if (ret == 1 || (*(struct SfMovieStHeader **)size)->type != 0x8001 || (*(struct SfMovieStHeader **)size)->sectorOffset != 0) {
            sf_movie_flag_80141A2B = 1;
        }
        if (sf_movie_flag_80141A2B) {
            f = 0;
        } else {
            if (!sf_movie_flag_80141A28) {
                uint32 g = (*(struct SfMovieStHeader **)size)->frame;

                if (sf_movie_last_frame < g || sf_movie_previous_frame >= g) {
                    sf_movie_flag_80141A2B = 1;
                }
            } else if (sf_movie_stream_end > 0) {
                sf_movie_last_frame = sf_movie_stream_end;
            } else {
                sf_movie_last_frame = ((uint32 *)sf_movie_file)[1] / ((*(struct SfMovieStHeader **)size)->sectorCount << 11);
            }
            f = sf_movie_flag_80141A2B ? 0 : (*(struct SfMovieStHeader **)size)->frame;
        }
    }
    sf_movie_previous_frame = f;
    sf_movie_current_frame = f;
    return 0;
}

/* MOVIE 0x8013DF00: output callback registered by MovieOpen. */
void MovieOutCallback(void)
{
    extern sint32 StCdIntrFlag;
    extern void StCdInterrupt(void);
    sint32 next;
    SfMovieRect *slice;

    if (sf_movie_mode_80141A30 == 1 && StCdIntrFlag == sf_movie_mode_80141A30) {
        StCdInterrupt();
        StCdIntrFlag = 0;
    }
    if (sf_movie_rect_80142A1C.x + sf_movie_rect_80142A1C.w * 2 <= sf_movie_rect_80142A14.x + sf_movie_rect_80142A14.w) {
        DecDCTout(sf_movie_out_buffers[sf_movie_out_index], sf_movie_word_80142A10);
    } else {
        DrawSync(0);
        sf_movie_frame_done = 1;
    }
    /* FORCED: asm_barrier, shaping_local. Snapshot the index before materializing
     * the slice pointer, then keep that pointer across LoadImage. */
    next = sf_movie_out_index;
    __asm__("" : : "r"(next));
    __asm__("" : "=r"(slice) : "0"(&sf_movie_rect_80142A1C));
    next = next == 0;
    sf_movie_out_index = next;
    LoadImage((SfClearRect *)slice, sf_movie_out_buffers[next]);
    slice->x += sf_movie_rect_80142A1C.w;
}

#else
typedef int sf_overlay_movie_counterparts_ps1_only;
#endif
