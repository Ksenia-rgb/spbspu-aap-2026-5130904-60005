#include "rectangle.hpp"
#include <stdexcept>

namespace novoydarskiy
{
  Rectangle::Rectangle(double x, double y, double width, double height):
    width_(width),
    height_(height),
    center_{x, y}
  {
    if (width_ <= 0.0 || height_ <= 0.0)
    {
      throw std::invalid_argument("Такого прямоугольника не существует");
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
  void Rectangle::move(const point_t& pos)
  {
    center_ = pos;
  }
  void Rectangle::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }
  void Rectangle::scale(double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("Коэффицент масштабирования должен быть больше нуля");
    }
    width_ *= factor;
    height_ *= factor;
  }
  Shape* Rectangle::clone() const
  {
    return new Rectangle(*this);
  }
}
