#pragma once
#include <vector>
#include <algorithm>
#include <complex>

#include "fftw3.h"

struct config
{
    // signal params
    int f;      // frequency 
    int Fs;     // start sampling frequency
    float start_t;
    float end_t;

    // quantization params
    int bit_depth;
};

struct sim_out
{
    std::vector<float> default_timeline;        // timeline before interpolation
    std::vector<float> default_float_signal;    // float signal before interpolation
    std::vector<float> default_float_signal_spectrum;   // |S(f)| for float signal before interpolation
    std::vector<float> default_freq_axis;               // frequency axis for default Fs

    std::vector<int16_t> quant_signal;
    std::vector<float> quant_spectrum;
    double quant_mse;


};


std::vector<float> create_timeline(float start, float end, float dt);
std::vector<float> gen_sin(const int& f, const std::vector<float>& timeline);
std::vector<float> spec_abs(const std::vector<std::complex<float>>& spectrum);
std::vector<float> freq(int Fs, int N);
std::vector<int16_t> quantizate(const std::vector<float>& signal, const int& bit_depth);
double quantization_mse(const std::vector<float>& reference, const std::vector<int16_t>& quant_signal, const int& bit_depth);

sim_out simulation(const config& cfg);

/*
    Execute FFT

    in: samples - signal in time domain

    I use FFTW3 library for FFT executing

*/
template <typename T>
std::vector<std::complex<float>> fft(std::vector<T>& samples){

    const int N = samples.size();
    std::vector<std::complex<float>> result(N);

    fftw_complex *in, *out;
    fftw_plan p;

    // arrays with special FFTW3 type
    in = (fftw_complex*) fftw_malloc(sizeof(fftw_complex) * N);
    out = (fftw_complex*) fftw_malloc(sizeof(fftw_complex) * N);

    // copy data in special array
    for(int i = 0; i < samples.size(); ++i){
        in[i][0] = samples[i];
        in[i][1] = 0.0;
    }

    /*
        FFT plan (settings)
        N - FFT_SIZE,
        in - input array,
        out - output array,
        FFTW_FORWARD - flag for FFT (for IFFT - FFTW_BACKWARD),
        FFTW_ESTIMATE - some flag
    */
    p = fftw_plan_dft_1d(N, in, out, FFTW_FORWARD, FFTW_ESTIMATE);

    // run FFT
    fftw_execute(p);

    // copy data from special array
    for(int i = 0; i < samples.size(); ++i){
        result[i] = std::complex<float>(out[i][0], out[i][1]);
    }

    // free memory
    fftw_destroy_plan(p);
    fftw_free(in); fftw_free(out);

    return result;
}

/*
    Rotate fft output
    in: samples - result of fft
    out: vector with rotate samples

    fft return spectrum, when frequency have next positions:
        |positive frequency|negative frequency|

    post fftshift:
        |negative frequency|positive frequency|

*/
template <typename T>
std::vector<std::complex<float>> fftshift(std::vector<std::complex<T>>&& samples){
    const int half = samples.size() / 2;
    std::rotate(samples.begin(), samples.begin() + half, samples.end());
    return samples;
}
