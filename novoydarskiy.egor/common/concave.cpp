#include "concave.hpp"
#include <stdexcept>
#include <cmath>
#include <cstddef>

namespace novoydarskiy
{
  constexpr double ODNA_VTORAYA = 0.5;

  double Concave::cross(const point_t& o, const point_t& a, const point_t& b)
  {
    return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x);
  }

  double Concave::triangleArea(const point_t& a, const point_t& b, const point_t& c)
  {
    return ODNA_VTORAYA * std::abs(cross(a, b, c));
  }

  bool Concave::isValid() const
  {
    for (std::size_t i = 0; i < 4; ++i)
    {
      for (std::size_t j = i + 1; j < 4; ++j)
      {
        if (p_[i].x == p_[j].x && p_[i].y == p_[j].y)
        {
          return false;
        }
      }
    }
    double s[4];
    for (std::size_t i = 0; i < 4; ++i)
    {
      s[i] = cross(p_[i], p_[(i + 1) % 4], p_[(i + 2) % 4]);
    }
    bool has_pos = false, has_neg = false;
    for (std::size_t i = 0; i < 4; ++i)
    {
      if (s[i] > 0)
      {
        has_pos = true;
      }
      if (s[i] < 0)
      {
        has_neg = true;
      }
      if (s[i] == 0)
      {
        throw std::invalid_argument("Четырехугольник вырожденный");
      }
    }
    return has_pos && has_neg;
  }

  Concave::Concave(const point_t& a, const point_t& b, const point_t& c, const point_t& d)
  {
    p_[0] = a;
    p_[1] = b;
    p_[2] = c;
    p_[3] = d;
    if (!isValid())
    {
      throw std::invalid_argument("Такого невыпуклого четырехугольника не существует");
    }
    center_ = getFrameRect().pos;
  }

  double Concave::getArea() const
  {
    return triangleArea(p_[0], p_[1], p_[2]) + triangleArea(p_[0], p_[2], p_[3]);
  }

  rectangle_t Concave::getFrameRect() const
  {
    double min_x = p_[0].x, max_x = p_[0].x;
    double min_y = p_[0].y, max_y = p_[0].y;
    for (std::size_t i = 1; i < 4; ++i)
    {
      if (p_[i].x < min_x)
      {
        min_x = p_[i].x;
      }
      if (p_[i].x > max_x)
      {
        max_x = p_[i].x;
      }
      if (p_[i].y < min_y)
      {
        min_y = p_[i].y;
      }
      if (p_[i].y > max_y)
      {
        max_y = p_[i].y;
      }
    }
    const point_t pos{(min_x + max_x) / 2.0, (min_y + max_y) / 2.0};
    return {max_x - min_x, max_y - min_y, pos};
  }

  void Concave::move(double dx, double dy)
  {
    for (std::size_t i = 0; i < 4; ++i)
    {
      p_[i].x += dx;
      p_[i].y += dy;
    }
    center_.x += dx;
    center_.y += dy;
  }

  void Concave::move(const point_t& pos)
  {
    const double dx = pos.x - center_.x;
    const double dy = pos.y - center_.y;
    move(dx, dy);
  }

  void Concave::scale(double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("Коэффицент масштабирования должен быть > 0");
    }
    for (std::size_t i = 0; i < 4; ++i)
    {
      p_[i].x = center_.x + (p_[i].x - center_.x) * factor;
      p_[i].y = center_.y + (p_[i].y - center_.y) * factor;
    }
  }

  Shape* Concave::clone() const
  {
    return new Concave(*this);
  }
}
