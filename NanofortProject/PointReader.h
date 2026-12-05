#pragma once
#include <string>
#include <vector>
#include "Point.h"

class PointReader {
 public:
  explicit PointReader(const std::string& path);

  void ReadPoints(std::vector<Point>& points) const;

 private:
  std::string path_;
};
