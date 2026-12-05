#include "Camera.h"
#include <algorithm>
#include <array>
#include <cmath>


void Camera::Rotate(float x, float y) {
  angleX_ += x;
  angleY_ += y;
}

void Camera::Zoom(float factor) {
  view_size_ = std::clamp(view_size_ * factor, 0.1f, 20.0f);
}

float Camera::view_size() const { return view_size_; }

float Camera::depth_scale() const { return 1.0f / (far_plane_ - near_plane_); }

Camera::Matrix Camera::Model() const {
  float cx = std::cos(angleX_);
  float sx = std::sin(angleX_);
  float cy = std::cos(angleY_);
  float sy = std::sin(angleY_);
  return {cy, 0, -sy, 0,
          sy * sx, cx, cy * sx, 0,
          sy * cx, -sx, cy * cx, 0,
          0, 0, 0, 1};
}

Camera::Matrix Camera::View() const {
  return {1, 0, 0, 0,
          0, 1, 0, 0,
          0, 0, 1, 0,
          -position_[0], -position_[1], -position_[2], 1};
}

Camera::Matrix Camera::Projection(float aspect) const {
  float depth = far_plane_ - near_plane_;
  return {1.0f / (view_size_ * aspect), 0, 0, 0,
          0, 1.0f / view_size_, 0, 0,
          0, 0, 2.0f / depth, 0,
          0, 0, -(far_plane_ + near_plane_) / depth, 1};
}
