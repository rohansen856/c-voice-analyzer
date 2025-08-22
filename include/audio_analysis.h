#ifndef AUDIO_ANALYSIS_H
#define AUDIO_ANALYSIS_H

#include "audio_reader.h"
#include <aubio/aubio.h>
#include <fftw3.h>
#define _USE_MATH_DEFINES
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define FRAME_SIZE 1024
#define HOP_SIZE 512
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

float calculate_rms(const float *frame, size_t frame_size);
float detect_pitch_autocorr(const float *frame, size_t frame_size, int sample_rate);
float calculate_spectral_centroid(const float *frame, size_t frame_size, int sample_rate);
void calculate_mfcc(const float *frame, size_t frame_size, int sample_rate, float *mfcc);
void estimate_formants(const float *frame, size_t frame_size, int sample_rate, float *formants);
AudioFeatures* analyze_audio(const AudioData *audio);
void free_audio_features(AudioFeatures *features);

#endif