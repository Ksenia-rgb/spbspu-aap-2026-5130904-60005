#include "shapes/rectangle.hpp"
#include <cmath>

namespace kozinskiy
{
  Rectangle::Rectangle(point_t center, double width, double height):
    center_(center),
    width_(width),
    height_(height)
  {
    if (!(std::isfinite(width) && width > 0 && std::isfinite(height) && height > 0))
    {
      throw ShapeError("Invalid rectangle dimensions");
    }
  }

  double Rectangle::getArea() const
  {
    return width_ * height_;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return {width_, height_, center_};
  }

  void Rectangle::move(point_t position)
  {
    center_ = position;
  }

  void Rectangle::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Rectangle::scale(double factor)
  {
    if (!std::isfinite(factor) || factor <= 0)
    {
      throw ShapeError("Scale factor must be finite and positive");
    }
    width_ *= factor;
    height_ *= factor;
  }

  Shape* Rectangle::clone() const
  {
    return new Rectangle(*this);
  }
}
