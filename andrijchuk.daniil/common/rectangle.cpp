#include "./shapes/rectangle.hpp"
#include <stdexcept>

namespace andrijchuk
{
  Rectangle::Rectangle(double width, double height, point_t pos):
    rectangle_t{width, height, pos}
  {
    if (width <= min_length || height <= min_length)
    {
      throw std::invalid_argument("Incorrect rectangle");
    }
  }

  double Rectangle::getArea() const noexcept
  {
    return width * height;
  }

  rectangle_t Rectangle::getFrameRect() const noexcept
  {
    return rectangle_t{width, height, pos};
  }

  void Rectangle::move(point_t pnt) noexcept
  {
    pos = pnt;
  }

  void Rectangle::move(double dx, double dy) noexcept
  {
    pos.x += dx;
    pos.y += dy;
  }

  void Rectangle::scale(double mult)
  {
    if (mult <= min_mult)
    {
      throw std::invalid_argument("Incorrect multiplier");
    }
    width *= mult;
    height *= mult;
  }
}
