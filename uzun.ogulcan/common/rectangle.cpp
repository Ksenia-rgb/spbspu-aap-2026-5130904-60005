#include "shapes/rectangle.hpp"
#include <stdexcept>
#include "shapes/base-types.hpp"
#include "shapes/geometry.hpp"

uzun::Rectangle::Rectangle(point_t center, double width, double height):
  rect_{width, height, center}
{
  if (!(width > 0.0) || !(height > 0.0))
  {
    throw std::invalid_argument("Rectangle sides must be positive");
  }
}

double uzun::Rectangle::getArea() const
{
  return rect_.width * rect_.height;
}

uzun::rectangle_t uzun::Rectangle::getFrameRect() const
{
  return rect_;
}

void uzun::Rectangle::move(point_t point)
{
  rect_.pos = point;
}

void uzun::Rectangle::move(double dx, double dy)
{
  rect_.pos.x += dx;
  rect_.pos.y += dy;
}

void uzun::Rectangle::scale(double factor)
{
  checkScaleFactor(factor);
  rect_.width *= factor;
  rect_.height *= factor;
}
