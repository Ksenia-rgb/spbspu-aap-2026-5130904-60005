#include "rectangle.hpp"
#include <cmath>
#include <stdexcept>

tanriverdikivanc::Rectangle::Rectangle(double width, double height, const point_t& center):
  rect_{width, height, center}
{
  if (!std::isfinite(width) || !std::isfinite(height) || width <= 0.0 || height <= 0.0)
  {
    throw std::invalid_argument("invalid rectangle size");
  }
  if (!std::isfinite(center.x) || !std::isfinite(center.y))
  {
    throw std::invalid_argument("invalid rectangle center");
  }
}

double tanriverdikivanc::Rectangle::getArea() const
{
  return rect_.width * rect_.height;
}

tanriverdikivanc::rectangle_t tanriverdikivanc::Rectangle::getFrameRect() const
{
  return rect_;
}

void tanriverdikivanc::Rectangle::move(const point_t& point)
{
  rect_.pos = point;
}

void tanriverdikivanc::Rectangle::move(double dx, double dy)
{
  rect_.pos.x += dx;
  rect_.pos.y += dy;
}

void tanriverdikivanc::Rectangle::scale(double factor)
{
  if (!std::isfinite(factor) || factor <= 0.0)
  {
    throw std::invalid_argument("invalid scale factor");
  }
  rect_.width *= factor;
  rect_.height *= factor;
}

tanriverdikivanc::Shape* tanriverdikivanc::Rectangle::clone() const
{
  return new Rectangle(*this);
}
