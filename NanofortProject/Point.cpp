#include "Point.h"

void NormalizePoints(std::vector<Point>& points) {
  if (points.empty()) {
    return;
  }
  std::array<float, Point::kDimension> minposition;
  std::array<float, Point::kDimension> maxposition;
  bool firstiter = true;
  for (const Point& point : points) {
    for (short i = 0; i < Point::kDimension; ++i) {
      if (firstiter) {
        maxposition[i] = point.position[i];
        minposition[i] = point.position[i];
      } else {
        maxposition[i] = std::max(point.position[i], maxposition[i]);
        minposition[i] = std::min(point.position[i], minposition[i]);
      }
    }
    if (firstiter) firstiter = false;
  }

  std::array<float, Point::kDimension> center;
  float sizeposition = 0;
  for (short i = 0; i < Point::kDimension; ++i) {
    center[i] = (minposition[i] + maxposition[i]) / 2.0f;
    sizeposition = std::max(maxposition[i] - minposition[i], sizeposition);
  }

  for (Point& point : points) {
    for (short i = 0; i < Point::kDimension; ++i) {
      point.position[i] -= center[i];
      if (sizeposition > 0) {
        point.position[i] *= 2.0f / sizeposition;
      }
    }
  }
}
