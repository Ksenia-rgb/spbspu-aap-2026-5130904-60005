#include "./shapes/complexquad.hpp"
#include <cmath>
#include <stdexcept>

namespace andrijchuk
{
  Complexquad::Complexquad(point_t a, point_t b, point_t c, point_t d):
    vert_{a, b, c, d},
    pos{0.0, 0.0}
  {
    double ux = b.x - a.x;
    double uy = b.y - a.y;
    double wx = d.x - c.x;
    double wy = d.y - c.y;
    double vect_prod = ux * wy - uy * wx;
    if (vect_prod == 0.0)
    {
      throw std::invalid_argument("Incorrect complexquad");
    }
    double t = ((c.x - a.x) * wy - (c.y - a.y) * wx) / vect_prod;
    double s = ((c.x - a.x) * uy - (c.y - a.y) * ux) / vect_prod;
    if (t <= 0.0 || t >= 1.0 || s <= 0.0 || s >= 1.0)
    {
      throw std::invalid_argument("Incorrect complexquad");
    }
    pos = {a.x + t * ux, a.y + t * uy};
  }

  double Complexquad::getArea() const noexcept
  {
    double ux = vert_[1].x - pos.x;
    double uy = vert_[1].y - pos.y;
    double wx = vert_[2].x - pos.x;
    double wy = vert_[2].y - pos.y;
    double first = std::abs(ux * wy - uy * wx) / 2;

    ux = vert_[3].x - pos.x;
    uy = vert_[3].y - pos.y;
    wx = vert_[0].x - pos.x;
    wy = vert_[0].y - pos.y;
    double second = std::abs(ux * wy - uy * wx) / 2;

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
    move(pnt.x - pos.x, pnt.y - pos.y);
  }

  void Complexquad::move(double dx, double dy) noexcept
  {
    for (std::size_t i = 0; i < numb_vert_cq; i++)
    {
      vert_[i].x += dx;
      vert_[i].y += dy;
    }
    pos.x += dx;
    pos.y += dy;
  }

  void Complexquad::scale(double mult)
  {
    if (mult <= min_mult)
    {
      throw std::invalid_argument("Incorrect multiplier");
    }
    for (std::size_t i = 0; i < numb_vert_cq; i++)
    {
      vert_[i].x = pos.x + mult * (vert_[i].x - pos.x);
      vert_[i].y = pos.y + mult * (vert_[i].y - pos.y);
    }
  }
}
