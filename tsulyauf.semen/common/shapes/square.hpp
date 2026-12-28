#ifndef SQUARE_HPP
#define SQUARE_HPP

#include "./base-types.hpp"
#include "./shape.hpp"

namespace tsulyauf
{

  class Square final: public Shape
  {
  public:
    Square(double side, point_t pos);

    double getArea() const override;

    rectangle_t getFrameRect() const override;

    void move(double dx, double dy) override;

    void move(point_t pos) override;

    Shape* clone() const override;

  private:
    double side_;
    point_t pos_;

    void doScale(double k) override;
  };

}

#endif
