#include "shapes/base-types.hpp"
#include <stdexcept>
#include "shapes/rectangle.hpp"

namespace cheberiak
{
  Rectangle::Rectangle(const double width, const double height, const point_t pos):
    width_(width),
    height_(height),
    pos_(pos)
  {
    if (width_ <= 0 || height_ <= 0)
    {
      throw std::invalid_argument("invalid_argument");
    }
  }
  double Rectangle::getArea() const
  {
    return width_ * height_;
  };
  rectangle_t Rectangle::getFrameRect() const
  {
    return rectangle_t{width_, height_, pos_};
  }
  void Rectangle::move(const point_t point)
  {
    pos_ = point;
  }
  void Rectangle::move(const double dx, const double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }
  void Rectangle::scale(const double k)
  {
    if (k <= 0)
    {
      throw std::invalid_argument("invalid_argument");
    }
    width_ *= k;
    height_ *= k;
  }
  Shape* Rectangle::clone() const
  {
    return new Rectangle(*this);
  }
};
