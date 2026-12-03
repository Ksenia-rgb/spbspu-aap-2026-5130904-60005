#ifndef BUBBLE_HPP
#define BUBBLE_HPP

#include "../base-types.hpp"
#include "../shape.hpp"

namespace udalcova
{
  class Bubble final: public Shape
  {
  public:
    Bubble(const point_t & pos, const point_t & circle, double radius);

    double getArea() const noexcept override;
    rectangle_t getFrameRect() const noexcept override;
    void move(const point_t & pos) noexcept override;
    void move(double dx, double dy) noexcept override;
    void scale(double k) override;

  private:
    point_t pos_;
    point_t circle_;
    double radius_;
  };
}

#endif
