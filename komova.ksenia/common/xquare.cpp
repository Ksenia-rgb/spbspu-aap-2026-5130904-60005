#include "shapes/xquare.hpp"

#include <cmath>
#include <stdexcept>

namespace komova {
  const double two = 2.0;
  Xquare::Xquare(point_t center, double side):
    center_(center),
    side_(side)
  {
    if (side <= 0.0) {
      throw std::invalid_argument("Xquare side must be positive");
    }
  }

  double Xquare::getArea() const
  {
    return side_ * side_;
  }

  rectangle_t Xquare::getFrameRect() const
  {
    const double diagonal = side_ * std::sqrt(two);
    return {diagonal, diagonal, center_};
  }

  void Xquare::move(point_t new_pos)
  {
    center_ = new_pos;
  }

  void Xquare::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Xquare::scale(double k)
  {
    if (k <= 0.0) {
      throw std::invalid_argument("Scale factor must be positive");
    }
    side_ *= k;
  }

  Shape *Xquare::clone() const
  {
    return new Xquare(*this);
  }
}
