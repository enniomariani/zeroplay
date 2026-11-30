#ifndef DEMUX_H
#define DEMUX_H

#include <libavformat/avformat.h>
#include "queue.h"

typedef struct {
    AVFormatContext *fmt_ctx;
    int              video_stream_idx;
    int              audio_stream_idx;
    int              subtitle_stream_idx;  /* -1 if none */
    int64_t          duration_us;          /* total file duration in microseconds */
    int              loop_seamless;        /* 1 = loop actual video seamlessly */

    int64_t          video_rebase;      /* rebase-values for seamless looping if audio duration != video-duration */
    int64_t          video_frame_ticks; /* fallback duration for a video packet when the container leaves pkt->duration unset */
    int64_t          audio_rebase;
    int64_t          sub_rebase;

    int64_t         seek_drop_audio_before_us;
    int64_t         seek_drop_subs_before_us;
    int64_t         audio_start_us;    /* raw→file-relative offset, audio stream */
    int64_t         subs_start_us;     /* same, subtitle stream */
    AVRational      audio_tb;
    AVRational      subs_tb;

    Queue           *video_queue;
    Queue           *audio_queue;
    Queue           *subtitle_queue;       /* NULL = drop subtitle packets */
} DemuxContext;

int  demux_open(DemuxContext *ctx, const char *filename,
                Queue *video_queue, Queue *audio_queue,
                int64_t hls_max_bandwidth, int separate_audio);
void demux_run(DemuxContext *ctx);
int  demux_seek(DemuxContext *ctx, int64_t target_us, int preroll);
int  demux_next_chapter(DemuxContext *ctx, int64_t current_us, int64_t *target_us);
int  demux_prev_chapter(DemuxContext *ctx, int64_t current_us, int64_t *target_us);
int  demux_has_subtitles(DemuxContext *ctx);  /* 1 if embedded subtitle stream found */
int64_t demux_stream_start_us(const AVStream *st, const AVFormatContext *fmt);
void demux_close(DemuxContext *ctx);

#endif
