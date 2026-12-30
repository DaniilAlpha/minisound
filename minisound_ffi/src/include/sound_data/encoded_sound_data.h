#ifndef ENCODED_SOUND_DATA_H
#define ENCODED_SOUND_DATA_H

#include <stdbool.h>
#include <stdint.h>

#include <result.h>

#include "export.h"
#include "sound_data.h"

typedef struct EncodedSoundData EncodedSoundData;

EncodedSoundData *encoded_sound_data_alloc(void);
Result encoded_sound_data_init(EncodedSoundData *self, uint8_t const *data, size_t data_size);
void encoded_sound_data_uninit(EncodedSoundData *self);
void encoded_sound_data_dealloc(EncodedSoundData *self);

EXPORT bool encoded_sound_data_get_is_looped(EncodedSoundData const *self);
EXPORT void encoded_sound_data_set_looped(EncodedSoundData *self, bool value, size_t delay_ms);

SoundData encoded_sound_data_ww_sound_data(EncodedSoundData *self);

#endif
