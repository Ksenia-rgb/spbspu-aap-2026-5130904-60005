#include <cmath>
#include "shapes/Xquare.hpp"
#include <stdexcept>
Xquare::Xquare(double side, const point_t &pos):
  side_(side),
  pos_(pos)
{}

double Xquare::getArea() const
{
  return side_ * side_;
}

rectangle_t Xquare::getFrameRect() const
{
  const double dva = 2.0;
  const double d = side_ * std::sqrt(dva);
  rectangle_t res = {d, d, pos_};
  return res;
}

void Xquare::scale(double k)
{
  if (k <= 0) {
    throw std::invalid_argument("invalid arg in scale");
  }

  side_ *= k;
}

void Xquare::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}
