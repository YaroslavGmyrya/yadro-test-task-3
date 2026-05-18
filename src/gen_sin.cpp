#include <vector>
#include <cmath>

#include "structs.hpp"
#include "fft.hpp"

/*
    Generate time axis
    in: 
        start - start time in seconds, 
        end - end time in seconds,
        dt - sampling interval (Ts)

    out: vector with time samples
*/
std::vector<float> create_timeline(const float& start, const float& end, const float& dt){
    int n = (end - start) / dt;     // count of samples

    std::vector<float> timeline;
    timeline.reserve(n);

    for(int i = 0; i < n; ++i){
        timeline.push_back(start + i * dt);
    }

    return timeline;
}

/*
    Generate sinusoid

    in: f - frequency, timeline - time axis
    out: vector with sinusoid samples
*/ 
std::vector<float> gen_sin(const int& f, const std::vector<float>& timeline){
    std::vector<float> sin_func;

    sin_func.reserve(timeline.size());

    float coeff = 2*M_PI*f;

    for(const float& t : timeline){
        sin_func.push_back(std::sin(coeff * t));
    }

    return sin_func;
}

/*
    This function run pipeline for sampler:
    1. Create time axis
    2. Generate sin and select samples
    3. Create freq axis
    4. Calculate spectrum
*/
info sin_gen_pipeline(const config& cfg){
    const float dt = 1.0 / cfg.Fs;

    // 1. Create time axis
    std::vector<float> time = create_timeline(cfg.start_t, cfg.end_t, dt);

    // 2. Generate sin
    std::vector<float> signal = gen_sin(cfg.f, time);

    // 3. Create frequency axis
    std::vector<float> freqs = freq(cfg.Fs, signal.size());

    // 4. Calculate spectrum
    std::vector<float> spec = spec_abs(fftshift(fft(signal)));

    info result;
    result.sig_f.time = time;
    result.sig_f.sig = signal;
    result.spec.freqs = freqs;
    result.spec.spec = spec;

    return result;

}
