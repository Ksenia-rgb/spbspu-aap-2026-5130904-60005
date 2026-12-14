#include "shapes/diamond.hpp"

#include <stdexcept>

denisevich::Diamond::Diamond(double dgx, double dgy, point_t c):
  diagx_(dgx),
  diagy_(dgy),
  center_(c)
{
  if (dgx <= 0.0 || dgy <= 0.0)
  {
    throw std::invalid_argument("Diamond : diagonals must be positive");
  }
}

denisevich::Diamond::Diamond(const Diamond& other):
  diagx_(other.diagx_),
  diagy_(other.diagy_),
  center_(other.center_)
{
}

denisevich::Shape* denisevich::Diamond::clone() const
{
  return new Diamond(*this);
}

double denisevich::Diamond::getArea() const
{
  const double half = 0.5;
  return half * diagx_ * diagy_;
}

denisevich::rectangle_t denisevich::Diamond::getFrameRect() const
{
  const rectangle_t back{center_, diagx_, diagy_};
  return back;
}

void denisevich::Diamond::move(point_t p)
{
  center_ = p;
}

void denisevich::Diamond::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void denisevich::Diamond::scale(double k)
{
  if (k <= 0.0)
  {
    throw std::invalid_argument("Diamond.scale() : invalid size factor");
  }
  diagx_ *= k;
  diagy_ *= k;
}
