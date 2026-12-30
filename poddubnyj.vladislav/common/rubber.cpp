#include "rubber.hpp"
#include <cmath>
#include <stdexcept>

namespace {
  const double PI = 3.14159265358979323846;
}

poddubnyj::Rubber::Rubber(double inner_radius, const point_t &inner_pos, double outer_radius, const point_t &outer_pos):
  inner_radius_(inner_radius),
  inner_pos_(inner_pos),
  outer_radius_(outer_radius),
  outer_pos_(outer_pos)
{
  if (inner_radius_ <= 0.0 || outer_radius_ <= inner_radius_) {
    throw std::invalid_argument("Invalid rubber radii");
  }
  const double dx = outer_pos_.x - inner_pos_.x;
  const double dy = outer_pos_.y - inner_pos_.y;
  const double dist = std::sqrt(dx * dx + dy * dy);
  if (dist + inner_radius_ >= outer_radius_) {
    throw std::invalid_argument("Inner circle must lie strictly inside outer circle");
  }
}

double poddubnyj::Rubber::getArea() const
{
  return PI * (outer_radius_ * outer_radius_ - inner_radius_ * inner_radius_);
}

poddubnyj::rectangle_t poddubnyj::Rubber::getFrameRect() const
{
  const double diameter = outer_radius_ + outer_radius_;
  return {diameter, diameter, outer_pos_};
}

void poddubnyj::Rubber::move(const point_t &pos)
{
  const double dx = pos.x - inner_pos_.x;
  const double dy = pos.y - inner_pos_.y;
  move(dx, dy);
}

void poddubnyj::Rubber::move(double dx, double dy)
{
  inner_pos_.x += dx;
  inner_pos_.y += dy;
  outer_pos_.x += dx;
  outer_pos_.y += dy;
}

void poddubnyj::Rubber::scale(double k)
{
  if (k <= 0.0) {
    throw std::invalid_argument("Invalid scale factor");
  }
  inner_radius_ *= k;
  outer_radius_ *= k;
  outer_pos_.x = inner_pos_.x + (outer_pos_.x - inner_pos_.x) * k;
  outer_pos_.y = inner_pos_.y + (outer_pos_.y - inner_pos_.y) * k;
}

poddubnyj::Shape *poddubnyj::Rubber::clone() const
{
  return new Rubber(*this);
}
