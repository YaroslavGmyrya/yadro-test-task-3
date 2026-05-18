#include <spdlog/spdlog.h>

#include "structs.hpp"
#include "matplotlibcpp.h"

namespace plt = matplotlibcpp;

sim_out simulation(const config& cfg);

int main(){
    config cfg;

    cfg.f = 25;
    cfg.Fs = 100;
    cfg.start_t = 0;
    cfg.end_t = 1;
    cfg.bit_depth = 16;
    cfg.L = 2;
    cfg.N = 35;

    sim_out results = simulation(cfg);
    // 1. Default float signal

    // 1.1 time domain
    plt::subplot(2, 1, 1);
    plt::plot(results.gen.sig_f.time, results.gen.sig_f.sig);
    plt::xlabel("t, s");
    plt::ylabel("A, V");
    plt::title("FLOAT S(t), f=" + std::to_string(cfg.f) + "Hz " + "Fs=" + std::to_string(cfg.Fs) + "Hz");

    // 2.2 frequency domain
    plt::subplot(2, 1, 2);
    plt::stem(results.gen.spec.freqs, results.gen.spec.spec);
    plt::xlabel("f, Hz");
    plt::ylabel("|S(f)|, V");
    plt::title("FLOAT |S(f)|, f=" + std::to_string(cfg.f) + "Hz " + "Fs=" + std::to_string(cfg.Fs) + "Hz");

    plt::show();

    // 2. Quantizate signal

    // 2.1 time domain
    plt::subplot(2, 1, 1);
    plt::plot(results.quant.sig_i.time, results.quant.sig_i.sig);
    plt::xlabel("t, s");
    plt::ylabel("A, V");
    plt::title("INT S(t), f=" + std::to_string(cfg.f) + "Hz " + "Fs=" + std::to_string(cfg.Fs) + "Hz");

    // 2.2 frequency domain
    plt::subplot(2, 1, 2);
    plt::stem(results.quant.spec.freqs, results.quant.spec.spec);
    plt::xlabel("f, Hz");
    plt::ylabel("|S(f)|, V");
    plt::title("INT |S(f)|, f=" + std::to_string(cfg.f) + "Hz " + "Fs=" + std::to_string(cfg.Fs) + "Hz");

    plt::show();

    // 3. Float Interpolate signal

    // 3.1 Oversampling

    //3.1.1 Time domain
    plt::subplot(2, 1, 1);
    plt::plot(results.upsampler.sig_f.time, results.upsampler.sig_f.sig);
    plt::xlabel("t, s");
    plt::ylabel("A, V");
    plt::title("OVERSAMPLING FLOAT S(t), f=" + std::to_string(cfg.f) + "Hz " + "Fs=" + std::to_string(cfg.Fs)+ "Hz");

    // 3.1.2 frequency domain
    plt::subplot(2, 1, 2);
    plt::stem(results.upsampler.spec.freqs, results.upsampler.spec.spec);
    plt::xlabel("f, Hz");
    plt::ylabel("|S(f)|, V");
    plt::title("OVERSAMPLING FLOAT |S(f)|, f=" + std::to_string(cfg.f) + "Hz " + "Fs=" + std::to_string(cfg.Fs)+ "Hz");

    plt::show();

    // 3.2 Float interpolation

    //3.2.1 Time domain
    plt::subplot(2, 1, 1);
    plt::plot(results.interp.sig_f.time, results.interp.sig_f.sig);
    plt::xlabel("t, s");
    plt::ylabel("A, V");
    plt::title("POST LPF FLOAT S(t), f=" + std::to_string(cfg.f) + "Hz " + "Fs=" + std::to_string(cfg.Fs)+ "Hz");

    // 3.2.2 frequency domain
    plt::subplot(2, 1, 2);
    plt::stem(results.interp.spec.freqs, results.interp.spec.spec);
    plt::xlabel("f, Hz");
    plt::ylabel("|S(f)|, V");
    plt::title("POST LPF FLOAT |S(f)|, f=" + std::to_string(cfg.f) + "Hz " + "Fs=" + std::to_string(cfg.Fs)+ "Hz");

    plt::show();


    // 4. INT Interpolate signal

    // 4.1 Oversampling

    //4.1.1 Time domain
    plt::subplot(2, 1, 1);
    plt::plot(results.upsampler_int.sig_i.time, results.upsampler_int.sig_i.sig);
    plt::xlabel("t, s");
    plt::ylabel("A, V");
    plt::title("OVERSAMPLING INT S(t), f=" + std::to_string(cfg.f) + "Hz " + "Fs=" + std::to_string(cfg.Fs)+ "Hz");

    // 4.1.2 frequency domain
    plt::subplot(2, 1, 2);
    plt::stem(results.upsampler_int.spec.freqs, results.upsampler_int.spec.spec);
    plt::xlabel("f, Hz");
    plt::ylabel("|S(f)|, V");
    plt::title("OVERSAMPLING INT |S(f)|, f=" + std::to_string(cfg.f) + "Hz " + "Fs=" + std::to_string(cfg.Fs)+ "Hz");

    plt::show();

    // 4.2 INT interpolation

    // 4.2.1 Time domain
    plt::subplot(2, 1, 1);
    plt::plot(results.interp_int.sig_i.time, results.interp_int.sig_i.sig);
    plt::xlabel("t, s");
    plt::ylabel("A, V");
    plt::title("POST LPF INT S(t), f=" + std::to_string(cfg.f) + "Hz " + "Fs=" + std::to_string(cfg.Fs)+ "Hz");

    // 4.2.2 frequency domain
    plt::subplot(2, 1, 2);
    plt::stem(results.interp_int.spec.freqs, results.interp_int.spec.spec);
    plt::xlabel("f, Hz");
    plt::ylabel("|S(f)|, V");
    plt::title("POST LPF INT |S(f)|, f=" + std::to_string(cfg.f) + "Hz " + "Fs=" + std::to_string(cfg.Fs) + "Hz");

    plt::show();


    // Errors


    // interpollation errors
    std::vector<int> axis;
    std::vector<float> MSE_float;
    std::vector<float> MSE_int;

    axis.reserve(cfg.Fs / 2);
    MSE_float.reserve(cfg.Fs / 2);
    MSE_int.reserve(cfg.Fs / 2);

    for(int i = 1; i < cfg.Fs / 2; ++i){
        cfg.f = i;

        results = simulation(cfg);

        axis.push_back(i);
        MSE_float.push_back(results.interp.metrics.interp_mse);
        MSE_int.push_back(results.interp_int.metrics.interp_mse);
    }

    plt::named_plot("FLOAT", axis, MSE_float);
    plt::named_plot("INT",axis, MSE_int);
    plt::xlabel("f, Hz");
    plt::legend();
    plt::ylabel("MSE");
    plt::title("Float Vs Integer interpolation errors");
    plt::show();

    // quantization error
    cfg.f = 25;
    cfg.Fs = 1200;
    axis.clear();
    std::vector<float> MSE_quantization;
    for(int i = 2; i <= 16; ++i){
        cfg.bit_depth = i;

        results = simulation(cfg);
        axis.push_back(i);
        MSE_quantization.push_back(results.quant.metrics.quant_mse);
    }

    plt::semilogy(axis, MSE_quantization);
    plt::xlabel("bit depth");
    plt::ylabel("MSE");
    plt::title("Quantization error");
    plt::show();

    return 0;
}