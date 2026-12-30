#ifndef REC_H
#define REC_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include <result.h>

#include "export.h"
#include "rec_sink/rec_sink.h"

typedef struct Rec Rec;
typedef struct ma_device ma_device;

EXPORT Rec *rec_alloc(void);
Result rec_init(Rec *self, RecSink rec_sink, ma_device *device);
EXPORT void rec_uninit(Rec *self);
EXPORT void rec_dealloc(Rec *self);

Result rec_write_raw(Rec *self, uint8_t const *data, size_t data_len_frames);
EXPORT Result rec_end(Rec *self);

#endif
