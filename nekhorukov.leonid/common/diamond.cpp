#include "diamond.hpp"

#include <stdexcept>

namespace nekhorukov
{
  const double kHalf = 0.5;
}

nekhorukov::Diamond::Diamond(const point_t & center, double diag_x, double diag_y):
  center_(center),
  diag_x_(diag_x),
  diag_y_(diag_y)
{
  if (diag_x <= 0.0 || diag_y <= 0.0)
  {
    throw std::invalid_argument("Diamond diagonals must be positive");
  }
}

double nekhorukov::Diamond::getArea() const
{
  return diag_x_ * diag_y_ * kHalf;
}

nekhorukov::rectangle_t nekhorukov::Diamond::getFrameRect() const
{
  return {diag_x_, diag_y_, center_};
}

void nekhorukov::Diamond::move(const point_t & point)
{
  center_ = point;
}

void nekhorukov::Diamond::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void nekhorukov::Diamond::scale(double coefficient)
{
  if (coefficient <= 0.0)
  {
    throw std::invalid_argument("Scale coefficient must be positive");
  }
  diag_x_ *= coefficient;
  diag_y_ *= coefficient;
}

nekhorukov::Diamond * nekhorukov::Diamond::clone() const
{
  return new Diamond(*this);
}
