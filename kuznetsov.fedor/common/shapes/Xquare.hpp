#ifndef XQUARE_HPP
#define XQUARE_HPP

#include <shapes/shapes.hpp>
class Xquare : public Shape 
{
    double side_;
    point_t pos_;

    public:

    Xquare(double side,const point_t& pos);

    double getArea() const override; 
    rectangle_t getFrameRect() const override;
    void scale (double k) override;
    void move (double dx,double dy) override;
};

#endif
