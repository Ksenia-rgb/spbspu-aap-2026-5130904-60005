#include "rectangle.hpp"

#include <stdexcept>

nekhorukov::Rectangle::Rectangle(const point_t & center, double width, double height):
  rect_{width, height, center}
{
  if (width <= 0.0 || height <= 0.0)
  {
    throw std::invalid_argument("Rectangle dimensions must be positive");
  }
}

double nekhorukov::Rectangle::getArea() const
{
  return rect_.width * rect_.height;
}

nekhorukov::rectangle_t nekhorukov::Rectangle::getFrameRect() const
{
  return rect_;
}

void nekhorukov::Rectangle::move(const point_t & point)
{
  rect_.pos = point;
}

void nekhorukov::Rectangle::move(double dx, double dy)
{
  rect_.pos.x += dx;
  rect_.pos.y += dy;
}

void nekhorukov::Rectangle::scale(double coefficient)
{
  if (coefficient <= 0.0)
  {
    throw std::invalid_argument("Scale coefficient must be positive");
  }
  rect_.width *= coefficient;
  rect_.height *= coefficient;
}

nekhorukov::Rectangle * nekhorukov::Rectangle::clone() const
{
  return new Rectangle(*this);
}
