#include "csv_reader.h"
#include "audio_synthesis.h"
#include <string.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <features.csv>\n", argv[0]);
        printf("Synthesizes audio from extracted features CSV file.\n");
        return 1;
    }

    const char *csv_file = argv[1];
    char wav_file[256];

    // Generate output filename
    strncpy(wav_file, csv_file, sizeof(wav_file) - 5);
    wav_file[sizeof(wav_file) - 5] = '\0';

    char *dot = strrchr(wav_file, '.');
    if (dot) {
        *dot = '\0';
    }
    strcat(wav_file, "_synthesized.wav");

    printf("Audio Feature Synthesizer\n");
    printf("=========================\n");
    printf("Input CSV: %s\n", csv_file);
    printf("Output WAV: %s\n\n", wav_file);

    printf("Loading features from CSV...\n");
    AudioFeatures *features = load_features_from_csv(csv_file);
    if (!features) {
        fprintf(stderr, "Failed to load features from CSV\n");
        return 1;
    }

    printf("\nSynthesizing audio...\n");
    printf("This is an approximation based on:\n");
    printf("- Pitch information (fundamental frequency)\n");
    printf("- RMS values (amplitude)\n");
    printf("- Basic formant filtering\n");
    printf("- Harmonic synthesis\n\n");

    printf("Note: Quality will be limited due to information loss in feature extraction.\n");
    printf("Missing: phase, detailed spectral content, noise characteristics.\n\n");

    SynthesizedAudio *audio = synthesize_from_features(features, 44100);
    if (!audio) {
        fprintf(stderr, "Failed to synthesize audio\n");
        free_audio_features(features);
        return 1;
    }

    printf("Writing WAV file...\n");
    write_wav_file(wav_file, audio);

    printf("\nSynthesis completed!\n");
    printf("Original duration: %.2f seconds\n", features->num_frames * features->frame_duration);
    printf("Synthesized duration: %.2f seconds\n", (float)audio->length / audio->sample_rate);
    printf("\nWarning: The synthesized audio is a rough approximation.\n");
    printf("It will sound robotic and lack the original's naturalness.\n");

    free_audio_features(features);
    free_synthesized_audio(audio);

    return 0;
}