#include "circle.hpp"
#include "shape.hpp"
#include <stdexcept>
#include <cmath>

namespace novoydarskiy
{
  Circle::Circle(double x, double y, double radius):
    center_{x, y},
    radius_(radius)
  {
    if (radius_ <= 0.0)
    {
      throw std::invalid_argument("Радиус круг должен быть > 0");
    }
  }

  double Circle::getArea() const
  {
    const double pi = std::acos(-1.0);
    return pi * radius_ * radius_;
  }

  rectangle_t Circle::getFrameRect() const
  {
    return {DIVISOR_TWO * radius_, DIVISOR_TWO * radius_, center_};
  }

  void Circle::move(const point_t& pos)
  {
    center_ = pos;
  }

  void Circle::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Circle::scale(double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("Коэффицент масштабирования должен быть > 0");
    }
    radius_ *= factor;
  }
  Shape* Circle::clone() const
  {
    return new Circle(*this);
  }
}
