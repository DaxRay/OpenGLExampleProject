#include "PointReader.h"
#include <algorithm>
#include <array>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "Point.h"

PointReader::PointReader(const std::string& path) : path_(path) {}

void PointReader::ReadPoints(std::vector<Point>& points) const {
    std::ifstream file(path_, std::ios::binary);
    if (!file) {
      throw std::runtime_error("Cannot open file: " + path_);
    }

    auto read_start = std::chrono::steady_clock::now();
    Point point{};
    while (file >> point.position[0] >> point.position[1] >>
           point.position[2] >> point.normal[0] >> point.normal[1] >>
           point.normal[2]) {
      file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      points.push_back(point);
    }
    auto read_end = std::chrono::steady_clock::now();
    double read_seconds =
        std::chrono::duration<double>(read_end - read_start).count();
    std::cout << "Read points: " << read_seconds << " s\n";
  }
