#include <cmath>

#include "fft.hpp"
#include "interpolator.hpp"
#include "quantizator.hpp"
#include "gen_sin.hpp"
#include "structs.hpp"

/*
    Simulation pipeline
    in: config from main
    out: struct with simulation results
*/
sim_out simulation(const config& cfg){

    sim_out results;

    // 1. Generate sin
    results.gen = sin_gen_pipeline(cfg);

    // 2. Quantizate signal
    results.quant = quantizate_pipeline(results.gen.sig_f.sig, cfg);
  
    // // 3. Interpolate float signal
    results.interp = interpolation_pipeline(results.gen.sig_f.sig, cfg, results.upsampler);

    // 4. Interpolate int signal
    results.interp_int = interpolation_pipeline(results.quant.sig_i.sig, cfg, results.upsampler_int);

    return results;
}