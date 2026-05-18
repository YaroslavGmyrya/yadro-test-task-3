#include <vector>
#include <cmath>
#include <iostream>

#include "structs.hpp"
#include "interpolator.hpp"
#include "fft.hpp"
#include "gen_sin.hpp"

/*
    "Same" convolve. Return convolve result with size = signal size.
    "Full" convolve have (signal_size + h_size - 1) len

    in: x - signal samples, h - impulse response
    out: vector with convolve
*/
std::vector<float> convolve(const std::vector<float>& x, const std::vector<float>& h)
{
    const int N = x.size();

    const int half = h.size() / 2;

    std::vector<float> y(x.size());

    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < h.size(); ++j) {

            int xi = i - j + half;

            if (xi >= 0 && xi < N) {
                y[i] += x[xi] * h[j];
            }
        }
    }

    return y;
}

/*
    Overload for int16_t
*/
std::vector<int16_t> convolve(const std::vector<int16_t>& x, const std::vector<float>& h)
{
    const int N = x.size();

    const int half = h.size() / 2;

    std::vector<int16_t> y(x.size());

    float tmp;

    for (int i = 0; i < N; ++i) {
        tmp = 0;
        for (int j = 0; j < h.size(); ++j) {

            int xi = i - j + half;

            if (xi >= 0 && xi < N) {
                tmp += x[xi] * h[j];
            }
        }

        if(tmp > 32767) tmp = 32767;
        if(tmp < -32768) tmp = -32768;

        y[i] = static_cast<int16_t>(tmp);
    }

    return y;
}

/*  
    Low Pass Filter. This filter save |f| < fc and delete other frequencies.
    LPF delete repeats of spectrum after oversampling
*/
std::vector<float> LPF(const std::vector<float>& samples, const int& Fs, const int& fc, const int& N, const int& L)
{
    int half = N / 2;

    std::vector<float> h(N);

    float wc = 2.0f * M_PI * fc / Fs;   // digital slice frequency

    for (int i = 0; i < N; ++i) {

        int n = i - half;

        // compute LPF impulse response (slice of theoretical impulse response)
        if (n == 0) 
            h[i] = wc / M_PI;
        else
            h[i] = std::sin(wc * n) / (M_PI * n);
    }

    // normalize impulse response
    float sum = 0;

    for (float v : h)
        sum += v;

    for (float& v : h)
        v *= L/sum;     // I mul L and IR, because post interpolation signal have A/L amplitude

    return convolve(samples, h);
}

/*
    Overload for int16_t
*/
std::vector<int16_t> LPF(const std::vector<int16_t>& samples, const int& Fs, const int& fc, const int& N, const int& L)
{
    int half = N / 2;

    std::vector<float> h(N);

    int wc = 2.0f * M_PI * fc / Fs;   // digital slice frequency

    for (int i = 0; i < N; ++i) {

        int n = i - half;

        // compute LPF impulse response (slice of theoretical impulse response)
        if (n == 0) 
            h[i] = wc / M_PI;
        else
            h[i] = std::sin(wc * n) / (M_PI * n);
    }

    // normalize impulse response
    float sum = 0;

    for (float v : h)
        sum += v;

    for (float& v : h) {
        v *= L/sum;     // I mul L and IR, because post interpolation signal have A/L amplitude
        v = std::round(v);
    }
    return convolve(samples, h);
}

/*
    This function rin interpolation pipeline

    Steps:
    1. Create timeline
    2. Upsampling 
    3. Calculate spectrum for upsampling signal
    4. LPF
    5. Calculate spectrum for filter output
    6. Calculate MSE

*/

info interpolation_pipeline(const std::vector<float>& signal,const config& cfg, info& upsampler){

    // 1. create timeline
    const int new_Fs = cfg.Fs*cfg.L;
    const float new_dt = 1.0/new_Fs;

    std::vector<float> time = create_timeline(cfg.start_t, cfg.end_t, new_dt);

    // 2. upsampling
    std::vector<float> sig = upsampling(signal, cfg.L);

    // 3. Calculate spectrum for upsampling signal

    std::vector<float> freqs = freq(new_Fs, sig.size());
    std::vector<float> spec = spec_abs(fftshift(fft(sig)));

    upsampler.sig_f.time = time;
    upsampler.sig_f.sig = sig;
    upsampler.spec.freqs = freqs;
    upsampler.spec.spec = spec;

    // 3. LPF
    sig = LPF(upsampler.sig_f.sig, new_Fs, cfg.Fs/2, cfg.N, cfg.L);

    // 4. Calculate spectrum
    freqs = freq(new_Fs, sig.size());
    spec = spec_abs(fftshift(fft(sig)));

    // 5. Calculate MSE
    std::vector<float> reference = gen_sin(cfg.f, time);

    double mse = interp_mse(reference, sig);
    
    info result;
    result.sig_f.time = time;
    result.sig_f.sig = sig;
    result.spec.freqs = freqs;
    result.spec.spec = spec;
    result.metrics.interp_mse = mse;

    return result;
}

/*
    Overload for int16_t
*/
info interpolation_pipeline(const std::vector<int16_t>& signal,const config& cfg, info& upsampler){

    // 1. create timeline
    const int new_Fs = cfg.Fs*cfg.L;
    const float new_dt = 1.0/new_Fs;

    std::vector<float> time = create_timeline(cfg.start_t, cfg.end_t, new_dt);

    // 2. upsampling
    std::vector<int16_t> sig = upsampling(signal, cfg.L);

    // 3. Calculate spectrum for upsampling signal
    std::vector<float> freqs = freq(new_Fs, sig.size());
    std::vector<float> spec = spec_abs(fftshift(fft(sig)));

    upsampler.sig_i.time = time;
    upsampler.sig_i.sig = sig;
    upsampler.spec.freqs = freqs;
    upsampler.spec.spec = spec;

    // 3. LPF
    sig = LPF(sig, new_Fs, cfg.Fs/2, cfg.N, cfg.L);

    // 4. Calculate spectrum
    freqs = freq(new_Fs, sig.size());
    spec = spec_abs(fftshift(fft(sig)));

    // 5. Calculate MSE
    std::vector<float> reference = gen_sin(cfg.f, time);

    // normalized to [-1;1]
    std::vector<float> sig_float(sig.size());

    for(int i = 0; i < sig.size(); ++i){
        sig_float[i] = static_cast<float>(sig[i]) / 32767.0;
    }

    double mse = interp_mse(reference, sig_float);
    
    info result;
    result.sig_i.time = time;
    result.sig_i.sig = sig;
    result.spec.freqs = freqs;
    result.spec.spec = spec;
    result.metrics.interp_mse = mse;

    return result;
}