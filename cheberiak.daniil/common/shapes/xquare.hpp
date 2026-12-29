#ifndef XQUARE_HPP
#define XQUARE_HPP
#include "base-types.hpp"
#include "shape.hpp"

namespace cheberiak
{
  class Xquare: public Shape
  {
    double side_;
    point_t pos_;
  public:
    Xquare(double side, point_t pos);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t point) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape* clone() const override;
    ~Xquare() = default;
  };
}
#endif
