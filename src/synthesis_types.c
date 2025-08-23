#include "synthesis_types.h"
#include <stdlib.h>

void free_audio_features(AudioFeatures *features) {
    if (features) {
        if (features->frames) {
            free(features->frames);
        }
        free(features);
    }
}