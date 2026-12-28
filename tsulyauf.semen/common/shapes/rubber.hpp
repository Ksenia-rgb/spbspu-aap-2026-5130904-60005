#ifndef RUBBER_HPP
#define RUBBER_HPP

#include "./base-types.hpp"
#include "./shape.hpp"

namespace tsulyauf
{

  class Rubber final: public Shape
  {
  public:
    Rubber(double radius_external, double radius_internal, point_t pos_external, point_t pos_internal);

    double getArea() const override;

    rectangle_t getFrameRect() const override;

    void move(double dx, double dy) override;

    void move(point_t pos) override;

    Shape* clone() const override;

  private:
    double radius_external_;
    double radius_internal_;
    point_t pos_external_;
    point_t pos_internal_;

    void doScale(double k) override;
  };

}

#endif
