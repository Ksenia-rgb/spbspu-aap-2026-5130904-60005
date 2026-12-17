#include "shapes/rectangle.hpp"

#include <stdexcept>

namespace komova {
  Rectangle::Rectangle(point_t pos, double width, double height):
    rect_{width, height, pos}
  {
    if (width <= 0.0 or height <= 0.0) {
      throw std::invalid_argument("Rectangle sides must be positive");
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

  void Rectangle::move(point_t new_pos)
  {
    rect_.pos = new_pos;
  }

  void Rectangle::move(double dx, double dy)
  {
    rect_.pos.x += dx;
    rect_.pos.y += dy;
  }

  void Rectangle::scale(double k)
  {
    if (k <= 0.0) {
      throw std::invalid_argument("Scale factor must be positive");
    }
    rect_.width *= k;
    rect_.height *= k;
  }

  Shape *Rectangle::clone() const
  {
    return new Rectangle(*this);
  }
}
