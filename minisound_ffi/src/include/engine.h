#ifndef ENGINE_H
#define ENGINE_H

#include <stdint.h>

#include <result.h>

#include "export.h"
#include "sound.h"

typedef struct Engine Engine;

EXPORT Engine *engine_alloc(void);
EXPORT Result engine_init(Engine *self, uint32_t period_ms);
EXPORT void engine_uninit(Engine *self);
EXPORT void engine_dealloc(Engine *self);

EXPORT Result engine_start(Engine *self);

EXPORT Result engine_load_sound(Engine *self, Sound *sound, uint8_t const *data, size_t data_size);
EXPORT Result engine_generate_waveform(Engine *self, Sound *sound);
EXPORT Result engine_generate_noise(Engine *self, Sound *sound, NoiseType type);
EXPORT Result engine_generate_pulse(Engine *self, Sound *sound);

#endif
