#define _GNU_SOURCE
#include "csv_reader.h"
#include <string.h>

char* read_csv_line(FILE *file) {
    char *line = malloc(2048);
    if (fgets(line, 2048, file)) {
        // Remove newline
        char *newline = strchr(line, '\n');
        if (newline) *newline = '\0';
        return line;
    }
    free(line);
    return NULL;
}

int parse_csv_line(const char *line, FrameFeatures *frame, size_t *frame_number, float *timestamp) {
    char *line_copy = strdup(line);
    char *token;
    int field = 0;

    token = strtok(line_copy, ",");
    while (token && field < 20) {
        switch (field) {
            case 0: *frame_number = (size_t)atoi(token); break;
            case 1: *timestamp = atof(token); break;
            case 2: frame->rms = atof(token); break;
            case 3: frame->pitch_hz = atof(token); break;
            case 4: frame->spectral_centroid = atof(token); break;
            case 5: case 6: case 7: case 8: case 9: case 10: case 11:
            case 12: case 13: case 14: case 15: case 16: case 17:
                if (field - 5 < MFCC_COEFFS) {
                    frame->mfcc[field - 5] = atof(token);
                }
                break;
            case 18: frame->formants[0] = atof(token); break;
            case 19: frame->formants[1] = atof(token); break;
            case 20: frame->formants[2] = atof(token); break;
        }
        token = strtok(NULL, ",");
        field++;
    }

    free(line_copy);
    return field >= 20; // Should have at least 20 fields
}

AudioFeatures* load_features_from_csv(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error opening CSV file: %s\n", filename);
        return NULL;
    }

    // Skip header line
    char *header = read_csv_line(file);
    if (!header) {
        fprintf(stderr, "Error reading CSV header\n");
        fclose(file);
        return NULL;
    }
    free(header);

    // Count lines first
    long pos = ftell(file);
    size_t line_count = 0;
    char *line;
    while ((line = read_csv_line(file)) != NULL) {
        line_count++;
        free(line);
    }

    // Reset to data start
    fseek(file, pos, SEEK_SET);

    AudioFeatures *features = malloc(sizeof(AudioFeatures));
    features->num_frames = line_count;
    features->frames = malloc(line_count * sizeof(FrameFeatures));
    features->frame_duration = 0.011610f; // Default frame duration

    size_t frame_idx = 0;
    while ((line = read_csv_line(file)) != NULL && frame_idx < line_count) {
        size_t frame_number;
        float timestamp;

        if (parse_csv_line(line, &features->frames[frame_idx], &frame_number, &timestamp)) {
            if (frame_idx == 1 && features->num_frames > 1) {
                // Calculate actual frame duration from timestamps
                float prev_timestamp = 0.0f; // Assume first frame is at 0
                features->frame_duration = timestamp - prev_timestamp;
            }
            frame_idx++;
        }

        free(line);
    }

    features->num_frames = frame_idx; // Actual number of parsed frames

    fclose(file);
    printf("Loaded %zu frames from CSV\n", features->num_frames);
    printf("Frame duration: %.6f seconds\n", features->frame_duration);

    return features;
}