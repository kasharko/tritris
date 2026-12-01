#pragma once

#include <cmath>

struct LatticeCoord {
  int a{};
  int b{};
  int c{};

  bool operator==(const LatticeCoord&) const = default;
};

constexpr LatticeCoord operator+(LatticeCoord lhs, LatticeCoord rhs) {
  return {lhs.a + rhs.a, lhs.b + rhs.b, lhs.c + rhs.c};
}

constexpr LatticeCoord operator-(LatticeCoord coord) {
  return {-coord.a, -coord.b, -coord.c};
}

constexpr LatticeCoord operator*(int scale, LatticeCoord coord) {
  return {scale * coord.a, scale * coord.b, scale * coord.c};
}

struct Point2 {
  float x{};
  float y{};
};

inline Point2 toCartesian(LatticeCoord coord) {
  const auto [a, b, c] = coord;
  const float x = 0.5 * a - 0.5 * c;
  const float y =
      -std::sqrt(3.) / 6 * a + std::sqrt(3.) / 3 * b - std::sqrt(3.) / 6 * c;
  return {x, y};
}
