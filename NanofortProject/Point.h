#pragma once
#include <algorithm>
#include <array>
#include <vector>

struct Point {
  static constexpr int kDimension = 3;
  std::array<float, kDimension> position;
  std::array<float, kDimension> normal;
};

void NormalizePoints(std::vector<Point>& points);
