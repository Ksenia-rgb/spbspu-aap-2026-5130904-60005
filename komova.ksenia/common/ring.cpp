#include "shapes/ring.hpp"

#include <cmath>
#include <stdexcept>

namespace komova {
  const double pi = 3.14159265358979323846;
  Ring::Ring(point_t center, double outer_radius, double inner_radius):
    center_(center),
    outer_radius_(outer_radius),
    inner_radius_(inner_radius)
  {
    if (outer_radius <= 0.0 or inner_radius <= 0.0) {
      throw std::invalid_argument("Ring radii must be positive");
    }
    if (inner_radius >= outer_radius) {
      throw std::invalid_argument("Inner radius must be less than outer radius");
    }
  }

  double Ring::getArea() const
  {
    return pi * (outer_radius_ * outer_radius_ - inner_radius_ * inner_radius_);
  }

  rectangle_t Ring::getFrameRect() const
  {
    const double side = 2 * outer_radius_;
    return {side, side, center_};
  }

  void Ring::move(point_t new_pos)
  {
    center_ = new_pos;
  }

  void Ring::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Ring::scale(double k)
  {
    if (k <= 0.0) {
      throw std::invalid_argument("Scale factor must be positive");
    }
    outer_radius_ *= k;
    inner_radius_ *= k;
  }

  Shape *Ring::clone() const
  {
    return new Ring(*this);
  }
}
