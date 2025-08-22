#ifndef RESAMPLER_H
#define RESAMPLER_H

#include "audio_reader.h"
#define _USE_MATH_DEFINES
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define TARGET_SAMPLE_RATE 44100

AudioData* resample_audio(const AudioData *input, int target_rate);
float sinc(float x);
AudioData* linear_interpolation_resample(const AudioData *input, int target_rate);

#endif