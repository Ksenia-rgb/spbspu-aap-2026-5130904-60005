#ifndef DIAMOND_HPP
#define DIAMOND_HPP

#include "shape.hpp"

namespace denisevich
{
  class Diamond: public Shape
  {
  public:
    Diamond(double dgx, double dgy, point_t c);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    double diagx_;
    double diagy_;
    point_t center_;
  };
}

#endif
