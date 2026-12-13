#ifndef CONCAVE_HPP
#define CONCAVE_HPP

#include "shape.hpp"

namespace novoydarskiy
{
  class Concave: public Shape
  {
  public:
    Concave(const point_t& a, const point_t& b, const point_t& c, const point_t& d);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
    Shape* clone() const override;

  private:
    point_t p_[4];
    point_t center_;

    static double cross(const point_t& o, const point_t& a, const point_t& b);
    static double triangleArea(const point_t& a, const point_t& b, const point_t& c);
    bool isValid() const;
  };
}

#endif
