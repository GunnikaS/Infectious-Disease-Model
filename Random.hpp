#pragma once
#include <random>

inline float random_number(float high){
  static std::random_device r;
  static std::default_random_engine generator{ r() };
  std::uniform_real_distribution<float> distribution(0.f, high);
  return distribution(generator);
}
