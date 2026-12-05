#include "./shapes/triangle.hpp"
#include <cmath>
#include <stdexcept>

namespace andrijchuk
{
  Triangle::Triangle(point_t a, point_t b, point_t c):
    vert_{a, b, c}
  {
    if (getArea() <= min_area)
    {
      throw std::invalid_argument("Incorrect triangle");
    }
    const double pos_x = (vert_[0].x + vert_[1].x + vert_[2].x) / 3;
    const double pos_y = (vert_[0].y + vert_[1].y + vert_[2].y) / 3;
    pos_ = {pos_x, pos_y};
  }

  double Triangle::getArea() const noexcept
  {
    const double ux = vert_[1].x - vert_[0].x;
    const double uy = vert_[1].y - vert_[0].y;
    const double wx = vert_[2].x - vert_[0].x;
    const double wy = vert_[2].y - vert_[0].y;
    const double vec_prod = ux * wy - uy * wx;
    return std::abs(vec_prod) / 2;
  }

  rectangle_t Triangle::getFrameRect() const noexcept
  {
    double top = vert_[0].y;
    double bottom = vert_[0].y;
    double right = vert_[0].x;
    double left = vert_[0].x;
    for (std::size_t i = 1; i < numb_vert_tr; i++)
    {
      top = vert_[i].y > top ? vert_[i].y : top;
      bottom = vert_[i].y < bottom ? vert_[i].y : bottom;
      right = vert_[i].x > right ? vert_[i].x : right;
      left = vert_[i].x < left ? vert_[i].x : left;
    }
    const double rect_width = right - left;
    const double rect_height = top - bottom;
    const double rect_pos_x = (right + left) / 2;
    const double rect_pos_y = (top + bottom) / 2;
    return {rect_width, rect_height, {rect_pos_x, rect_pos_y}};
  }

  void Triangle::move(point_t pnt) noexcept
  {
    move(pnt.x - pos_.x, pnt.y - pos_.y);
  }

  void Triangle::move(double dx, double dy) noexcept
  {
    for (std::size_t i = 0; i < numb_vert_tr; i++)
    {
      vert_[i].x += dx;
      vert_[i].y += dy;
    }
    pos_.x += dx;
    pos_.y += dy;
  }

  void Triangle::scale(double mult)
  {
    if (mult <= min_mult)
    {
      throw std::invalid_argument("Incorrect multiplier");
    }
    for (std::size_t i = 0; i < numb_vert_tr; i++)
    {
      vert_[i].x = pos_.x + mult * (vert_[i].x - pos_.x);
      vert_[i].y = pos_.y + mult * (vert_[i].y - pos_.y);
    }
  }

  Triangle *Triangle::clone() const
  {
    return new Triangle(*this);
  }
}
