#pragma once
#include <array>

class Camera {
 public:
  static constexpr int kDimension = 3;
  static constexpr int kMatrixDimension = 4;
  static constexpr int kMatrixSize = kMatrixDimension * kMatrixDimension;
  using Matrix = std::array<float, kMatrixSize>;

  void Rotate(float x, float y);

  void Zoom(float factor);

  float view_size() const;
  float depth_scale() const;

  Matrix Model() const;

  Matrix View() const;

  Matrix Projection(float aspect) const;

 private:
  std::array<float, kDimension> position_ = {0.0f, 0.0f, -3.0f};
  float angleX_ = 0;
  float angleY_ = 0;
  float view_size_ = 2.0f;
  float near_plane_ = 0.1f;
  float far_plane_ = 10.0f;
};
