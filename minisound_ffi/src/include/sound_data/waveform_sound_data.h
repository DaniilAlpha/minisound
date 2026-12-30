#ifndef WAVEFORM_SOUND_DATA_H
#define WAVEFORM_SOUND_DATA_H

#include <result.h>

#include "export.h"
#include "sound_data.h"

typedef struct WaveformSoundData WaveformSoundData;
typedef enum WaveformType {
    WAVEFORM_TYPE_SINE,
    WAVEFORM_TYPE_SQUARE,
    WAVEFORM_TYPE_TRIANGLE,
    WAVEFORM_TYPE_SAWTOOTH
} WaveformType;

WaveformSoundData *waveform_sound_data_alloc(void);
Result waveform_sound_data_init(
    WaveformSoundData *self,
    int format,
    uint32_t channels,
    uint32_t sample_rate
);
void waveform_sound_data_uninit(WaveformSoundData *self);
void waveform_sound_data_dealloc(WaveformSoundData *self);

EXPORT WaveformType waveform_sound_data_get_type(WaveformSoundData *self);
EXPORT void waveform_sound_data_set_type(WaveformSoundData *self, WaveformType value);

EXPORT double waveform_sound_data_get_freq(WaveformSoundData *self);
EXPORT void waveform_sound_data_set_freq(WaveformSoundData *self, double value);

SoundData waveform_sound_data_ww_sound_data(WaveformSoundData *self);

#endif
