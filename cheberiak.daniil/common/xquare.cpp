#include "shapes/base-types.hpp"
#include "shapes/xquare.hpp"
#include <stdexcept>
#include <cmath>

namespace cheberiak
{
  Xquare::Xquare(const double side, const point_t pos):
    side_(side),
    pos_(pos)
  {
    if (side_ <= 0)
    {
      throw std::invalid_argument("invalid_argument");
    }
  }
  double Xquare::getArea() const
  {
    constexpr double HALF = 0.5;
    const double diagonal = side_ * sqrt(2);
    return HALF * diagonal * diagonal;
  };
  rectangle_t Xquare::getFrameRect() const
  {
    const double rectangle_side = side_ * sqrt(2);
    return rectangle_t{rectangle_side, rectangle_side, pos_};
  }
  void Xquare::move(const point_t point)
  {
    pos_ = point;
  }
  void Xquare::move(const double dx, const double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }
  void Xquare::scale(const double k)
  {
    if (k <= 0)
    {
      throw std::invalid_argument("invalid_argument");
    }
    side_ *= k;
  }
  Shape* Xquare::clone() const
  {
    return new Xquare(*this);
  }
};
