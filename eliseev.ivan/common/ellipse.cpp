#include <shapes.hpp>
#include <cmath>
#include <stdexcept>

namespace eliseev
{
  const double PI = std::acos(-1.0);

  Ellipse::Ellipse(double rx, double ry, const point_t& pos):
    rx_(rx),
    ry_(ry),
    pos_(pos)
  {
    if (rx_ <= 0.0 || ry_ <= 0.0 || !std::isfinite(rx_) || !std::isfinite(ry_))
    {
      throw std::invalid_argument("Invalid ellipse radii");
    }
  }

  double Ellipse::getArea() const
  {
    return PI * rx_ * ry_;
  }

  rectangle_t Ellipse::getFrameRect() const
  {
    return {TWO * rx_, TWO * ry_, pos_};
  }

  void Ellipse::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Ellipse::move(const point_t& pos)
  {
    pos_ = pos;
  }

  void Ellipse::scale(double k)
  {
    if (!std::isfinite(k) || k <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    rx_ *= k;
    ry_ *= k;
  }
}
