#include <shapes.hpp>
#include <cmath>
#include <stdexcept>

namespace eliseev
{
  Rectangle::Rectangle(double width, double height, const point_t& pos):
    width_(width),
    height_(height),
    pos_(pos)
  {
    if (width_ <= 0.0 || height_ <= 0.0 || !std::isfinite(width_) || !std::isfinite(height_))
    {
      throw std::invalid_argument("Invalid rectangle dimensions");
    }
  }

  double Rectangle::getArea() const
  {
    return width_ * height_;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return {width_, height_, pos_};
  }

  void Rectangle::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Rectangle::move(const point_t& pos)
  {
    pos_ = pos;
  }

  void Rectangle::scale(double k)
  {
    if (!std::isfinite(k) || k <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    width_ *= k;
    height_ *= k;
  }
}
