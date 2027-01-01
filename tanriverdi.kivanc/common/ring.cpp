#include "ring.hpp"
#include <cmath>
#include <stdexcept>

namespace
{
  const double pi = 3.14159265358979323846;
}

tanriverdikivanc::Ring::Ring(const point_t& center, double outer_radius, double inner_radius):
  center_(center),
  outer_radius_(outer_radius),
  inner_radius_(inner_radius)
{
  if (!std::isfinite(center.x) || !std::isfinite(center.y))
  {
    throw std::invalid_argument("invalid ring center");
  }
  if (!std::isfinite(outer_radius) || !std::isfinite(inner_radius) || inner_radius <= 0.0
      || outer_radius <= inner_radius)
  {
    throw std::invalid_argument("invalid ring radius");
  }
}

double tanriverdikivanc::Ring::getArea() const
{
  return pi * (outer_radius_ * outer_radius_ - inner_radius_ * inner_radius_);
}

tanriverdikivanc::rectangle_t tanriverdikivanc::Ring::getFrameRect() const
{
  return {2 * outer_radius_, 2 * outer_radius_, center_};
}

void tanriverdikivanc::Ring::move(const point_t& point)
{
  center_ = point;
}

void tanriverdikivanc::Ring::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void tanriverdikivanc::Ring::scale(double factor)
{
  if (!std::isfinite(factor) || factor <= 0.0)
  {
    throw std::invalid_argument("invalid scale factor");
  }
  outer_radius_ *= factor;
  inner_radius_ *= factor;
}

tanriverdikivanc::Shape* tanriverdikivanc::Ring::clone() const
{
  return new Ring(*this);
}
