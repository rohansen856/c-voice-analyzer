# API Documentation

## Audio Reader Module (`audio_reader.h`)

### Data Structures

```c
typedef struct {
    float *data;        // Audio samples normalized to [-1, 1]
    size_t length;      // Number of samples
    int sample_rate;    // Sample rate in Hz
    int channels;       // Number of audio channels
} AudioData;
```

### Functions

#### `int init_audio_reader(void)`
Initialize the mpg123 library. Must be called before loading audio files.

**Returns**: 0 on success, -1 on failure

#### `void cleanup_audio_reader(void)`
Clean up mpg123 library resources. Call at program exit.

#### `AudioData* load_mp3_file(const char *filename)`
Load an MP3 file and return audio data.

**Parameters**:
- `filename`: Path to the MP3 file

**Returns**: Pointer to AudioData structure, or NULL on failure

#### `void free_audio_data(AudioData *audio)`
Free memory allocated for AudioData structure.

#### `void print_audio_info(const AudioData *audio)`
Print audio file information to stdout.

---

## Resampler Module (`resampler.h`)

### Constants

```c
#define TARGET_SAMPLE_RATE 44100
```

### Functions

#### `AudioData* resample_audio(const AudioData *input, int target_rate)`
Resample audio to target sample rate using linear interpolation.

**Parameters**:
- `input`: Source audio data
- `target_rate`: Target sample rate in Hz

**Returns**: New AudioData with resampled audio, or NULL on failure

---

## Audio Analysis Module (`audio_analysis.h`)

### Constants

```c
#define FRAME_SIZE 1024     // Analysis frame size in samples
#define HOP_SIZE 512        // Frame hop size in samples
#define MFCC_COEFFS 13      // Number of MFCC coefficients
#define NUM_FORMANTS 3      // Number of formants to estimate
```

### Data Structures

```c
typedef struct {
    float rms;                          // Root Mean Square
    float pitch_hz;                     // Pitch in Hz
    float spectral_centroid;            // Spectral centroid in Hz
    float mfcc[MFCC_COEFFS];           // MFCC coefficients
    float formants[NUM_FORMANTS];       // Formant frequencies in Hz
} FrameFeatures;

typedef struct {
    FrameFeatures *frames;   // Array of frame features
    size_t num_frames;       // Number of frames
    float frame_duration;    // Duration of each frame in seconds
} AudioFeatures;
```

### Functions

#### `float calculate_rms(const float *frame, size_t frame_size)`
Calculate Root Mean Square of audio frame.

#### `float detect_pitch_autocorr(const float *frame, size_t frame_size, int sample_rate)`
Detect pitch using autocorrelation method.

**Returns**: Fundamental frequency in Hz, or 0 if no pitch detected

#### `float calculate_spectral_centroid(const float *frame, size_t frame_size, int sample_rate)`
Calculate spectral centroid using FFT.

**Returns**: Spectral centroid frequency in Hz

#### `void calculate_mfcc(const float *frame, size_t frame_size, int sample_rate, float *mfcc)`
Calculate Mel-Frequency Cepstral Coefficients.

**Parameters**:
- `mfcc`: Output array of size MFCC_COEFFS

#### `void estimate_formants(const float *frame, size_t frame_size, int sample_rate, float *formants)`
Estimate formant frequencies using spectral peak detection.

**Parameters**:
- `formants`: Output array of size NUM_FORMANTS

#### `AudioFeatures* analyze_audio(const AudioData *audio)`
Analyze entire audio file and extract features for all frames.

**Returns**: AudioFeatures structure with all frame analysis results

#### `void free_audio_features(AudioFeatures *features)`
Free memory allocated for AudioFeatures structure.

---

## CSV Output Module (`csv_output.h`)

### Functions

#### `int write_features_to_csv(const AudioFeatures *features, const char *filename)`
Write audio features to CSV file.

**Parameters**:
- `features`: Audio features to write
- `filename`: Output CSV file path

**Returns**: 0 on success, -1 on failure

#### `void write_csv_header(FILE *file)`
Write CSV header row to file.

#### `void write_frame_features(FILE *file, const FrameFeatures *frame, size_t frame_number, float timestamp)`
Write a single frame's features to CSV file.