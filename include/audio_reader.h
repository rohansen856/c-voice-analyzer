#ifndef AUDIO_READER_H
#define AUDIO_READER_H

#include <mpg123.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    float *data;
    size_t length;
    int sample_rate;
    int channels;
} AudioData;

int init_audio_reader(void);
void cleanup_audio_reader(void);
AudioData* load_mp3_file(const char *filename);
void free_audio_data(AudioData *audio);
void print_audio_info(const AudioData *audio);

#endif