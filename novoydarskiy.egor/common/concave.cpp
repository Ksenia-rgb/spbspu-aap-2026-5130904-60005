#include "concave.hpp"
#include <stdexcept>
#include <cmath>

namespace novoydarskiy
{

  double Concave::cross(const point_t& o, const point_t& a, const point_t& b)
  {
    return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x);
  }

  double Concave::triangleArea(const point_t& a, const point_t& b, const point_t& c)
  {
    return 0.5 * std::abs(cross(a, b, c));
  }

  bool Concave::isValid() const
  {
    for (int i = 0; i < 4; ++i)
    {
      for (int j = i + 1; j < 4; ++j)
      {
        if (p_[i].x == p_[j].x && p_[i].y == p_[j].y)
        {
          return false;
        }
      }
    }
    double s[4];
    for (int i = 0; i < 4; ++i)
    {
      s[i] = cross(p_[i], p_[(i + 1) % 4], p_[(i + 2) % 4]);
    }
    bool hasPos = false, hasNeg = false;
    for (int i = 0; i < 4; ++i)
    {
      if (s[i] > 0)
      {
        hasPos = true;
      }
      if (s[i] < 0)
      {
        hasNeg = true;
      }
      if (s[i] == 0)
      {
        throw std::invalid_argument("Четырехугольник вырожденный");
      }
    }
    return hasPos && hasNeg;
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
    center_ = c;
  }

  double Concave::getArea() const
  {
    return triangleArea(p_[0], p_[1], p_[2]) + triangleArea(p_[0], p_[2], p_[3]);
  }

  rectangle_t Concave::getFrameRect() const
  {
    double minX = p_[0].x, maxX = p_[0].x;
    double minY = p_[0].y, maxY = p_[0].y;
    for (int i = 1; i < 4; ++i)
    {
      if (p_[i].x < minX)
      {
        minX = p_[i].x;
      }
      if (p_[i].x > maxX)
      {
        maxX = p_[i].x;
      }
      if (p_[i].y < minY)
      {
        minY = p_[i].y;
      }
      if (p_[i].y > maxY)
      {
        maxY = p_[i].y;
      }
    }
    point_t pos{(minX + maxX) / 2.0, (minY + maxY) / 2.0};
    return {maxX - minX, maxY - minY, pos};
  }

  void Concave::move(double dx, double dy)
  {
    for (int i = 0; i < 4; ++i)
    {
      p_[i].x += dx;
      p_[i].y += dy;
    }
    center_.x += dx;
    center_.y += dy;
  }

  void Concave::move(const point_t& pos)
  {
    double dx = pos.x - center_.x;
    double dy = pos.y - center_.y;
    move(dx, dy);
  }

  void Concave::scale(double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("Коэффицент масштабирования должен быть > 0");
    }
    for (int i = 0; i < 4; ++i)
    {
      p_[i].x = center_.x + (p_[i].x - center_.x) * factor;
      p_[i].y = center_.y + (p_[i].y - center_.y) * factor;
    }
  }

}
