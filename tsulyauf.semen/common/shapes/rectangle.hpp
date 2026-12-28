#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "./base-types.hpp"
#include "./shape.hpp"

namespace tsulyauf
{

  class Rectangle final: public Shape
  {
  public:
    Rectangle(double width, double height, point_t pos);

    double getArea() const override;

    rectangle_t getFrameRect() const override;

    void move(double dx, double dy) override;

    void move(point_t pos) override;

    Shape* clone() const override;

  private:
    rectangle_t figure_;

    void doScale(double k) override;
  };

}

#endif
