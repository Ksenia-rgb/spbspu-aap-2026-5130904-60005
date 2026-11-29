#ifndef TRIANGLE_HPP
#define TRIANGLE_HPP

#include <cstddef>
#include "base-types.hpp"
#include "shape.hpp"

namespace andrijchuk {
    class Triangle: public Shape {
    private:
        static constexpr std::size_t numb_vert_tr = 3; 
        point_t vert_[numb_vert_tr];
        point_t pos;
    public:
        Triangle(point_t, point_t, point_t);
        double getArea() const noexcept override;
        rectangle_t getFrameRect() const noexcept override;
        void move(point_t pnt) noexcept override;
        void move(double dx, double dy) noexcept override;
        void scale(double mult) override;
    };
}

#endif