#include "diamond.hpp"

#include <stdexcept>

#include "base-types.hpp"
#include "constants.hpp"

namespace laptev
{
  Diamond::Diamond(double diag_h, double diag_v, const point_t& pos):
    diag_h_(diag_h),
    diag_v_(diag_v),
    pos_(pos)
  {
    if (!(diag_h_ > 0.0) || !(diag_v_ > 0.0))
    {
      throw std::invalid_argument("Diamond: diagonals must be positive");
    }
  }

  double Diamond::getArea() const
  {
    return constants::half * diag_h_ * diag_v_;
  }

  rectangle_t Diamond::getFrameRect() const
  {
    return {diag_h_, diag_v_, pos_};
  }

  void Diamond::move(const point_t& pos)
  {
    pos_ = pos;
  }

  void Diamond::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Diamond::scale(double k)
  {
    if (!(k > 0.0))
    {
      throw std::invalid_argument("Diamond: scaling factor must be positive");
    }

    diag_h_ *= k;
    diag_v_ *= k;
  }
}
