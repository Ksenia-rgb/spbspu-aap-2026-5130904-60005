#include <shapes/Rectangle.hpp>
#include <stdexcept>

Rectangle::Rectangle(const rectangle_t& rect):
  rect_(rect)
{
  if (rect_.width <= 0 || rect_.height <= 0)
  {
    throw std::invalid_argument("invlaid arg in construct\n");
  }
}

double Rectangle::getArea() const
{
  return rect_.width * rect_.height;
}

rectangle_t Rectangle::getFrameRect() const
{
  return rect_;
}

void Rectangle::scale(double k)
{
  if (k <= 0)
  {
    throw std::invalid_argument("invalid arg in scale\n");
  }
  rect_.width *= k;
  rect_.height *= k;
}

void Rectangle::move(double dx, double dy)
{
  rect_.pos.x += dx;
  rect_.pos.y += dy;
}
