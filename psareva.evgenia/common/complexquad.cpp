#include "shapes/complexquad.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace
{
  bool isFinitePoint(const psareva::point_t& p)
  {
    return std::isfinite(p.x) && std::isfinite(p.y);
  }

  double calcTriangleArea(const psareva::point_t& a, const psareva::point_t& b, const psareva::point_t& c)
  {
    const double ux = b.x - a.x;
    const double uy = b.y - a.y;
    const double vx = c.x - a.x;
    const double vy = c.y - a.y;
    return std::abs(ux * vy - uy * vx) / 2;
  }

  bool findStrictIntersection(const psareva::point_t& p1, const psareva::point_t& p2, const psareva::point_t& p3,
      const psareva::point_t& p4, psareva::point_t& intersection)
  {
    const double eps = 1e-12;
    const double ux = p2.x - p1.x;
    const double uy = p2.y - p1.y;
    const double wx = p4.x - p3.x;
    const double wy = p4.y - p3.y;
    const double u_len_sq = ux * ux + uy * uy;
    const double w_len_sq = wx * wx + wy * wy;
    const double denom = ux * wy - uy * wx;
    if (!std::isfinite(u_len_sq) || !std::isfinite(w_len_sq) || u_len_sq <= 0.0 || w_len_sq <= 0.0)
    {
      return false;
    }
    if (std::abs(denom) <= eps * std::sqrt(u_len_sq * w_len_sq))
    {
      return false;
    }
    const double rx = p3.x - p1.x;
    const double ry = p3.y - p1.y;
    const double t = (rx * wy - ry * wx) / denom;
    const double s = (rx * uy - ry * ux) / denom;
    if (!std::isfinite(t) || !std::isfinite(s) || t <= eps || t >= 1.0 - eps || s <= eps || s >= 1.0 - eps)
    {
      return false;
    }
    const psareva::point_t candidate = {p1.x + t * ux, p1.y + t * uy};
    if (!isFinitePoint(candidate))
    {
      return false;
    }
    intersection = candidate;
    return true;
  }

  void validateComplexquadState(const psareva::point_t* vertices, std::size_t count, const psareva::point_t& center)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      if (!isFinitePoint(vertices[i]))
      {
        throw std::invalid_argument("Invalid complexquad vertex");
      }
    }
    if (!isFinitePoint(center))
    {
      throw std::invalid_argument("Invalid complexquad center");
    }
    const double area1 = calcTriangleArea(vertices[0], center, vertices[3]);
    const double area2 = calcTriangleArea(vertices[1], center, vertices[2]);
    const double total = area1 + area2;
    if (!std::isfinite(total) || area1 <= 0.0 || area2 <= 0.0 || total <= 0.0)
    {
      throw std::invalid_argument("Invalid complexquad area");
    }
  }
}

constexpr std::size_t psareva::Complexquad::vertices_count;

psareva::Complexquad::Complexquad(const point_t& a, const point_t& b, const point_t& c, const point_t& d):
  vertices_{a, b, c, d},
  center_{0.0, 0.0}
{
  for (std::size_t i = 0; i < vertices_count; ++i)
  {
    if (!isFinitePoint(vertices_[i]))
    {
      throw std::invalid_argument("Invalid complexquad vertex");
    }
  }
  if (!findStrictIntersection(a, b, c, d, center_))
  {
    if (!findStrictIntersection(b, c, d, a, center_))
    {
      throw std::invalid_argument("Complexquad has no self-intersection");
    }
    vertices_[0] = b;
    vertices_[1] = c;
    vertices_[2] = d;
    vertices_[3] = a;
  }
  validateComplexquadState(vertices_, vertices_count, center_);
}

psareva::Complexquad* psareva::Complexquad::clone() const
{
  return new Complexquad(*this);
}

double psareva::Complexquad::getArea() const
{
  return calcTriangleArea(vertices_[0], center_, vertices_[3]) + calcTriangleArea(vertices_[1], center_, vertices_[2]);
}

psareva::rectangle_t psareva::Complexquad::getFrameRect() const
{
  double min_x = vertices_[0].x;
  double max_x = vertices_[0].x;
  double min_y = vertices_[0].y;
  double max_y = vertices_[0].y;
  for (std::size_t i = 1; i < vertices_count; ++i)
  {
    min_x = std::min(min_x, vertices_[i].x);
    max_x = std::max(max_x, vertices_[i].x);
    min_y = std::min(min_y, vertices_[i].y);
    max_y = std::max(max_y, vertices_[i].y);
  }
  const double width = max_x - min_x;
  const double height = max_y - min_y;
  return {width, height, {(min_x + max_x) / 2, (min_y + max_y) / 2}};
}

void psareva::Complexquad::move(const point_t& pos)
{
  if (!isFinitePoint(pos))
  {
    throw std::invalid_argument("Invalid target position");
  }
  move(pos.x - center_.x, pos.y - center_.y);
}

void psareva::Complexquad::move(double dx, double dy)
{
  if (!std::isfinite(dx) || !std::isfinite(dy))
  {
    throw std::invalid_argument("Invalid shift values");
  }
  point_t next_vertices[vertices_count] = {};
  for (std::size_t i = 0; i < vertices_count; ++i)
  {
    next_vertices[i] = {vertices_[i].x + dx, vertices_[i].y + dy};
  }
  const point_t next_center = {center_.x + dx, center_.y + dy};
  validateComplexquadState(next_vertices, vertices_count, next_center);
  for (std::size_t i = 0; i < vertices_count; ++i)
  {
    vertices_[i] = next_vertices[i];
  }
  center_ = next_center;
}

void psareva::Complexquad::scale(double k)
{
  if (!std::isfinite(k) || k <= 0.0)
  {
    throw std::invalid_argument("Invalid scale factor");
  }
  point_t next_vertices[vertices_count] = {};
  for (std::size_t i = 0; i < vertices_count; ++i)
  {
    next_vertices[i] = {center_.x + (vertices_[i].x - center_.x) * k, center_.y + (vertices_[i].y - center_.y) * k};
  }
  validateComplexquadState(next_vertices, vertices_count, center_);
  for (std::size_t i = 0; i < vertices_count; ++i)
  {
    vertices_[i] = next_vertices[i];
  }
}
