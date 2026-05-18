#pragma once

#include <vector>
#include "structs.hpp"

std::vector<float> LPF(const std::vector<float>& samples, const int& Fs, const int& fc, const int& N, const int& L);
std::vector<float> convolve(const std::vector<float>& x, const std::vector<float>& h);
info interpolation_pipeline(const std::vector<float>& signal,const config& cfg, info& upsampler);
info interpolation_pipeline(const std::vector<int16_t>& signal,const config& cfg, info& upsampler);

/*
    Return samples with new Fs. Append L-1 zeros bw original samples

    in: samples - original samples, L - count of zeros
    out: signal with new Fs (old_Fs * L)
*/
template <typename T>
std::vector<T> upsampling(const std::vector<T>& samples, const int& L){
    std::vector<T> result;
    result.reserve(samples.size() * L);

    for(int i = 0; i < samples.size(); ++i){
        result.push_back(samples[i]);

        for(int l = 0; l < L-1; ++l){
            result.push_back(0);
        }
    }

    return result;
}   

/*
    Interpolation MSE
    in: reference - идеальный сигнал, interp - сигнал после интерполяции с теми же параметрами
    out: MSE
*/
template <typename T>
double interp_mse(const std::vector<float>& reference, const std::vector<T>& interp){
    double mse = 0;
    
    for(int i = 0; i < reference.size(); ++i){
        mse += std::pow(reference[i] - interp[i], 2);
    }

    return mse / reference.size();

}