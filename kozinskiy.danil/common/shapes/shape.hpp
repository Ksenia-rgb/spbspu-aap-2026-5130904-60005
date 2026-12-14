#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "base-types.hpp"
#include <exception>

namespace kozinskiy
{
  class ShapeError: public std::exception
  {
  public:
    explicit ShapeError(const char* message) noexcept:
      message_(message)
    {}

    const char* what() const noexcept override
    {
      return message_;
    }

  private:
    const char* message_;
  };

  class Shape
  {
  public:
    virtual ~Shape() = default;
    virtual double getArea() const = 0;
    virtual rectangle_t getFrameRect() const = 0;
    virtual void move(point_t position) = 0;
    virtual void move(double dx, double dy) = 0;
    virtual void scale(double factor) = 0;
    virtual Shape* clone() const = 0;
  };
}

#endif
