#include "shapes/ellipse.hpp"
#include <cmath>

namespace kozinskiy
{
  Ellipse::Ellipse(point_t center, double radius_x, double radius_y):
    center_(center),
    radius_x_(radius_x),
    radius_y_(radius_y)
  {
    if (!(std::isfinite(radius_x) && radius_x > 0 && std::isfinite(radius_y) && radius_y > 0))
    {
      throw ShapeError("Invalid ellipse dimensions");
    }
  }

  double Ellipse::getArea() const
  {
    return std::acos(-1.0) * radius_x_ * radius_y_;
  }

  rectangle_t Ellipse::getFrameRect() const
  {
    return {2 * radius_x_, 2 * radius_y_, center_};
  }

  void Ellipse::move(point_t position)
  {
    center_ = position;
  }

  void Ellipse::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Ellipse::scale(double factor)
  {
    if (!std::isfinite(factor) || factor <= 0)
    {
      throw ShapeError("Scale factor must be finite and positive");
    }
    radius_x_ *= factor;
    radius_y_ *= factor;
  }

  Shape* Ellipse::clone() const
  {
    return new Ellipse(*this);
  }
}
