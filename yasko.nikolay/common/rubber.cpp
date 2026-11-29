#include <shapes/rubber.hpp>
#include <stdexcept>
#include <cmath>

namespace yasko
{
  double Pi = std::acos(-1);
}
yasko::rubber::rubber(const point_t &bigCenter, double bigRadius, const point_t &smallCenter, double smallRadius):
  bigCenter_(bigCenter),
  bigRadius_(bigRadius),
  smallCenter_(smallCenter),
  smallRadius_(smallRadius)
{
  if (smallRadius_ <= 0.0 || bigRadius_ <= 0.0)
  {
    throw std::invalid_argument("rubber : radius must be > 0");
  }
  double dist = std::sqrt(std::pow(smallCenter_.x - bigCenter_.x, 2) + std::pow(smallCenter_.y - bigCenter_.y, 2));
  if (dist == 0.0)
  {
    throw std::invalid_argument("rubber : circles must not be coaxial");
  }
  if (dist + smallRadius_ > bigRadius_)
  {
    throw std::invalid_argument("rubber : small circle must be inside");
  }
}
double yasko::rubber::getArea() const
{
  return Pi * (bigRadius_ * bigRadius_ - smallRadius_ * smallRadius_);
}
yasko::rectangle_t yasko::rubber::getFrameRect() const
{
  return {2.0 * bigRadius_, 2.0 * bigRadius_, bigCenter_};
}
void yasko::rubber::move(const point_t &p)
{
  double dx = p.x - smallCenter_.x;
  double dy = p.y - smallCenter_.y;
  move(dx, dy);
}
void yasko::rubber::move(double dx, double dy)
{
  smallCenter_.x += dx;
  smallCenter_.y += dy;
  bigCenter_.x += dx;
  bigCenter_.y += dy;
}
void yasko::rubber::scale(double k)
{
  if (k <= 0)
  {
    throw std::invalid_argument("scale : 'k' must be > 0 ");
  }
  bigCenter_.x = smallCenter_.x + k * (bigCenter_.x - smallCenter_.x);
  bigCenter_.y = smallCenter_.y + k * (bigCenter_.y - smallCenter_.y);
  smallRadius_ *= k;
  bigRadius_ *= k;
}
