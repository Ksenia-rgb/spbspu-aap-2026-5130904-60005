#include "rectangle.hpp"
#include <stdexcept>

poddubnyj::Rectangle::Rectangle(double width, double height, const point_t &pos):
  width_(width),
  height_(height),
  pos_(pos)
{
  if (width_ <= 0.0 || height_ <= 0.0) {
    throw std::invalid_argument("Invalid rectangle dimensions");
  }
}

double poddubnyj::Rectangle::getArea() const
{
  return width_ * height_;
}

poddubnyj::rectangle_t poddubnyj::Rectangle::getFrameRect() const
{
  return {width_, height_, pos_};
}

void poddubnyj::Rectangle::move(const point_t &pos)
{
  pos_ = pos;
}

void poddubnyj::Rectangle::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void poddubnyj::Rectangle::scale(double k)
{
  if (k <= 0.0) {
    throw std::invalid_argument("Invalid scale factor");
  }
  width_ *= k;
  height_ *= k;
}

poddubnyj::Shape *poddubnyj::Rectangle::clone() const
{
  return new Rectangle(*this);
}
