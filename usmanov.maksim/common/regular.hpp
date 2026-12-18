#ifndef REGULAR_HPP
#define REGULAR_HPP

#include <cstddef>
#include "shape.hpp"

namespace usmanov
{
  class Regular: public Shape
  {
  public:
    Regular(std::size_t vertices, double radius, const point_t &center);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    std::size_t vertices_;
    double radius_;
    point_t center_;
  };
}

#endif
