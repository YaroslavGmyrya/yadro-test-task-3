#include <vector>
#include <cmath>
#include <complex>

/*
    Generate time axis
    in: 
        start - start time in seconds, 
        end - end time in seconds,
        dt - sampling interval (Ts)

    out: vector with time samples
*/
std::vector<float> create_timeline(float start, float end, float dt){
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
    Calculate frequency axis

    in: Fs - sampling frequency, N - lenght of spectrum

    frequency axis for fft located in range [-fs/2; fs/2]
    with step Fs/N

*/
std::vector<float> freq(int Fs, int N){
    std::vector<float> f(N);

    float step = float(Fs) / N;
    int half = N / 2;

    for(int i = 0; i < N; i++){
        f[i] = (i - half) * step;
    }

    return f;
}

/*
    Calculate |S(f)|

    in: spectrum - post fft vector

    Just return abs of spectrum

*/
std::vector<float> spec_abs(const std::vector<std::complex<float>>& spectrum){
    std::vector<float> amps(spectrum.size());

    for(int i = 0; i < spectrum.size(); ++i){
        amps[i] = std::abs(spectrum[i]);
    }

    return amps;
}

std::vector<int16_t> quantizate(const std::vector<float>& signal, const int& bit_depth){
    std::vector<int16_t> result;
    result.reserve(signal.size());

    const int scale_value = pow(2, bit_depth-1) - 1;

    for(const float& sample : signal){
        result.push_back(std::round(sample * scale_value));
    }

    return result;
}

double quantization_mse(const std::vector<float>& reference, const std::vector<int16_t>& quant_signal, const int& bit_depth){
    float mse = 0;

    const int scale_value = pow(2, bit_depth-1) - 1;
    
    for(int i = 0; i < reference.size(); ++i){
        mse += std::pow(reference[i] - quant_signal[i] / scale_value, 2);
    }

    return mse / reference.size();

}