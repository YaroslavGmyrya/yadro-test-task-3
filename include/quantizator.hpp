#pragma once

#include <vector>
#include <cstdint>

#include "structs.hpp"

std::vector<int16_t> quantizate(const std::vector<float>& signal, const int& bit_depth);
double quantization_mse(const std::vector<float>& reference, const std::vector<int16_t>& quant_signal, const int& bit_depth);


info quantizate_pipeline(const std::vector<float>& signal, const config& cfg);