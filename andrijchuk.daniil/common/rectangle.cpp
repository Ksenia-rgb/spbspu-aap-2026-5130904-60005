#include "./shapes/rectangle.hpp"
#include <stdexcept>

namespace andrijchuk
{
  Rectangle::Rectangle(double width, double height, point_t pos):
    rect_{width, height, pos}
  {
    if (width <= min_length || height <= min_length)
    {
      throw std::invalid_argument("Incorrect rectangle");
    }
  }

  double Rectangle::getArea() const noexcept
  {
    return rect_.width * rect_.height;
  }

  rectangle_t Rectangle::getFrameRect() const noexcept
  {
    return rect_;
  }

  void Rectangle::move(point_t pnt) noexcept
  {
    rect_.pos = pnt;
  }

  void Rectangle::move(double dx, double dy) noexcept
  {
    rect_.pos.x += dx;
    rect_.pos.y += dy;
  }

  void Rectangle::scale(double mult)
  {
    if (mult <= min_mult)
    {
      throw std::invalid_argument("Incorrect multiplier");
    }
    rect_.width *= mult;
    rect_.height *= mult;
  }

  Rectangle *Rectangle::clone() const
  {
    return new Rectangle(*this);
  }
}
