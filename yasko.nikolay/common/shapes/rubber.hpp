#ifndef YASKO_RUBBER_HPP
#define YASKO_RUBBER_HPP

#include "../shapes/shape.hpp"
namespace yasko
{
  class rubber: public Shape
  {
  public:
    rubber(const point_t &bigCenter, double bigRadius, const point_t &smallCener, double smallRadius);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    point_t bigCenter_;
    double bigRadius_;
    point_t smallCenter_;
    double smallRadius_;
  };
}

#endif
