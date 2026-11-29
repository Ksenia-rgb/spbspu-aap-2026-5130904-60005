#ifndef YASKO_DIAMOND_HPP
#define YASKO_DIAMOND_HPP

#include "../shapes/shape.hpp"

namespace yasko
{
  class diamond: public Shape
  {
  public:
    diamond(const point_t &center, double verticalDiag, double horizontalDiag);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    point_t center_;
    double verticalDiag_;
    double horizontalDiag_;
  };
}

#endif
