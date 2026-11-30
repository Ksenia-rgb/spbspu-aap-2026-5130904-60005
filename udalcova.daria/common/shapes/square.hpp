#ifndef SQUARE_HPP
#define SQUARE_HPP

#include "../base-types.hpp"
#include "../shape.hpp"

namespace udalcova
{
  class Square final: public Shape
  {
  public:
    Square(const point_t & pos, double side);

    double getArea() const noexcept override;
    rectangle_t getFrameRect() const noexcept override;
    void move(const point_t & pos) noexcept override;
    void move(double dx, double dy) noexcept override;
    void scale(double k) override;

  private:
    point_t pos_;
    double side_;
  };
}

#endif
