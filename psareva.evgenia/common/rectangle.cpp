#include "shapes/rectangle.hpp"
#include <cmath>
#include <stdexcept>

namespace
{
  void validateRectangle(const psareva::rectangle_t& rect)
  {
    const double area = rect.width * rect.height;
    const bool valid_pos = std::isfinite(rect.pos.x) && std::isfinite(rect.pos.y);
    const bool valid_size
        = std::isfinite(rect.width) && std::isfinite(rect.height) && rect.width > 0.0 && rect.height > 0.0;
    const bool valid_area = std::isfinite(area) && area > 0.0;
    if (!valid_pos || !valid_size || !valid_area)
    {
      throw std::invalid_argument("Invalid rectangle parameters");
    }
  }
}

psareva::Rectangle::Rectangle(const point_t& pos, double width, double height):
  rect_{width, height, pos}
{
  validateRectangle(rect_);
}

psareva::Rectangle* psareva::Rectangle::clone() const
{
  return new Rectangle(*this);
}

double psareva::Rectangle::getArea() const
{
  return rect_.width * rect_.height;
}

psareva::rectangle_t psareva::Rectangle::getFrameRect() const
{
  return rect_;
}

void psareva::Rectangle::move(const point_t& pos)
{
  rectangle_t next = rect_;
  next.pos = pos;
  validateRectangle(next);
  rect_ = next;
}

void psareva::Rectangle::move(double dx, double dy)
{
  if (!std::isfinite(dx) || !std::isfinite(dy))
  {
    throw std::invalid_argument("Invalid shift values");
  }
  rectangle_t next = rect_;
  next.pos.x += dx;
  next.pos.y += dy;
  validateRectangle(next);
  rect_ = next;
}

void psareva::Rectangle::scale(double k)
{
  if (!std::isfinite(k) || k <= 0.0)
  {
    throw std::invalid_argument("Invalid scale factor");
  }
  rectangle_t next = rect_;
  next.width *= k;
  next.height *= k;
  validateRectangle(next);
  rect_ = next;
}
