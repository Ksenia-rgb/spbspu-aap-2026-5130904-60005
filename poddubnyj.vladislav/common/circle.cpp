#include "circle.hpp"
#include <stdexcept>

namespace {
  const double PI = 3.14159265358979323846;
}

poddubnyj::Circle::Circle(double radius, const point_t &pos):
  radius_(radius),
  pos_(pos)
{
  if (radius_ <= 0.0) {
    throw std::invalid_argument("Invalid circle radius");
  }
}

double poddubnyj::Circle::getArea() const
{
  return PI * radius_ * radius_;
}

poddubnyj::rectangle_t poddubnyj::Circle::getFrameRect() const
{
  const double diameter = radius_ + radius_;
  return {diameter, diameter, pos_};
}

void poddubnyj::Circle::move(const point_t &pos)
{
  pos_ = pos;
}

void poddubnyj::Circle::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void poddubnyj::Circle::scale(double k)
{
  if (k <= 0.0) {
    throw std::invalid_argument("Invalid scale factor");
  }
  radius_ *= k;
}

poddubnyj::Shape *poddubnyj::Circle::clone() const
{
  return new Circle(*this);
}
