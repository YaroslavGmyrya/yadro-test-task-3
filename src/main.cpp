#include "../include/dsp_module.hpp"
#include "../include/matplotlibcpp.h"

namespace plt = matplotlibcpp;

int main(){
    config cfg;

    cfg.f = 25;
    cfg.Fs = 100;
    cfg.start_t = 0;
    cfg.end_t = 1;

    sim_out results = simulation(cfg);


    // 1. Default float signal
    plt::subplot(2, 1, 1);
    plt::plot(results.default_timeline, results.default_float_signal);
    plt::xlabel("t, s");
    plt::ylabel("A, V");
    plt::title("DEFAULT FLOAT S(t), f=" + std::to_string(cfg.f) + "Hz " + "Fs=" + std::to_string(cfg.Fs));

    plt::subplot(2, 1, 2);
    plt::stem(results.default_freq_axis, results.default_float_signal_spectrum);
    plt::xlabel("t, s");
    plt::ylabel("A, V");
    plt::title("DEFAULT FLOAT S(t), f=" + std::to_string(cfg.f) + "Hz " + "Fs=" + std::to_string(cfg.Fs));

    plt::show();

    return 0;
}