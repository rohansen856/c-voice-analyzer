#include "audio_reader.h"
#include <string.h>

int init_audio_reader(void) {
    int err = mpg123_init();
    if (err != MPG123_OK) {
        fprintf(stderr, "Error initializing mpg123: %s\n", mpg123_plain_strerror(err));
        return -1;
    }
    return 0;
}

void cleanup_audio_reader(void) {
    mpg123_exit();
}

AudioData* load_mp3_file(const char *filename) {
    mpg123_handle *mh;
    unsigned char *buffer;
    size_t buffer_size;
    size_t done;
    int err;

    long rate;
    int channels, encoding;

    mh = mpg123_new(NULL, &err);
    if (mh == NULL) {
        fprintf(stderr, "Error creating mpg123 handle: %s\n", mpg123_plain_strerror(err));
        return NULL;
    }

    if (mpg123_open(mh, filename) != MPG123_OK) {
        fprintf(stderr, "Error opening file %s: %s\n", filename, mpg123_strerror(mh));
        mpg123_delete(mh);
        return NULL;
    }

    if (mpg123_getformat(mh, &rate, &channels, &encoding) != MPG123_OK) {
        fprintf(stderr, "Error getting format info: %s\n", mpg123_strerror(mh));
        mpg123_delete(mh);
        return NULL;
    }

    buffer_size = mpg123_outblock(mh);
    buffer = malloc(buffer_size * sizeof(unsigned char));

    AudioData *audio = malloc(sizeof(AudioData));
    audio->sample_rate = (int)rate;
    audio->channels = channels;
    audio->length = 0;
    audio->data = NULL;

    size_t total_samples = 0;
    size_t capacity = 1024 * 1024;
    float *temp_data = malloc(capacity * sizeof(float));

    while (mpg123_read(mh, buffer, buffer_size, &done) == MPG123_OK) {
        size_t samples_in_buffer = done / sizeof(short);

        if (total_samples + samples_in_buffer > capacity) {
            capacity *= 2;
            temp_data = realloc(temp_data, capacity * sizeof(float));
        }

        short *short_buffer = (short*)buffer;
        for (size_t i = 0; i < samples_in_buffer; i++) {
            temp_data[total_samples + i] = (float)short_buffer[i] / 32768.0f;
        }

        total_samples += samples_in_buffer;
    }

    audio->data = malloc(total_samples * sizeof(float));
    memcpy(audio->data, temp_data, total_samples * sizeof(float));
    audio->length = total_samples;

    free(temp_data);
    free(buffer);
    mpg123_close(mh);
    mpg123_delete(mh);

    return audio;
}

void free_audio_data(AudioData *audio) {
    if (audio) {
        if (audio->data) {
            free(audio->data);
        }
        free(audio);
    }
}

void print_audio_info(const AudioData *audio) {
    if (audio) {
        printf("Sample Rate: %d Hz\n", audio->sample_rate);
        printf("Channels: %d\n", audio->channels);
        printf("Length: %zu samples (%.2f seconds)\n",
               audio->length, (float)audio->length / audio->sample_rate);
    }
}