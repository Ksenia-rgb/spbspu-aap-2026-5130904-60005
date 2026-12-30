#include "./shapes/rubber.hpp"
#include <cmath>
#include <stdexcept>

namespace kirillin {
namespace {
const double PI = std::acos(-1.0);
}

Rubber::Rubber(point_t large_center, double large_radius, point_t small_center,
               double small_radius)
    : large_center_(large_center), large_radius_(large_radius),
      small_center_(small_center), small_radius_(small_radius) {
  if (large_radius <= 0 || small_radius <= 0 || large_radius <= small_radius) {
    throw std::invalid_argument("Invalid Rubber radius");
  }
  const double dx = large_center.x - small_center.x;
  const double dy = large_center.y - small_center.y;
  const double distance = std::sqrt(dx * dx + dy * dy);
  if (distance + small_radius > large_radius || distance == 0) {
    throw std::invalid_argument(
        "Small circle must be inside large and not concentric");
  }
}

double Rubber::getArea() const {
  return PI * (large_radius_ * large_radius_ - small_radius_ * small_radius_);
}
rectangle_t Rubber::getFrameRect() const {
  return {2 * large_radius_, 2 * large_radius_, large_center_};
}

void Rubber::move(double dx, double dy) {
  large_center_.x += dx;
  large_center_.y += dy;
  small_center_.x += dx;
  small_center_.y += dy;
}

void Rubber::move(point_t pos) {
  const double dx = pos.x - small_center_.x;
  const double dy = pos.y - small_center_.y;
  small_center_ = pos;
  large_center_.x += dx;
  large_center_.y += dy;
}

void Rubber::scale(double k) {
  if (k <= 0)
    throw std::invalid_argument("Scale factor must be positive");
  large_radius_ *= k;
  small_radius_ *= k;
  large_center_.x = small_center_.x + (large_center_.x - small_center_.x) * k;
  large_center_.y = small_center_.y + (large_center_.y - small_center_.y) * k;
}
Shape *Rubber::clone() const { return new Rubber(*this); }
} // namespace kirillin
