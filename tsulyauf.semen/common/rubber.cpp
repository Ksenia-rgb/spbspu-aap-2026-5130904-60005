#include "./shapes/rubber.hpp"

#include <cmath>
#include <stdexcept>

#include "shapes/shape.hpp"

namespace
{

  const double pi = 3.14159265358979323846;

}

tsulyauf::Rubber::Rubber(double radius_external, double radius_internal, point_t pos_external, point_t pos_internal):
  radius_external_(radius_external),
  radius_internal_(radius_internal),
  pos_external_(pos_external),
  pos_internal_(pos_internal)
{
  const double dx = pos_external.x - pos_internal.x;
  const double dy = pos_external.y - pos_internal.y;
  const double d = std::sqrt(dx * dx + dy * dy);
  if (radius_external <= 0.0 || radius_internal <= 0.0 || d == 0.0 || d + radius_internal >= radius_external)
  {
    throw std::invalid_argument("Wrong rubber sizes!");
  }
}

double tsulyauf::Rubber::getArea() const
{
  return (radius_external_ * radius_external_ - radius_internal_ * radius_internal_) * pi;
}

tsulyauf::rectangle_t tsulyauf::Rubber::getFrameRect() const
{
  return rectangle_t{radius_external_ * 2, radius_external_ * 2, pos_external_};
}

void tsulyauf::Rubber::move(double dx, double dy)
{
  pos_external_.x += dx;
  pos_external_.y += dy;
  pos_internal_.x += dx;
  pos_internal_.y += dy;
}

void tsulyauf::Rubber::move(point_t pos)
{
  const double dx = pos.x - pos_internal_.x;
  const double dy = pos.y - pos_internal_.y;
  move(dx, dy);
}

void tsulyauf::Rubber::doScale(double k)
{
  const double dx = (pos_external_.x - pos_internal_.x) * k;
  const double dy = (pos_external_.y - pos_internal_.y) * k;

  pos_external_.x = pos_internal_.x + dx;
  pos_external_.y = pos_internal_.y + dy;

  radius_external_ *= k;
  radius_internal_ *= k;
}

tsulyauf::Shape* tsulyauf::Rubber::clone() const
{
  return new Rubber(*this);
}
