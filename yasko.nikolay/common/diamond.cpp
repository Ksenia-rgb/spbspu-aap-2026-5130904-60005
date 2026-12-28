#include "shapes/diamond.hpp"
#include <stdexcept>

yasko::Diamond::Diamond(const point_t &center, double vertical_diag, double horizontal_diag):
  center_(center),
  vertical_diag_(vertical_diag),
  horizontal_diag_(horizontal_diag)
{
  if (horizontal_diag_ <= 0.0 || vertical_diag_ <= 0.0)
  {
    throw std::invalid_argument("diamond: diagonals must be > 0");
  }
}
double yasko::Diamond::getArea() const
{
  return vertical_diag_ * horizontal_diag_ / 2;
}
yasko::rectangle_t yasko::Diamond::getFrameRect() const
{
  return {horizontal_diag_, vertical_diag_, center_};
}
void yasko::Diamond::move(const point_t &p)
{
  center_ = p;
}
void yasko::Diamond::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}
void yasko::Diamond::scale(double k)
{
  if (k <= 0.0)
  {
    throw std::invalid_argument("Scale : 'k' must be > 0");
  }
  horizontal_diag_ *= k;
  vertical_diag_ *= k;
}
yasko::Shape *yasko::Diamond::clone() const
{
  return new Diamond(*this);
}
