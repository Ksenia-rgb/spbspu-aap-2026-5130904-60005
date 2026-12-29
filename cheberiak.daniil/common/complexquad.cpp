#include "shapes/base-types.hpp"
#include "shapes/complexquad.hpp"
#include <stdexcept>
#include <cmath>
#include <algorithm>

namespace cheberiak
{
  struct line_t
  {
    const double a;
    const double b;
    const double c;
  };
  static double lenght(const point_t p1, const point_t p2) noexcept
  {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
  }
  static line_t findFunc(const point_t p1, const point_t p2) noexcept
  {
    const double A = p1.y - p2.y;
    const double B = p2.x - p1.x;
    const double C = p1.x * p2.y - p2.x * p1.y;
    return line_t{A, B, C};
  }
  static bool isInsideSegment(const point_t o, const point_t a, const point_t b) noexcept
  {
    return (o.x - a.x) * (o.x - b.x) + (o.y - a.y) * (o.y - b.y) < 0.0;
  }

  static bool tryIntersection(
      point_t& o, const point_t p1, const point_t p2, const point_t p3, const point_t p4) noexcept
  {
    const line_t ratio1 = findFunc(p1, p2);
    const line_t ratio2 = findFunc(p3, p4);
    const double D = ratio1.a * ratio2.b - ratio2.a * ratio1.b;
    if (D == 0)
    {
      return false;
    }
    const double inter_x = (ratio1.b * ratio2.c - ratio2.b * ratio1.c) / D;
    const double inter_y = (ratio2.a * ratio1.c - ratio1.a * ratio2.c) / D;
    const point_t candidate{inter_x, inter_y};
    if (isInsideSegment(candidate, p1, p2) && isInsideSegment(candidate, p3, p4))
    {
      o = candidate;
      return true;
    }
    return false;
  }
  static double triangleArea(const point_t a, const point_t b, const point_t c) noexcept
  {
    const double ab = lenght(a, b);
    const double bc = lenght(b, c);
    const double ca = lenght(c, a);
    const double p = (ab + bc + ca) / 2.0;

    return std::sqrt(p * (p - ab) * (p - bc) * (p - ca));
  }

  static const point_t scaleVertex(point_t& vertex, const point_t pos, const double k) noexcept
  {
    vertex.x = pos.x + k * (vertex.x - pos.x);
    vertex.y = pos.y + k * (vertex.y - pos.y);
    return vertex;
  }

  static void moveVertex(point_t& vertex, const double dx, const double dy) noexcept
  {
    vertex.x += dx;
    vertex.y += dy;
  }

  Complexquad::Complexquad(const point_t a, const point_t b, const point_t c, const point_t d):
    a_(a),
    b_(b),
    c_(c),
    d_(d)
  {
    point_t pos{};
    if (!tryIntersection(pos, a_, b_, c_, d_) && !tryIntersection(pos, b_, c_, d_, a_))
    {
      throw std::invalid_argument("Invalid complexquad");
    }
  }
  double Complexquad::getArea() const
  {
    point_t o{};
    if (tryIntersection(o, a_, b_, c_, d_))
    {
      return triangleArea(a_, o, d_) + triangleArea(b_, o, c_);
    }
    if (tryIntersection(o, b_, c_, d_, a_))
    {
      return triangleArea(a_, o, b_) + triangleArea(c_, o, d_);
    }
    throw std::invalid_argument("Complexquad has no crossing sides");
  }

  rectangle_t Complexquad::getFrameRect() const
  {
    const double min_x = std::min({a_.x, b_.x, c_.x, d_.x});
    const double max_x = std::max({a_.x, b_.x, c_.x, d_.x});
    const double min_y = std::min({a_.y, b_.y, c_.y, d_.y});
    const double max_y = std::max({a_.y, b_.y, c_.y, d_.y});
    const double width = max_x - min_x;
    const double height = max_y - min_y;
    const point_t center{min_x + width / 2.0, min_y + height / 2.0};
    return {width, height, center};
  }
  void Complexquad::move(const point_t point)
  {
    point_t pos{};
    if (!tryIntersection(pos, a_, b_, c_, d_) && !tryIntersection(pos, b_, c_, d_, a_))
    {
      throw std::invalid_argument("Complexquad has no crossing sides");
    }
    const double dx = point.x - pos.x;
    const double dy = point.y - pos.y;
    moveVertex(a_, dx, dy);
    moveVertex(b_, dx, dy);
    moveVertex(c_, dx, dy);
    moveVertex(d_, dx, dy);
  }
  void Complexquad::move(const double dx, const double dy) noexcept
  {
    moveVertex(a_, dx, dy);
    moveVertex(b_, dx, dy);
    moveVertex(c_, dx, dy);
    moveVertex(d_, dx, dy);
  }
  void Complexquad::scale(const double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    point_t pos{};
    if (!tryIntersection(pos, a_, b_, c_, d_) && !tryIntersection(pos, b_, c_, d_, a_))
    {
      throw std::invalid_argument("Complexquad has no crossing sides");
    }
    scaleVertex(a_, pos, k);
    scaleVertex(b_, pos, k);
    scaleVertex(c_, pos, k);
    scaleVertex(d_, pos, k);
  }
  Shape* Complexquad::clone() const
  {
    return new Complexquad(*this);
  }
};
