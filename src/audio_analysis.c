#include "audio_analysis.h"
#include <string.h>
#include <stdlib.h>

float calculate_rms(const float *frame, size_t frame_size) {
    float sum = 0.0f;
    for (size_t i = 0; i < frame_size; i++) {
        sum += frame[i] * frame[i];
    }
    return sqrtf(sum / frame_size);
}

float detect_pitch_autocorr(const float *frame, size_t frame_size, int sample_rate) {
    float *autocorr = malloc(frame_size * sizeof(float));

    for (size_t lag = 0; lag < frame_size; lag++) {
        autocorr[lag] = 0.0f;
        for (size_t i = 0; i < frame_size - lag; i++) {
            autocorr[lag] += frame[i] * frame[i + lag];
        }
    }

    float max_val = 0.0f;
    size_t max_lag = 0;
    size_t min_lag = sample_rate / 800;
    size_t max_search_lag = sample_rate / 80;

    for (size_t lag = min_lag; lag < max_search_lag && lag < frame_size; lag++) {
        if (autocorr[lag] > max_val) {
            max_val = autocorr[lag];
            max_lag = lag;
        }
    }

    free(autocorr);

    if (max_lag == 0) return 0.0f;
    return (float)sample_rate / (float)max_lag;
}

float calculate_spectral_centroid(const float *frame, size_t frame_size, int sample_rate) {
    fftwf_complex *fft_out = fftwf_malloc(sizeof(fftwf_complex) * (frame_size/2 + 1));
    float *fft_in = fftwf_malloc(sizeof(float) * frame_size);

    memcpy(fft_in, frame, frame_size * sizeof(float));

    fftwf_plan plan = fftwf_plan_dft_r2c_1d(frame_size, fft_in, fft_out, FFTW_ESTIMATE);
    fftwf_execute(plan);

    float weighted_sum = 0.0f;
    float magnitude_sum = 0.0f;

    for (size_t i = 0; i < frame_size/2 + 1; i++) {
        float magnitude = sqrtf(fft_out[i][0] * fft_out[i][0] + fft_out[i][1] * fft_out[i][1]);
        float frequency = (float)i * sample_rate / frame_size;

        weighted_sum += frequency * magnitude;
        magnitude_sum += magnitude;
    }

    fftwf_destroy_plan(plan);
    fftwf_free(fft_in);
    fftwf_free(fft_out);

    return magnitude_sum > 0 ? weighted_sum / magnitude_sum : 0.0f;
}

void calculate_mfcc(const float *frame, size_t frame_size, int sample_rate, float *mfcc) {
    const int num_mel_filters = 26;
    const int num_fft_bins = frame_size / 2 + 1;

    fftwf_complex *fft_out = fftwf_malloc(sizeof(fftwf_complex) * num_fft_bins);
    float *fft_in = fftwf_malloc(sizeof(float) * frame_size);

    memcpy(fft_in, frame, frame_size * sizeof(float));

    for (size_t i = 0; i < frame_size; i++) {
        fft_in[i] *= 0.54f - 0.46f * cosf(2.0f * M_PI * i / (frame_size - 1));
    }

    fftwf_plan plan = fftwf_plan_dft_r2c_1d(frame_size, fft_in, fft_out, FFTW_ESTIMATE);
    fftwf_execute(plan);

    float *power_spectrum = malloc(num_fft_bins * sizeof(float));
    for (int i = 0; i < num_fft_bins; i++) {
        power_spectrum[i] = fft_out[i][0] * fft_out[i][0] + fft_out[i][1] * fft_out[i][1];
    }

    float mel_filters[num_mel_filters];
    for (int i = 0; i < num_mel_filters; i++) {
        mel_filters[i] = 0.0f;
        for (int j = 0; j < num_fft_bins; j++) {
            float freq = (float)j * sample_rate / frame_size;
            float mel_freq = 2595.0f * log10f(1.0f + freq / 700.0f);

            float filter_response = 0.0f;
            float center_mel = 1127.0f * logf(1.0f + (float)(i + 1) * sample_rate / (2.0f * frame_size * 700.0f));
            float width = 1127.0f * logf(1.0f + sample_rate / (2.0f * frame_size * 700.0f));

            if (fabsf(mel_freq - center_mel) < width) {
                filter_response = 1.0f - fabsf(mel_freq - center_mel) / width;
            }

            mel_filters[i] += power_spectrum[j] * filter_response;
        }

        if (mel_filters[i] > 0) {
            mel_filters[i] = logf(mel_filters[i]);
        }
    }

    for (int i = 0; i < MFCC_COEFFS; i++) {
        mfcc[i] = 0.0f;
        for (int j = 0; j < num_mel_filters; j++) {
            mfcc[i] += mel_filters[j] * cosf(M_PI * i * (j + 0.5f) / num_mel_filters);
        }
    }

    free(power_spectrum);
    fftwf_destroy_plan(plan);
    fftwf_free(fft_in);
    fftwf_free(fft_out);
}

void estimate_formants(const float *frame, size_t frame_size, int sample_rate, float *formants) {
    fftwf_complex *fft_out = fftwf_malloc(sizeof(fftwf_complex) * (frame_size/2 + 1));
    float *fft_in = fftwf_malloc(sizeof(float) * frame_size);

    memcpy(fft_in, frame, frame_size * sizeof(float));

    fftwf_plan plan = fftwf_plan_dft_r2c_1d(frame_size, fft_in, fft_out, FFTW_ESTIMATE);
    fftwf_execute(plan);

    float *spectrum = malloc((frame_size/2 + 1) * sizeof(float));
    for (size_t i = 0; i < frame_size/2 + 1; i++) {
        spectrum[i] = sqrtf(fft_out[i][0] * fft_out[i][0] + fft_out[i][1] * fft_out[i][1]);
    }

    int formant_count = 0;
    float last_magnitude = 0.0f;
    int in_peak = 0;

    for (size_t i = 1; i < frame_size/2 && formant_count < NUM_FORMANTS; i++) {
        float frequency = (float)i * sample_rate / frame_size;

        if (frequency < 200.0f) continue;
        if (frequency > 4000.0f) break;

        if (spectrum[i] > last_magnitude && !in_peak) {
            in_peak = 1;
        } else if (spectrum[i] < last_magnitude && in_peak) {
            formants[formant_count] = (float)(i-1) * sample_rate / frame_size;
            formant_count++;
            in_peak = 0;
        }

        last_magnitude = spectrum[i];
    }

    while (formant_count < NUM_FORMANTS) {
        formants[formant_count] = 0.0f;
        formant_count++;
    }

    free(spectrum);
    fftwf_destroy_plan(plan);
    fftwf_free(fft_in);
    fftwf_free(fft_out);
}

AudioFeatures* analyze_audio(const AudioData *audio) {
    size_t num_frames = (audio->length - FRAME_SIZE) / HOP_SIZE + 1;

    AudioFeatures *features = malloc(sizeof(AudioFeatures));
    features->num_frames = num_frames;
    features->frame_duration = (float)HOP_SIZE / audio->sample_rate;
    features->frames = malloc(num_frames * sizeof(FrameFeatures));

    for (size_t frame_idx = 0; frame_idx < num_frames; frame_idx++) {
        size_t start_idx = frame_idx * HOP_SIZE;
        const float *frame = &audio->data[start_idx];

        features->frames[frame_idx].rms = calculate_rms(frame, FRAME_SIZE);
        features->frames[frame_idx].pitch_hz = detect_pitch_autocorr(frame, FRAME_SIZE, audio->sample_rate);
        features->frames[frame_idx].spectral_centroid = calculate_spectral_centroid(frame, FRAME_SIZE, audio->sample_rate);

        calculate_mfcc(frame, FRAME_SIZE, audio->sample_rate, features->frames[frame_idx].mfcc);
        estimate_formants(frame, FRAME_SIZE, audio->sample_rate, features->frames[frame_idx].formants);
    }

    return features;
}

void free_audio_features(AudioFeatures *features) {
    if (features) {
        if (features->frames) {
            free(features->frames);
        }
        free(features);
    }
}