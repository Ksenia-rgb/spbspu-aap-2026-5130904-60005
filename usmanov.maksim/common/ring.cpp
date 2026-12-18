#include "ring.hpp"
#include <stdexcept>
#include <cmath>

namespace usmanov
{
  Ring::Ring(double inner_radius, double outer_radius, const point_t &center):
    inner_radius_(inner_radius),
    outer_radius_(outer_radius),
    center_(center)
  {
    if (inner_radius <= 0.0 || outer_radius <= inner_radius)
    {
      throw std::invalid_argument("Invalid ring radii");
    }
  }

  double Ring::getArea() const
  {
    const double pi = std::acos(-1.0);
    return pi * (outer_radius_ * outer_radius_ - inner_radius_ * inner_radius_);
  }
#include "ring.hpp"
#include <stdexcept>
#include <cmath>

namespace usmanov
{
  Ring::Ring(double inner_radius, double outer_radius, const point_t &center):
    inner_radius_(inner_radius),
    outer_radius_(outer_radius),
    center_(center)
  {
    if (inner_radius <= 0.0 || outer_radius <= inner_radius)
    {
      throw std::invalid_argument("Invalid ring radii");
    }
  }

  double Ring::getArea() const
  {
    const double pi = std::acos(-1.0);
    return pi * (outer_radius_ * outer_radius_ - inner_radius_ * inner_radius_);
  }

  rectangle_t Ring::getFrameRect() const
  {
    const double diameter = 2.0 * outer_radius_;
    return {diameter, diameter, center_};
  }

  void Ring::move(const point_t &pos)
  {
    center_ = pos;
  }

  void Ring::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Ring::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    inner_radius_ *= k;
    outer_radius_ *= k;
  }
}
