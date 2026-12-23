#include <shapes.hpp>
#include <cmath>
#include <stdexcept>

namespace eliseev
{
  const double MIN_ANGLES = 3.0;
  const double PI = std::acos(-1.0);

  Regular::Regular(double angles, double radius, const point_t& pos):
    angles_(angles),
    radius_(radius),
    pos_(pos)
  {
    if (!std::isfinite(angles_) || angles_ < MIN_ANGLES || std::floor(angles_) != angles_ || !std::isfinite(radius_)
        || radius_ <= 0.0)
    {
      throw std::invalid_argument("Invalid regular polygon");
    }
  }

  double Regular::getArea() const
  {
    return angles_ * std::sin(TWO * PI / angles_) / TWO * radius_ * radius_;
  }

  rectangle_t Regular::getFrameRect() const
  {
    const double step = TWO * PI / angles_;
    const double left = radius_ * std::cos(std::floor(angles_ / TWO) * step);
    const double top = radius_ * std::sin(std::round(angles_ / 4.0) * step);
    const double center_x = pos_.x + (radius_ + left) / TWO;
    return {radius_ - left, TWO * top, {center_x, pos_.y}};
  }

  void Regular::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Regular::move(const point_t& pos)
  {
    pos_ = pos;
  }

  void Regular::scale(double k)
  {
    if (!std::isfinite(k) || k <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    radius_ *= k;
  }
}
