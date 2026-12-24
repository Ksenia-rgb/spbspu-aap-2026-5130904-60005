#include "circle.hpp"

#include <cmath>

#include "constants.hpp"

Circle::Circle(double radius, const point_t& pos):
  radius_(radius),
  pos_(pos)
{}

double Circle::getArea() const
{
  return std::acos(-1.0) * radius_ * radius_;
}

rectangle_t Circle::getFrameRect() const
{
  return {radius_ * constants::two, radius_ * constants::two, pos_};
}

void Circle::move(const point_t& pos)
{
  pos_ = pos;
}

void Circle::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void Circle::scale(double k)
{
  radius_ *= k;
}
