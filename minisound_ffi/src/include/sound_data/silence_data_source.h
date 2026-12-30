#ifndef SILENCE_DATA_SOURCE_H
#define SILENCE_DATA_SOURCE_H

#include <miniaudio.h>
#include <result.h>

typedef struct SilenceDataSourceConfig {
    ma_format format;
    ma_uint32 sample_rate;
    ma_uint32 channel_count;

    ma_uint64 len_frames;
} SilenceDataSourceConfig;

SilenceDataSourceConfig silence_data_source_config(
    ma_format format,
    ma_uint32 sample_rate,
    ma_uint32 channel_count,

    ma_uint64 len_frames
);

typedef struct SilenceDataSource {
    ma_data_source_base _ds;

    SilenceDataSourceConfig _config;
    ma_uint64 _pos_frames;
} SilenceDataSource;

Result silence_data_source_init(SilenceDataSource *self, SilenceDataSourceConfig const *config);
void silence_data_source_uninit(SilenceDataSource *self);

#endif
