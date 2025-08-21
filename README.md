# Voice Feature Analyzer

A professional C-based audio analysis tool for extracting voice features from MP3 files.

## Features

- **Audio Loading**: Supports MP3 files using libmpg123
- **Sample Rate Conversion**: Automatic resampling to 44.1kHz
- **Frame-based Analysis**: 1024-sample frames with 512-sample hop size
- **Feature Extraction**:
  - RMS (Root Mean Square) - Loudness measure
  - Pitch Detection - Fundamental frequency using autocorrelation
  - Spectral Centroid - Frequency-weighted spectral center
  - MFCC Coefficients - 13 mel-frequency cepstral coefficients
  - Formant Estimation - 3 formant frequency estimates
- **CSV Output**: Structured data export for further processing

## Directory Structure

```
voice-analyzer/
├── src/                    # Source files
│   ├── main.c             # Main program
│   ├── audio_reader.c     # MP3 file loading
│   ├── resampler.c        # Sample rate conversion
│   ├── audio_analysis.c   # Feature extraction algorithms
│   └── csv_output.c       # CSV file writing
├── include/               # Header files
│   ├── audio_reader.h
│   ├── resampler.h
│   ├── audio_analysis.h
│   └── csv_output.h
├── build/                 # Compiled object files
├── output/                # Generated CSV files
├── docs/                  # Documentation
├── Makefile              # Build configuration
└── README.md             # This file
```

## Dependencies

Install required libraries on Ubuntu/Debian:

```bash
sudo apt-get update
sudo apt-get install libmpg123-dev libaubio-dev libfftw3-dev
```

Or use the Makefile:

```bash
make install-deps
```

## Building

```bash
make
```

This will:
- Create necessary directories (build/, output/)
- Compile all source files to object files in build/
- Link everything into the `voice_features` executable

## Usage

### Feature Extraction

```bash
./voice_features <input.mp3>
```

Example:
```bash
./voice_features input.mp3
```

Output will be saved as `output/input_features.csv`

### Audio Synthesis (Reconstruction)

```bash
./voice_synthesizer <features.csv>
```

Example:
```bash
./voice_synthesizer output/input_features.csv
```

Output will be saved as `output/input_features_synthesized.wav`

**Important Note**: The synthesized audio is a rough approximation and will sound robotic. This is due to information loss during feature extraction:
- Phase information is completely lost
- Only fundamental frequency is preserved (not harmonic structure)
- MFCC coefficients are perceptually-weighted, not direct spectral data
- Formant information lacks bandwidth and amplitude details
- No noise or unvoiced sound characteristics

## Output Format

The CSV file contains the following columns:

| Column | Description |
|--------|-------------|
| Frame | Frame number (0-indexed) |
| Timestamp | Time in seconds |
| RMS | Root Mean Square (loudness) |
| Pitch_Hz | Fundamental frequency in Hz |
| Spectral_Centroid_Hz | Spectral centroid in Hz |
| MFCC_1 to MFCC_13 | Mel-frequency cepstral coefficients |
| Formant_1_Hz to Formant_3_Hz | Formant frequencies in Hz |

## Cleaning

Remove compiled files and outputs:

```bash
make clean
```

## Technical Details

- **Frame Size**: 1024 samples
- **Hop Size**: 512 samples (50% overlap)
- **Target Sample Rate**: 44.1 kHz
- **Frame Duration**: ~11.6 ms
- **Windowing**: Hamming window for MFCC calculation
- **Pitch Range**: 80-800 Hz detection range

## License

This project is provided as-is for educational and research purposes.