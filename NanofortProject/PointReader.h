#pragma once
#ifdef _WIN32
#include <windows.h>
#endif
#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct Point {
  float position[3];
  float normal[3];
};

class PointReader {
 public:
  explicit PointReader(const std::string& path) : path_(path) {}

  void ReadPoints(std::vector<Point>& points) const {
#ifdef _WIN32
    wchar_t executable_path[MAX_PATH]{};
    GetModuleFileNameW(nullptr, executable_path, MAX_PATH);
    std::ifstream file(std::filesystem::path(executable_path).parent_path() / path_,
                       std::ios::binary);
#else
    std::ifstream file(path_, std::ios::binary);
#endif
    if (!file) {
      throw std::runtime_error("Cannot open file: " + path_);
    }

    auto read_start = std::chrono::steady_clock::now();
    constexpr size_t kBlockSize = 64 * 1024;
    char buffer[kBlockSize];
    std::string data;
    while (file.read(buffer, kBlockSize) || file.gcount() > 0) {
      data.append(buffer, static_cast<size_t>(file.gcount()));
    }
    if (file.bad()) {
      throw std::runtime_error("Cannot read file: " + path_);
    }
    file.close();

    size_t line_count = std::count(data.begin(), data.end(), '\n');
    if (!data.empty() && data.back() != '\n') {
      ++line_count;
    }


    points.reserve(line_count);
    std::istringstream input(data);
    std::string().swap(data);
    Point point{};
    while (input >> point.position[0] >> point.position[1] >>
           point.position[2] >> point.normal[0] >> point.normal[1] >>
           point.normal[2]) {
      input.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      points.push_back(point);
    }
    auto read_end = std::chrono::steady_clock::now();
    double read_seconds =
        std::chrono::duration<double>(read_end - read_start).count();
    std::cout << "Read points: " << read_seconds << " s\n";
  }

 private:
  std::string path_;
};
