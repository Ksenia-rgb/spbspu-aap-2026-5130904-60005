#ifndef POLYGON_HPP
#define POLYGON_HPP

#include <cstddef>

#include "shape.hpp"

namespace novikov
{
  class Polygon: public Shape
  {
  public:
    Polygon(const Polygon& other);
    Polygon(const point_t* vertices, std::size_t count);
    ~Polygon() override;
    Polygon& operator=(const Polygon& other);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& point) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;
    std::unique_ptr< Shape > clone() const override;

  private:
    point_t* vertices_;
    std::size_t count_;

    point_t getCenter() const;
    double getTwiceArea() const;
  };
}

#endif
