#ifndef NEKHORUKOV_TRIANGLE_HPP
#define NEKHORUKOV_TRIANGLE_HPP

#include "shape.hpp"

namespace nekhorukov
{
  class Triangle : public Shape
  {
  public:
    Triangle(const point_t & a, const point_t & b, const point_t & c);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & point) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;
    Triangle * clone() const override;
  private:
    point_t getCenter() const;
    point_t a_;
    point_t b_;
    point_t c_;
  };
}

#endif
