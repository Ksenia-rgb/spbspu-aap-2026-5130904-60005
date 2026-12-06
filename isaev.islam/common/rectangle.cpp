#include "shapes/rectangle.hpp"
#include "shapes/base-types.hpp"

#include <cmath>
#include <stdexcept>

namespace
{
  bool isFinite(const isaev::point_t & p)
  {
    return std::isfinite(p.x) && std::isfinite(p.y);
  }

  void validate(const isaev::rectangle_t & r)
  {
    const double area = r.width * r.height;
    bool ok = isFinite(r.pos);
    ok = ok && std::isfinite(r.width) && std::isfinite(r.height);
    ok = ok && std::isfinite(area) && (r.width > 0.0) && (r.height > 0.0) && (area > 0.0);
    if (!ok)
    {
      throw std::invalid_argument("Rectangle: invalid or overflowing parameters");
    }
  }

  isaev::rectangle_t makeRectangle(const isaev::point_t & left_bottom, const isaev::point_t & right_top)
  {
    const double width = right_top.x - left_bottom.x;
    const double height = right_top.y - left_bottom.y;
    const isaev::point_t center{left_bottom.x + width / 2, left_bottom.y + height / 2};
    return isaev::rectangle_t{width, height, center};
  }
}

isaev::Rectangle::Rectangle(const point_t & center, double width, double height):
  rect_{width, height, center}
{
  validate(rect_);
}

isaev::Rectangle::Rectangle(const point_t & left_bottom, const point_t & right_top):
  rect_(makeRectangle(left_bottom, right_top))
{
  validate(rect_);
}

double isaev::Rectangle::getArea() const
{
  return rect_.width * rect_.height;
}

isaev::rectangle_t isaev::Rectangle::getFrameRect() const
{
  return rect_;
}

void isaev::Rectangle::move(const point_t & p)
{
  rectangle_t r = rect_;
  r.pos = p;
  validate(r);
  rect_ = r;
}

void isaev::Rectangle::move(double dx, double dy)
{
  rectangle_t r = rect_;
  r.pos.x += dx;
  r.pos.y += dy;
  validate(r);
  rect_ = r;
}

void isaev::Rectangle::scale(double k)
{
  if (!(k > 0.0) || !std::isfinite(k))
  {
    throw std::invalid_argument("Rectangle: scale factor must be positive and finite");
  }
  rectangle_t r = rect_;
  r.width *= k;
  r.height *= k;
  validate(r);
  rect_ = r;
}

isaev::Shape * isaev::Rectangle::clone() const
{
  return new Rectangle(*this);
}
