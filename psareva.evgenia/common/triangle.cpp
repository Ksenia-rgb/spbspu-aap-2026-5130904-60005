#include "shapes/triangle.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace
{
  bool isFinitePoint(const psareva::point_t& p)
  {
    return std::isfinite(p.x) && std::isfinite(p.y);
  }

  double distSq(const psareva::point_t& a, const psareva::point_t& b)
  {
    const double dx = b.x - a.x;
    const double dy = b.y - a.y;
    return dx * dx + dy * dy;
  }

  double calcArea(const psareva::point_t& a, const psareva::point_t& b, const psareva::point_t& c)
  {
    const double ux = b.x - a.x;
    const double uy = b.y - a.y;
    const double vx = c.x - a.x;
    const double vy = c.y - a.y;
    return std::abs(ux * vy - uy * vx) / 2;
  }

  void validateTriangle(const psareva::point_t* vertices, std::size_t count)
  {
    const double eps = 1e-12;
    for (std::size_t i = 0; i < count; ++i)
    {
      if (!isFinitePoint(vertices[i]))
      {
        throw std::invalid_argument("Invalid triangle vertex");
      }
    }
    const double ab_sq = distSq(vertices[0], vertices[1]);
    const double bc_sq = distSq(vertices[1], vertices[2]);
    const double ca_sq = distSq(vertices[2], vertices[0]);
    const double max_edge_sq = std::max(ab_sq, std::max(bc_sq, ca_sq));
    const double area = calcArea(vertices[0], vertices[1], vertices[2]);
    if (!std::isfinite(max_edge_sq) || !std::isfinite(area) || area <= eps * max_edge_sq || area <= 0.0)
    {
      throw std::invalid_argument("Degenerate triangle");
    }
    const psareva::point_t center
        = {(vertices[0].x + vertices[1].x + vertices[2].x) / 3, (vertices[0].y + vertices[1].y + vertices[2].y) / 3};
    if (!isFinitePoint(center))
    {
      throw std::invalid_argument("Invalid triangle center");
    }
  }
}

constexpr std::size_t psareva::Triangle::vertices_count;

psareva::Triangle::Triangle(const point_t& a, const point_t& b, const point_t& c):
  vertices_{a, b, c}
{
  validateTriangle(vertices_, vertices_count);
}

psareva::Triangle* psareva::Triangle::clone() const
{
  return new Triangle(*this);
}

psareva::point_t psareva::Triangle::getCenter() const
{
  return {
      (vertices_[0].x + vertices_[1].x + vertices_[2].x) / 3, (vertices_[0].y + vertices_[1].y + vertices_[2].y) / 3};
}

double psareva::Triangle::getArea() const
{
  return calcArea(vertices_[0], vertices_[1], vertices_[2]);
}

psareva::rectangle_t psareva::Triangle::getFrameRect() const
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

void psareva::Triangle::move(const point_t& pos)
{
  if (!isFinitePoint(pos))
  {
    throw std::invalid_argument("Invalid target position");
  }
  const point_t center = getCenter();
  move(pos.x - center.x, pos.y - center.y);
}

void psareva::Triangle::move(double dx, double dy)
{
  if (!std::isfinite(dx) || !std::isfinite(dy))
  {
    throw std::invalid_argument("Invalid shift values");
  }
  point_t next[vertices_count] = {};
  for (std::size_t i = 0; i < vertices_count; ++i)
  {
    next[i] = {vertices_[i].x + dx, vertices_[i].y + dy};
  }
  validateTriangle(next, vertices_count);
  for (std::size_t i = 0; i < vertices_count; ++i)
  {
    vertices_[i] = next[i];
  }
}

void psareva::Triangle::scale(double k)
{
  if (!std::isfinite(k) || k <= 0.0)
  {
    throw std::invalid_argument("Invalid scale factor");
  }
  const point_t center = getCenter();
  point_t next[vertices_count] = {};
  for (std::size_t i = 0; i < vertices_count; ++i)
  {
    next[i] = {center.x + (vertices_[i].x - center.x) * k, center.y + (vertices_[i].y - center.y) * k};
  }
  validateTriangle(next, vertices_count);
  for (std::size_t i = 0; i < vertices_count; ++i)
  {
    vertices_[i] = next[i];
  }
}
