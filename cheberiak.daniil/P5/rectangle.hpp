#ifndef CHEBERIAK_RECTANGLE_HPP
#define CHEBERIAK_RECTANGLE_HPP
#include "base-types.hpp"
#include "shape.hpp"


namespace cheberiak{
    class rectangle :public Shape {
        double width_;
        double height_;
        point_t pos_;
    public:
        rectangle(double width, double height, point_t pos);
        double getArea() const override;
        rectangle_t getFrameRect() const override;
        void move(point_t point) override;
        void move(double dx, double dy) override;
        void scale(double k)  override;
        ~rectangle() = default;
    };
}
#endif