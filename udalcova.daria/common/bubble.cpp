#include "bubble.hpp"

#include <cmath>
#include <stdexcept>

namespace
{
  constexpr double PI = 3.14159265358979323846;
}

udalcova::Bubble::Bubble(const point_t & pos, const point_t & circle, const double radius):
  pos_(pos),
  circle_(circle),
  radius_(radius)
{
  if (!std::isfinite(pos_.x) || !std::isfinite(pos_.y) || !std::isfinite(circle_.x) || !std::isfinite(circle_.y)
      || !std::isfinite(radius_))
  {
    throw std::invalid_argument("Wrong bubble");
  }
  if (radius_ <= 0)
  {
    throw std::invalid_argument("Wrong radius");
  }
  const double dx = pos_.x - circle_.x;
  const double dy = pos_.y - circle_.y;
  const double dist2 = dx * dx + dy * dy;
  if (dist2 == 0 || dist2 >= radius_ * radius_)
  {
    throw std::invalid_argument("Wrong center");
  }
}

double udalcova::Bubble::getArea() const noexcept
{
  return PI * radius_ * radius_;
}

udalcova::rectangle_t udalcova::Bubble::getFrameRect() const noexcept
{
  return rectangle_t{2 * radius_, 2 * radius_, circle_};
}

void udalcova::Bubble::move(const point_t & pos) noexcept
{
  move(pos.x - pos_.x, pos.y - pos_.y);
}

void udalcova::Bubble::move(const double dx, const double dy) noexcept
{
  pos_.x += dx;
  pos_.y += dy;
  circle_.x += dx;
  circle_.y += dy;
}

void udalcova::Bubble::scale(const double k)
{
  if (!std::isfinite(k) || k <= 0)
  {
    throw std::invalid_argument("Wrong scale");
  }
  circle_.x = pos_.x + (circle_.x - pos_.x) * k;
  circle_.y = pos_.y + (circle_.y - pos_.y) * k;
  radius_ *= k;
}
