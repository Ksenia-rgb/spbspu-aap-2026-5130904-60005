#include "circle.hpp"

#include <stdexcept>

#include "base-types.hpp"
#include "constants.hpp"

namespace laptev
{
  Circle::Circle(double radius, const point_t& pos):
    radius_(radius),
    pos_(pos)
  {
    if (!(radius_ > 0.0))
    {
      throw std::invalid_argument("Circle: radius must be positive");
    }
  }

  double Circle::getArea() const
  {
    return constants::pi * radius_ * radius_;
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
    if (!(k > 0.0))
    {
      throw std::invalid_argument("Circle: scaling factor must be positive");
    }

    radius_ *= k;
  }
}
