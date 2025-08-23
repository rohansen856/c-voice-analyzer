#include "audio_synthesis.h"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

float interpolate_frequency(float current, float target, float smoothing_factor) {
    if (target == 0.0f) return current * 0.95f; // Decay to silence
    return current + (target - current) * smoothing_factor;
}

float generate_harmonic_tone(float frequency, float phase, int harmonics) {
    if (frequency <= 0.0f) return 0.0f;

    float output = 0.0f;
    float total_amplitude = 0.0f;

    for (int h = 1; h <= harmonics && h <= 8; h++) {
        float harmonic_freq = frequency * h;
        float amplitude = 1.0f / (h * h); // Decreasing amplitude for higher harmonics

        output += amplitude * sinf(phase * h);
        total_amplitude += amplitude;
    }

    return output / total_amplitude;
}

float apply_formant_filter(float input, const float *formants, float sample_rate) {
    // Simple formant emphasis using additive synthesis
    float output = input;

    for (int i = 0; i < NUM_FORMANTS; i++) {
        if (formants[i] > 0.0f && formants[i] < sample_rate / 2) {
            float formant_phase = 2.0f * M_PI * formants[i] / sample_rate;
            float formant_gain = 0.3f / (i + 1); // Decreasing gain for higher formants
            output += input * formant_gain * sinf(formant_phase);
        }
    }

    return output * 0.5f; // Normalize
}

SynthesizedAudio* synthesize_from_features(const AudioFeatures *features, int sample_rate) {
    if (!features || features->num_frames == 0) return NULL;

    // Calculate total length using HOP_SIZE (not full frame duration)
    // The frame_duration represents the hop size, but analysis included both stereo channels
    // so we need to halve the duration to get correct timing
    size_t samples_per_hop = (size_t)(features->frame_duration * sample_rate / 2.0f);
    size_t total_samples = features->num_frames * samples_per_hop;

    SynthesizedAudio *audio = malloc(sizeof(SynthesizedAudio));
    audio->samples = calloc(total_samples, sizeof(float));
    audio->length = total_samples;
    audio->sample_rate = sample_rate;

    SynthesisState state = {0.0f, 0.0f, 0.0f};

    for (size_t frame_idx = 0; frame_idx < features->num_frames; frame_idx++) {
        const FrameFeatures *frame = &features->frames[frame_idx];

        // Smooth frequency transitions
        float target_freq = frame->pitch_hz;
        float smooth_freq = interpolate_frequency(state.prev_freq, target_freq, 0.1f);
        state.prev_freq = smooth_freq;

        // Generate samples for this hop
        for (size_t s = 0; s < samples_per_hop; s++) {
            size_t sample_idx = frame_idx * samples_per_hop + s;
            if (sample_idx >= total_samples) break;

            float sample = 0.0f;

            if (smooth_freq > 50.0f) { // Only synthesize if we have a reasonable pitch
                // Phase accumulation
                state.phase += 2.0f * M_PI * smooth_freq / sample_rate;
                if (state.phase > 2.0f * M_PI) {
                    state.phase -= 2.0f * M_PI;
                }

                // Generate harmonic tone
                sample = generate_harmonic_tone(smooth_freq, state.phase, 6);

                // Apply formant filtering
                sample = apply_formant_filter(sample, frame->formants, sample_rate);

                // Apply RMS-based amplitude
                sample *= frame->rms * 2.0f; // Scale up RMS

                // Simple envelope to avoid clicks
                float envelope = 1.0f;
                if (s < samples_per_hop * 0.1f) {
                    envelope = (float)s / (samples_per_hop * 0.1f);
                } else if (s > samples_per_hop * 0.9f) {
                    envelope = 1.0f - (float)(s - samples_per_hop * 0.9f) / (samples_per_hop * 0.1f);
                }
                sample *= envelope;
            } else {
                // Silence or noise for unvoiced segments
                if (frame->rms > 0.001f) {
                    // Generate white noise for unvoiced segments
                    sample = ((float)rand() / RAND_MAX - 0.5f) * frame->rms * 0.1f;
                }
            }

            // Clamp output
            if (sample > 1.0f) sample = 1.0f;
            if (sample < -1.0f) sample = -1.0f;

            audio->samples[sample_idx] = sample;
        }
    }

    return audio;
}

void write_wav_file(const char *filename, const SynthesizedAudio *audio) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Error opening WAV file for writing: %s\n", filename);
        return;
    }

    // WAV header
    uint32_t sample_rate = audio->sample_rate;
    uint16_t num_channels = 1; // Mono
    uint16_t bits_per_sample = 16;
    uint32_t byte_rate = sample_rate * num_channels * bits_per_sample / 8;
    uint16_t block_align = num_channels * bits_per_sample / 8;
    uint32_t data_size = audio->length * block_align;
    uint32_t chunk_size = 36 + data_size;

    // RIFF header
    fwrite("RIFF", 1, 4, file);
    fwrite(&chunk_size, 4, 1, file);
    fwrite("WAVE", 1, 4, file);

    // fmt chunk
    fwrite("fmt ", 1, 4, file);
    uint32_t fmt_size = 16;
    fwrite(&fmt_size, 4, 1, file);
    uint16_t audio_format = 1; // PCM
    fwrite(&audio_format, 2, 1, file);
    fwrite(&num_channels, 2, 1, file);
    fwrite(&sample_rate, 4, 1, file);
    fwrite(&byte_rate, 4, 1, file);
    fwrite(&block_align, 2, 1, file);
    fwrite(&bits_per_sample, 2, 1, file);

    // data chunk
    fwrite("data", 1, 4, file);
    fwrite(&data_size, 4, 1, file);

    // Convert float samples to 16-bit PCM
    for (size_t i = 0; i < audio->length; i++) {
        int16_t sample = (int16_t)(audio->samples[i] * 32767.0f);
        fwrite(&sample, 2, 1, file);
    }

    fclose(file);
    printf("WAV file written: %s\n", filename);
    printf("Duration: %.2f seconds\n", (float)audio->length / audio->sample_rate);
}

void free_synthesized_audio(SynthesizedAudio *audio) {
    if (audio) {
        if (audio->samples) {
            free(audio->samples);
        }
        free(audio);
    }
}