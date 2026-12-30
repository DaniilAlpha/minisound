part of "minisound_ffi.dart";

final class FfiEngine implements PlatformEngine {
  FfiEngine._() : _self = _binds.engine_alloc() {
    if (_self == nullptr) throw MinisoundPlatformOutOfMemoryException();
  }

  final Pointer<c.Engine> _self;

  @override
  Future<void> init(int periodMs) async {
    final r = _binds.engine_init(_self, periodMs);
    if (r != c.Result.Ok) {
      throw MinisoundPlatformException("Failed to init the engine (code: $r).");
    }
  }

  @override
  void dispose() {
    _binds.engine_uninit(_self);
    _binds.engine_dealloc(_self);
  }

  @override
  void start() {
    final r = _binds.engine_start(_self);
    if (r != c.Result.Ok) {
      throw MinisoundPlatformException(
          "Failed to start the engine (code: $r).");
    }
  }

  @override
  Future<FfiEncodedSound> loadSound(TypedData data) async {
    final sound = _binds.sound_alloc();
    if (sound == nullptr) throw MinisoundPlatformOutOfMemoryException();

    final dataLength = data.lengthInBytes;
    final dataPtr = malloc.allocate<Uint8>(dataLength);
    if (dataPtr == nullptr) {
      _binds.sound_dealloc(sound);
      throw MinisoundPlatformOutOfMemoryException();
    }

    dataPtr.copy(data);

    final r = _binds.engine_load_sound(_self, sound, dataPtr, dataLength);
    if (r != c.Result.Ok) {
      malloc.free(dataPtr);
      _binds.sound_dealloc(sound);
      throw MinisoundPlatformException("Failed to load a sound (code: $r).");
    }

    return FfiEncodedSound._(sound, data: dataPtr);
  }

  @override
  FfiWaveformSound generateWaveform() {
    final sound = _binds.sound_alloc();
    if (sound == nullptr) throw MinisoundPlatformOutOfMemoryException();

    final r = _binds.engine_generate_waveform(_self, sound);
    if (r != c.Result.Ok) {
      _binds.sound_dealloc(sound);
      throw MinisoundPlatformException("Failed to load a sound (code: $r).");
    }

    return FfiWaveformSound._(sound);
  }

  @override
  FfiNoiseSound generateNoise(NoiseType type) {
    final sound = _binds.sound_alloc();
    if (sound == nullptr) throw MinisoundPlatformOutOfMemoryException();

    final r = _binds.engine_generate_noise(_self, sound, type.toC());
    if (r != c.Result.Ok) {
      _binds.sound_dealloc(sound);
      throw MinisoundPlatformException("Failed to load a sound (code: $r).");
    }

    return FfiNoiseSound._(sound, type);
  }

  @override
  FfiPulseSound generatePulse() {
    final sound = _binds.sound_alloc();
    if (sound == nullptr) throw MinisoundPlatformOutOfMemoryException();

    final r = _binds.engine_generate_pulse(_self, sound);
    if (r != c.Result.Ok) {
      _binds.sound_dealloc(sound);
      throw MinisoundPlatformException("Failed to load a sound (code: $r).");
    }

    return FfiPulseSound._(sound);
  }
}

extension on WaveformType {
  c.WaveformType toC() => switch (this) {
        WaveformType.sine => c.WaveformType.WAVEFORM_TYPE_SINE,
        WaveformType.square => c.WaveformType.WAVEFORM_TYPE_SQUARE,
        WaveformType.triangle => c.WaveformType.WAVEFORM_TYPE_TRIANGLE,
        WaveformType.sawtooth => c.WaveformType.WAVEFORM_TYPE_SAWTOOTH,
      };
}

extension on c.WaveformType {
  WaveformType toDart() => switch (this) {
        c.WaveformType.WAVEFORM_TYPE_SINE => WaveformType.sine,
        c.WaveformType.WAVEFORM_TYPE_SQUARE => WaveformType.square,
        c.WaveformType.WAVEFORM_TYPE_TRIANGLE => WaveformType.triangle,
        c.WaveformType.WAVEFORM_TYPE_SAWTOOTH => WaveformType.sawtooth,
      };
}

extension on NoiseType {
  c.NoiseType toC() => switch (this) {
        NoiseType.white => c.NoiseType.NOISE_TYPE_WHITE,
        NoiseType.pink => c.NoiseType.NOISE_TYPE_PINK,
        NoiseType.brownian => c.NoiseType.NOISE_TYPE_BROWNIAN,
      };
}
