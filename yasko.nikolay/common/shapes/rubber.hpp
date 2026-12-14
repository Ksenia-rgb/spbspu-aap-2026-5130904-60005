#ifndef RUBBER_HPP
#define RUBBER_HPP

#include "../shapes/shape.hpp"
namespace yasko
{
  class Rubber : public Shape
  {
  public:
    Rubber(const point_t &big_center, double big_radius, const point_t &small_center, double small_radius);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape *clone() const override;

  private:
    point_t big_center_;
    double big_radius_;
    point_t small_center_;
    double small_radius_;
  };
}

#endif
