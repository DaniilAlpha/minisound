#ifndef RECORDER_H
#define RECORDER_H

#include <stdbool.h>
#include <stdint.h>

#include <result.h>

#include "audio_common.h"
#include "export.h"
#include "rec.h"

typedef struct Recorder Recorder;
typedef void RecorderOnDataFn(size_t pos, uint8_t *data, size_t data_size);

EXPORT Recorder *recorder_alloc(size_t max_rec_count);
EXPORT Result recorder_init(Recorder *self, uint32_t period_ms);
EXPORT void recorder_uninit(Recorder *self);
EXPORT void recorder_dealloc(Recorder *self);

EXPORT bool recorder_get_is_recording(Recorder const *self, Rec const *rec);

EXPORT Result recorder_start(Recorder *self);

EXPORT Result recorder_save_rec(
    Recorder *self,
    Rec *rec,
    AudioEncoding encoding,
    SampleFormat sample_format,
    uint32_t channel_count,
    uint32_t sample_rate,

    uint8_t **data_ptr,
    size_t *data_size_ptr
);
EXPORT Result recorder_resume_rec(Recorder *self, Rec *rec);
EXPORT Result recorder_pause_rec(Recorder *self, Rec const *rec);

#endif
