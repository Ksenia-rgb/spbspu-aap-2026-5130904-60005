#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include <shapes/base-types.hpp>
#include <shapes/shapes.hpp>
#include <iostream>

class Rectangle : public Shape 
{
    rectangle_t rect_;

    public:

    Rectangle(const rectangle_t& rect);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void scale (double k) override;
    void move (double dx, double dy) override;

};

#endif
