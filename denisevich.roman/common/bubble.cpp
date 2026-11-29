#include "shapes/bubble.hpp"

#include <cmath>
#include <stdexcept>

denisevich::Bubble::Bubble(point_t c, point_t s, double r):
  rad(r),
  center(c),
  strange(s)
{
  const double distance = std::hypot(s.x - c.x, s.y - c.y);
  if (r <= 0.0 || distance <= 0.0 || distance >= r) {
    throw std::invalid_argument("Bubble : unacceptable point or radius");
  }
}

double denisevich::Bubble::getArea() const
{
  const double pi = std::acos(-1.0);
  return pi * rad * rad;
}

denisevich::rectangle_t denisevich::Bubble::getFrameRect() const
{
  const double diameterFactor = 2.0;
  const rectangle_t back{center, diameterFactor * rad, diameterFactor * rad};
  return back;
}

void denisevich::Bubble::move(point_t p)
{
  move(p.x - strange.x, p.y - strange.y);
}

void denisevich::Bubble::move(double dx, double dy)
{
  center.x += dx;
  center.y += dy;
  strange.x += dx;
  strange.y += dy;
}

void denisevich::Bubble::scale(double k)
{
  if (k <= 0.0) {
    throw std::invalid_argument("Bubble.scale() : invalid size factor");
  }
  center.x = strange.x + k * (center.x - strange.x);
  center.y = strange.y + k * (center.y - strange.y);
  rad *= k;
}
