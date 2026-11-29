#ifndef COMPLEXQUAD_HPP
#define COMPLEXQUAD_HPP

#include <cstddef>
#include "./base-types.hpp"
#include "./shape.hpp"
    
namespace andrijchuk {
    class Complexquad: public Shape {
    private:
        static constexpr std::size_t numb_vert_cq = 4;
        point_t vert_[numb_vert_cq];
        point_t pos;
    public:
        Complexquad(point_t a, point_t b, point_t c, point_t d);
        double getArea() const noexcept override;
        rectangle_t getFrameRect() const noexcept override;
        void move(point_t pnt) noexcept override;
        void move(double dx, double dy) noexcept override;
        void scale(double mult) override;
    };
}

#endif