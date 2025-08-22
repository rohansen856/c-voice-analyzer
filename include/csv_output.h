#ifndef CSV_OUTPUT_H
#define CSV_OUTPUT_H

#include "audio_analysis.h"
#include <stdio.h>

int write_features_to_csv(const AudioFeatures *features, const char *filename);
void write_csv_header(FILE *file);
void write_frame_features(FILE *file, const FrameFeatures *frame, size_t frame_number, float timestamp);

#endif