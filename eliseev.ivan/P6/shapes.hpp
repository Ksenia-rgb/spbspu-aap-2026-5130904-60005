#ifndef SHAPES_HPP
#define SHAPES_HPP

#include "shape.hpp"

namespace eliseev
{
  class Rectangle: public Shape
  {
  public:
    Rectangle(double width, double height, const point_t& pos);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(double dx, double dy) override;
    void move(const point_t& pos) override;
    void scale(double k) override;
    Shape* clone() const override;

  private:
    double width_;
    double height_;
    point_t pos_;
  };

  class Ellipse: public Shape
  {
  public:
    Ellipse(double rx, double ry, const point_t& pos);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(double dx, double dy) override;
    void move(const point_t& pos) override;
    void scale(double k) override;
    Shape* clone() const override;

  private:
    double rx_;
    double ry_;
    point_t pos_;
  };

  class Regular: public Shape
  {
  public:
    Regular(int angles, double radius, const point_t& pos);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(double dx, double dy) override;
    void move(const point_t& pos) override;
    void scale(double k) override;
    Shape* clone() const override;

  private:
    int angles_;
    double radius_;
    point_t pos_;
  };
}

#endif
