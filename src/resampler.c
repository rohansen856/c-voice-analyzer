#include "resampler.h"
#include <string.h>
#include <stdlib.h>

float sinc(float x) {
    if (x == 0.0f) return 1.0f;
    float pi_x = M_PI * x;
    return sinf(pi_x) / pi_x;
}

AudioData* linear_interpolation_resample(const AudioData *input, int target_rate) {
    if (input->sample_rate == target_rate) {
        AudioData *output = malloc(sizeof(AudioData));
        output->sample_rate = target_rate;
        output->channels = input->channels;
        output->length = input->length;
        output->data = malloc(input->length * sizeof(float));
        memcpy(output->data, input->data, input->length * sizeof(float));
        return output;
    }

    float ratio = (float)target_rate / (float)input->sample_rate;
    size_t output_length = (size_t)(input->length * ratio);

    AudioData *output = malloc(sizeof(AudioData));
    output->sample_rate = target_rate;
    output->channels = input->channels;
    output->length = output_length;
    output->data = malloc(output_length * sizeof(float));

    for (size_t i = 0; i < output_length; i++) {
        float src_index = (float)i / ratio;
        size_t index1 = (size_t)src_index;
        size_t index2 = index1 + 1;

        if (index2 >= input->length) {
            index2 = input->length - 1;
        }

        float frac = src_index - index1;
        output->data[i] = input->data[index1] * (1.0f - frac) +
                         input->data[index2] * frac;
    }

    return output;
}

AudioData* resample_audio(const AudioData *input, int target_rate) {
    return linear_interpolation_resample(input, target_rate);
}