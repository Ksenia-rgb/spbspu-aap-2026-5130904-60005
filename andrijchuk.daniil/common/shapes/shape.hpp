#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "base-types.hpp"

namespace andrijchuk {
    class Shape {
        public:
        virtual ~Shape() = default;
        virtual double getArea() const noexcept = 0;
        virtual rectangle_t getFrameRect() const noexcept = 0;
        virtual void move(point_t) noexcept = 0;
        virtual void move(double, double) noexcept = 0;
        virtual void scale(double) = 0;
    };
}

#endif