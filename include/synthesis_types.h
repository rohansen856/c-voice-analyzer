#ifndef SYNTHESIS_TYPES_H
#define SYNTHESIS_TYPES_H

#include <stddef.h>

#define MFCC_COEFFS 13
#define NUM_FORMANTS 3

typedef struct {
    float rms;
    float pitch_hz;
    float spectral_centroid;
    float mfcc[MFCC_COEFFS];
    float formants[NUM_FORMANTS];
} FrameFeatures;

typedef struct {
    FrameFeatures *frames;
    size_t num_frames;
    float frame_duration;
} AudioFeatures;

void free_audio_features(AudioFeatures *features);

#endif