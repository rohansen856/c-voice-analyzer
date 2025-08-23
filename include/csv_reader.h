#ifndef CSV_READER_H
#define CSV_READER_H

#include "synthesis_types.h"
#include <stdio.h>
#include <stdlib.h>

AudioFeatures* load_features_from_csv(const char *filename);
int parse_csv_line(const char *line, FrameFeatures *frame, size_t *frame_number, float *timestamp);
char* read_csv_line(FILE *file);

#endif