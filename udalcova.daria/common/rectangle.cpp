#include "rectangle.hpp"

#include <cmath>
#include <stdexcept>

udalcova::Rectangle::Rectangle(const double width, const double height, const point_t & pos):
  width_(width),
  height_(height),
  pos_(pos)
{
  if (!std::isfinite(pos_.x) || !std::isfinite(pos_.y) || !std::isfinite(width_) || !std::isfinite(height_))
  {
    throw std::invalid_argument("Wrong rectangle");
  }
  if (width_ <= 0 || height_ <= 0)
  {
    throw std::invalid_argument("Wrong sides");
  }
}

double udalcova::Rectangle::getArea() const noexcept
{
  return width_ * height_;
}

udalcova::rectangle_t udalcova::Rectangle::getFrameRect() const noexcept
{
  return rectangle_t{width_, height_, pos_};
}

void udalcova::Rectangle::move(const point_t & pos) noexcept
{
  pos_ = pos;
}

void udalcova::Rectangle::move(const double dx, const double dy) noexcept
{
  pos_.x += dx;
  pos_.y += dy;
}

void udalcova::Rectangle::scale(const double k)
{
  if (!std::isfinite(k) || k <= 0)
  {
    throw std::invalid_argument("Wrong scale");
  }
  width_ *= k;
  height_ *= k;
}
