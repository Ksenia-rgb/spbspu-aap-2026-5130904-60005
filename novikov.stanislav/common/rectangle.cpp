#include "shapes/rectangle.hpp"

#include <memory>
#include <stdexcept>

novikov::Rectangle::Rectangle(double width, double height, const point_t& center):
  width_(width),
  height_(height),
  center_(center)
{
  if ((width_ <= 0.0) || (height_ <= 0.0))
  {
    throw std::invalid_argument("Invalid rectangle parameters");
  }
}

double novikov::Rectangle::getArea() const
{
  return width_ * height_;
}

novikov::rectangle_t novikov::Rectangle::getFrameRect() const
{
  return {width_, height_, center_};
}

void novikov::Rectangle::move(const point_t& point)
{
  center_ = point;
}

void novikov::Rectangle::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void novikov::Rectangle::scale(double coefficient)
{
  if (coefficient <= 0.0)
  {
    throw std::invalid_argument("Invalid coefficient");
  }
  width_ *= coefficient;
  height_ *= coefficient;
}

std::unique_ptr< novikov::Shape > novikov::Rectangle::clone() const
{
  return std::make_unique< Rectangle >(*this);
}
