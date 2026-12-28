#ifndef POLYGON_HPP
#define POLYGON_HPP

#include <cstddef>

#include "shape.hpp"
#include "base-types.hpp"

namespace isaev
{
  class Polygon final: public Shape
  {
  public:
    Polygon(const point_t* vertices, std::size_t count);
    Polygon(const Polygon& other);
    Polygon& operator=(const Polygon& other);
    ~Polygon() override;

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape* clone() const override;

  private:
    point_t* vertices_;
    std::size_t count_;
  };
}

#endif
