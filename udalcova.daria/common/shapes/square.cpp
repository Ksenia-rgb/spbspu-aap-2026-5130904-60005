#include "square.hpp"

#include <cmath>
#include <stdexcept>

udalcova::Square::Square(const point_t & pos, const double side):
  pos_(pos),
  side_(side)
{
  if (!std::isfinite(pos_.x) || !std::isfinite(pos_.y) || !std::isfinite(side_))
  {
    throw std::invalid_argument("Wrong square");
  }
  if (side_ <= 0)
  {
    throw std::invalid_argument("Wrong side");
  }
}

double udalcova::Square::getArea() const noexcept
{
  return side_ * side_;
}

udalcova::rectangle_t udalcova::Square::getFrameRect() const noexcept
{
  return rectangle_t{side_, side_, pos_};
}

void udalcova::Square::move(const point_t & pos) noexcept
{
  pos_ = pos;
}

void udalcova::Square::move(const double dx, const double dy) noexcept
{
  pos_.x += dx;
  pos_.y += dy;
}

void udalcova::Square::scale(const double k)
{
  if (!std::isfinite(k) || k <= 0)
  {
    throw std::invalid_argument("Wrong scale");
  }
  side_ *= k;
}
