#include <shapes/diamond.hpp>
#include <stdexcept>

yasko::diamond::diamond(const point_t &center, double verticalDiag, double horizontalDiag):
  center_(center),
  verticalDiag_(verticalDiag),
  horizontalDiag_(horizontalDiag)
{
  if (horizontalDiag_ <= 0.0 || verticalDiag_ <= 0.0)
  {
    throw std::invalid_argument("diamond: diagonals must be > 0");
  }
}
double yasko::diamond::getArea() const
{
  return 0.5 * verticalDiag_ * horizontalDiag_;
}
yasko::rectangle_t yasko::diamond::getFrameRect() const
{
  return {horizontalDiag_, verticalDiag_, center_};
}
void yasko::diamond::move(const point_t &p)
{
  center_ = p;
}
void yasko::diamond::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}
void yasko::diamond::scale(double k)
{
  if (k <= 0.0)
  {
    throw std::invalid_argument("Scale : 'k' must be > 0");
  }
  horizontalDiag_ *= k;
  verticalDiag_ *= k;
}
