#include <vector>
#include <complex>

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