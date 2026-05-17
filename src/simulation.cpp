#include "../include/dsp_module.hpp"

/*
    Simulation pipeline
    in: config from main
    out: struct with simulation results
*/
sim_out simulation(const config& cfg){

    sim_out results;

    // 1. Create signal
    
    // 1.1 Create time axis
    const float Ts = 1.0 / cfg.Fs;
    results.default_timeline = create_timeline(cfg.start_t, cfg.end_t, Ts);

    // 1.2 Select samples
    results.default_float_signal = gen_sin(cfg.f, results.default_timeline);

    // 1.3.2 Frequency domain
    results.default_float_signal_spectrum = spec_abs(fftshift(fft(results.default_float_signal)));
    results.default_freq_axis = freq(cfg.Fs, results.default_float_signal_spectrum.size());

    // 2. Quantizate signal

    // 2.1 Quantizate
    results.quant_signal = quantizate(results.default_float_signal, cfg.bit_depth);
    results.quant_spectrum = spec_abs(fftshift(fft(results.default_float_signal)));
    results.quant_mse = quantization_mse(results.default_float_signal, results.quant_signal, cfg.bit_depth);

    return results;
}