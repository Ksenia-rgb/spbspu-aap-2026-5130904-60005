#include "./shapes/rectangle.hpp"

#include <stdexcept>

#include "shapes/shape.hpp"

tsulyauf::Rectangle::Rectangle(double width, double height, point_t pos):
  figure_{width, height, pos}
{
  if (width <= 0.0 || height <= 0.0)
  {
    throw std::invalid_argument("Wrong rectangle sizes!");
  }
}

double tsulyauf::Rectangle::getArea() const
{
  return figure_.width * figure_.height;
}

tsulyauf::rectangle_t tsulyauf::Rectangle::getFrameRect() const
{
  return figure_;
}

void tsulyauf::Rectangle::move(double dx, double dy)
{
  figure_.pos.x += dx;
  figure_.pos.y += dy;
}

void tsulyauf::Rectangle::move(point_t pos)
{
  figure_.pos = pos;
}

void tsulyauf::Rectangle::doScale(double k)
{
  figure_.width *= k;
  figure_.height *= k;
}

tsulyauf::Shape* tsulyauf::Rectangle::clone() const
{
  return new Rectangle(*this);
}
