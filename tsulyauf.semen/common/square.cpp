#include "./shapes/square.hpp"

#include <stdexcept>

#include "shapes/shape.hpp"

tsulyauf::Square::Square(double side, point_t pos):
  side_(side),
  pos_(pos)
{
  if (side <= 0.0)
  {
    throw std::invalid_argument("Wrong square sizes!");
  }
}

double tsulyauf::Square::getArea() const
{
  return side_ * side_;
}

tsulyauf::rectangle_t tsulyauf::Square::getFrameRect() const
{
  return rectangle_t{side_, side_, pos_};
}

void tsulyauf::Square::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void tsulyauf::Square::move(point_t pos)
{
  pos_ = pos;
}

void tsulyauf::Square::doScale(double k)
{
  side_ *= k;
}

tsulyauf::Shape* tsulyauf::Square::clone() const
{
  return new Square(*this);
}
