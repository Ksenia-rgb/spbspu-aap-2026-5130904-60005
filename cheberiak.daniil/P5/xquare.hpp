#ifndef CHEBERIAK_XQUARE_HPP
#define CHEBERIAK_XQUARE_HPP
#include "base-types.hpp"
#include "shape.hpp"


namespace cheberiak{
    class xquare :public Shape {
        double side_;
        point_t pos_;
    public:
        xquare(double side, point_t pos);
        double getArea() const override;
        rectangle_t getFrameRect() const override;
        void move(point_t point) override;
        void move(double dx, double dy) override;
        void scale(double k)  override;
        ~xquare() = default;
    };
}
#endif