#ifndef COMPLEXQUAD_HPP
#define COMPLEXQUAD_HPP
#include "base-types.hpp"
#include "shape.hpp"

namespace cheberiak
{
  class Complexquad: public Shape
  {
    point_t a_;
    point_t b_;
    point_t c_;
    point_t d_;
  public:
    Complexquad(point_t p1, point_t p2, point_t p3, point_t p4);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t point) override;
    void move(double dx, double dy) noexcept override;
    void scale(double k) override;
    Shape* clone() const override;
    ~Complexquad() = default;
  };
}
#endif
