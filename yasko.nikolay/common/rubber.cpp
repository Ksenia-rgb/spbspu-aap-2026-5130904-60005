#include "shapes/rubber.hpp"
#include <stdexcept>
#include <cmath>

namespace yasko
{
  const double pi = std::acos(-1);
}
yasko::Rubber::Rubber(const point_t &big_center, double big_radius, const point_t &small_center, double small_radius):
  big_center_(big_center),
  big_radius_(big_radius),
  small_center_(small_center),
  small_radius_(small_radius)
{
  if (small_radius_ <= 0.0 || big_radius_ <= 0.0)
  {
    throw std::invalid_argument("rubber : radius must be > 0");
  }
  const double dist
      = std::sqrt(std::pow(small_center_.x - big_center_.x, 2) + std::pow(small_center_.y - big_center_.y, 2));
  if (dist == 0.0)
  {
    throw std::invalid_argument("rubber : circles must not be coaxial");
  }
  if (dist + small_radius_ > big_radius_)
  {
    throw std::invalid_argument("rubber : small circle must be inside");
  }
}
double yasko::Rubber::getArea() const
{
  return pi * (big_radius_ * big_radius_ - small_radius_ * small_radius_);
}
yasko::rectangle_t yasko::Rubber::getFrameRect() const
{
  return {2 * big_radius_, 2 * big_radius_, big_center_};
}
void yasko::Rubber::move(const point_t &p)
{
  const double dx = p.x - small_center_.x;
  const double dy = p.y - small_center_.y;
  move(dx, dy);
}
void yasko::Rubber::move(double dx, double dy)
{
  small_center_.x += dx;
  small_center_.y += dy;
  big_center_.x += dx;
  big_center_.y += dy;
}
void yasko::Rubber::scale(double k)
{
  if (k <= 0)
  {
    throw std::invalid_argument("scale : 'k' must be > 0 ");
  }
  big_center_.x = small_center_.x + k * (big_center_.x - small_center_.x);
  big_center_.y = small_center_.y + k * (big_center_.y - small_center_.y);
  small_radius_ *= k;
  big_radius_ *= k;
}
yasko::Shape *yasko::Rubber::clone() const
{
  return new Rubber(*this);
}
