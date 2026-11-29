#include "rectangle.hpp"
#include <stdexcept>

namespace usmanov
{
  Rectangle::Rectangle(double width, double height, const point_t &pos):
    rect_{width, height, pos}
  {
    if (width <= 0.0 || height <= 0.0)
    {
      throw std::invalid_argument("Rectangle dimensions must be positive");
    }
  }

  Rectangle::Rectangle(const point_t &bottom_left, const point_t &top_right):
    rect_{
      top_right.x - bottom_left.x,
      top_right.y - bottom_left.y,
      {(bottom_left.x + top_right.x) / 2.0, (bottom_left.y + top_right.y) / 2.0}
    }
  {
    if (rect_.width <= 0.0 || rect_.height <= 0.0)
    {
      throw std::invalid_argument("Invalid rectangle corner coordinates");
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

  void Rectangle::move(const point_t &pos)
  {
    rect_.pos = pos;
  }

  void Rectangle::move(double dx, double dy)
  {
    rect_.pos.x += dx;
    rect_.pos.y += dy;
  }

  void Rectangle::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    rect_.width *= k;
    rect_.height *= k;
  }
}
