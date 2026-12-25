#include <shapes/square.hpp>

#include <stdexcept>

namespace abdullaeva {
  Square::Square(point_t pos, double side):
    pos_(pos),
    side_(side)
  {
    if (!(side > 0.0)) {
      throw std::invalid_argument("square side must be positive");
    }
  }

  double Square::getArea() const
  {
    return side_ * side_;
  }

  rectangle_t Square::getFrameRect() const
  {
    return {side_, side_, pos_};
  }

  void Square::move(point_t destination)
  {
    pos_ = destination;
  }

  void Square::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Square::scale(double factor)
  {
    if (!(factor > 0.0)) {
      throw std::invalid_argument("scale factor must be positive");
    }
    side_ *= factor;
  }

  Shape *Square::clone() const
  {
    return new Square(*this);
  }
}
