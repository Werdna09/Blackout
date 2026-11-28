#pragma once
#include <cmath>
struct Vec {
  float x{}, y{};
  Vec operator+(Vec b) const { return {x + b.x, y + b.y}; }
  Vec operator-(Vec b) const { return {x - b.x, y - b.y}; }
  Vec operator*(float k) const { return {x * k, y * k}; }
};
inline float dot(Vec a, Vec b) { return a.x * b.x + a.y * b.y; }
inline float length(Vec v) { return std::sqrt(dot(v, v)); }
inline Vec unit(Vec v) {
  float n = length(v);
  return n > 0 ? v * (1 / n) : Vec{};
}
