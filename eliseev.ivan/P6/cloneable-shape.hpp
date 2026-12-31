#ifndef CLONEABLE_SHAPE_HPP
#define CLONEABLE_SHAPE_HPP

#include "../common/shape.hpp"

namespace eliseev
{
  class CloneableShape: public Shape
  {
  public:
    virtual CloneableShape* clone() const = 0;
  };

  template< class T >
  class Figure: public CloneableShape
  {
  public:
    explicit Figure(const T& shape):
      shape_(shape)
    {}

    Figure* clone() const override
    {
      return new Figure(*this);
    }

    double getArea() const override
    {
      return shape_.getArea();
    }

    rectangle_t getFrameRect() const override
    {
      return shape_.getFrameRect();
    }

    void move(double dx, double dy) override
    {
      shape_.move(dx, dy);
    }

    void move(const point_t& pos) override
    {
      shape_.move(pos);
    }

    void scale(double k) override
    {
      shape_.scale(k);
    }

  private:
    T shape_;
  };
}

#endif
