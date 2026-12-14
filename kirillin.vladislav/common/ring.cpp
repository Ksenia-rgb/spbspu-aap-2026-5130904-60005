#include "./shapes/ring.hpp"
#include <cmath>
#include <stdexcept>

namespace kirillin {
namespace {
const double PI = std::acos(-1.0);
}

Ring::Ring(point_t pos, double inner_radius, double outer_radius)
    : pos_(pos), inner_radius_(inner_radius), outer_radius_(outer_radius) {
  if (inner_radius <= 0 || outer_radius <= inner_radius) {
    throw std::invalid_argument("Invalid Ring radius");
  }
}

double Ring::getArea() const {
  return PI * (outer_radius_ * outer_radius_ - inner_radius_ * inner_radius_);
}

rectangle_t Ring::getFrameRect() const {
  return {2 * outer_radius_, 2 * outer_radius_, pos_};
}

void Ring::move(double dx, double dy) {
  pos_.x += dx;
  pos_.y += dy;
}

void Ring::move(point_t pos) { pos_ = pos; }

void Ring::scale(double k) {
  if (k <= 0)
    throw std::invalid_argument("Scale factor must be positive");
  inner_radius_ *= k;
  outer_radius_ *= k;
}
Shape *Ring::clone() const { return new Ring(*this); }
} // namespace kirillin
