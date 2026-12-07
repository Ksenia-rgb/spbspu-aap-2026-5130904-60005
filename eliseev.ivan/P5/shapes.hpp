#ifndef SHAPES_HPP
#define SHAPES_HPP

#include <cmath>
#include <stdexcept>
#include "base-types.hpp"
#include "shape.hpp"

namespace eliseev
{
  const double TWO = 2.0;
  const double HALF = 0.5;
  const double PI = 3.14159265358979323846;
  const double ZERO = 0.0;

  class Rectangle: public Shape
  {
  public:
    Rectangle(double width, double height, const point_t& pos):
      width_(width),
      height_(height),
      pos_(pos)
    {
      if (width_ <= ZERO || height_ <= ZERO)
      {
        throw std::invalid_argument("Invalid dimensions");
      }
    }

    double getArea() const override
    {
      return width_ * height_;
    }
    rectangle_t getFrameRect() const override
    {
      return {width_, height_, pos_};
    }
    void move(double dx, double dy) override
    {
      pos_.x += dx;
      pos_.y += dy;
    }
    void move(const point_t& pos) override
    {
      pos_ = pos;
    }

    void scale(double k) override
    {
      if (k <= ZERO)
      {
        throw std::invalid_argument("Invalid scale");
      }
      width_ *= k;
      height_ *= k;
    }

  private:
    double width_;
    double height_;
    point_t pos_;
  };

  class Ellipse: public Shape
  {
  public:
    Ellipse(double rx, double ry, const point_t& pos):
      rx_(rx),
      ry_(ry),
      pos_(pos)
    {
      if (rx_ <= ZERO || ry_ <= ZERO)
      {
        throw std::invalid_argument("Invalid radii");
      }
    }

    double getArea() const override
    {
      return PI * rx_ * ry_;
    }
    rectangle_t getFrameRect() const override
    {
      return {TWO * rx_, TWO * ry_, pos_};
    }
    void move(double dx, double dy) override
    {
      pos_.x += dx;
      pos_.y += dy;
    }
    void move(const point_t& pos) override
    {
      pos_ = pos;
    }

    void scale(double k) override
    {
      if (k <= ZERO)
      {
        throw std::invalid_argument("Invalid scale");
      }
      rx_ *= k;
      ry_ *= k;
    }

  private:
    double rx_;
    double ry_;
    point_t pos_;
  };

  class Regular: public Shape
  {
  public:
    Regular(int angles, double radius, const point_t& pos):
      angles_(angles),
      radius_(radius),
      pos_(pos)
    {
      if (angles_ < 3 || radius_ <= ZERO)
      {
        throw std::invalid_argument("Invalid polygon");
      }
    }

    double getArea() const override
    {
      return HALF * angles_ * radius_ * radius_ * std::sin(TWO * PI / angles_);
    }
    rectangle_t getFrameRect() const override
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
    void move(double dx, double dy) override
    {
      pos_.x += dx;
      pos_.y += dy;
    }
    void move(const point_t& pos) override
    {
      pos_ = pos;
    }

    void scale(double k) override
    {
      if (k <= ZERO)
      {
        throw std::invalid_argument("Invalid scale");
      }
      radius_ *= k;
    }

  private:
    int angles_;
    double radius_;
    point_t pos_;
  };
}

#endif
