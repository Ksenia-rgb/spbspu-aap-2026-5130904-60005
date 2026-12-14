#ifndef DIAMOND_HPP
#define DIAMOND_HPP

#include "../shapes/shape.hpp"

namespace yasko
{
  class Diamond : public Shape
  {
  public:
    Diamond(const point_t &center, double vertical_diag, double horizontal_diag);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape *clone() const override;

  private:
    point_t center_;
    double vertical_diag_;
    double horizontal_diag_;
  };
}

#endif
