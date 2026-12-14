#include "shapes/complexquad.hpp"
#include <cmath>

namespace kozinskiy
{
  namespace
  {
    point_t difference(point_t a, point_t b)
    {
      return {a.x - b.x, a.y - b.y};
    }

    double cross(point_t a, point_t b)
    {
      return a.x * b.y - a.y * b.x;
    }

    bool intersect(point_t a, point_t b, point_t c, point_t d, point_t& center)
    {
      const point_t ab = difference(b, a);
      const point_t cd = difference(d, c);
      const point_t ac = difference(c, a);
      const double divisor = cross(ab, cd);
      if (divisor == 0)
      {
        return false;
      }
      const double t = cross(ac, cd) / divisor;
      const double u = cross(ac, ab) / divisor;
      if (!(0 < t && t < 1 && 0 < u && u < 1))
      {
        return false;
      }
      center = {a.x + t * ab.x, a.y + t * ab.y};
      return true;
    }
  }

  Complexquad::Complexquad(point_t a, point_t b, point_t c, point_t d):
    vertices_{a, b, c, d},
    center_{}
  {
    if (intersect(a, b, c, d, center_))
    {
      return;
    }
    if (!intersect(b, c, d, a, center_))
    {
      throw ShapeError("Opposite sides must cross in their interiors");
    }
    vertices_[0] = b;
    vertices_[1] = c;
    vertices_[2] = d;
    vertices_[3] = a;
  }

  double Complexquad::getArea() const
  {
    const point_t a = difference(vertices_[0], center_);
    const point_t b = difference(vertices_[1], center_);
    const point_t c = difference(vertices_[2], center_);
    const point_t d = difference(vertices_[3], center_);
    return (std::abs(cross(b, c)) + std::abs(cross(d, a))) / 2;
  }

  rectangle_t Complexquad::getFrameRect() const
  {
    double left = vertices_[0].x;
    double right = left;
    double bottom = vertices_[0].y;
    double top = bottom;
    for (const point_t& vertex : vertices_)
    {
      left = std::fmin(left, vertex.x);
      right = std::fmax(right, vertex.x);
      bottom = std::fmin(bottom, vertex.y);
      top = std::fmax(top, vertex.y);
    }
    return {right - left, top - bottom, {(left + right) / 2, (bottom + top) / 2}};
  }

  void Complexquad::move(point_t position)
  {
    move(position.x - center_.x, position.y - center_.y);
  }

  void Complexquad::move(double dx, double dy)
  {
    for (point_t& vertex : vertices_)
    {
      vertex.x += dx;
      vertex.y += dy;
    }
    center_.x += dx;
    center_.y += dy;
  }

  void Complexquad::scale(double factor)
  {
    if (!std::isfinite(factor) || factor <= 0)
    {
      throw ShapeError("Scale factor must be finite and positive");
    }
    for (point_t& vertex : vertices_)
    {
      vertex.x = center_.x + factor * (vertex.x - center_.x);
      vertex.y = center_.y + factor * (vertex.y - center_.y);
    }
  }

  Shape* Complexquad::clone() const
  {
    return new Complexquad(*this);
  }
}
