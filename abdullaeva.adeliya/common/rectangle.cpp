#include <shapes/rectangle.hpp>

#include <stdexcept>

namespace abdullaeva {
  Rectangle::Rectangle(point_t pos, double width, double height):
    rect_{width, height, pos}
  {
    if (!(width > 0.0 && height > 0.0)) {
      throw std::invalid_argument("rectangle sides must be positive");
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

  void Rectangle::move(point_t destination)
  {
    rect_.pos = destination;
  }

  void Rectangle::move(double dx, double dy)
  {
    rect_.pos.x += dx;
    rect_.pos.y += dy;
  }

  void Rectangle::scale(double factor)
  {
    if (!(factor > 0.0)) {
      throw std::invalid_argument("scale factor must be positive");
    }
    rect_.width *= factor;
    rect_.height *= factor;
  }

  Shape *Rectangle::clone() const
  {
    return new Rectangle(*this);
  }
}
