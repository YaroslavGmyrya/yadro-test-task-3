#include <vector>
#include <cstdint>
#include <cmath>
#include <iostream>

#include "gen_sin.hpp"
#include "fft.hpp"

#include "structs.hpp"

/*
    Translate float signal to integer bit_depth grid

    in: signal - samples of float signal, bit_depth - bit_depth of grid
    out: vector with int16_t samples in range [-2^bit_depth, 2^bit_depth-1]
*/
std::vector<int16_t> quantizate(const std::vector<float>& signal, const int& bit_depth){
    std::vector<int16_t> result;
    result.reserve(signal.size());
    
    const int scale_value = pow(2, bit_depth-1) - 1;

    for(const float& sample : signal){
        result.push_back(std::round(sample * scale_value));
    }

    return result;
}

/*
    MSE between float and quantizate signal

    in: reference - origin signal (float), quant_signal - integer signal
    out: MSE
*/
double quantization_mse(const std::vector<float>& reference, const std::vector<int16_t>& quant_signal, const int& bit_depth){
    double mse = 0;

    const float scale_value = pow(2, bit_depth-1) - 1;
    
    for(int i = 0; i < reference.size(); ++i){
        double tmp = quant_signal[i] / scale_value;
        mse += std::pow(reference[i] - tmp, 2);        
    }

    return mse / reference.size();

}

/*
    This function run quntization pipeline.

    Steps:
    1. Create time axis
    2. Qunatizate signal
    3. Calculate error (MSE)
    4. Create freq axis
    5. Calculate spectrum
*/
info quantizate_pipeline(const std::vector<float>& signal, const config& cfg){

    // 1. Create time axis
    const float dt = 1.0/cfg.Fs;
    std::vector<float> time = create_timeline(cfg.start_t, cfg.end_t, dt);

    // 2. Quantizate signal
    std::vector<int16_t> int_signal = quantizate(signal, cfg.bit_depth);

    // 3. Compute MSE
    double mse = quantization_mse(signal, int_signal, cfg.bit_depth);

    // 4. Create freq axis
    std::vector<float> freqs = freq(cfg.Fs, int_signal.size());

    // 5. Calculate spectrum
    std::vector<float> spec = spec_abs(fftshift(fft(int_signal)));

    info result;
    result.sig_i.time = time;
    result.sig_i.sig = int_signal;
    result.spec.freqs = freqs;
    result.spec.spec = spec;
    result.metrics.quant_mse = mse;

    return result;
}