# Audio Synthesis Documentation

## Overview

The voice synthesizer attempts to reconstruct audio from extracted features. This is an extremely challenging task due to significant information loss during the analysis phase.

## What Information Is Available

From the CSV features, we have:
- **RMS Values**: Root Mean Square (amplitude/loudness)
- **Pitch**: Fundamental frequency in Hz
- **Spectral Centroid**: Frequency-weighted spectral center
- **MFCC Coefficients**: 13 mel-frequency cepstral coefficients
- **Formant Estimates**: 3 formant frequency peaks

## What Information Is Lost

Critical information that cannot be recovered:
- **Phase Information**: Completely lost during FFT analysis
- **Harmonic Structure**: Only fundamental frequency preserved
- **Spectral Details**: MFCC are perceptually-weighted summaries
- **Formant Bandwidths**: Only peak frequencies, not Q-factors
- **Noise Components**: No unvoiced/fricative characteristics
- **Transients**: Attack and decay information

## Synthesis Approach

### 1. Pitch-Based Synthesis
```c
float generate_harmonic_tone(float frequency, float phase, int harmonics)
```
- Generates harmonics using sinusoidal synthesis
- Uses decreasing amplitude for higher harmonics (1/h²)
- Limited to 8 harmonics to avoid aliasing

### 2. Amplitude Control
```c
sample *= frame->rms * 2.0f;
```
- Uses RMS values to control overall amplitude
- Applies smoothing envelope to avoid clicks

### 3. Formant Filtering
```c
float apply_formant_filter(float input, const float *formants, float sample_rate)
```
- Simple additive synthesis for formant emphasis
- Decreasing gain for higher formants

### 4. Frequency Smoothing
```c
float interpolate_frequency(float current, float target, float smoothing_factor)
```
- Prevents abrupt pitch changes
- Uses 10% smoothing factor for natural transitions

## Limitations

### Quality Issues
- **Robotic Sound**: No natural vocal tract modeling
- **Missing Noise**: No fricatives, plosives, or breathiness
- **Harmonic Artifacts**: Simple harmonic synthesis
- **Formant Approximation**: Basic additive filtering

### Technical Constraints
- **No Phase Coherence**: Random phase relationships
- **Limited Bandwidth**: 44.1kHz sampling, ~20kHz max frequency
- **Frame-Based**: 11.6ms temporal resolution
- **Monophonic**: Stereo information lost

## Expected Results

The synthesized audio will:
- ✅ Preserve approximate pitch contours
- ✅ Maintain relative loudness levels
- ✅ Show basic formant characteristics
- ❌ Sound natural or human-like
- ❌ Preserve speech intelligibility well
- ❌ Maintain original timbre

## Use Cases

This synthesis is suitable for:
- **Research**: Understanding feature importance
- **Visualization**: Audio feature validation
- **Education**: Demonstrating analysis limitations
- **Debugging**: Verifying extraction algorithms

**Not suitable for:**
- High-quality audio reproduction
- Speech recognition training
- Musical applications
- Commercial audio production

## Improvement Possibilities

To enhance quality, consider:
- **Vocoder Synthesis**: Use spectral envelope modeling
- **Neural Networks**: Train ML models for reconstruction
- **Additional Features**: Extract more detailed spectral information
- **Phase Prediction**: Use ML to estimate phase relationships
- **Noise Modeling**: Add stochastic components for unvoiced sounds