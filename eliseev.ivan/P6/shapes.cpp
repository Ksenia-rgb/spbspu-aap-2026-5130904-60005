#include "shapes.hpp"

#include <cmath>
#include <stdexcept>

namespace
{
  const double TWO = 2.0;
  const double HALF = 0.5;
  const double PI = 3.14159265358979323846;
  const double ZERO = 0.0;
}

namespace eliseev
{
  Rectangle::Rectangle(double width, double height, const point_t& pos):
    width_(width),
    height_(height),
    pos_(pos)
  {
    if (width_ <= ZERO || height_ <= ZERO)
    {
      throw std::invalid_argument("Invalid rectangle dimensions");
    }
  }

  double Rectangle::getArea() const
  {
    return width_ * height_;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return {width_, height_, pos_};
  }

  void Rectangle::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Rectangle::move(const point_t& pos)
  {
    pos_ = pos;
  }

  void Rectangle::scale(double k)
  {
    if (k <= ZERO)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    width_ *= k;
    height_ *= k;
  }

  Shape* Rectangle::clone() const
  {
    return new Rectangle(*this);
  }

  Ellipse::Ellipse(double rx, double ry, const point_t& pos):
    rx_(rx),
    ry_(ry),
    pos_(pos)
  {
    if (rx_ <= ZERO || ry_ <= ZERO)
    {
      throw std::invalid_argument("Invalid ellipse radii");
    }
  }

  double Ellipse::getArea() const
  {
    return PI * rx_ * ry_;
  }

  rectangle_t Ellipse::getFrameRect() const
  {
    return {TWO * rx_, TWO * ry_, pos_};
  }

  void Ellipse::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Ellipse::move(const point_t& pos)
  {
    pos_ = pos;
  }

  void Ellipse::scale(double k)
  {
    if (k <= ZERO)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    rx_ *= k;
    ry_ *= k;
  }

  Shape* Ellipse::clone() const
  {
    return new Ellipse(*this);
  }

  Regular::Regular(int angles, double radius, const point_t& pos):
    angles_(angles),
    radius_(radius),
    pos_(pos)
  {
    if (angles_ < 3 || radius_ <= ZERO)
    {
      throw std::invalid_argument("Invalid regular polygon");
    }
  }

  double Regular::getArea() const
  {
    return HALF * angles_ * radius_ * radius_ * std::sin(TWO * PI / angles_);
  }

  rectangle_t Regular::getFrameRect() const
  {
    double min_x = radius_;
    double max_x = -radius_;
    double min_y = radius_;
    double max_y = -radius_;

    for (int i = 0; i < angles_; ++i)
    {
      const double angle = TWO * PI * i / angles_;
      const double x = radius_ * std::cos(angle);
      const double y = radius_ * std::sin(angle);

      if (x < min_x)
      {
        min_x = x;
      }
      if (x > max_x)
      {
        max_x = x;
      }
      if (y < min_y)
      {
        min_y = y;
      }
      if (y > max_y)
      {
        max_y = y;
      }
    }

    return {max_x - min_x, max_y - min_y, pos_};
  }

  void Regular::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Regular::move(const point_t& pos)
  {
    pos_ = pos;
  }

  void Regular::scale(double k)
  {
    if (k <= ZERO)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    radius_ *= k;
  }

  Shape* Regular::clone() const
  {
    return new Regular(*this);
  }
}
