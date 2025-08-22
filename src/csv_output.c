#include "csv_output.h"

void write_csv_header(FILE *file) {
    fprintf(file, "Frame,Timestamp,RMS,Pitch_Hz,Spectral_Centroid_Hz");

    for (int i = 0; i < MFCC_COEFFS; i++) {
        fprintf(file, ",MFCC_%d", i + 1);
    }

    for (int i = 0; i < NUM_FORMANTS; i++) {
        fprintf(file, ",Formant_%d_Hz", i + 1);
    }

    fprintf(file, "\n");
}

void write_frame_features(FILE *file, const FrameFeatures *frame, size_t frame_number, float timestamp) {
    fprintf(file, "%zu,%.6f,%.6f,%.2f,%.2f",
            frame_number,
            timestamp,
            frame->rms,
            frame->pitch_hz,
            frame->spectral_centroid);

    for (int i = 0; i < MFCC_COEFFS; i++) {
        fprintf(file, ",%.6f", frame->mfcc[i]);
    }

    for (int i = 0; i < NUM_FORMANTS; i++) {
        fprintf(file, ",%.2f", frame->formants[i]);
    }

    fprintf(file, "\n");
}

int write_features_to_csv(const AudioFeatures *features, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        fprintf(stderr, "Error opening file %s for writing\n", filename);
        return -1;
    }

    write_csv_header(file);

    for (size_t i = 0; i < features->num_frames; i++) {
        float timestamp = i * features->frame_duration;
        write_frame_features(file, &features->frames[i], i, timestamp);
    }

    fclose(file);
    printf("Features written to %s\n", filename);
    printf("Total frames: %zu\n", features->num_frames);

    return 0;
}