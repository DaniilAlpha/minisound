#ifndef ENCODED_REC_SINK_H
#define ENCODED_REC_SINK_H

#include <stdbool.h>
#include <stdint.h>

#include <result.h>

#include "audio_common.h"
#include "rec_sink.h"

typedef struct EncodedRecSink EncodedRecSink;

EncodedRecSink *encoded_rec_sink_alloc(void);
Result encoded_rec_sink_init(
    EncodedRecSink *self,
    AudioEncoding encoding,
    SampleFormat sample_format,
    uint32_t channel_count,
    uint32_t sample_rate,

    uint8_t **data_ptr,
    size_t *data_size_ptr
);
void encoded_rec_sink_uninit(EncodedRecSink *self);
void encoded_rec_sink_dealloc(EncodedRecSink *self);

RecSink encoded_rec_sink_ww_rec_sink(EncodedRecSink *self);

#endif
