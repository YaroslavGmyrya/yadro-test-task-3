#pragma once

#include <vector>
#include <cstdint>

struct config
{
    // signal params
    int f;      // frequency 
    int Fs;     // start sampling frequency
    float start_t;
    float end_t;

    // quantization params
    int bit_depth;          // depth of grid

    // interpolator params
    int L;                  // Fs mul
    int N;                  // FIR len
};

struct spectrum
{
    std::vector<float> freqs;
    std::vector<float> spec;
};

struct signal_f
{
    std::vector<float> time;
    std::vector<float> sig;
};

struct signal_i
{
    std::vector<float> time;
    std::vector<int16_t> sig;
};

struct metrics_s{
    double quant_mse;
    double interp_mse;
};

struct info
{
    spectrum spec;
    signal_f sig_f;
    signal_i sig_i;
    metrics_s metrics;
};

struct sim_out{
    info gen;
    info quant;
    info interp;
    info interp_int;
    info upsampler;
    info upsampler_int;
};
