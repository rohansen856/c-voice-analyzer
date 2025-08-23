#ifndef AUDIO_SYNTHESIS_H
#define AUDIO_SYNTHESIS_H

#include "synthesis_types.h"
#include <math.h>
#include <stdio.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

typedef struct {
    float *samples;
    size_t length;
    int sample_rate;
} SynthesizedAudio;

typedef struct {
    float phase;
    float prev_freq;
    float envelope_state;
} SynthesisState;

SynthesizedAudio* synthesize_from_features(const AudioFeatures *features, int sample_rate);
float generate_harmonic_tone(float frequency, float phase, int harmonics);
float apply_formant_filter(float input, const float *formants, float sample_rate);
void write_wav_file(const char *filename, const SynthesizedAudio *audio);
void free_synthesized_audio(SynthesizedAudio *audio);
float interpolate_frequency(float current, float target, float smoothing_factor);

#endif