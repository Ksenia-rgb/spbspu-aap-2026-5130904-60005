#ifndef YASKO_RECTANGLE_HPP
#define YASKO_RECTANGLE_HPP

#include "../shapes/shape.hpp"

namespace yasko
{
  class rectangle: public Shape
  {
  public:
    rectangle(const point_t &center, double width, double height);
    rectangle(const point_t &left_corner, const point_t &right_corner);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    point_t center_;
    double width_;
    double height_;
  };
}

#endif
