#include "audio_reader.h"
#include "resampler.h"
#include "audio_analysis.h"
#include "csv_output.h"
#include <string.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <input.mp3>\n", argv[0]);
        return 1;
    }

    const char *input_file = argv[1];
    char output_file[256];
    const char *filename = strrchr(input_file, '/');
    filename = filename ? filename + 1 : input_file;

    snprintf(output_file, sizeof(output_file), "output/%s", filename);
    char *dot = strrchr(output_file, '.');
    if (dot) {
        *dot = '\0';
    }
    strcat(output_file, "_features.csv");

    printf("Voice Feature Analyzer\n");
    printf("======================\n");
    printf("Input file: %s\n", input_file);
    printf("Output file: %s\n\n", output_file);

    if (init_audio_reader() != 0) {
        fprintf(stderr, "Failed to initialize audio reader\n");
        return 1;
    }

    printf("Loading audio file...\n");
    AudioData *audio = load_mp3_file(input_file);
    if (!audio) {
        fprintf(stderr, "Failed to load audio file\n");
        cleanup_audio_reader();
        return 1;
    }

    printf("Original audio info:\n");
    print_audio_info(audio);
    printf("\n");

    AudioData *resampled_audio = NULL;
    if (audio->sample_rate != TARGET_SAMPLE_RATE) {
        printf("Resampling to %d Hz...\n", TARGET_SAMPLE_RATE);
        resampled_audio = resample_audio(audio, TARGET_SAMPLE_RATE);
        if (!resampled_audio) {
            fprintf(stderr, "Failed to resample audio\n");
            free_audio_data(audio);
            cleanup_audio_reader();
            return 1;
        }
        printf("Resampled audio info:\n");
        print_audio_info(resampled_audio);
        printf("\n");
    } else {
        printf("Audio already at target sample rate, skipping resampling.\n\n");
        resampled_audio = audio;
    }

    printf("Analyzing audio features...\n");
    printf("Frame size: %d samples\n", FRAME_SIZE);
    printf("Hop size: %d samples\n", HOP_SIZE);
    printf("Frame duration: %.2f ms\n\n", (float)HOP_SIZE / TARGET_SAMPLE_RATE * 1000);

    AudioFeatures *features = analyze_audio(resampled_audio);
    if (!features) {
        fprintf(stderr, "Failed to analyze audio\n");
        if (resampled_audio != audio) {
            free_audio_data(resampled_audio);
        }
        free_audio_data(audio);
        cleanup_audio_reader();
        return 1;
    }

    printf("Analysis complete!\n");
    printf("Total frames analyzed: %zu\n", features->num_frames);
    printf("Total duration: %.2f seconds\n\n", features->num_frames * features->frame_duration);

    printf("Writing results to CSV...\n");
    if (write_features_to_csv(features, output_file) != 0) {
        fprintf(stderr, "Failed to write CSV file\n");
        free_audio_features(features);
        if (resampled_audio != audio) {
            free_audio_data(resampled_audio);
        }
        free_audio_data(audio);
        cleanup_audio_reader();
        return 1;
    }

    printf("\nFeature extraction completed successfully!\n");
    printf("CSV file contains the following columns:\n");
    printf("- Frame: Frame number\n");
    printf("- Timestamp: Time in seconds\n");
    printf("- RMS: Root Mean Square (loudness)\n");
    printf("- Pitch_Hz: Fundamental frequency in Hz\n");
    printf("- Spectral_Centroid_Hz: Spectral centroid in Hz\n");
    printf("- MFCC_1 to MFCC_13: Mel-frequency cepstral coefficients\n");
    printf("- Formant_1_Hz to Formant_3_Hz: Formant frequencies in Hz\n");

    free_audio_features(features);
    if (resampled_audio != audio) {
        free_audio_data(resampled_audio);
    }
    free_audio_data(audio);
    cleanup_audio_reader();

    return 0;
}