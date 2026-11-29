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
    double pos_x = (vert_[0].x + vert_[1].x + vert_[2].x) / 3;
    double pos_y = (vert_[0].y + vert_[1].y + vert_[2].y) / 3;
    pos = {pos_x, pos_y};
  }

  double Triangle::getArea() const noexcept
  {
    double ux = vert_[1].x - vert_[0].x, uy = vert_[1].y - vert_[0].y;
    double wx = vert_[2].x - vert_[0].x, wy = vert_[2].y - vert_[0].y;
    double vec_prod = ux * wy - uy * wx;
    return std::abs(vec_prod) / 2;
  }

  rectangle_t Triangle::getFrameRect() const noexcept
  {
    double top = vert_[0].y, bottom = vert_[0].y, right = vert_[0].x, left = vert_[0].x;
    for (std::size_t i = 1; i < numb_vert_tr; i++)
    {
      top = vert_[i].y > top ? vert_[i].y : top;
      bottom = vert_[i].y < bottom ? vert_[i].y : bottom;
      right = vert_[i].x > right ? vert_[i].x : right;
      left = vert_[i].x < left ? vert_[i].x : left;
    }
    double rect_width = right - left;
    double rect_height = top - bottom;
    double rect_pos_x = (right + left) / 2, rect_pos_y = (top + bottom) / 2;
    rectangle_t rect = {rect_width, rect_height, {rect_pos_x, rect_pos_y}};
    return rect;
  }

  void Triangle::move(point_t pnt) noexcept
  {
    move(pnt.x - pos.x, pnt.y - pos.y);
  }

  void Triangle::move(double dx, double dy) noexcept
  {
    for (std::size_t i = 0; i < numb_vert_tr; i++)
    {
      vert_[i].x += dx;
      vert_[i].y += dy;
    }
    pos.x += dx;
    pos.y += dy;
  }

  void Triangle::scale(double mult)
  {
    if (mult <= min_mult)
    {
      throw std::invalid_argument("Incorrect multiplier");
    }
    vert_[0] = {pos.x + mult * (vert_[0].x - pos.x), pos.y + mult * (vert_[0].y - pos.y)};
    vert_[1] = {pos.x + mult * (vert_[1].x - pos.x), pos.y + mult * (vert_[1].y - pos.y)};
    vert_[2] = {pos.x + mult * (vert_[2].x - pos.x), pos.y + mult * (vert_[2].y - pos.y)};
  }
}
