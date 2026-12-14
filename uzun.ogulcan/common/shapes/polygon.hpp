#ifndef POLYGON_HPP
#define POLYGON_HPP

#include <cstddef>
#include "base-types.hpp"
#include "shape.hpp"

namespace uzun
{
  class Polygon: public Shape
  {
  public:
    Polygon(const point_t * points, std::size_t count);
    Polygon(const Polygon & other);
    Polygon(Polygon && other) noexcept;
    ~Polygon() override;
    Polygon & operator=(const Polygon & other);
    Polygon & operator=(Polygon && other) noexcept;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t point) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
  private:
    point_t * points_;
    std::size_t count_;
    point_t getCenter() const;
  };
}

#endif
