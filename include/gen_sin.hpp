#pragma once

#include <vector>

#include "structs.hpp"

std::vector<float> create_timeline(const float& start, const float& end, const float& dt);
std::vector<float> gen_sin(const int& f, const std::vector<float>& timeline);

info sin_gen_pipeline(const config& cfg);
