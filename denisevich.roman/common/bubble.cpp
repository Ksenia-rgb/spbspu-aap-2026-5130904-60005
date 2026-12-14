#include "shapes/bubble.hpp"

#include <cmath>
#include <stdexcept>

denisevich::Bubble::Bubble(point_t c, point_t s, double r):
  rad_(r),
  center_(c),
  strange_(s)
{
  const double distance = std::hypot(s.x - c.x, s.y - c.y);
  if (r <= 0.0 || distance <= 0.0 || distance >= r)
  {
    throw std::invalid_argument("Bubble : unacceptable point or radius");
  }
}

denisevich::Bubble::Bubble(const Bubble& other):
  rad_(other.rad_),
  center_(other.center_),
  strange_(other.strange_)
{
}

denisevich::Shape* denisevich::Bubble::clone() const
{
  return new Bubble(*this);
}

double denisevich::Bubble::getArea() const
{
  const double pi = std::acos(-1.0);
  return pi * rad_ * rad_;
}

denisevich::rectangle_t denisevich::Bubble::getFrameRect() const
{
  const double diameterFactor = 2.0;
  const rectangle_t back{center_, diameterFactor * rad_, diameterFactor * rad_};
  return back;
}

void denisevich::Bubble::move(point_t p)
{
  move(p.x - strange_.x, p.y - strange_.y);
}

void denisevich::Bubble::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
  strange_.x += dx;
  strange_.y += dy;
}

void denisevich::Bubble::scale(double k)
{
  if (k <= 0.0)
  {
    throw std::invalid_argument("Bubble.scale() : invalid size factor");
  }
  center_.x = strange_.x + k * (center_.x - strange_.x);
  center_.y = strange_.y + k * (center_.y - strange_.y);
  rad_ *= k;
}
