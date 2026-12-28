#ifndef COMPLEXQUAD_HPP
#define COMPLEXQUAD_HPP

#include <cstddef>
#include "base-types.hpp"
#include "shape.hpp"

namespace psareva
{
  class Complexquad: public Shape
  {
  public:
    Complexquad(const point_t& a, const point_t& b, const point_t& c, const point_t& d);
    Complexquad* clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    static constexpr std::size_t vertices_count = 4;
    point_t vertices_[vertices_count];
    point_t center_;
  };
}

#endif
