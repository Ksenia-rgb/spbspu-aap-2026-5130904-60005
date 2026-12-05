#include "./shapes/complexquad.hpp"
#include <cmath>
#include <stdexcept>

namespace andrijchuk
{
  Complexquad::Complexquad(point_t a, point_t b, point_t c, point_t d):
    vert_{a, b, c, d},
    pos_{0.0, 0.0}
  {
    const double ux = b.x - a.x;
    const double uy = b.y - a.y;
    const double wx = d.x - c.x;
    const double wy = d.y - c.y;
    const double vect_prod = ux * wy - uy * wx;
    if (vect_prod == 0.0)
    {
      throw std::invalid_argument("Incorrect complexquad");
    }
    const double t = ((c.x - a.x) * wy - (c.y - a.y) * wx) / vect_prod;
    const double s = ((c.x - a.x) * uy - (c.y - a.y) * ux) / vect_prod;
    if (t <= 0.0 || t >= 1.0 || s <= 0.0 || s >= 1.0)
    {
      throw std::invalid_argument("Incorrect complexquad");
    }
    pos_ = {a.x + t * ux, a.y + t * uy};
  }

  double Complexquad::getArea() const noexcept
  {
    const double ux1 = vert_[1].x - pos_.x;
    const double uy1 = vert_[1].y - pos_.y;
    const double wx1 = vert_[2].x - pos_.x;
    const double wy1 = vert_[2].y - pos_.y;
    const double first = std::abs(ux1 * wy1 - uy1 * wx1) / 2;

    const double ux2 = vert_[3].x - pos_.x;
    const double uy2 = vert_[3].y - pos_.y;
    const double wx2 = vert_[0].x - pos_.x;
    const double wy2 = vert_[0].y - pos_.y;
    const double second = std::abs(ux2 * wy2 - uy2 * wx2) / 2;

    return first + second;
  }

  rectangle_t Complexquad::getFrameRect() const noexcept
  {
    double left = vert_[0].x;
    double right = vert_[0].x;
    double bottom = vert_[0].y;
    double top = vert_[0].y;
    for (std::size_t i = 1; i < numb_vert_cq; i++)
    {
      left = vert_[i].x < left ? vert_[i].x : left;
      right = vert_[i].x > right ? vert_[i].x : right;
      bottom = vert_[i].y < bottom ? vert_[i].y : bottom;
      top = vert_[i].y > top ? vert_[i].y : top;
    }
    return {right - left, top - bottom, {(left + right) / 2, (bottom + top) / 2}};
  }

  void Complexquad::move(point_t pnt) noexcept
  {
    move(pnt.x - pos_.x, pnt.y - pos_.y);
  }

  void Complexquad::move(double dx, double dy) noexcept
  {
    for (std::size_t i = 0; i < numb_vert_cq; i++)
    {
      vert_[i].x += dx;
      vert_[i].y += dy;
    }
    pos_.x += dx;
    pos_.y += dy;
  }

  void Complexquad::scale(double mult)
  {
    if (mult <= min_mult)
    {
      throw std::invalid_argument("Incorrect multiplier");
    }
    for (std::size_t i = 0; i < numb_vert_cq; i++)
    {
      vert_[i].x = pos_.x + mult * (vert_[i].x - pos_.x);
      vert_[i].y = pos_.y + mult * (vert_[i].y - pos_.y);
    }
  }

  Complexquad *Complexquad::clone() const
  {
    return new Complexquad(*this);
  }
}
