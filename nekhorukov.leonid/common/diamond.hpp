#ifndef NEKHORUKOV_DIAMOND_HPP
#define NEKHORUKOV_DIAMOND_HPP

#include "shape.hpp"

namespace nekhorukov
{
  class Diamond : public Shape
  {
  public:
    Diamond(const point_t & center, double diag_x, double diag_y);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & point) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;
    Diamond * clone() const override;
  private:
    point_t center_;
    double diag_x_;
    double diag_y_;
  };
}

#endif
